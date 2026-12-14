# Bedrock memory and directory (MD)

The memory and directory unit is the Bedrock's memory controller and coherence directory. Its registers start 7.5 MiB
into the node's register space, from the current-cell vector through the memory debug selector. Its register
layouts, with a grade on each field, are in [devices/bedrock_md/registers.toml](registers.toml); the generated
reference is [devices/bedrock_md/registers.md](registers.md). The register names and offsets are in the
[chip page](../bedrock/README.md), which this page extends and does not repeat.

No Bedrock specification is held. Field positions, access widths and the reset statements come from the public
Linux 2.5.40 SN1 memory-directory header and its companion. The public Linux v2.5.0 SN1 address header gives the
backdoor formulas. Coherence behaviour comes from the Origin 2000 paper and the MIPS and NEC processor manuals,
and the self-test and ECC code tables come from the shipped boot firmware and its memory diagnostic. Every fact
below carries a grade. A grade of established here means a published source states the fact. Inferred means a
reasoned reading, a software expectation or a sibling-chip reading. Nothing here is a hardware read.

Reset fetch, the compatibility segment (ckseg1) and the Bedrock node number, as the PROMs and IRIX use them: [platforms/decode-reset-and-kseg1.md](../../platforms/decode-reset-and-kseg1.md).

## Reset

- The refresh enable bit is cleared on reset, so the first DIMM operation must be a mode-register write. The
  header states this. The refresh enable and threshold survive a soft reset.
- Memory configuration, refresh control and directory configuration keep their contents through the soft reset
  that the header names. The header does not say which reset that is.
- The outgoing reply queue reads 12 entries in each header field and 24 in each data field at reset. The outgoing
  request queue defaults to four entries in each of its three fields.
- The header gives no reset value for the other registers. Those reset values are unknown.

## The outgoing request queue size register (hub offset `0x7c0050`)

Also searched as: MD register `0x40050`, the offset relative to the start of the MD block at `0x780000`, as an
emulator's access log names it; `outgoing_request_queue_size` in [registers.md](registers.md).

- Established (public SN1 header): the register is three 3-bit fields, one per request queue: processor interface 0
  at 10:8, interface 1 at 18:16 and the third queue at 26:24. Each defaults to four, which is also the maximum, so
  the reset value is `0x0000000004040400`. A request header occupies one entry.
- Observed (boot trace of a four-processor Tezro, IP35 PROM 6.210 and IRIX 6.5.30): a write to this register
  during bring-up, with a value equal to the reset default (from a trace summary; the raw access log is not
  held, and the write count per boot was not recorded). Inferred: the write restores the default and changes
  nothing.
- Software expectation: no read-back and no completion wait follows the write in anything examined, so a model
  that stores the value is sufficient. Unknown: whether a write above four, or a write while requests are
  queued, resizes the queue or is ignored; the header says neither. A readback after writing values 1 to 7 on a
  Bedrock would settle it.
- Unknown: the PROM instruction that issues the store. The PROM's register table lists the offset (a descriptor
  record, not a store), and no direct address formation with `0x7c` and `0x50` exists. The program counter of the
  store in a boot trace would settle it.
- The earlier-generation Hub keeps the same idea in `MD_MOQ_SIZE` at `0x2000a0`, with reply-queue size at 13:8 and
  request-queue size at 4:0; IRIX source for that Hub writes the default `0x3212` from the boot PROM
  (`MMS_RESET_DEFAULTS`) and the kernel's per-node init later writes `0x3012`, with the comment that the reply queue
  is reduced to avoid overflow corruption (IRIX source, hub initialisation and the PROM memory-directory setup;
  established for the Hub, not transferable to Bedrock, which has no such header in IRIX source). See
  [the Hub memory and directory page](../hub_md/README.md).

## Banks and sizes

- A node has eight software banks of 1 GB. Software bank n starts at node offset n gigabytes.
- The four DIMM positions in memory configuration each hold two physical banks. Each position has a byte with two
  bank enables, a DRAM width bit and a size code.
- Size codes in the companion header: 0 empty, 1 is 64 MB, 2 is 128 MB, 3 is 256 MB, 4 is 512 MB and 5 is 1 GB.
  The register header's rule is 64 MB times a power of two, which agrees. The companion is partly carried over
  from an earlier machine, so the code table is inferred.
- The bank-select field maps locational banks to software banks by exclusive-or.
- The header says software must ask the system controller whether a DIMM is x4 or x8/x16 before it sets the
  width. The header gives no encoding of the width bit.

- IA-64 view (software expectation, SGI's Linux port for the Itanium node, Linux v2.5.0; [platforms/sn1-ia64](../../platforms/sn1-ia64/README.md)):
  the same eight 1 GB software banks per node and the same size codes (1 to 5 for 64 MB to 1 GB, two banks per size
  nibble) appear in `mmzone_sn1.h`, and the port's fake firmware builds its memory map from them. The Itanium node's
  junk bus also carries the Synergy processor-bus ASIC that the timing register's `synergy_*` fields name.

## Backdoors into the directory and the ECC

The public SN1 address header defines carriers that software uses to reach the unit's storage through ordinary
loads and stores. The formulas are established as header facts. What the carriers hold is graded below.

- **Directory word.** The directory word for an ordinary physical address `pa` is at the Hub special space base
  plus seven eighths of 8 GiB, plus the node number bits, plus `(pa >> 3) & 0x3ffffff0`. Each 128-byte memory line
  has one 64-bit directory word, so words are on a 16-byte stride. For node zero the words begin at uncached
  address `0x90000001c0000000`, derived from the formula.
- **Page counter.** The header names an entry 8 bytes past the directory word, in each 16-byte slot. The header
  gives its address and says that counter and protection entries use four interleaves at a 16-byte stride. It
  gives no counter fields, increment or saturation rules, and no alias rule. Its contents are unknown.
- **Protection entry.** The protection accessor adds 0x408 to the seven-eighths base. It selects one entry per
  16 KiB page, using bits 8:7 of the physical address for one of four interleaves. The header gives no meaning for
  the entry's bits, so access enforcement is unknown.
- **Memory ECC entry.** Five eighths of the node space holds one check byte per doubleword:
  `(pa & NASID_MASK) | 5/8 * 8 GiB | (((pa >> 3) & 0x3fffffff) ^ 7)`. The halfword form uses `^ 6` and covers two
  bytes. The header states the formula only.
- **Scrub carrier.** Four eighths of the node space uses the same index transform as the ECC entry. The header
  names it and says nothing more. The boot firmware's memory test reads check bytes through it, so a byte read
  must return the check byte. What a store there does is unknown.

Directory word formats (both flavors use bits 1:0 for the format):

- Format 0 is unowned, 1 is pointer, 2 is shared fine, and 3 is shared coarse in the standard flavor or shared sparse
  in the premium flavor. The directory configuration register's bit 0 selects the premium flavor, which uses 64-bit
  words. The standard flavor uses the low 32 bits.
- Pointer format: state in bits 4:2 (0 exclusive, 4 busy shared, 5 busy exclusive, 6 wait, 7 poisoned), first
  pointer in bits 15:8, and in a premium word bits 24:22 extend the pointer to bits 10:8. A pointer carries its node
  above three device bits. Device bit 1 marks an I/O owner. A processor's slice is device bit 0 plus device bit 2
  shifted down one, so slices 0 to 3 are device values 0, 1, 4 and 5.
- Shared-fine format: first tag in bits 4:2 (premium adds 23:22) and first vector in bits 15:8 (premium adds 31:24).
  A vector bit stands for one processor interface, not one processor. That reading is inferred from the
  diagnostics that exercise the format.

## Directory state and the protocol

The header names the states but not the transitions. The expected protocol is inferred for Bedrock from the
Origin 2000 Hub paper and from the processor side.

- Software expectation for the Origin 2000 Hub, from Laudon and Lenoski (ISCA 1997, section 3.2): a read of an unowned line
  makes the reader the exclusive owner. A read of a shared line adds the reader to the sharers. A read of a line
  another processor owns ends shared between the two after an intervention. A read-exclusive or upgrade makes the
  requester the owner and invalidates other copies. An owner's write-back returns the line to unowned. Clean
  exclusive and shared copies are dropped without telling the directory.
- Inferred for Bedrock: the same protocol carries over. The directory transitions that the boot diagnostic checks
  are the protocol's, not a Bedrock specification.
- Established for the processor, from the NEC VR10000 and VR12000 manual (U10278EJ4V0UM00, revision 4) and the MIPS
  R10000 manual version 2.0: under cache algorithm 5 a load miss issues a coherent block read shared, which may
  return an exclusive line. Under algorithm 4 a load miss issues a coherent block read exclusive. A store miss
  issues a read exclusive, and a store to a shared copy issues an upgrade. Algorithm 3 and uncached references make
  no coherent request. Index and hit WriteBack Invalidate write a dirty block back and drop a clean one. Hit Invalidate drops the block without a write-back.
- Unknown: the busy and wait states on Bedrock, what the unit does to a word for an I/O requester, the
  premium-directory behaviour of each transition, and how an instruction fetch's read is classed.

## Error records and check codes

The memory error register holds an address, an eight-bit syndrome and a valid and overrun flag pair for each of
three kinds. The kinds are read correctable, write uncorrectable and read uncorrectable. The address and syndrome
belong to the earliest error of the highest priority. A kind's overrun is set when its address could not be
recorded. Bit 63 is set when uncorrectable errors reached different cache lines. The header's summary gives the
order of each pair's bits in one place only, so the pair order in the defs file is inferred. The directory error
record follows the same rule. Its valid bits are explicit in the header: 63 uncorrectable, 62 double-bit
protection, 61 correctable and 60 correctable protection, with the overrun bits 59 to 56 in the same order.

**Memory and directory check codes (unknown).** The unit stores one check byte per doubleword and checks it on reads, and the
directory word carries check bits (premium flavor: seven bits at 37:32 and 48; standard flavor: six bits at 21:16). The
column tables for both codes that an earlier version of this page listed were said to be the boot firmware's memory
diagnostic's own tables. They could not be reproduced: neither table, as bytes, halfwords or words, is in any of the shipped
firmware images or IRIX objects held for this check, so the lists are removed rather than left as unverified facts. Route:
disassemble the memory diagnostic (the table may be built by code rather than stored) or find a published check-matrix
page for the Bedrock memory and directory unit.

**Checking on a read.** The header gives the error records. The behaviour that makes them fire is inferred from the
diagnostics:

- A write with ECC in force regenerates the check field. A write with the ignore bit set stores the word as written.
- A read of a line whose check byte or word disagrees is checked, unless the ignore bit is set. A correctable
  syndrome latches a correctable error and corrects the stored value. Any other nonzero syndrome latches an
  uncorrectable error.
- An uncached read of an uncorrectable doubleword takes a bus error, which the diagnostic requires. What a cached
  read of the same doubleword does is unknown. The processor manual says a double, single or partial-word read
  with the error indication posts a Bus Error, and a block read posts a Cache Error. Which one the Hub's reply
  produces for a cached read is not established.
- A data write to a marked line rewrites the entry and unmarks the line. The header does not state that. It is
  inferred from the diagnostics that write data and then read it back cleanly.
- The scrub carrier reads and writes the check byte of the block it covers. Its store semantics are unknown.

## Memory special space (fetch-and-op)

The processor's uncached attribute 2 selects the memory special space. The unit reaches ordinary node memory
through its fetch-and-op operations. The Bedrock header describes only the operation cache: two status registers,
each with a valid bit and a 27-bit address at bits 32:6. Each cached entry is one 64-byte block.

The operation encodings are inferred for Bedrock from the public SN2 header (Linux v5.3, `arch/ia64/include/asm/sn/mspec.h`),
where the block is 64 bytes and the first 8 bytes are the variable:

- A load at offset 0 returns the value. A load at 8 fetches and increments. A load at 16 fetches and decrements.
  A load at 24 fetches and clears.
- A store at 0 stores. A store at 8 or 16 increments or decrements and ignores the data. A store at 24 ands and a
  store at 32 ors.
- A store at 56 clears a cache entry. No consumer issues it, and the offsets 40 and 48 are never issued.
- Bit 2 of the address selects a 32-bit word of the variable. An operation then acts on that word only.
- The fetch-and-op test in the boot diagnostic confirms the 32-bit form and the word-wise increment and decrement.
  That is a software expectation, not a hardware read.

Whether Bedrock performs the operation in a cache, and what an operation on a line held in a processor cache does,
are unknown.

## Interrupts

- A correctable memory or directory error raises level-1 bit 61. The public interrupt tables give the number.
  The line that raises it on Bedrock is inferred from the diagnostic's wait on that bit.
- An uncorrectable memory or directory error raises error-interrupt pending bit 24. The processor-interface header
  assigns the bit to memory and directory errors, and its comment says it must be cleared in the MD unit. The line
  that raises it is inferred. The diagnostics wait on the bit through the monitor's interrupt path.
- The per-processor uncached-uncorrectable pair, bits 20 and 21, is in the processor-interface header. Whether the
  MD unit raises them is unknown.
- The error line follows pending bits under the mask, as the processor-interface page records. Which interface
  each error reaches is unknown.

## Self-test (software expectation)

The stock boot firmware uses the self-test registers in a fixed sequence. The sequence is a software expectation,
read from the shipped firmware's disassembly. It does not establish the hardware's command precedence, self-clearing
behaviour, reset status, algorithm or duration.

1. Write 0x4 to self-test control to reset the engine.
2. Write the pattern with bit 7 set to self-test data. The memory probe supplies pattern 0x5a, so the data word is 0xda.
3. Write a start word to self-test control. The start word is `((dimm << 5) & 0x60) | ((bank << 4) & 0x10) | 1`. The
   eight start words for DIMM-bank pairs 0/0 through 3/1 are 0x01, 0x11, 0x21, 0x31, 0x41, 0x51, 0x61 and 0x71.
4. Poll the status done bit until it sets or a deadline passes. The deadline is inferred to be about 625 ms.
5. On done with passed clear, read the error address, the directory error data and the four memory error data
   registers. If done never sets, write 0x2 to stop the engine and report a hang.

The firmware accepts a result only when both done and passed are set. A status word that stays zero is a timeout,
not a bad-memory report.

The zero-pattern phase, with data 0x80 (write control set, pattern zero, no other control), is inferred to write
zero through the selected bank and to clear its check marks. The name of the control bit supports that reading.
It has not been checked on hardware.

## Page migration

Does the Bedrock count references per page and interrupt on migration? **Yes, as far as the shipped software and its
header say; what the silicon does has not been measured.** Also searched as: page counters, migration candidate,
`MD_MIG_*`, reference count, IP35 NUMA migration, Origin 3000, Origin 350, Tezro, Fuel.

| Part | Statement | Grade |
|---|---|---|
| Counters | the memory controller keeps a reference count per page for each node in the page's protection entry. The shipped IRIX 6.5.30 header defines it as bits 23:5 of a premium-DIMM entry (width `0x7ffff`) and bits 15:5 of a standard-DIMM entry (width `0x7ff`); bits 4:3 are the per-page migration mode (0 off, 1 previous-relative, 2 initial-absolute, 3 initial-relative). The header's protection-field mask (`0xff`) overlaps bits 7:5, so which bits are protection and which are count is unresolved | established (header constants); layout overlap unknown |
| Configuration | `MD_MIG_CONFIG` at `+0x780018`: enable (bit 32), node mask (bits 23:16), interval (bits 9:0, units not given); the software that uses the migration interface never writes it, so who sets the enable is unknown | established ([registers.toml](registers.toml)) |
| Thresholds | `MD_MIG_DIFF_THRESH` `+0x7c0040` and `MD_MIG_VALUE_THRESH` `+0x7c0048`: valid bit 63, value bits 14:0 | established |
| Candidate | `MD_MIG_CANDIDATE` `+0x7c0030`, read through the clear alias `+0x7c0038`: valid (63), type (33), overrun (32), node id (bits 31:24 in the header's node macro), initiator 11 bits at 31:21 (the header lists both fields; they overlap), page address bits 20:0 | established (header) |
| Interrupt | pending bank 0 bit 3 of the processor interface (`ip_page_migration`) in [Bedrock PI](../bedrock_pi/README.md); the header says only one processor per Bedrock should enable it; the remap register can forward it to the I/O interface | established (header) |
| Threshold sense | software stores a down-counted difference threshold (`0x7fff` minus the wanted difference) in the IRIX 6.5.10 to 6.5.16 IP35 kernel; the Origin 2000's kernel source says a Hub 2.1 and later compares against the mask minus the register value. So the IP35 compare is probably down-counted too | inferred |
| Does silicon increment the count on a remote access and raise the interrupt | nothing independent of the headers and kernels was found: no hardware read, no manual page. A backdoor page-counter address block exists (counters interleaved at four addresses 0x10 apart, per the header) | unknown; settled by a Bedrock reference or a measurement on an Origin 350 with migration enabled |

The IRIX 6.5.10 to 6.5.16 IP35 kernel reads the candidate through its clear alias and arms the thresholds with bit 63 set. The clear
alias removes the candidate only by inference. The [chip page](../bedrock/README.md) covers the IRIX side of the same sequence.
Whether our emulation model implements the counters is a statement about the model, not the chip, and is not recorded here.

## Refresh

The header gives the threshold as 3125 Bedrock clocks, which is 4096 refreshes per 64 ms (15.6 microseconds each).
The Origin 3000 architecture book says the interface refreshes about every 8 microseconds. The two disagree, and
the clock rate that would reconcile them is inferred. The conflict is unresolved. Refresh progression is not a
property the header describes beyond the threshold and the enable bit.

## Bring-up and software expectations

- Refresh is off after reset, so firmware's first DIMM operation is a mode-register write (the header states the reset
  value; the sequence is a software expectation). Then it sizes and tests memory with the self-test sequence below.
- The stock IP35 PROM uses performance counter 0 as a software lock word during its memory-copy phase (claim and release
  bits around a per-processor table check) and the Itanium port uses it the same way. The register is plain storage for
  that purpose; nothing counts into it. Rating: software expectation from PROM disassembly.
- The current-cell register selects which regions may reach the node's Hub-special registers; with a region's bit clear
  the local and remote register windows are denied. Its reset value is unknown, and a zero reset would make the L1 UART
  unreachable through the remote window OpenBSD uses. Settled by a trace of the PROM's writes to `0x780000` or a read after
  PROM hand-off.
- The queue-size register's write during bring-up with its default value is described above.

## Timing and ordering

- Refresh: the header's threshold is 3125 clocks; see [Refresh](#refresh) for the unresolved disagreement with the
  architecture book.
- Self-test: the firmware's deadline for done is inferred at about 625 ms; no source gives the engine's duration.
- Directory and ECC backdoors take effect on the write; nothing held states a settling time. Unknown; would be settled by a
  hardware trace of a backdoor write followed by a read.

## DMA

The unit is the memory and directory target of DMA and block transfers and is not itself a bus master or a descriptor
engine. Rating: inferred (the datasheet's statement; no public source says otherwise).

## Byte order and revisions

- Register and backdoor words are 64-bit. The backdoor ECC carriers are accessed in byte lanes whose addressing follows the
  big-endian layout (`^ 7` byte carriers); the details are in [Backdoors into the directory and the ECC](#backdoors-into-the-directory-and-the-ecc).
- Revisions. Unknown: whether the unit differs between Bedrock revisions; the revision register is in the
  [local block](../bedrock_lb/README.md); would be settled by a Bedrock specification or reads on two revisions.

## Errata and driver workarounds

- The header's issue-block debug selector width conflict (prose says three bits, both endian layouts declare two) is
  recorded under [Known gaps](#known-gaps-and-what-would-settle-them).
- No Bedrock MD erratum is published. Unknown: whether any exists; would be settled by a Bedrock revision guide.

## Known gaps and what would settle them

- Field positions of the miscellaneous error words and the protocol error record. Route: the header's field
  tables for those registers, read in full.
- Reset values of every register except the header's statements above. Route: a Bedrock specification or a read of
  a running machine after firmware hand-off, with the explicit agreement that physical tests need.
- The width conflict in the issue-block debug selector. Route: the header's endian layouts against its prose.
- The order of the valid and overrun bits within each memory error flag pair, and the bits 54 to 52 that the
  diagnostic waits on. Route: the header's flag summary, read against the diagnostic.
- Whether the page counter at the `+8` offset counts, and what the protection entry's bits mean. Route: a
  hardware counter specification or a matching-revision measurement.
- Refresh interval: the 3125-cycle threshold against the book's 8 microseconds. Route: the Bedrock clock rate from
  a specification, or a measurement of refresh traffic.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) and the [chip page](../bedrock/README.md) |
| reset values | [Reset](#reset) |
| bring-up sequence | [Bring-up and software expectations](#bring-up-and-software-expectations) and [Self-test](#self-test-software-expectation) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA](#dma) |
| byte order | [Byte order and revisions](#byte-order-and-revisions) |
| error behaviour | [Error records and check codes](#error-records-and-check-codes) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | Unknown: whether the unit differs between Bedrock revisions; would be settled by a Bedrock specification or reads of one register on two revisions |
| software expectations | [Bring-up and software expectations](#bring-up-and-software-expectations) |
| pixel formats and arithmetic | Not applicable: the unit holds memory, directory and ECC state, not pixel data |
| algorithms | [Error records and check codes](#error-records-and-check-codes) for the SECDED codes, and [Directory state and the protocol](#directory-state-and-the-protocol) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Banks and sizes](#banks-and-sizes) for the DIMM positions and bank selection |

Checklist: complete
