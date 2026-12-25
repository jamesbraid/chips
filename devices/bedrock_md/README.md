# Bedrock memory and directory (MD)

The memory and directory unit is the Bedrock's memory controller and coherence directory. Its registers start 7.5 MiB
into the node's register space, from the current-cell vector through the memory debug selector. Its register
layouts, with a grade on each field, are in [devices/bedrock_md/registers.toml](registers.toml); the generated
reference is [devices/bedrock_md/registers.md](registers.md). The register names and offsets are in the
[chip page](../bedrock/README.md), which this page extends and does not repeat.

No Bedrock specification is held. Field positions, access widths and the reset statements that the header gives come from the public
Linux 2.5.40 SN1 memory-directory header and its companion. The other reset values come from the IP35 PROM
register table ([Reset](#reset)). The public Linux v2.5.0 SN1 address header gives the
backdoor formulas. Coherence behaviour comes from the Origin 2000 paper and the MIPS and NEC processor manuals,
and the self-test and ECC code tables come from the shipped boot firmware and its memory diagnostic. Every fact
below carries a grade. Established means read in full from a public header, a published document or a shipped binary; a
register header's statement about hardware is a software definition, so as a statement about the silicon it is established, and the registers.toml grades say which source states it. Inferred means a reasoned reading or a sibling-chip
reading, with the reasoning given. Unknown names what would settle it. Nothing here is a hardware read.

Reset fetch, the compatibility segment (ckseg1) and the Bedrock node number, as the PROMs and IRIX use them: [platforms/decode-reset-and-kseg1.md](../../platforms/decode-reset-and-kseg1.md).

## Reset

- The refresh enable bit is cleared on reset, so the first DIMM operation must be a mode-register write. The
  header states this. The refresh enable and threshold survive a soft reset. The refresh control register's reset word is
  `0x800`: threshold 2048 clocks, enable clear (the header's reset-default constant, and the PROM register table agrees;
  established). It is not the operating threshold: the header's 3125-clock figure and the PROM's 1562 or 3125 are
  what software writes before it enables refresh (see [Refresh](#refresh)).
- Soft reset keeps the memory configuration, the refresh enable and threshold, and the directory configuration, each by the
  header's own statement. Directory words and the check bytes are held in DIMM storage that the same configuration keeps
  refreshing and addressable, so they probably survive too; that is inferred, because no source states it. Unknown:
  whether a soft reset clears the directory or the check bytes in hardware. The soft-reset path of PROM 6.210 (from `0x1fc01bac`
  to `0x1fc01d60`, the stretch read) stores zero to the performance counter 0 register (`0x790010`) and touches no other MD
  register; it does not read directory or ECC state in that stretch. A readback of a backdoor word across a soft reset
  would settle it.
- A write to the outgoing reply queue size register resets the credit counters to the defaults (the header says so, with
  the fields read-only; established). A read returns the counters' current values, not the last write. Nothing
  held writes the register: the PROM table lists it and no shipped software access was found.
- Memory configuration, refresh control and directory configuration keep their contents through the soft reset
  that the header names. The header does not say which reset that is.
- The outgoing reply queue reads 12 entries in each header field and 24 in each data field at reset. The outgoing
  request queue defaults to four entries in each of its three fields.
- The header gives no reset value for the other registers. The IP35 PROM 6.210 carries a register table in the same layout as IRIX's
  hwreg tables (24-byte register records and 16-byte field records); there each field has a "set upon reset" flag and a "system reset
  initial value", and a register's reset is the OR of its flagged fields (IRIX source, `hwreg_reset_default`; table layout decoded
  from the image). That is a vendor statement of reset values, so `registers.toml` grades them established in the retools sense (the
  source states them), and as a prose rating they are established: a firmware table, never a hardware read, and registers
  or fields the table leaves unflagged (reserved fields, the self-test control and status words) have no stated reset, so those
  are unknown. The table's values were checked against the image for every register that carries one.

## The outgoing request queue size register (hub offset `0x7c0050`)

Also searched as: MD register `0x40050`, the offset relative to the start of the MD block at `0x780000`, as an
emulator's access log names it; `outgoing_request_queue_size` in [registers.md](registers.md).

- Established (public SN1 header): the register is three 3-bit fields, one per request queue: processor interface 0
  at 10:8, interface 1 at 18:16 and the third queue at 26:24. Each defaults to four, which is also the maximum, so
  the reset value is `0x0000000004040400`. A request header occupies one entry.
- Inferred, from a trace summary only: a boot of a four-processor Tezro (IP35 PROM 6.210 and IRIX 6.5.30) is reported to
  write this register during bring-up with a value equal to the reset default. The raw access log is not held and the
  write count per boot was not recorded, so this is not re-checkable here and is not graded established. Inferred: the write
  restores the default and changes nothing.
- Established: no read-back and no completion wait follows the write in anything examined, so a model
  that stores the value is sufficient. Unknown: whether a write above four, or a write while requests are
  queued, resizes the queue or is ignored; the header says neither. A readback after writing values 1 to 7 on a
  Bedrock would settle it.
- Unknown: the instruction that issues the store. The PROM's register table lists the offset (a descriptor
  record, not a store). A constant-tracking scan of the PROM 6.210 code (lui, ori, daddiu, shift and add forms, with
  base-plus-displacement stores) finds no formation of the local address `0x17c0050` or `0x7c0050`; the same scan finds the
  known read of `0x7c0018` at `0x1fc05b1c` and bases of `0x7c0000` at `0x1fc1ab8c`, `0x1fc69dec`, `0x1fc6a3b4` and `0x1fc6a7f8`, none
  with displacement `0x50`. So any store is through a computed address (a table-driven or indexed access), which was not
  traced. The program counter of the store in a boot trace would settle it.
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

- IA-64 view (established, SGI's Linux port for the Itanium node, Linux v2.5.0; [platforms/sn1-ia64](../../platforms/sn1-ia64/README.md)):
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
  16 KiB page, using bits 8:7 of the physical address for one of four interleaves. The SN1 header gives no meaning for
  the entry's bits, so access enforcement is unknown. The IRIX page-migration code places per-page reference counts
  and a migration mode in the protection entry ([Page migration](#page-migration)); whether the page counter entry
  above is separate storage from it is unknown (a hardware read of both after remote accesses would settle it).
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
- A pointer word also carries a priority field (7:5), a local-protection bit, a critical-word offset (premium 42:40,
  standard 26:24) and a second pointer (premium 47:43 and 56:54, standard 31:27); the local-protection bit is 38 in a
  premium word and 22 in a standard one (public header, established for the positions). The header gives no meaning for
  the priority, critical-word and second-pointer fields and the `ndir` diagnostic checks none of them, so their
  contents are unknown; a Bedrock specification would settle them.
- Shared-fine format: first tag in bits 4:2 (premium adds 23:22) and first vector in bits 15:8 (premium adds 31:24).
  A vector bit stands for one processor interface, not one processor. That reading is inferred from the
  diagnostics that exercise the format.

## Directory state and the protocol

The header names the states but not the transitions. The expected protocol is inferred for Bedrock from the
Origin 2000 Hub paper and from the processor side.

- Established for the Origin 2000 Hub, from Laudon and Lenoski (ISCA 1997, section 3.2): a read of an unowned line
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
- Instruction fetch (established for the processor, R10000 User's Manual v2.0): a cached instruction fetch that misses in
  the secondary cache issues a block read request (printed p. 113), an uncached one a double, single or partial-word read
  (p. 115), and either carries read cause 0, "instruction access", in SysCmd[4:3] (Table 6-5, p. 96), separate from data
  access, load-linked and prefetch. The manual's Table 4-2 lists the block-read command by cache algorithm for load
  and store misses only, so which command an instruction fetch uses under algorithms 4 and 5 is unknown, as is whether
  the Bedrock directory treats cause 0 differently from a data read (settled by a Bedrock specification or a trace
  of the request's cause bits).
- Unknown: the busy and wait states on Bedrock, what the unit does to a word for an I/O requester and the
  premium-directory behaviour of each transition.

## Error records and check codes

The memory error register holds an address, an eight-bit syndrome and a valid and overrun flag pair for each of
three kinds. The kinds are read correctable, write uncorrectable and read uncorrectable. The address and syndrome
belong to the earliest error of the highest priority. A kind's overrun is set when its address could not be
recorded. Bit 63 is set when uncorrectable errors reached different cache lines. The header's description puts
the valid bit at bit 0 of each pair and the overrun bit at bit 1, so the pairs are 53:52, 57:56 and 61:60 with valid
below overrun. The directory error
record follows the same rule. Its valid bits are explicit in the header: 63 uncorrectable, 62 double-bit
protection, 61 correctable and 60 correctable protection, with the overrun bits 59 to 56 in the same order.

**Memory and directory check codes.** The unit stores one check byte per doubleword and checks it on reads, and the
directory word carries check bits (premium flavor: seven bits at 37:32 and 48; standard flavor: six bits at 21:16). The
column tables are in the shipped sMDK diagnostics, not in the boot firmware or any IRIX object held; they are listed under
[ECC column tables](#ecc-column-tables-from-the-smdk-diagnostics) and graded inferred as the hardware's codes. No published
check-matrix page for the unit is held, which is what would make them established.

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
  That is established, not a hardware read.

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

## Self-test (established)

The stock boot firmware uses the self-test registers in a fixed sequence. The sequence is established,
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
| Thresholds | `MD_MIG_DIFF_THRESH` `+0x7c0040` and `MD_MIG_VALUE_THRESH` `+0x7c0048`: valid bit 63; value bits 14:0 are the register header's field (bits 31:15 reserved there); the companion header's value mask is 20 bits and IRIX writes overflow counts up to bit 18 on premium memory, so the hardware width is unknown | valid bit and bits 14:0 established (register header); width above bit 14 unknown, settled by a Bedrock specification or a readback of the register after writing ones |
| Candidate | `MD_MIG_CANDIDATE` `+0x7c0030`, read through the clear alias `+0x7c0038`, register header layout: valid (63), local (34), type (33), overrun (32), initiator 11 bits at 31:21, page address bits 20:0. The IRIX node macro takes the upper eight bits (31:24) of the initiator as the node id, so the two overlap. IRIX does not read overrun or local (see the decode below). The companion Linux header's older layout (address 17:0, node 28:20, overrun 29, type 30) disagrees and is not used | register header layout established; software's use of bits 31:24 is established |
| Interrupt | pending bank 0 bit 3 of the processor interface (`ip_page_migration`) in [Bedrock PI](../bedrock_pi/README.md); the header says only one processor per Bedrock should enable it; the remap register can forward it to the I/O interface | established (header) |
| Threshold sense | software stores a down-counted difference threshold (`0x7fff` minus the wanted difference) in the IRIX 6.5.10 to 6.5.16 IP35 kernel; the Origin 2000's kernel source says a Hub 2.1 and later compares against the mask minus the register value. So the IP35 compare is probably down-counted too | inferred |
| Does silicon increment the count on a remote access and raise the interrupt | nothing independent of the headers and kernels was found: no hardware read, no manual page. A backdoor page-counter address block exists (counters interleaved at four addresses 0x10 apart, per the header) | unknown; settled by a Bedrock reference or a measurement on an Origin 350 with migration enabled |

The IRIX 6.5.10 to 6.5.16 IP35 kernel reads the candidate through its clear alias and arms the thresholds with bit 63 set. The clear
alias removes the candidate only by inference. The [chip page](../bedrock/README.md) covers the IRIX side of the same sequence.
Whether our emulation model implements the counters is a statement about the model, not the chip, and is not recorded here.

## Refresh

The header gives the threshold as 3125 Bedrock clocks, which is 4096 refreshes per 64 ms (15.6 microseconds each).
The Origin 3000 architecture book says the interface refreshes about every 8 microseconds. At the 200 MHz clock the PROM
prints these are not a clock-rate disagreement: 3125 clocks is 64 ms over 4096 refreshes, 8 microseconds is 64 ms over 8192.
Inferred: they belong to DRAM parts with 4096 and 8192 refreshes per window. Refresh progression is not a property the header
describes beyond the threshold and the enable bit.
The stock PROM writes `7810 * clock / 1e9` (7.81 us, 1562 at 200 MHz) with bit 63, and doubles it to 15.62 us (3125 at 200 MHz)
for smaller DIMMs (see [memory bring-up](../../software/firmware/ip35/prom-memory-bringup.md)), so both the book's roughly 8 us
figure and the header's 3125-clock figure appear in firmware. Which DIMMs need which is inferred from that choice; a
refresh-rate figure from a DIMM data sheet at each size, or a measurement of refresh traffic, would settle it.

## Bring-up and software expectations

- Refresh is off after reset, so firmware's first DIMM operation is a mode-register write (the header states the reset
  value; the sequence is established). Then it sizes and tests memory with the self-test sequence below.
- The stock IP35 PROM uses performance counter 0 as a software lock word during its memory-copy phase (claim and release
  bits around a per-processor table check) and the Itanium port uses it the same way. The register is plain storage for
  that purpose; nothing counts into it. Rating: established from PROM disassembly. The PROM's read-modify-write
  of the lock word is itself bracketed by a test-and-set of the hub-wide lock in local-block scratch 3 (PROM routines
  `0x1fc066f8` and `0x1fc066dc`; established). The scratch-3 lock is broken after a bounded poll
  ([local block, scratch words](../bedrock_lb/README.md#scratch-words-as-the-prom-uses-them)), so a peer that holds a
  lock-word bit across that bound can have the PROM proceed anyway. Which of the two routines takes and which releases
  was not recorded: unknown.
- The current-cell register selects which regions may reach the node's Hub-special registers; with a region's bit clear
  the local and remote register windows are denied. The PROM's register table gives all ones (established; no hardware read), so every region starts inside the cell and the L1 UART
  stays reachable through the remote window OpenBSD uses; a zero reset would make it unreachable. A read after a hardware reset
  would confirm it; a trace of the PROM's writes to `0x780000` would show whether the PROM changes it.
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
- Unknown: what an access narrower than 64 bits does to a register. The header gives 64-bit widths only; would be settled by a Bedrock specification or a narrow-access read on hardware.
- Revisions. Unknown: whether the unit differs between Bedrock revisions; the revision register is in the
  [local block](../bedrock_lb/README.md); would be settled by a Bedrock specification or reads on two revisions.

## Errata and driver workarounds

- The header's issue-block debug selector width conflict (prose says three bits, both endian layouts declare two) is
  recorded under [Known gaps](#known-gaps-and-what-would-settle-them).
- No Bedrock MD erratum is published. Unknown: whether any exists; would be settled by a Bedrock revision guide.

## Role, consumers and special windows

- The unit has three blocks: issue (arbitrates requests, drives the DIMM address and control lines), memory (data and ECC)
  and directory (coherence state). It supports page migration, refreshes the DDR SDRAM, and has built-in self test over
  data, ECC and directory. Source: Origin 3000 System Architecture 108-0240-002, printed p. 2-13. US 6,751,698 B1 shows
  separate memory-data and directory-data paths (original PDF p. 1) and names the Bedrock memory and directory destination
  on PDF p. 14, sheet 11, fig. 7F; those pages do not define the backdoor address or the counters. Established
  (published statements).
- No public MIPS consumer touches an MD register on IP35. OpenBSD's only access is the Origin 200 LED write
  (`ip27_machdep.c` lines 426-432, IP27 only); its IP35 MD base is defined and unused. The out-of-tree port has no SN1 MD
  header (only a bank-count define, `agent.h` line 21). Memory size comes from PROM-left configuration records (OpenBSD
  `sginode.c` via `mnode.h` 362-365; `ip35-memory.c` 148-166), never from the configuration register. The Itanium port reads
  the four clear registers at probe (`huberror.c` 54-57 for `0x780058`). Established (survey of the cited trees).
- Established: Itanium `mem_refcnt.c` 31-32 reads the value threshold through the 20-bit mask of the companion
  header (`hubmd_next.h` 45-46), over-reading five reserved bits. `hubspc.c` 207-214 rewrites the two flash timing fields
  when a user maps the PROM. `io/l1.c` 208, 268 and 295-303 use performance counter 0 as a 20-bit lock word.
- Hub special windows: the LED sits at local register window offset `0xc0` plus 8 bytes per processor slice (Itanium
  `sn/leds.h` 17-19, `setup.c` 371), 64 bytes above the L1 UART at `+0x80` that OpenBSD and the out-of-tree port use. The
  UART registers appear in no MD header. No header says which unit decodes these windows; the Origin 3000 book gives
  local PIO to the local block (p. 2-17). The MD LED registers `0x7a0010` to `0x7a0028` are read-only value views (header
  1106-1132); whether a window write drives them is unknown, and the Origin 200 OpenBSD LED write does not transfer.
  Established. Would be settled by a PROM trace of window writes plus reads of `0x7a0010` to `0x7a0028`.
- Registers: `misc_error1` (`0x780048`) holds a 38-bit address plus flags (header 700-743); `misc_error0` (`0x780040`)
  holds message header fields and 2-bit error flags (640-654); both layouts are now in `registers.toml` (word 0 holds
  command, source, supplemental, virtual channel and tail at 6:0, 18:8, 30:20, 33:32 and 36; word 1 holds the address
  at 40:3; both end in the same crossbar-error field at 51:48 and six flag pairs at 63:52, the low bit of a pair meaning
  information captured and the high bit overrun). In each memory
  configuration lane, bit 2 (bits 2, 10, 18, 26) is not a defined field and the PROM decode ignores bits 3:2
  (established from the header field list and the PROM decode). The refresh-control header constant `0x800`, which it
  calls the reset default, agrees with the PROM register table value; the enable bit 63 is 0.
- Directory error: bits 32:3 hold the node-relative Hub special address of the entry, that is the seven-eighths backdoor
  base `0x1_c000_0000` plus the backdoor offset. The Origin 300 sMDK `ndir` test compares it only as a 32-bit truncation,
  with correctable valid for a single-bit error and uncorrectable valid for a double-bit one (reading the clear register
  clears it). Established.
- Sources of the diagnostic facts below: the Origin 300/350 sMDK diagnostic package ("sMDK Field Diagnostics (Origin 3000)
  6.124", the `field_diags_stand` product of an IRIX 6.5.17 offline build in the Internal Support Tools 2.7 distribution),
  by disassembly. Addresses are virtual addresses in the static MIPS-IV executables; image checksums (SHA-256): `ndir`
  `1211e6e5e6c0adc35fdfeb75a7013fa3f0252cc5f2e66597cf744ad8c6161fee`, `nmem`
  `09a10ceaa9f373a0b9bd3bb2c2267f9f166ac6dae45ac3aebd99fec017d43865`, `smdk` monitor
  `4dc74ee3f5cb17dba2d086dd866632c9b1a9a2a99278ab1b8dc5e9aada67c272`. Which of the three a cited address belongs to
  is stated where the program is named (`ndir`, `nmem`, or the monitor for `0xc000...` addresses).

## Directory entry layout, PROM probe and ECC carrier behaviour

- A Bedrock directory entry is one word with no low/high split (v2.5.0 `sn/addrs.h` lines 197-211, where both
  compatibility names map to one address). Mainline IP27's SN0 low/high pair is 8 bytes apart (`arch/mips/include/asm/sn/addrs.h`
  187-206) and does not transfer. For memory address `0x01a0_0000` the directory word is at `0x9000_0001_c034_0000` and
  the counter entry at `0x9000_0001_c034_0008`. The counter entry keeps the node and 16 KiB page bits and picks one of
  four interleaves 16 bytes apart (`addrs.h` 213-214, 268-273). The protection accessor adds `0x408` (218-223); the
  classifier tells counters from protection entries by bits 10 and 3 (331-333). The companion header gives zero as the
  software initial value for standard and premium directory words and counters (`hubmd_next.h` 268-292, 635-648) and states
  no hardware reset. Established as header facts. The inverse directory transform keeps the node bits and shifts the masked
  directory-word address left by 3 (derived; inferred).
- PROM protection probe: for software bank b in 0..7 and sample j in 0..15, physical = `(b << 30) + 0x3c000000 - j * 0x04000000`
  and device offset = `0x07800408 + b * 0x08000000 - j * 0x00800000`. That spans `0x408` to `0x3f800408` in a `0x4000_0000`
  protection aperture, 128 words in all. The first pattern is `0x599a599a599a599a` (the 16-bit pattern `X xor 0x5a5a` for
  X = 960 MB, replicated, consistent with the bank-configuration page). The first compare is under `0x0000ffff0000ffff`;
  later verification compares the whole word, then falls back to the mask, then clears and rereads the entries. Established
  for the loop shape (disassembly); established for what hardware must answer. Unknown: protection entry bit
  meanings, power-on values, aliasing across regions and interleaves, nonzero-region behaviour and the absent-bank read value;
  settled by a Bedrock specification or a matching-revision measurement.
- What the probe needs from a populated and an absent bank (established, from emulator runs of PROM 6.210 against both
  shapes; not a silicon measurement). A populated bank must hold the marker: with the store discarded and the load returning zero for
  every bank, the PROM cleared offsets `0x0780_0408` down through `0x0400_0408` and finished with memory configuration
  `0x2700_0000_0000_0000`, whereas when entries above the installed density alias lower ones (the protection address follows the same
  missing high DRAM address bits as the bank's memory) every sampled offset echoed the marker exactly and the configuration became
  `0x2700_0000_4b4b_4b4b`, size code 4 for each enabled descriptor position. So a 256 MiB bank wants its protection entries to repeat
  at 256 MiB. An absent bank must accept the marker store and must not echo the marker in the two lanes the PROM selects for that
  bank on the following load; neither access may raise a bus error (a rejected access at `0x0780_0408` raised Cause 7 at the PROM's
  load). Ordinary directory words beyond an installed bank's capacity must still fault. That the real chip mirrors, rather than the
  PROM merely accepting any echo, is inferred.
- The PROM's default-word producer (`0x1fc660b8`) writes `0x2700_0000_5353_5353` before probing (bit 61, bits 58:56 = 7 and
  every lane `0x53`, both enables and size 5), seen in a PROM boot with no SPD. Rating: established as the PROM's output.
- ECC accesses by the stock PROM (established, from its own half-word stores and traced register values): first
  aligned 16-bit zero stores; its paired-address check writes two 64-bit words at physical base + size/2 and +8, then writes
  and compares a 16-bit ECC carrier. Test values at ECC offset 6 are `a55a`, `5aa5`, `9999` and `6666`; the shared checker
  contains `0x1fc5552c` (carrier read) and `0x1fc55530` (data load). The base + size/2 value is `0x2000_0000` for the 1 GiB
  size code on bank 0, and ECC carrier `0x0400_0006` then holds the byte pair. The positioned check word the PROM expects
  at the carrier offset modulo 8 comes from these bits of the source register:

  | Memory address mod `0x40` | ECC carrier offset mod 8 | Check word position in source register |
  |---|---|---|
  | `0x00` | 6 | 15:0 |
  | `0x10` | 4 | 63:48 |
  | `0x20` | 2 | 47:32 |
  | `0x30` | 0 | 31:16 |

  The fourth case, physical `0x1fff_fff0`, maps to carrier offset `0x03ff_fff8` (position 0). The architectural low 16 bits of
  the register are zero in all cases, so the Bedrock ECC path must deliver the positioned half-word, not the low 16 bits.
  The SysAD signalling and the Bedrock lane wiring are unknown.
- Byte carriers are `^7` and half-word carriers `^6`: the half-word at carrier `k^6` (k an even doubleword index) holds the
  even doubleword's byte in its low half (byte carrier `k^7`) and the odd doubleword's in its high half. Inferred from the
  sMDK injector (`0x10013a80`), which reads the half-word at `carrier^6` and replaces the lane that `(carrier^6)&1` selects;
  the stock PROM only reads back what it wrote and cannot tell the orders apart. The header's comment that backdoor ECC
  bytes are packed little-endian and "require a swizzle" is on [the reset mode bits page](../../platforms/ip35/reset-mode-bits.md).
- Scrub carrier (`BDECC_SCRUB`, node 0 at `0x1_0000_0000` in node-relative form, same index transform as the entry
  carrier): the sMDK memory diagnostic stores a zero doubleword at the aligned scrub address before reading back a corrected
  one (`0x100138f0`, `sd $zero` at `0x10013944`), and its check-byte read routine (`0x10013950`) reads through the scrub
  carrier `^7`, not the entry carrier. Established. The existing text attributes those reads to the boot
  firmware's memory test; the diagnostic's own reads are what this disassembly shows, and which program does it was not
  re-checked. What a store means (block against line, whether a byte write overrides) is unknown.

## ECC column tables from the sMDK diagnostics

Rating: the table bytes are established as read from the `ndir` and `nmem` images named above (each entry is a 32-bit
big-endian word whose value fits in a byte; the lists below match the words at the cited addresses exactly). That they are
the hardware's codes is inferred: they are a diagnostic's own tables and no published source states them. The properties
below were checked arithmetically on the bytes read from the images (premium: 64 distinct odd-weight columns, XOR 0,
single-bit columns at indices 32 to 37 and 48; standard: 32 distinct odd-weight columns, XOR 0, single-bit columns at
indices 16 to 21; memory: 72 distinct odd-weight columns, XOR `0xff`).

- Properties: the premium table has 64 distinct odd-weight columns whose XOR is 0, with the check positions (indices
  32-37 and 48) as unit vectors. The standard table has 32 distinct odd-weight columns with XOR 0 and check positions at
  indices 16-21 (bits 21:16). The memory table has 72 distinct odd-weight columns, and their XOR is `0xff`.
- Directory codes (`ndir`, columns at `0x100187d8` premium and `0x100188d8` standard, one column per word bit):
  - Premium, 64 entries: `1f 2f 37 3b 3d 3e 07 0b 0d 0e 13 15 16 19 1a 1c` / `7f 4f 57 5b 5d 5e 67 6b 6d 6e 73 75 76 79 7a 7c` /
    `01 02 04 08 10 20 23 25 26 29 2a 2c 31 32 34 38` / `40 43 45 46 49 4a 4c 51 52 54 58 61 62 64 68 70`.
  - Standard, 32 entries: the premium first row, then `01 02 04 08 10 20 23 25 26 29 2a 2c 31 32 34 38`.
- Memory code (`nmem` table at `0x10024eb8`, 72 bytes; entry b for data bit b, then the 8 check-bit unit vectors):
  `13 23 43 83 2f f1 0d 07 d0 70 4f f8 61 62 64 68` / `1c 2c 4c 8c 15 25 45 85 19 29 49 89 1a 2a 4a 8a` /
  `51 52 54 58 91 92 94 98 a1 a2 a4 a8 31 32 34 38` / `16 26 46 86 1f f2 0b 0e b0 e0 8f f4 c1 c2 c4 c8` /
  `01 02 04 08 10 20 40 80`. Examples: data bit 5 gives syndrome `0xf1` (entry 5); check bit 4 gives `0x10` (entry 68).
- Reading: a word's syndrome is the XOR of the columns of its set bits. Zero means codeword, a column means that bit is in
  error, any other value is uncorrectable. For the memory code the diagnostic writes a zero doubleword, forces check entry b
  and expects the read to return `1 << b` (`0x100068d0` to `0x100068dc`), which fixes entry 0 as data bit 0. The check byte
  is written back after correction.
- Directory check field placement is already recorded (premium 37:32 and 48, standard 21:16); the diagnostic's injector
  (`0x100039a8`, `0x10003838`), check-bit predicate (`0x10005038`, `0x100050b0`) and section-4 printer (`0x10009340`,
  `0x100093f8`) support it. The flavour comes from directory-config bit 0.
- Directory SECDED injection (`ndir` section 2, `0x10003790` to `0x10003874`), established: write zero with ECC in
  force, set ignore, read back, write the raw non-codeword, clear ignore, read the memory line once through uncached
  space, then read the word through the backdoor and expect the nearest codeword. The error register must hold the
  injected syndrome at 46:40. For a double-bit error the uncached read must take a bus error; its handler clears PI
  error-pending bits 20 and 21 and the error-status clear aliases. The polling process (`0x100033c0`) blocks in monitor
  call `0x18` with argument `0x7e` (`0x10003474`) and records the register when bit 61 is set (`0x100035cc`); a second process
  (`0x100044d8`) blocks with `0x99` (`0x10004754`) and reads bit 63. `0x7e` = 64+61+1 and `0x99` = 128+24+1, both inferred
  (bank-1 bit 61 and error-interrupt bit 24). Sections 0, 1 and 3 write patterns with ECC in force and compare with the
  check field masked, so a write with ECC in force regenerates the field (inferred).
- Memory ECC requirements (`nmem` section 2: injector `0x10007250`, comparison `0x100072d0`, register check `0x10007010`,
  polling process `0x10006c50`), established: write the doubleword uncached, force the check byte through the
  five-eighths backdoor and read back uncached. A data bit is expected corrected; a check bit leaves the word unchanged.
  Before each read of the error register it blocks in monitor call `0x18` with arguments `0x7e`, 1 (`0x10006e60`), then
  requires a nonzero read-correctable field (bits 54:52 per the diagnostic; the header's pair is 53:52 with 55:54 reserved,
  so the diagnostic reads one reserved bit more). Bits 47:40
  must equal the forced entry and bits 32:3 the doubleword's physical address in place. After a correcting read the check
  byte reads back as the code's byte for the corrected word. Forced even-weight syndromes must make the uncached read take
  a bus error (handler installed for signal 10 at `0x100079d0`; handler `0x10009070` clears PI pending bits 20 and 21 and
  the clear aliases `0x438` and `0x458`). Before the section it clears the memory-correctable mask bit (bank 1 bit 61) in
  every PI mask (`0x100093f0`, called from `0x10006758`). It may set and clear the memory-block ECC ignore bit around a
  backdoor check-byte read.
- The sMDK monitor idle loop and interrupt handler service error-pending bits through one routine (`0xc000000000101298`):
  read the pending view at `0x3f8`, AND with the processor's own mask (`0x408` or `0x410` by slot), write the result to
  `0x400` to clear. On bit 24 it calls `0xc00000000010d904`, which reads the memory and directory error registers through
  their clear aliases (`0x7e0018`, `0x7c0018`, `0x7c0028`). Hardware interrupt 4 is the error line. That the call wakes
  the process blocked in call `0x18` is inferred. Established (monitor disassembly); this is the only known
  consumer that reads the clear aliases as part of normal error handling.
- Monitor privilege state (established, monitor disassembly): the monitor runs its own code, its idle loop included, with the interrupt-enable bit clear (Status
  `0xb40000e0`). It creates the diagnostic process with interrupts enabled and every interrupt-mask bit set (Status
  `0xb400ffe3` at `0xc000000000110b4c`; the exception-level bit there is set only for the return from exception).
- Two service points, both calling the routine at `0xc000000000101298`: the idle loop (call at `0xc000000000101670`, in the
  loop at `0xc000000000101664`), and entry 0 of the exception table, the interrupt handler, which on hardware interrupt 4
  (the error line, see [Bedrock processor interface, interrupts](../bedrock_pi/README.md#interrupt-banks-and-masks)) calls it at
  `0xc000000000111060`. Which of the two serviced a given injected error is not established.
- The processor's error mask bit therefore does two jobs: it is the idle loop's polling interest and it enables the error
  line. A diagnostic that waits on bit 24 needs the pending bit, readable through `0x400` and `0x3f8` alike and cleared by
  writing the bit to `0x400`, and the error line following pending bits under the mask (inferred from the code).
- The monitor's primitive that sets a bit in one processor's mask, chosen by slot, is `0xc00000000010c984`. It has three
  callers: `0xc00000000010cab0` passes bit 24 as a constant; `0xc00000000010cea4` passes one of two constant masks chosen by slot
  (`0x2aa555555` or `0x554aaaaaa`, neither with bit 24); `0xc0000000001101b0` passes a single shifted bit. The path from
  monitor call `0x18` with argument `0x99` to any of them was not traced: unknown. A hardware breakpoint on the call at
  `0xc000000000111060` during one injection would show whether the line path runs.
- Uncorrectable read response: the NEC VR10000 manual (U10278EJ4V0UM00 rev 4, printed pp. 106 and 316) says the CPU
  posts a Bus Error for a double, single or partial-word read response with the uncorrectable indication, and a Cache Error
  for a block response; a block read that gets an error completion posts a Bus Error (p. 316). The public PI header gives
  separate bits for uncached uncorrectable (20, 21), bad-quality data (25, 26) and uncorrectable cached-load (27, 28) next to
  bit 24 (`hubpi_next.h` 232-267, linux-2.5.0). Origin 3000 architecture book section 4.1 says SECDED errors cause
  interrupts handled by the cache-exception handler. Established for the processor side; inferred for the Hub. Unknown:
  whether a doubleword marked double-error and read cached completes with data or faults.
- Interrupts: a correctable directory error raising bank-1 bit 61 and an uncorrectable one raising error-interrupt bit 24
  is inferred from the `ndir` wait on the same monitor call as `nmem` and from the header comment on bit 24 ("must be
  cleared in MD", which names the unit, not its memory). The correctable bit 61 is listed in Itanium `sn1/intr.h` line 198
  (the Itanium port panics on it) and OpenBSD `hub.h` line 126. `nmem` clears bits 20, 21 and 24 in every present
  processor's error mask at the start of its uncorrectable phase (AND `0xffff_ffff_fecf_ffff`, `0x100095c0` via
  `0x100077a8` calling `0x100094f0`), installs the bus-error handler (`0x100079d0`, handler `0x10009070`) and restores the
  bits at exit (`0x10007e2c` calling `0x10009220`). Each injection (`0x10008810`, `0x10008a00`, `0x10008d30`) writes the
  doubleword, forces the check byte, reads uncached and takes a bus error, then waits for a flag its watcher sets after
  monitor call `0x18` argument `0x99` returns and the memory error register has been read (`0x10007fd0`, loop
  `0x1000834c`). Which interface the unit signals is unknown.
- Error priority (header): uncorrectable above protection above correctable; the diagnostic exercises only the two
  directory kinds. A region's cell bit also gates the local and remote register windows; the header attributes region size
  to the NI while the local block's revision register holds it (header lines 321-354), already in `registers.toml`.
- Memory-error pair bit order: valid at 52, 56 and 60, overrun at 53, 57 and 61, as the header's description states
  (established); the diagnostic's wait on bits 54:52 includes the reserved bit 54 and is not a different assignment.

## Fetch-and-op word forms, self-test and directory protocol as the diagnostics use them

Rating: established (Origin 300 sMDK diagnostics) unless marked.

- Fetch-and-op: `scct` synchronises on a read at offset 8 of the 64-byte block at `0x940000000038c000` (`ld $s2, 8($s5)` at
  `0x10002c60`). `nmem` section 3 stores and loads patterns at offset 0 of `0x9400000000506000` (`0x1000af18`). Section 4
  entries are `0x1000ae10`, `0x1000b750`, `0x1000bc10`, `0x1000c760`, `0x1000d2f0` and `0x1000d6e0`, with word forms from
  `0x1000b350`. They establish: the operation is address bits 5:3 (`and ~0x38` then `ori`, `0x1000b770`); a store at the
  increment or decrement offset ignores its data (`0x1000b80c`, `0x1000bcd8`); a load at 24 returns the value and clears
  it (`0x1000c938`); a store at 24 ANDs and at 32 ORs (`0x1000d3e0`, `0x1000d7d0`); 32-bit loads and stores use address
  bit 2 to name the high word (0) or low word (4) of the variable with the operation unchanged (`0x1000b46c` to
  `0x1000b47c`, `0x1000c140` to `0x1000c154`, `0x1000c300` to `0x1000c314`, `0x1000cdb8`, `0x1000dbac`); offsets 40, 48 and
  56 are never issued.
  - Word increment/decrement test (`0x1000c100`): both words start at `0x80000000`, then `0x10000` 32-bit increments at
    offset 8 on the high word and `0x10000` decrements at offset 16 on the low word, expecting `0x80010000` and
    `0x7fff0000`. After reloading, `0x10000` 32-bit fetch-and-decrement loads on the high word and as many
    fetch-and-increment loads on the low word expect the last old values `0x7fff0001` and `0x8000ffff`.
  - Load-clear word test (`0x1000caa0`): both words filled with ones, a 32-bit load-clear at offset 24 on one word expects
    that word zero and the other still all ones.
  - So a 32-bit operation acts on its addressed word only (increment and decrement wrap inside the word with no carry).
    Inferred; no public source states a 32-bit encoding. Unknown what a 32-bit AND or OR does to the other word (inferred
    unchanged).
- Self-test (PROM 6.210, caller `0x1fc309cc`, deadline 625,000 in the PROM's scaled-time domain; see
  [memory bring-up](../../software/firmware/ip35/prom-memory-bringup.md)): the MIPS addresses on node 0 are control
  `0x9200_0000_01fa_0030`, data `0x...01fa_0038`, error address `0x...01fa_0040` and status `0x...01fa_0048`. The helper reads
  the local-block real-time control at `0x9200_0000_0160_4200` and the PI real-time counter at `0x9200_0000_0103_0100` and
  computes `counter * ((((control & 0x3ff0) >> 3) + 2)) / 200`; at 1.25 MHz and 200 MHz that is 625 ms (inferred). After
  the first `done` the PROM writes the original pattern `0x5a` without bit 7, writes the same start word again and waits
  for `done` under a new deadline, accepting the result only when status bits 1:0 are both set. It never waits to see `done`
  clear after reset or start, so the intermediate transition and self-clearing are unknown. If `done` is clear at the
  deadline it writes stop `0x2`, reports a hang and returns -2 without reading the error-capture registers. The caller walks
  DIMMs 0-3 and banks 0-1, retrying each selection once after a negative return (two hang/-2 pairs per selection). The lower
  routine returns a nonzero error count even when every detail register is zero, while its caller treats an all-zero
  error-address word as premium memory; error-address bit 48 or 49 is the minimum detail that avoids that classification
  (branch shape only; the code address is unrecorded, unverified). The selector identifies locational bank 2 * DIMM + bank
  (inferred from the start-word encoding); the bank-select XOR then maps it to a software bank.
- Directory protocol as `ndir` section 4 expects (routine `0x10006f84`, checker `0x10009964`): each line starts with a cached
  store of zero followed by index writeback-invalidate on the primary D-cache set (`cache 1`, both ways) and secondary set
  (`cache 3`, both ways), expecting UNOWNED (`0x100097dc`); "flush" below is that pair (`0x100098a4`). Single-processor
  sequence: UNOWNED -(read)-> EXCLUSIVE clean; -(read)-> EXCLUSIVE clean; -(flush)-> EXCLUSIVE clean; -(write)-> EXCLUSIVE
  dirty; -(read)-> EXCLUSIVE dirty; -(write)-> EXCLUSIVE dirty; -(flush)-> UNOWNED; UNOWNED -(write)-> EXCLUSIVE dirty;
  -(flush)-> UNOWNED; UNOWNED -(prefetch with read hint)-> SHARED; SHARED -(write)-> EXCLUSIVE dirty; -(flush)-> UNOWNED. Read
  is a cached `ld`, write a cached `sd`, prefetch `pref 6` (`0x1000034c`). Multi-processor steps (order not traced): UNOWNED or
  EXCLUSIVE -(all read)-> EXCLUSIVE or SHARED; SHARED or EXCLUSIVE dirty -(all write)-> EXCLUSIVE dirty; EXCLUSIVE dirty or
  SHARED -(all read)-> EXCLUSIVE dirty or SHARED; SHARED -(write)-> EXCLUSIVE dirty; EXCLUSIVE dirty -(all read)-> EXCLUSIVE
  dirty or SHARED; SHARED -(all flush)-> SHARED; SHARED -(write and flush)-> UNOWNED.
  - A pointer entry is checked for its state field and first pointer (which must name the requester); a shared entry for the
    first vector or first tag. Decoders are at `0x1000857c`, `0x100085e0`, `0x100085fc`, `0x100086d8` and `0x10008764`. The
    requester's pointer is `nasid << 3` plus 0, 1, 4 or 5 for processors 0..3 (established for the header encodings).
  - Inferred from `ndir` alone: a shared-fine vector bit stands for one processor interface, index
    `nasid * 2 + processor / 2`; a flush of a clean exclusive line sends nothing and leaves the owner; a flush of a dirty
    line writes back and returns the line to UNOWNED; a read of an UNOWNED line grants EXCLUSIVE; a prefetch with read
    hint grants SHARED.
  - The R10000 makes the eliminate request optional behind its PrcElmReq mode bit (manual printed p. 123). `ndir`'s
    `0xa800...` addresses are cache algorithm 5, so its loads are shared reads and an UNOWNED line grants EXCLUSIVE as the
    diagnostic expects (established for the processor side: R10000 User's Manual v2.0 Table 4-2, p. 57, algorithm text
    p. 54). Origin 3000 architecture book p. 1-3 names unowned, exclusive and shared states in general terms only.
  - Unknown: busy and wait states on Bedrock, what the unit writes for an I/O requester, premium-directory behaviour of
    each transition, and which block-read command an instruction fetch sends (cause 0 per R10000 Table 6-5; see
    [Directory state and the protocol](#directory-state-and-the-protocol)).
- Directory word macros (`hubmd_next.h`): `MD_PTR_NODE_SHFT` 3, `MD_PTR_DEVICE_MASK` 7, `MD_PTR_OWNER_IO(x)` is `x & 2`, slice
  from `MD_PTR_SUBNODE0_MASK` 1 and `MD_PTR_SUBNODE1_MASK` 4.

## What IRIX 6.5.10 to 6.5.16 does for page migration

Rating: established, from the IRIX 6.5.10 to 6.5.16 IP35 kernel binaries; function addresses were not recorded.
Offsets are local window offsets `0x7c0038`, `0x7c0040` and `0x7c0048`. The handler never touches `0x7c0030`, and the
migration config at `0x780018` is never accessed, so who sets enable is unknown.

| Step | Access | Software does |
|---|---|---|
| Boot arm, difference threshold | write `0x7c0040` | Once per node before any counter setup: bit 63 set, low bits `0x7fff` minus a count. The count is 50% of 2047 on standard memory (default), giving `0x8000000000007c00`. If the configuration is not yet filled in the count is 0 and the value is `0x8000000000007fff` (initialiser order read, not run). On premium memory the subtraction goes negative and the stored value is `0xfffffffffffc8000`, setting every upper bit. |
| Boot arm, value threshold | write `0x7c0048` | Only if counters are enabled: bit 63 set, low bits an overflow count that can exceed 15 bits on premium memory (up to 19). Bit 62 and action fields 37:32 are written zero. Unknown whether bits 18:15 are ignored and whether the interrupt is enabled with bit 62 clear. |
| Interrupt entry | read `0x7c0038`, then read-modify-write `0x7c0040` and `0x7c0048` clearing bit 63 | One read of the candidate, then both thresholds disarmed. |
| Drain | read `0x7c0038` repeatedly | Ends when bit 63 is clear or the new low 21 bits equal the previous candidate's. A read removing the candidate and exposing the next queued one is inferred. |
| Re-arm | read-modify-write `0x7c0048`, then `0x7c0040`, setting bit 63 | No write to any pending register occurs in the path. |

The stored values and sequence are established as what the software does; the hardware effect is unknown.

- Candidate decode as software uses it: bit 63 valid (a clear bit means no candidate and the drain ends); bit 33 threshold
  type (set: the page is considered for a move; clear: the page's counters are folded or restarted; inferred that set comes
  from the difference threshold, unknown which register raises which); bits 31:24 the requesting node's NASID (the upper
  eight of the 11-bit initiator at 31:21, bits 23:21 unused; inferred that the low three bits name the unit in the node);
  bits 20:0 the page field; bits 34 and 32 not read. The page frame is the reporting hub's NASID shifted to bit 19 of a
  frame number, ORed with the page field. The frame is in 16 KiB units with the node at physical bit 33 and 19 frame bits
  per node (inferred). The page field is two bits wider than 19 and bits 20:19 land on the node bits, so software relies on
  them reading 0 or on the Hub reporting a different unit (unknown).
- Counter word address as IRIX computes it (frame number f, counting node NASID c):
  `0x90000001c0000408 | ((f << 14) & (0x7f << 33)) | ((f & 0x7ffff) << 11) | ((c & 0x1e) << 5)`. That is 2 KiB per 16 KiB
  frame and 16 groups of 64 bytes selected by bits 4:1 of c, so NASIDs 2k and 2k+1 share a group. The count is `(word >> 5)`
  masked to 11 bits (`0x7ff`, standard) or 19 bits (`0x7ffff`, premium), the width coming from the counting node's memory
  kind, not the page's. Write-back stores `(offset << 5) | mode | 0xffff`; for an 11-bit counter the stored value is
  exactly `0xffff`. What the low 16 bits mean on write is unknown. Established for what software computes. The base `0x408`
  is the protection-entry offset, not `+8`, and selector bits 9:6 do not match the protection accessor's physical bits
  8:7, so either another alias exists or this code was never run on hardware (unknown).
- Compare sense: IRIX stores `0x7fff` minus the desired difference. The header says the threshold is reached when the
  difference is at least the threshold. For a desired difference of 0 the stored value is the largest 15-bit value, which
  is never reached under the header's reading and always under an inverted one. A down-counted compare is hinted
  (inferred); which is right is unknown. A crossing is intended to load the candidate (setting bit 33 for a difference
  crossing, inferred) and raise the level-3 migration interrupt subject to the migration config (inferred). The action and
  saturation fields are always written zero. Whether hardware clears bit 63 of a threshold on a crossing is unknown
  (software clears it explicitly). Periodic scanning is software-timer driven with no register involved.
- The Origin 200 Hub kernel path uses offsets `0x30`, `0x38` and `0x48` of its own window with other roles (stores the
  difference threshold at `0x30`, loops reading `0x48` until bit 63 clears, so the candidate sits where Bedrock keeps the
  value threshold). The layouts must not be transferred either way (established for the offsets, inferred for the roles).
  A claimed Origin 200 Hub erratum in the difference-threshold interrupt logic comes from a single note derived from
  restricted material and is confirmed by nothing else here; it is not recorded.

## Known gaps and what would settle them

- Meaning of the miscellaneous error and protocol error record fields. Positions are in the defs file (from the public
  header); the header gives names only. Route: a Bedrock specification, or an injected error read back on hardware.
- Hardware reset values. The PROM register table lists one for each register (established, never a hardware
  read); a read of a running machine after firmware hand-off settles only the registers firmware never writes, and
  physical tests need the repository owner's agreement.
- The width of the issue-block debug selector: the header's prose says three bits and both of its layouts declare two,
  so the header cannot settle it. Route: the design specification the header cites (not held), or a readback after writing
  ones on hardware.
- Whether the page counter at the `+8` offset counts, whether it is separate storage from the protection entry, and
  what the protection entry's bits mean. Route: a hardware counter specification or a matching-revision measurement.
- Refresh interval: which DIMMs need the 7.8 us and which the 15.6 us threshold (inferred above). Route: DIMM data
  sheets, or a measurement of refresh traffic.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) and the [chip page](../bedrock/README.md) |
| reset values | [Reset](#reset) |
| bring-up sequence | [Bring-up and software expectations](#bring-up-and-software-expectations) and [Self-test](#self-test-established) |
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

## Cold read

Last read at c00fd4a6e64b on 2026-12-24: 1 gaps fixed, 1 hardware-only, 16 model approximations listed below.

The approximations are against `hw/misc/sgi-bedrock-md.c` at QEMU sgi-origami d21ddde88792.

- Reply credit queue (`0x780060`): writes are ignored and reads return the reset word, since no credits are tracked. The page has a read return the counters' current values and a write reset them.
- Request queue size (`0x7c0050`): writes are ignored and reads return 4, 4, 4. Partial: whether a write above four, or one made with requests queued, resizes the queue.
- Fetch-and-op status 0 and 1 (`0x780020`, `0x780028`): read `0xc0` and no cache entry is ever captured. Partial: whether Bedrock captures entries and what sets their valid bit.
- Miscellaneous error words (`0x780040`, `0x780048`, `0x780058`): read zero, writes ignored, no message recorded. Partial: which errors fill these words and their fields.
- Protocol error record and clear alias (`0x7c0020`, `0x7c0028`): read zero, and no protocol error is raised. Partial: which request raises one on Bedrock.
- Migration candidate and clear alias (`0x7c0030`, `0x7c0038`): read zero. Page counters are stored but no access increments them, so no candidate and no migration interrupt. Partial: whether silicon counts remote references and raises the interrupt.
- Error clear aliases (`0x7c0018`, `0x7e0018`): reading clears the record, while the base registers do not. Partial: whether reading or writing the alias clears it on Bedrock.
- Self-test: completes 1 us after start, with the result taken from whether the selected bank fits installed memory. It never reports a directory-block failure, and the captured data registers read zero. Partial: the test duration (the 625 ms deadline is inferred), the algorithm, and what a failing bank reports.
- LED registers (`0x7a0010` to `0x7a0028`) and self-test control (`0x7a0030`) read zero, and LED writes are ignored. Partial: the LED bank values and whether a window write drives them; the self-test control readback.
- Refresh live counter (bits 23:12): reads zero, and refresh never advances. Partial: what the live counter counts, since the page gives only its name.
- Issue debug selector: stores two bits. Partial: whether the selector is two or three bits wide.
- Migration value threshold: keeps bits 14:0 and drops bits 18:15. Partial: whether bits 18:15 are ignored on hardware.
- Memory configuration bits 58:56: read back as written. Partial: what a read of them returns.
- Registers the page leaves without a reset (memory configuration, performance selects, self-test control and status) reset to zero. Partial: their reset values.
- Soft reset keeps the directory, page-counter and check-byte tables. A power-on reset clears them and the protection entries. Partial: whether a soft reset clears the directory or check bytes, and the power-on protection values.
- Register accesses are accepted at 8 bytes only; a narrower access is refused as invalid rather than given a register result. Partial: what a narrower access does on hardware.
