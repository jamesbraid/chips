# Hub processor interface

The processor interface (PI) is the Hub block that faces the node's two processors: one PI serves both (established, Theory of Operations 007-3439-002: up to two processors link to the Hub, printed p. 77, and Figure 3-2, printed p. 78, draws one processor interface). Its offsets sit
below `0x200000` in the Hub register space, and the second processor's set repeats the first at the
pairing offsets the header gives. The census in [devices/hub/README.md](../hub/README.md) reaches
the interrupt, real-time counter, error and timer registers. The register list with grades is in
[devices/hub_pi/registers-extra.md](registers-extra.md) and [devices/hub/registers.md](../hub/registers.md).
This page covers what the public Linux SN0 processor-interface header adds, and what stays open.

Mapped uncached accesses, the region-present register and the memory configuration word, as the PROMs and IRIX use them: [platforms/decode-mapped-uncached-and-region.md](../../platforms/decode-mapped-uncached-and-region.md).

## Sources

- The public Linux SN0 Hub processor-interface header at tag v7.2-rc7 (`arch/mips/include/asm/sn/sn0/hubpi.h`).
  It gives names, offsets, masks and shifts. It gives no access types and no reset values.
- The IRIX register table, which the IP27 PROM 6.156 image also carries, does state reset values. `registers-extra.toml`
  records them as established in the retools sense (the source states them). As a prose rating they are established: a firmware table, never a hardware read.
- The public OpenBSD IP27 kernel file `sys/arch/sgi/sgi/ip27_machdep.c` at commit
  `2df91d80c104636deeef8124252ddd5951b55fbf`, for the counter rate. This is established.

## From the public header

Registers the census does not reach are in [devices/hub_pi/registers-extra.toml](registers-extra.toml). The header gives names, offsets
and fields but no access type; access comes from the IRIX register table where it lists the register and from the census load and
store sites otherwise (see Open below).

- **Protection.** The CPU protection register at offset 0, the protection override at 8 and the
  interrupt-pending protection register at 16. The header names the override and gives no unlock value.
- **Region present** at `0x18` is in the census ([devices/hub/registers.md](../hub/registers.md)), not in the extra list. The header's comment says only "indicates whether region exists". One bit per region, a region being a node or, in coarse mode, eight nodes. IRIX stores the mask of regions holding a probed node ORed with 1 on every node and reads it only to explain a cached bus error. A clear bit makes a cached access to that region fail with an error reply (inferred). The IRIX register table gives a reset of all ones (established as the table's value; no hardware read). The evidence is in [decode-mapped-uncached-and-region.md](../../platforms/decode-mapped-uncached-and-region.md).
- **Reply level** at `0x60`, **non-maskable interrupt to processor B** at `0x78`, and **soft reset**
  at `0x80`. The header's comment says the soft reset goes to both processors.
- **Cross-call pending** set, clear and mask registers at `0xc8` to `0xe8`. Processor B sits eight
  bytes above processor A in each pair.
- **Clock filter control** at `0x168`, next to the real-time clock control register. The header gives no fields. The IRIX register table
  gives fields (error counter 40:31, dropout count 30:21, dropout counter 20:11, mask enable 10, mask counter 9:2, offset 1:0, the
  counters read-only), but the IRIX header disables its own layout as changed in a later Hub and implemented only in Hub revision 2, and no
  IRIX source (kernel or PROM) or OpenBSD code reads or writes the register, and the census finds no access to it in the shipped kernel
  or PROM (established; Linux's tree was not available to re-read). Its use and the layout on this Hub revision are unknown; a Hub specification
  would settle them.
- **Built-in self-test** registers at `0x200` to `0x230`. The header names them and says nothing of their use. The IRIX register table gives
  write data (0x200, 64-bit, write-only), read data (0x208, read-only), count and target (0x210, write-only; target bits 7:6, count 5:0), ready
  (0x218, one bit read-only) and three write-only trigger registers for shift load, shift unload and enter-run (0x220 to 0x230), and no
  IRIX or OpenBSD source and no kernel or PROM site in the census uses any of them (established). Their purpose is read from the names only
  (inferred: a scan-test port for manufacturing); a Hub specification would settle it.
- **Graphics page, credit, bias and interrupt counter** for each processor, at `0x300` to `0x340`. Each
  processor's set is `0x28` above the other's. The interrupt compare at `0x320` and `0x348` is already in
  devices/hub/registers.toml. The header names the counters and gives no field layout beyond the page enable.
- **Clear aliases** of error status 0 at `0x438` and `0x458`. The header's comment says a read clears
  the register. PROM 6.156 instead stores a 64-bit zero to `0x438` to discard a stale record (established that the
  store clears status 0); no held code touches `0x458`, so its write behaviour is inferred by symmetry. Whether a nonzero or
  a narrower store has the same effect is unknown. The read-to-clear behaviour rests on that header comment alone. The kernel's use of the status 1 alias is recorded in devices/hub/README.md and is not reconciled here.
- **Spool compare, CRB timeout, forced check bits and negative-acknowledge** registers at `0x470` to `0x4b8`.

The layouts the header gives for registers the census names are these:

- **Interrupt cause bits.** The five Hub-driven processor lines report on Cause bits 10 to 14, named
  in the header as the pending bank, the second bank with cross-call, the real-time comparator, the
  profiling comparator and Hub errors. The profiling comparator is bit 13, which is IP5. That matches
  the header's comment calling the profiling line level 5. The mask of all five is `0x7c00`.
- **Real-time clock control** at `0x160`. Use-internal is bit 16. The global clock flag is bit 15 and
  the global clock count is bits 14:8. The maximum count is bits 7:1, and the global clock enable is bit 0.
  The header does not say what the maximum count sets; the PROM's set-up routine writes (Hub clock / counter rate) / 2 - 1 into it, a
  seven-bit divisor that IRIX source says allows even clock ratios from 10 to 256 (established, so it sets the counter rate).
  See the rate section.
- **Cached-alias size.** The register at `0x28` holds a code from 0 to 15. The codes are 0 for no alias,
  then 4 KB at code 1, doubling at each step to 64 MB at code 15. The header gives each name.
- **Processor bus checks** at `0x490`. Six enable bits: error-correction generation (bit 0), data-quality
  generation (bit 1), SysAD parity (bit 2), SysCmd parity (bit 3), SysState parity (bit 4) and data-quality
  checking (bit 5).
- **Negative-acknowledge counters** at `0x4a8` and `0x4b0`. Enable is bit 20, and the count is bits 19:0.
  The compare at `0x4b8` is twenty bits wide.
- **Graphics page enable** is bit 40 of each page register. The header does not give the page address
  bits or the width of the credit fields.

## The real-time counter rate

The rate software assumes is 1,250,000 Hz (one count per 800 ns). Rating: established. The public IRIX source fixes
the 800 ns cycle for every Hub clock frequency, the PROM configuration constant is 1250 kHz, and the PROM derives the
divisor as Hub clock over counter rate; the OpenBSD IP27 kernel registers the counter at the same frequency. That is source
evidence for what software relies on, not a hardware measurement. Details and the other clock facts: [real-time counter](../hub/real-time-counter.md).

The census gives a consistent but not independent check. The IP27 kernel stores the counter plus 1250 as the
profiling compare (devices/hub/README.md). At 1.25 MHz that is one millisecond.

That the rate comes from the clock control register on this chip is established for the divisor field (the PROM's set-up
routine computes it from the Hub clock) and the use-internal and enable bits; see the real-time counter page. The Bedrock
layout is not used for any field.

## Graphics credit block

The header names ten registers for the graphics page, credit, bias and interrupt counter, and the page enable bit, and says
nothing of what they count. The credit semantics, the IRIX use and what stays unknown are in the graphics flow control paragraph
of [Firmware and driver evidence](#firmware-and-driver-evidence-for-the-processor-interface-established).

## Interrupt delivery

The census in devices/hub/README.md has the bank-to-level table, the levels the kernel connects and the
dispatcher. This import adds the Cause bit positions above. How a line behaves when its pending bits change, and what the
kernel writes while it services one, is on [interrupt-delivery.md](../hub/interrupt-delivery.md).

## Not imported

- **The second interrupt-modify offset.** A note from another project gave `0x200090` as the offset a processor with slice bit 1 set uses for the pending-modify register. No public source states it and it was not re-read from the kernel binaries, so it is not imported. The window bases and node shift are cited to the Linux address headers.
- **Stock PROM and IRIX kernel behaviour**: the processor rendezvous, the deliberate bus-error probe, the status-record check and the
  graphics credit sequences are in [Firmware and driver evidence](#firmware-and-driver-evidence-for-the-processor-interface-established).

## Behaviour notes

Ratings: software expectations from the public IRIX, Linux and OpenBSD sources and shipped binaries unless stated.

- **Lines to the processor.** The Hub drives five of the processor's six external interrupt lines: line 0 (Cause bit 10)
  follows any unmasked bit of pending bank 0, line 1 (bit 11) bank 1 and the cross-call sources, line 2 (bit 12) the
  real-time comparator, line 3 (bit 13) the profiling comparator, line 4 (bit 14) the Hub error-pending register gated by
  the processor's error mask. Line 5 is the processor's own count and compare. All five are level-triggered: they follow
  pending and mask state and drop when software clears the last visible pending bit. Stated identically by the IRIX header
  and by Linux's and OpenBSD's setup code (established).
- **Device to Hub path.** A device raises a level at a Bridge; the Bridge writes the crosstalk view of the interrupt-modify
  register (bit 47 set, destination node at bit 38, offset `0x0180_0090`); the write sets pending bit `n` when it carries
  bit 8 and clears it without. Linux and OpenBSD compute the same constant independently. That a write to the register does
  nothing else is not stated.
- **Masked service.** OpenBSD's handler reads the pending bank and mask, writes the mask back with every pending bit removed,
  services them and restores the mask; Linux does the same to stop recursion. A model that ignores mask writes while an
  interrupt is in service breaks both.
- **Boot state.** OpenBSD writes zero to all four mask registers early and then reads both pending registers; Linux builds up
  from zero. A zero reset of the masks agrees with both (inferred). Linux then sets the I/O interface's crosstalk timeouts,
  enables the counter interrupt for both processors, disables profiling, zeroes the counter and clears both counter-pending
  bits; every one of those must accept a write with no unlock.
- **A compare written behind the counter waits for the wrap.** The IRIX 6.5.30 miniroot quiesces a secondary
  processor's ticks by writing the compare to zero while the counter is high, and depends on the silence that follows;
  a model that fires a passed compare at once storms both processors. Real machines boot this IRIX, so a passed compare
  probably waits for the wrap on hardware (inferred from that dependence; the model-run reproductions are not hardware
  evidence). Rating: established, inferred; not a hardware measurement.
- **Present and enabled registers.** CPU present (`0x40`, `0x48`) and enable (`0x50`, `0x58`) are read in one place in
  Linux's IP27 code (bit 0 of each, printed). Present is hardware-sensed state that no firmware writes, so it must report
  the node's real population. The 6.156 IP27 PROM never stores a nonzero value to an enable register and IRIX 6.5.30
  only reads them; the PROM can disable a processor by clearing its enable (published power-on diagnostics manual
  108-0161-002, section 2.1.1). Inferred: hardware presents the enable set, by the time firmware runs, for a populated processor, although the IRIX register table gives both enables a reset of 0 ([Hub register reference](../hub/registers.md)).
  Unknown: whether a strap or the module controller sets it, and the value hardware holds at reset; settled by a Hub specification or a read
  before any firmware write.
- **Error handling in Linux.** Its bus-error setup clears the error-pending bits for the faulting processor, zeroes that
  processor's error mask, spool address and spool size (disabling spooling) before printing.
- **Where the rate comes from.** See [The real-time counter rate](#the-real-time-counter-rate).

## Errata, byte order, revisions and wiring

- Errata: no PI erratum is published; the revision-gated kernel workaround writes a memory-controller register
  ([hub README, errata](../hub/README.md#errata-and-driver-workarounds)).
- Byte order: IRIX source accesses every Hub register as a 64-bit value (established), so the register file is 64 bits wide
  and the widths in the next section are field extents inside it, not access widths. No byte-order behaviour is stated. Unknown for
  narrower accesses; would be settled by a Hub specification or a narrow load on a live Hub.
- Revisions: see [Revision differences](../hub/README.md#revision-differences); no PI-specific difference is known.
- Board wiring: the five processor interrupt lines above; Bridge pin levels are in
  [interrupt-delivery.md](../hub/interrupt-delivery.md#carrier-bridges-which-levels-and-how-intb-reaches-the-bridge).

## Firmware and driver evidence for the processor interface (established)

Read from the IRIX register table, IRIX 6.5.30 disassembly, PROM 6.156 and public Linux and OpenBSD code. No register value
here was read from a machine.

**Widths and access.** Each register is a 64-bit word; the IRIX table's widths below are the extents of its fields, not access widths. The table's field extents are: real-time counter and compare 52, profile compare
32, per-processor pending and enable 1, counter clock control 17, filter control 41, interrupt modify 9, the mask registers 64,
error pending 25, spool address bits 31:3, spool size 4, spool compare 21, request-buffer timeout 12 (bits 11:4 eight write
buffers, 3:0 four read buffers), system-address check enable 6, force-bad-check 8, nack count 21 (bit 20 enable, 19:0 count)
and nack compare 20. Error pending bit 24 is read-only and must be cleared at the memory unit; bits 23:0 are write-one-to-clear
(inferred). The table marks the four interrupt mask registers read-only, yet Linux and OpenBSD write them; they are
read-write. The reply-level register is at `0x60` (Linux and IRIX headers); the table's `0x01_0060` is taken as a typo
(inferred). Real-time local control: the table's max-count field (bits 7:1) resets `0x100`, which does not fit seven bits (the IRIX header makes the field seven
bits wide, mask `0x7f` at shift 1, and the divisor the PROM computes needs only six), so the reset of that field is unknown (the table's value is a
table error or a different field extent; unknown, settled by a Hub specification or a read of the register before the PROM's first
store at `0x1fc5ac90`). PROM 6.156's setup routine (`0x1fc5ac50`) stores only bit 16 (`0x10000`) first, so the state after the first store is `0x10000`, and it stores the divisor and the enable bits last (`0x10047` for a 90 MHz Hub clock, a field value of 35).
Every protection-override register in the table (processor, I/O, network, memory) shows `0x5347_4972_756c_6573` ("SGIrules")
in its reset column; that is the string to write, not a reset state, and the field is write-only. The graphics credit and
page registers' resets of 0 in the register file come from that table alone: established as the vendor table's values, with no measurement.

**Real-time counter.** The PROM's init routine (`0x1fc5ac50`, called from `0x1fc011f8`) stores `0x10000` to the counter-clock
control, zeroes the counter, reads two words at physical `0x1000_0078` (dividend) and `0x1000_0080` (divisor) and stores
`(((q >> 1) - 1) << 1) | 0x10001`. It is called with no processor-number test, so a second processor reaching it would zero the
counter under the first. In the Bedrock-generation PROM time conversion is `counter * (2 * (max_count + 1)) / 200` with a 200 MHz
controller clock, i.e. rate = clock / (2 * (max + 1)); for a 90 MHz Hub and max count 35 that gives exactly 1.25 MHz, observed
as agreement and not solved for (inferred). The IP27 PROM converts with `count * 8 / 10` (`0x1fc5ad4c`). OpenBSD registers the
counter at exactly 1,250,000 Hz; Linux's 800 ns cycle is not independent corroboration (its own comment calls it a hack). A
compare behind the counter waits for the wrap (inferred; whether an equal one fires, and whether the compare is equality or greater-or-equal, is unknown, see [real-time-counter.md](../hub/real-time-counter.md#what-happens-when-the-compare-is-at-or-behind-the-counter)); a guest-dependence observation
supports it: an IRIX 6.5.30 two-node miniroot writes compare 0 unguarded with the counter already high and depends on silence
(model-run evidence only). Unknown: whether the divisor implies another rate on other Hub clocks; would be settled by a paired
90 MHz and 97.5 MHz Origin (mode words `0x1211a785` and `0x1213a785`) reading max-count (expect 35 and 38) with a counter
measurement.

**Interrupt allocation.** Linux names first-bank bits 0 to 6 and starts software allocation at bit 7 (bit 6 collides with
cross-call B); OpenBSD allocates first-bank bits 11 to 63 and second-bank bits 0 to 35; firmware reserves a block of the second
bank; thirteen bits are fixed by the hardware (seven in the first bank, bits 0 to 6; six in the second, bits 58 to 63). Bit 57 is not one of them: IRIX
reserves it as the I/O error interrupt that the PROM programs into the I/O interface, so it is a fourteenth fixed bit by software
convention (IRIX source; established). Also fixed in IRIX's first bank are bits 7 and 8, the cross-processor action for each
processor, and bit 9, the system-controller message; OpenBSD uses bits 7 to 10 as four inter-processor interrupts, so 7 and 8 agree and
bit 9 differs. IRIX 6.5.30 and Linux were not re-read for these bit numbers. In the second bank IRIX also fixes bits 39 to 44, 53 to 55
and the PROM block 45 to 52 (IRIX source). Second-bank bit 58 is "clock dropout" in the IRIX table and "clock
error" in Linux and OpenBSD, the same bit. IRIX reserves its hardwired level table only on the node's first processor, only if
that processor is enabled and on the node, through a once-only flag (IRIX 6.5.30 `0xc000000000039d04`). Interrupt-modify is the
only way to set or clear software pending bits, and cross-call set and clear also drive first-bank bits 5 and 6. The Bridge's
per-pin interrupt address register is bits 17:16 top two address bits, 15:8 target node, 7:0 interrupt number: Linux computes
`0x0180_0090` directly and OpenBSD subtracts the node's crosstalk base and adds the node at bit 38, two derivations that agree.

**Error latches (PROM 6.156 and IRIX 6.5.30).** The PROM stores 64-bit zero to the status 0 clear alias `0x438` at `0x1fc56548`
to `0x1fc5660c` when status 0 is not already valid for the expected address, then does one 64-bit load from
`0x9200_0000_0240_0208` (physical `0x0240_0208`, the I/O interface bus-error register) inside a fault guard. The Hub fails the
read itself and nothing goes out on the crosstalk link; it latches status 0 for the issuing processor with valid (bit 63) and
address bits 61:25 = `0x48_0041` (physical bits 39:3), and the fault handler then writes `0x30_0000` to error pending (`0x400`).
PROM 6.11 loads `0x9600_0000_ffff_ff00` (physical `0xffff_ff00`, the old workaround address Linux names) instead and also writes
`0x30_0000` to `0x400`. IRIX 6.5.30's check runs at `0xc000000000044304` to `0xc000000000044380` before per-processor and
per-Hub setup (`0xc000000000044404`). A 64-bit zero store to `0x448`/`0x468` ends the whole record including status 0: IRIX's
spool fetch loop (`hubpi_spool_get_next`, `0xc000000000033ffc`) needs status 0 not valid to terminate (inferred). Per-processor
setup (`0xc0000000000267e0`) sets workaround flags: Hub revision 2 flags `0x17`, revisions 5 and 6 flags `0x8`, revisions 3 and 4
none; when flag bit 1 is clear (every revision but 2) the per-Hub setup stores 64-bit zero to `0x448`/`0x468` at
`0xc000000000032800` and `0xc000000000032808`; revision 2 instead repeats the guarded probe from a clock-tick routine at
`0xc000000000035034` (called at `0xc000000000046248` when flag bit 4 is set), and the stack walker skips the live status registers
when flag bit 1 is set. The overrun bit (62) setting when a failed read arrives while valid, keeping the first record, and
instruction fetches from I/O space also recording, are inferred. Unknown: error type, request number, supplemental, command and
status 1 contents of the PROM-latched record; whether reading a status 1 clear alias also ends status 0; whether a 32-bit alias
access clears a 64-bit report; the effect of the `0x448` store on status 1 alone. Would be settled by a real Hub 2.1 or later:
after the PROM leaves its record, read `0x430`, store 64-bit zero to `0x448`, read `0x430` again, and repeat with 32-bit and read
variants. OpenBSD stores a PROM-operation word (request code, magic, skip-diagnostics and skip-memory-init flags) into error
stack address A (`0x418`) on halt and reboot immediately before resetting through the network interface, so the register must
survive until the reset. Linux's bus-error setup clears error pending, mask, spool address and spool size.

**Processor-number scratch and enables.** Register `0x20` is the processor number within the node (see `PI_CPU_NUM` in
[the Hub page](../hub/README.md)) and software also stores to it as a debug convention: a logic-analyser macro and a simulation comment,
IRIX PCI bridge and Hub I/O drivers store markers there, no held code reads a stored marker back, and the PROM
exception path stores cause, EPC and bad address there (`0x1fc02998`). That explains why the PROM stores there. Unknown: whether a store changes what a
later read returns; a store then a read on a live Hub would settle it. PROM 6.156 never stores a nonzero value to either processor enable; its only stores are zeros to the partner's
enable on a pair-liveness failure (`0x1fc58850`) and in the withdraw path (`0x1fc57fc8` to `0x1fc57ff8`, with the I/O interface
scratch alive bit), and the IP27 PROM manual (108-0161-002 section 2.1.1 step 4) says the PROM disables a processor named
DisableA or DisableB by turning off its enable. IRIX 6.5.30 only reads the enables. Unknown: why the PROM's processor counts come
from the present registers (`0x40`, `0x48`) when an enable is clear, whether processor 1 leaves reset with processor 0, and the
strap or module-controller source of the reset enable; would be settled by a real node with one processor disabled.

**PROM rendezvous (PROM 6.156, established).** The soft-reset and NMI entry (`0x1fc02510`) uses a block separate from
the launch block at `0x9600_0000_0000_3000 + (nasid << 32)` (+`0x40` for processor 1): an eight-byte signature at +0, the handler
address at +`0x10` and its complement at +`0x18`; a zero address or bad block enters the error path. The launch block's poster is
`0x1fc04bd0` and the slave loop `0x1fc04884`; the pointer table is at `0x9600_0000_0000_2000 + (nasid << 32)`, +8 and +`0x28` for
processor 1; there is no synchronisation between the busy word and the poke; the slave clears the complement before testing
(`0x1fc04a9c`); the status routine `0x1fc04c78` returns 1, 2 or 0. Stage one of the PROM (`0x1fc00000` to `0x1fc5afbf`) contains
no load-linked or store-conditional. The all-ones store to network scratch 0 is at `0x1fc00e94`; its reader waits in 100 ms steps
(`0x186a0`) up to 45 s (`0x2aea540`) then treats the register as zero, which takes a different branch (`0x1fc22ed8` into
`0x1fc23664`, "no hub", inferred); bits 55:48 are read-modify-written through the node alias `0x1e0_0100` at `0x1fc4bfac` to
`0x1fc4bfc0`. The per-processor check at `0x1fc585a8` returns true for processor 0 regardless and false for processor 1 while bit
23 of I/O interface scratch 0 (`0x40_0150`) is set; a third branch tests bit 22 for processor 3; the error-entry routine
`0x1fc588e0` clears the caller's bit (23 for processor 0, 22 for 1), tests bit 21 and sets it (`0x1fc58a1c`); bits 23 and 22 are
also cleared by a timer-driven routine (`0x1fc06028`, `0x1fc060dc`); bit 35 is tested in the global barrier at `0x1fc4f17c`. In
the node barrier the master ORs `0x400000` and the node count into its own scratch-1 register (`0x1fc4ff2c` to `0x1fc4ff44`),
rewrites the low 16 bits of each peer (`0x1fc4d83c` to `0x1fc4d880`), then waits on peer bit 22 and the count. The merge routine
(`0x1fc4c81c`) copies +`0x22` by NIC match (+`0x40`), re-reads status bits 16:8 for a destination entry with a zero NIC, returns at
once if destination equals source (`0x1fc4c838`) and prints "Can't update nasid for headless node!" (text at `0x1fc64cf0`);
scratch-1 bit 51 is used by a later discovery pass (`0x1fc22f94`, `0x1fc23504`) as "node field valid". Progress codes are stored to
the compare registers (`0x5e`, `0x5f`, `0x60`, `0x5d`, `0x3`, `0x35`, `0x36`, `0x4`, `0x5`, `0xa`, `0xb`, `0xc`, `0x2a`, `0x2b` at
`0x1fc00850` to `0x1fc020b0`), each paired with a front-panel store; only `0x24` is polled. Front-panel registers are
`0x22_0050 + 8 * cpu` or `0x22_0080 + 0x20 * cpu`, selected by a word at physical `0x1000_0090`, with extra spin for processor 1.
Unknown: who stores the NIC into network scratch 0 and who sets scratch-1 bit 22 on a peer (callers `0x1fc5a854`, `0x1fc23740`);
the meaning of I/O scratch 0 bits 23 and 22; who sets bit 35; the meaning of network scratch-1 bits 47:44 (value `0xc` aborts
the wait at `0x1fc39124`) and bit 53. Would be settled by reading those callers and a boot trace of a two-node machine.

**Graphics flow control (inferred for the register semantics, from SN1-generation headers; established for IRIX
use).** Two register sets: A at `0x300` to `0x320` and B at `0x328` to `0x348` (B = A + `0x28`), belonging to the node's two
processor slots, not to graphics contexts. Page register: bit 40 enable, address bits 39:17 (established for the SN1 chip,
inferred here); credit counter 12 bits (inferred); bias 12 bits; interrupt counter and compare 26 bits (inferred). SN1 rules
(established there, inferred for this Hub): the credit counter falls by 1 per doubleword sent through the page and rises by 1 per
doubleword acknowledged; an uncached store of four bytes or fewer counts as one doubleword; below the bias the Hub withholds
write-ready, sends an interrupt, then re-allows write-ready (the bias comment says "at or below", edge unknown and internally
inconsistent); the interrupt counter loads from compare on an interrupt, NMI or soft reset, zeroes when credit rises above bias and
counts 1 per clock while credit is at or below zero. IRIX (`gfx_flow.o`, `unix.IP27`): attach writes the page address with bit 40
set (+`0x78c`), detach writes `0xdeadbabe` (+`0x8f0`); the board's widget base + `0x12_0400`; the credit count is read as a 64-bit
load from `0x9200_0000_0100_0000 + 0x308 + 0x28 * slot` shifted left 3 (doublewords to bytes), with the slot byte at +`0x520` of
per-processor data; attach writes 0 to bias then the saved count to the counter; detach reads the counter back. For Hub revision
below 3 attach masks error interrupt 8 and detach unmasks it. Sizing: in doubleword mode total = bytes / 8 up to 101 and bias 68
(8 when total < 69); in transaction mode total = ((bytes - `0x220`) / 128) + 20 up to 27 and bias 20; the MGRAS board passes 1024
bytes (101 credits, bias 68) and KONA passes a tunable (initially 101) times 8. The Hub revision gate: IRIX flow init reads each
Hub revision (status bits 7:4) and clears its transaction-credit flag if any Hub is below revision 4; the flag's initial data is
zero in the shipped kernel, so it runs doubleword mode; with the flag clear it stores 0 to `0x02_0068` on every Hub of revision 4
or later. The SN1 header calls that offset the graphics credit mode (bit 0 = transaction mode) while the IRIX table calls it a
reset-survivor flag and Linux's SN0 header a hard-reset bit; this reading, that from revision 4 the offset carries the credit mode,
is inferred, while a hard-reset bit whose role was not read, and the power-and-reset page's "power-on state", are the other
reading (conflict, unsettled; the IRIX table gives a reset of 1, no hardware read). KONA waits (`kona_flow.o` +`0x754`) up to 1000 polls 1 us apart while count < bias;
when it runs out it reads the pipe FIFO level at widget +`0x800208`, compares with 768 and yields if above; if count reaches the bias
it re-reads and kills the pipe (death reason `0x19`) when the count in bytes exceeds the total; its textport writes 168 to the counter
and 36 to the bias on attach (168 exceeds total 101). MGRAS waits compare against bias after each attach in ten functions and call
the high-water interrupt routine below bias, or in resume (+`0x59ec` to +`0x5a30`) poll without a time limit until count reaches bias
or board-status bit 3 sets, only when a flag is zero. Flow init writes 10000 to both interrupt compares of every node; the interrupt
handler and detach zero the interrupt counter and nothing else writes it; first-bank pending bits 1 and 2 (Linux's `GFX_INTR_A/B`)
connect bit 1 + slot on every enabled processor to the delayed high-water handler (`0xc000000000395e6c`); detach clears the pending
bit via interrupt-modify and reads the first bank back. The graphics-entry routing writes (valid 20, slot 16, node 12:4, widget 3:0)
go into the entry owned on the pipe's master node (`gfx_flow.o` +`0x794` to +`0x7e0`) and detach writes 0; with transaction credits off
IRIX uses one pipe per node and the first entry, with them on two. SN1 moves the node to bits 12:5, adds a processor bit at 4 and drops
valid. A wrong count is fatal to the guest: above total kills the pipe and wrap below zero reads as a large unsigned value; a store-only
non-counting model satisfies IRIX (inferred, not run). Unknown: the hardware reset of these registers (the table's 0 is established); behaviour below 0 or above `0xfff`; whether a
store outside the enabled page but to the same widget is counted; clock and rate of the interrupt counter; whether the stall edge is below
or at-or-below the bias; the interrupt source (bias test or counter reaching compare); what the I/O interface does with a response from a
widget no valid graphics entry names; whether the IO6 PROM path programs the counter; whether IRIX's page stores are uncached or
uncached-accelerated. Would be settled by a real Origin 2000 or Onyx2 with an InfiniteReality pipe (attach a flow, set bias above count,
stop the pipe draining, read counters at intervals, write count 1 and issue two stores to the page) or a published Hub specification.

**Cache alias and region present writes (established).** `PI_CALIAS_SIZE`: OpenBSD writes zero; Linux zero on the boot node
and a code for 8 KB on additional nodes; IRIX writes 2; the PROM writes 1. `PI_REGION_PRESENT`: OpenBSD writes all ones during setup;
Linux a computed mask with the low bit forced on.

## Further facts from the processor-interface datasheet

Established from the public Linux and OpenBSD sources and IRIX 6.5.30 disassembly unless stated.

- **Counter read by OpenBSD.** OpenBSD reads the Hub counter through the node-explicit half of the Hub window and truncates it to 32 bits, using it only as a monotonic reference; it drives its clock from the processor's own count and compare. Linux is what makes the comparator, pending bit and enable bit matter.
- **Bridge clear mode.** Linux enables a per-pin mode bit in the Bridge that makes it send a clearing packet when the device's level input falls, and notes that IRIX also sets address bits the Bridge documentation calls reserved. A device level that drops can therefore clear its own pending bit through the interrupt-modify register. How the Bridge splits the per-pin word between the address and the data of the write is the Bridge's contract.
- **IRIX old-firmware check.** For every processor selected to boot, the IRIX 6.5.30 kernel reads that processor's non-clearing status 0 (`0x430` for A, `0x450` for B) and accepts the PROM only if bit 63 is set and bits 61:25 equal `0x48_0041` (physical `0x0240_0208`). It ignores the error type, request number, supplemental and command fields, status 1 and the error-pending register. A failure for any booting processor selects the conservative programmed-I/O mode and later prints one old-firmware warning. The check is at `0xc000000000044304` to `0xc000000000044380`, with the status load, the compare against `0x48_0041` and the bit 63 test visible in the disassembly.
- **How the failing address is named publicly.** Linux `hubio.h` names offset `0x140_0208` from the Hub register alias `IIO_IIBUSERR` ("Reads here cause a bus error") and `addrs.h` makes it `ERR_STS_WAR_ADDR`. The alias starts at widget 1's small window, `0x0100_0000` (`IALIAS_BASE`), giving `0x0240_0208`. PROM 6.11's `0xffff_ff00` is the old workaround offset, eight 512 MiB banks minus `0x100` (`OLD_ERR_STS_WAR_OFFSET`). Linux executes neither workaround, and OpenBSD 7.9 does not define them. A PROM stale-state capture can show every processor with Cause ExcCode 7, EPC `0x1fc565f0` and BadVAddr `0x9200_0000_0240_0208`: that is the leftover state of the one deliberate probe (the load is in the delay slot of the jump at `0x1fc565f0`) and not a bus-error loop; Status has EXL clear.
- **Status register reads in the early PROM.** An earlier datasheet recorded that the PROM's early Hub inspection reads processor A status 0 (`0x430`), B status 0 (`0x450`) and both status 1 clear-on-read aliases (`0x448`, `0x468`); that was not re-read in the PROM image, and the census, which finds only the kernel's stores to the two aliases and no PROM site for them (the PROM builds these addresses at run time), neither confirms nor contradicts it (inferred, unconfirmed). Whether a read of the status 1 alias also ends the status 0 record is unknown, and whether a 32-bit alias access clears a 64-bit report is unknown.
- **NI status register.** `NI_STATUS_REV_ID` has the chip revision in bits 7:4 (`NSRI_REV`) and the node number in bits 16:8 (`NSRI_NODEID`), per the public Linux `hubni.h`.
- **Graphics driver details (established, IRIX 6.5.30 and 6.5.22 disassembly).**
  - The InfiniteReality count readers are the one wait routine, the five pipe-detach paths that compare the count with the bias first (below it they call the wait; at or above it, or while the high-water handler runs, they detach at once), the detach path that copies the counter into the flow's saved count with no test, and a diagnostic query (ioctl `0x2776`) that reports total, bias and count with no test. A direct load that bypasses the accessor was looked for only in the textport, which has none.
  - Every other operation that attaches the flow writes the saved count back, writes the bias and calls the wait. The textport never reads the counter; it writes 168 to the counter and 36 to the bias on attach and 64 to the counter on detach (168 exceeds the 101 total, so a model that clamps at the total corrupts it).
  - The wait polls once per microsecond, at most 1000 times, while count is below bias; a software flag meaning a high-water handler is running ends it early. Running out of polls does not kill the pipe: it reads the pipe's FIFO level at widget `+0x800208`, compares it with 768 and yields if above. The 6.5.5 header's death code 24, "credit count stuck below bias", is raised by neither build. The only credit-driven death is reason `0x19` (25) when the count in bytes exceeds the total after reaching the bias, and that death resets the adaptor.
  - The totals come from the flow structure, not the Hub registers. The tunable `kona_dwcredits` has initial data 101 in the 6.5.30 kernel, times eight bytes, so the pipe runs with 101 credits and bias 68; a kernel with a different tunable differs (inferred, not checked).
  - The high-water callback decides by the pipe's own FIFO level, not the Hub count. MGRAS's callback waits up to ten microseconds for a board status bit, marks the process suspended, starts a FIFO timer and reschedules. Detach clears pending bit 1 plus the slot through interrupt-modify and reads the first bank back.
  - A counter that stores a write and returns it satisfies every InfiniteReality reader (inferred, not run); a counter that reads zero does not hang or kill the pipe but costs a full millisecond wait per attach; a wrong count is fatal (above the total kills the pipe, a wrap below zero reads as a large unsigned value). MGRAS's resume path polls with no time limit only when a flag at `+0x44` of a structure is zero and also stops when board-status bit 3 sets, so a counter that stays below the bias would hang it (inferred, not run). Whether the IO6 PROM's InfiniteReality path programs the counter is unknown.
- **Compare behind the counter, evidence.** In the two-node IRIX 6.5.30 miniroot, writing the secondary processor's compare to zero with the counter high and depending on the silence that follows was reproduced in two configurations: a two-node boot and a single-node two-CPU installed-disk boot caught under a live debugger (the secondary's compare read zero against a counter near 1.6 billion while the match-at-once model cycled through the timer path). Only a second processor brings a stale compare into play; a single-processor boot uses only the first compare. Linux's post-write `-ETIME` guard is the matching view from the other side. Model-run evidence, not a hardware measurement.
- **Present and enable registers in Linux.** `ip27-init.c` tests bit 0 of the four registers at `0x40`, `0x48`, `0x50` and `0x58` in exactly one place, two print statements: present decides "a" versus "no" CPU, enabled only appends ", CPU is running". The 6.156 PROM's only stores to the enables are zeros (the partner's on a failed rendezvous at `0x1fc58850`, and its own on a withdraw path at `0x1fc57fc8` to `0x1fc57ff8`); a read of either enable by the PROM was not found.
- **Processor number register.** The registers at `0x20` are defined once in both IRIX and mainline Linux (found by offset, not name). No held code reads back a value it wrote there (reads return the processor number). IRIX's headers document writing it as a debug convention (a logic-analyser macro and a simulation-log comment); IRIX's PCI bridge and Hub I/O drivers store markers with nothing read back.
- **IRIX register table anomalies (for the record).** The table marks all four interrupt mask registers read-only and gives them the pending register's field names, probably copied; Linux and OpenBSD write them on every enable, disable and priority change. The counter clock control's maximum-count field is bits 7:1 with a declared reset of `0x100`, which does not fit seven bits; either the field is bits 8:1 or the reset is wrong.
- **Interrupt service.** OpenBSD's handler reads the pending bank and mask, writes the mask back with every pending bit removed, services and restores it; Linux does the same to stop recursion.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [registers-extra.md](registers-extra.md#registers) and [Hub register inventory](../hub/README.md#pi-processor-interface) |
| reset values | Established for the 26 registers of [registers-extra.toml](registers-extra.toml) and the census registers that the IRIX register table gives a reset ([the Hub register reference](../hub/registers.md)); unknown for the rest and for every hardware read; settled by a Hub specification or a read of each register on a live Hub before firmware writes it |
| bring-up sequence | [Behaviour notes](#behaviour-notes) (boot state) and the [Hub access sequences](../hub/README.md#access-sequences-established-unless-marked) |
| interrupts | [Behaviour notes](#behaviour-notes) and [interrupt-delivery.md](../hub/interrupt-delivery.md) |
| DMA and descriptor formats | Not applicable: the interface forwards processor requests and holds interrupt, timer and error state; it has no DMA engine |
| byte order | [Errata, byte order, revisions and wiring](#errata-byte-order-revisions-and-wiring) |
| error behaviour | [Hub error and interrupt handling](../hub/README.md#error-and-interrupt-handling-established-unless-marked) |
| timing and ordering | [real-time-counter.md](../hub/real-time-counter.md) and [Behaviour notes](#behaviour-notes) (compare behind the counter) |
| revision differences | [Hub revision differences](../hub/README.md#revision-differences) |
| software expectations | [Behaviour notes](#behaviour-notes) |
| pixel formats and arithmetic | Not applicable: the graphics registers are flow-control credits and counters ([Graphics credit block](#graphics-credit-block)), not pixel data |
| algorithms | Not applicable: no hash, CRC or filter; the counter and compares are in [real-time-counter.md](../hub/real-time-counter.md) |
| errata and driver workarounds | [Errata, byte order, revisions and wiring](#errata-byte-order-revisions-and-wiring) |
| board wiring | [Errata, byte order, revisions and wiring](#errata-byte-order-revisions-and-wiring) |

Checklist: complete

## Open

- **Reset values.** The IRIX register table states a reset for 26 of the registers in `registers-extra.toml` and for
  the census registers (established: a vendor table, never a hardware read; `reset_from` names the table and its PROM image offset). The remaining
  registers have none, and no hardware read of any reset is held. A read of each register on a live Hub before firmware writes it
  would settle them, or a Hub specification.
- **Graphics credit semantics** and the page address field: see the graphics section.
- **Sense of the interrupt-modify write.** Settled: bit 8 set posts the level and bit 8 clear removes it, from the public IRIX
  source (send is `0x100 | level`, clear is the bare level) and the PROM's paired set and clear stores. See
  [interrupt-delivery.md](../hub/interrupt-delivery.md).
- **Access types** are not measured on hardware for any register. Of the 51 registers in
  [devices/hub_pi/registers-extra.toml](registers-extra.toml), 39 take their access from the IRIX register table (established; the four interrupt mask registers, listed in
  the Hub register reference, are marked read-only there although Linux and OpenBSD write them) and 12 from the load and
  store sites the census finds in the shipped kernel and PROM: real-time local control, interrupt-modify, the error pending and mask pair, error
  status 0 and 1 for both processors, their two clear aliases and the cached-alias size. A live read, or a Hub specification, would settle
  them.

## Cold read

Last read at d24b4d56c5cb on 2026-12-24: 6 gaps fixed, 7 hardware-only, 8 model approximations listed below.

- `PI_RT_LOCAL_CTRL` resets to `0x10000`, so its max-count field resets to 0; the page calls that field's reset unknown.
- Registers at `0x00` to `0x10`, `0x30`, `0x38`, `0x60`, `0xc8` to `0xe8`, `0x168`, `0x200` to `0x230`, `0x470`, `0x478` and `0x490` to `0x4b8` are unimplemented and read zero, including where the table's reset is not zero (`0x00`, `0x30`).
- Error pending reads zero and ignores writes; the time-out registers at `0x480` and `0x488` read zero.
- Error records keep only status 0; status 1 reads zero; an alias store clears only when full-width and zero.
- `0x02_0068` takes a zero store and its read is unimplemented (table reset 1); the error stack addresses survive reset (table reset 0).
- Writes to the processor-number register change nothing; soft reset reaches only enabled processors.
- Comparators match at equality, once; the profiling comparator is 52 bits where the table gives a 32-bit field.
- Graphics credits wrap at both ends, the write stall has no length, the interrupt counter does not run and the interrupt is raised at once below the bias.
