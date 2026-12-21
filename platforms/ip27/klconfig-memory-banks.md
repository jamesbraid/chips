# IP27 KLCONFIG memory banks: how a guest turns bank sizes into memory ranges

Origin 200, Origin 2000, Onyx2 (Hub, IP27) node board. Names: KLCONFIG memory bank component (`KLSTRUCT_MEMBNK`, `klmembnk`),
`membnk_bnksz` index and bank numbers versus the Origin 200 maintenance guide, `membnk_memsz`, memory map, memory descriptors, "slot", 128 MB slot, `slot_psize_compute`,
`kl_add_memory_ip27`, `MD_MEMORY_CONFIG` bank size codes.

Questions answered:

1. Where does OpenBSD on IP27 get its memory map, which structure does it read, and how can a page at a high physical
   address enter its free list?
2. Where does a guest get 320 MiB of usable memory on a 256 MiB machine, which structure does it read, and what must a model
   write so the advertised ranges match what is backed?

Companion pages: [node configuration](node-configuration.md), [PROM routing tables](../../software/firmware/ip27/prom-routing-tables.md), [the Hub memory
configuration word](../decode-mapped-uncached-and-region.md), [IP35 memory population](../ip35/memory-population.md) for the
Bedrock equivalent.

## The structure (established)

The node board's entry in KLCONFIG (the board list reached from the per-node directory) carries one memory-bank component
(IRIX 6.5.7 `klmembnk_t`):

| Field | Meaning |
|---|---|
| component header | the generic component record |
| `membnk_memsz` | total memory of the node in megabytes |
| `membnk_dimm_select` | bank-to-physical-address mapping (the PROM's DIMM swap setting, below) |
| `membnk_bnksz[8]` | one halfword per bank, **megabytes**; 8 entries in M mode, 4 in N mode (`MD_MEM_BANKS`) |
| `membnk_attr` | bit per bank, set when the bank has premium directory memory |

Bank b is the 512 MB window at node offset b << 29 (`MD_BANK_SHFT`). The size codes of the Hub memory configuration word are
4 MB shifted left by the code: 64 MB, 128 MB and 512 MB are the codes the header marks valid. The IP27 PROM does not refuse 256 MB banks by
board type; it disables one only when the node's processor clock is 180 or 195 MHz ([decode page](../decode-mapped-uncached-and-region.md), "Bank enable"),
so a 256 MB bank can appear on a faster node (a held 270 MHz Origin 200 reports two).

## Which bank number: the maintenance guide, the hinv listing and the array index

The index of `membnk_bnksz` is the *locational* bank: bank 0 is the DIMM position in slot 0 of the node board, and the PROM's and
hinv's "Bank n" is that index (**established**, IRIX 6.5.7 `sn0hinv`, which loops over the array and prints the index). When the
PROM's swap setting is on, the same listing adds "Software Bank" = index XOR (dimm-select / 2); the swap exists so that bank 0 or
its partner can hold physical address 0 (`translate_hub_mcreg`, `swap_memory_banks`). The word "first fitted bank" is therefore not
the rule: an empty bank is skipped in the listing, but the PROM requires memory in bank 0 or, if swapped, bank 1.

Origin 200 maintenance guide (007-3709-002, printed pages 46 to 53) numbers four socket pairs bank 0 to bank 3, outermost pair
first, and says to fill from bank 0 inwards without skipping. Four banks agrees in count with the four-entry array of N mode (`MD_MEM_BANKS`; the node board has eight sockets), and a real Origin 200 hinv capture shows "Bank 0, 64 MBytes" on a machine whose minimum fitted pair is 2 x 32 MB
(the guide's minimum module size). That makes the guide's bank 0 the array's index 0 on a one-pair machine (**inferred**: two
vendor statements chained). Which socket pair corresponds to each higher index is a board-wiring fact no held manual states
(**unknown**, would be settled by an hinv listing from a machine with known DIMM positions, one pair moved at a time).

## How a guest turns it into ranges (established for IRIX and OpenBSD)

Both read only this component, not a range list. IRIX `slot_psize_compute` and OpenBSD `kl_add_memory_ip27` (sginode.c, at
commit 2df91d80c104636deeef8124252ddd5951b55fbf) implement the same rule. A slot is 128 MB (`SLOT_SHIFT` 27); a node has 32
slots in M mode, 16 in N mode; bank b owns slots 4b to 4b+3. For bank size S in MB:

- S at most 128: only the first slot of the bank (slot 4b, at node offset b * 512 MB) holds memory, S MB of it. The other three
  slots of the bank are empty.
- S above 128: all four slots hold memory, S/4 MB each, at node offsets b * 512 MB + k * 128 MB for k = 0 to 3.

(IRIX's note on this branch calls it a hack for 128 MB DIMM banks.) The base of each range is `nasid` shifted left by 32 (M
mode) or 31 (N mode), plus the slot offset. The kernel does not manage the first 32 MB; OpenBSD skips them too. Each slot's range is
registered in the physical-page free list ("memrange") as it is computed, so any page in a registered range can be handed out;
nothing checks the range against what the machine backs.

If the PROM's "swap all banks" setting is on, the IRIX kernel reads `membnk_bnksz[(slot / 4) ^ (membnk_dimm_select / 2)]`,
that is, the structure is in locational order and the kernel swaps pairs into software order. OpenBSD does not translate (it
reads the dimm-select field only for a debug print), so the two disagree when the swap is on; IP35 behaves the same way
([IP35 memory population](../ip35/memory-population.md)).

## Worked case: 320 MiB on a 256 MiB machine

The advertised ranges total 256 MiB (four 64 MB pieces); 320 MB is only the top address of slot 2, not an amount of usable memory. The "320 MiB usable" premise is wrong: the guest is told about 256 MiB spread over a 320 MB span.

A model that declares its whole 256 MiB as bank 0 (size 256) has declared four 64 MB pieces. The guest registers 0 to 64 MB,
128 to 192 MB, 256 to 320 MB and 384 to 448 MB. If the machine backs only 0 to 256 MB contiguously, the second half of
slot 1 and all of slots 2 and 3 are advertised but not backed: slot 2 ends at 320 MB (0x14000000), so the highest registered
page is just below it, which is what a top-down allocator reaches last (a store at 0x13ffc000 in the reported fault).
**Established** for the rule; the fault itself is a model run.

What a model must write so that advertised equals backed (derived from the rule, **established**):

- Contiguous memory of N MB starting at node offset 0 can be described only in two shapes: banks of 512 MB each (each gives four
  contiguous 128 MB slots, so 512 MB, 1 GB ...), or one or two banks of at most 128 MB (each bank gives only slot 4b).
- A 256 MB machine has no exact contiguous description. Either back the four 64 MB pieces the guest computes (0, 128, 256
  and 384 MB offsets), or describe two 128 MB banks and back 0 to 128 MB and 512 to 640 MB, or use 512 MB. Declaring bank 0 as
  256 and backing 256 MB contiguous is the mismatch.
- The guests never hand out the first 32 MB (the IRIX free-memory base is 0x2000000, OpenBSD skips it), so the PROM and
  directory areas there need no exclusion from the declared ranges.

`membnk_memsz` is the total in MB; the guests above do not use it for the ranges (IRIX computes from the bank array), so it
cannot repair a mismatched bank array.
