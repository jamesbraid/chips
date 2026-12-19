# IP30 dual-processor Octane: start-up, HEART and module facts

How a two-processor Octane (IP30 with two R10000 or R12000 parts) starts its second processor, what the HEART
processor-disable and status bits do, and how interrupts fan out to two CPUs. The page serves a clean-room model of the
dual machine; each fact says where it comes from so a reviewer can re-check it. The single-processor facts are in
[devices/heart/README.md](../../devices/heart/README.md) and [reset-byte-order.md](reset-byte-order.md).

Also known as: the dual Octane and dual Octane2 (module part names PM20, PM20250MHZ, PM20300MHZ, PM20360MHZ,
PM20400MHZ, PM20600MHZ; single-processor PM10400MHZ), HEART processor interface, MPCONF, IPI, second-CPU start.

Short answers to questions people ask about the dual machine (details in the numbered sections):

| Question | Answer | Where |
|---|---|---|
| How does the PROM start CPU 1, where does it park, what does it write to MPCONF? | Both CPUs run the reset vector. CPU 1 polls ISR bit 46+1 (no timeout), is woken by a SET_ISR write, clears the bit, runs its cache diagnostics, then parks polling its own MPCONF record's launch word every millisecond. | G3 |
| Does it read PRID at `0x50000`? | Yes, every processor, first instruction after reset, to choose master or slave and to index its mask and MPCONF record. | G3, G10 |
| Which IPI bits? | ISR bit 46+n through SET_ISR and CLR_ISR; the debugger stop is 42+n; the bus error is 59+n. | G5 |
| Does CPU 1 run in the same byte order as CPU 0? | Each R10000 takes its mode word at reset on its own SysAD; the PROM and IRIX are one big-endian build for both. Whether a dual module could mix is not shown. | [reset-byte-order](reset-byte-order.md#dual-processor-modules-and-the-mode-word) |
| What do the NT-side questions about starting CPU 1 ask? | They ask what a Windows NT port expects, which is a design choice and not a hardware fact. The facts an IRIX-style start-up relies on are the rows above. | G3 |

Already settled elsewhere and not repeated: four HEART interrupt masks at `0x10000 + 8n`; processor id at `0x50000`;
IPI vectors 46+n through SET_ISR and CLR_ISR (`0x10020`, `0x10028`); debugger-stop vectors 42+n; bus-error vector 59+n;
128-byte MPCONF records at physical `0x600` indexed by processor number; per-processor Count and Compare.

## How facts are graded

The labels are four. They map onto the repository's three
([AGENTS.md](../../AGENTS.md)) as follows: established is established; software expectation and inferred are both
inferred there, split by whether a program was seen doing it; unknown is unknown.

- **established**: a binary address, a published document page or a capture states it. For a hardware behaviour, only a
  document or capture can establish it. What a program does is established by the address where it does it.
- **software expectation**: a program (the shipped PROM, the IRIX kernel, Linux, OpenBSD) relies on the behaviour, so a
  model that breaks it breaks that program. Not proof of what the silicon does.
- **inferred**: a reading with its reasoning given.
- **unknown**: not settled; the page says what would settle it. Nothing here is "observed": no real-machine capture of a
  dual machine's HEART registers is held.

Source tags used in the tables and text:

- **PROM@a**: `IP30prom.bin` (6.5.30 firmware, `root/firmware/IP30prom.bin`), disassembled as 64-bit big-endian MIPS at
  base `0xffffffffbfc00000`; `a` is the address in that view. The image holds two copies of the start-up code, a first
  stage ("RPROM", copy near `0xbfc00000` to `0xbfc2ffff`) and the main firmware ("FPROM", copy near `0xbfc30000`).
  Both copies were checked where the tag says so.
- **K@a**: IRIX 6.5.30 `unix` for IP30 (`root/IP30/unix`, ELF, symbols present), address in its link view.
- **SRC**: the public IRIX 6.5.7 source tree, read in 2026-12 and restated here in my own words; no source text and no
  file names are reproduced. Names of functions, macros and registers are the source's own. Where a binary address
  follows, the binary confirms the behaviour.
- **LNX**: Linux v6.12, `arch/mips/include/asm/sgi/heart.h` and `arch/mips/sgi-ip30/ip30-{smp,irq,timer}.c`.
- **OBSD**: OpenBSD sgi port at commit `7011342f6a72`, `sys/arch/sgi/xbow/xheart.c`, `xheartreg.h`,
  `sys/arch/sgi/sgi/ip30_machdep.c` (the sgi port is gone from OpenBSD master).
- **OTR**: SGI, "OCTANE Technical Report" (1997)
  in the Origami repository, by printed page.
- **OG**: SGI, "Octane Workstation Owner's Guide", 007-3435-004, by printed page.

## Summary

| Gap | Answer | Grade | Source |
|---|---|---|---|
| G1 | STATUS bits 7:4 are a per-processor "present" bit: set for each processor HEART found at reset, and not cleared by setting the matching disable bit. Bit 15 is not read or defined by any held software; one Octane2 capture (revision F) shows it set. HEART revision 4 is rev D; software tells F (6) apart only in memory sizing (G1, revision paragraph), and no held code reads a STATUS bit that differs. | status 7:4: software expectation, inferred for the hardware; bit 15: observed set on one revision F capture, meaning and revision D value unknown; rev F differences: unknown | PROM@0xbfc00880, PROM@0xbfc15f58, K@0xa800000020012528, SRC, OTR p.2-16/2-17 |
| G2 | MODE 63:60 are per-processor disable bits. Power-on value inferred 0 (all processors running). A set bit stops that processor taking part (the PROM sets it to stop a polling slave loading the bus, and the kernel sets it on a processor that failed to start); clearing it lets the processor run again where it stopped, with its state kept. The PROM sets all other installed processors' bits at its first instruction block, clears each in turn to start it, sets it again on a timeout, and clears all four before handing over to the main firmware. | writes and order: established; hold-in-reset vs stalling: inferred (stalling); reset value: inferred | PROM@0xbfc00918, PROM@0xbfc15ed8, PROM@0xbfc15f7c, PROM@0xbfc160e8, PROM@0xbfc306d0, PROM@0xbfc32fdc |
| G3 | Both processors leave reset together and run the PROM from the reset vector. The lowest-numbered present processor is master; the other polls ISR for its own IPI bit. Master relaunches the slave twice, waiting 1 s for the cache-diagnostic start flag in the second. Slave parks in a loop polling its MPCONF launch word. CPU 1 never answering: the first wake has no timeout and hangs the master; the second times out after 1 s and disables CPU 1. | established (what the PROM does); that processor 1 runs at reset: inferred | PROM@0xbfc00878-0xbfc00930, PROM@0xbfc15e80-0xbfc16120, PROM@0xbfc30650-0xbfc306e8, PROM@0xbfc32fb0-0xbfc330a8, SRC |
| G4 | `bootmaster` (one ASCII digit) overrides the default master after the diagnostics if that processor is present and passed; CPU 1 can be master and the PROM then moves the error-interrupt enable. NVRAM CPU-disable mask (magic `0xB210`, bits 3:0) makes the master set the others' disable bits. | established | PROM@0xbfc15c04, PROM@0xbfc15cf0, SRC |
| G5 | Each processor's mask filters the global ISR into that processor's own five level pins; a bit set in two masks reaches both. All five levels are per processor. Level 4 drives Cause IP6 (not IP7), 3 drives IP5, 2 IP4, 1 IP3, 0 IP2. | pin map: established; per-processor delivery and both-masks: software expectation; per-CPU pins for levels 0, 1, 3: inferred; what the silicon does for a device bit enabled in two masks: unknown (no software does it; shipped IRIX gives each device vector one processor, see below) | K badaddr (chips), K@0xa800000020013e50, K@0xa80000002003fac8, SRC, LNX heart.h |
| G6 | IMSR (`0x10038`) is the global ISR ANDed with the reading processor's own mask. | inferred (strong) | K@0xa80000002003fe98, SRC |
| G7 | Timer bit 50 and COMPARE are not used by any held software. No processor is known to receive it. | unknown | K, PROM, SRC, LNX |
| G8 | NMI: the source of the signal is not in any held file; the PROM and kernel handlers expect it on both processors, with the non-master one a little behind. | source: unknown; both processors: software expectation | PROM@0xbfc003c0, PROM@0xbfc00410, SRC |
| G9 | SYNC is a read used as a local ordering flush; TRIGGER is written with CP0 Cause and EPC by the PROM's exception handlers and is not an inter-processor primitive. Nothing orders two processors through either. | role of both in HEART: unknown; use: established | PROM@0xbfc00d5c-0xbfc00da8, K, SRC |
| G10 | No per-processor window or alias is used. Whether Crosstalk requests carry the processor number: not shown, but error latches (BERR_MISC, PIU_ERR, PIO error latches) record the processor number. | alias: unknown; latches: established | chips HEART page, K |
| G11 | One module per machine, with one or two R10000-family parts; the PROM and kernel read a single "processor module" one-wire record through HEART's MicroLAN at `0xb8`, not one per CPU. Socket-to-processor numbering, shipped clock and cache pairings, and board requirements are not held. | one record: established (binary + SRC); the rest: unknown | K@0xa800000020013854, OG pp.48-53, OTR p.7-1 |
| G12 | IRIX defaults every cached page to the exclusive-on-write coherency attribute on a dual machine and drops to exclusive on a single one; Linux sets CCA 5 on SMP. No software sets HM_IO_COH_EN. | software expectation | SRC, LNX ip30-smp.c |
| G13 | MODE bit 22 resets the whole system (a timed-out slave uses it to reset the machine, master included). Bit 23 is set by the public Linux restart and by the 4.17 PROM's Odyssey bring-up (see G13). A single processor reset by itself is not shown anywhere. | bit 22 use: established; scope: inferred; bit 23 and single-CPU reset: unknown | PROM@0xbfc30b6c, PROM@0xbfc0b35c, SRC |
| G15 | MODE 59:57 are named "max processor requests" style bits in IRIX's header; no held software writes them. | unknown | SRC (name only) |

## G1. The STATUS word with two processors

Register `0x80`, read as a doubleword. Bits 3:0 are HEART's own widget number (settled in the HEART page).

**Bits 7:4 are one bit per processor slot, set when HEART found a processor in that slot.** (software expectation for
the meaning; inferred for how HEART gets them)

- The PROM's first master/slave decision reads them with the processor id from `0x50000`: a processor whose own bit has
  any lower bit set is a slave (PROM@0xbfc00878: `PRID`, `daddi 4`, mask `status & 0xf0`, branch at PROM@0xbfc008a0;
  FPROM copy PROM@0xbfc30650 to PROM@0xbfc30678).
- The kernel reads the whole nibble again at start-up and combines it with the MODE disable nibble:
  `processor_enabled[i] = !(MODE & disable(i)) && (STATUS & present(i))` (`mlreset`, K@0xa800000020012528 to K@0xa800000020012550: it
  reads MODE, then STATUS at offset 128, and shifts by 60 and by 4). The loop in `allowboot` that starts them runs to 2
  (K@0xa800000020012af0). A separate function, `cpu_exists`, tests only the STATUS bit (K@0xa800000020012a34). The
  kernel prints "Processor n is disabled" for a processor that exists but is not enabled, so it expects a disabled
  processor to keep its STATUS bit.
- The firmware's own library has a function that probes every processor, disabled ones included, that counts STATUS bits alone, and a
  second that masks them with MODE (SRC; the PROM's `disable` command uses both).
- **Writing a disable bit does not change STATUS.** The master sets the other installed processors' disable bits at
  PROM@0xbfc00918 and then, in the main firmware's start-up, reads STATUS bit `4+i` again to decide whom to wake
  (PROM@0xbfc15f58, PROM@0xbfc32fdc). A disabled processor must still read as present or that loop would skip it and
  the second processor would never be started. Software expectation.
- HEART learns the number of processors during reset: "During reset, the Heart ASIC determines the number of processors
  and programs the PIU accordingly. Each processor contains dedicated grant and request signals as well as processor
  state signals which connect directly to the Heart ASIC. These signals allow the Heart ASIC to determine the
  master/slave and processor state status of each processor" (OTR p.2-16 and 2-17). Established that detection happens
  at reset from those signals. Whether the bit follows a processor that later stops requesting is unknown; no held
  program tests it.
- The names differ: the IRIX header calls the nibble "processor active", the PROM source's own macro calls the same bit
  "installed". Which word, present or running, HEART means is not stated; the program behaviour above says present.

**Bit 15.** No held software or header defines or tests it. The IRIX header names bits 14 (`HSTL_SDRV`), 13:12 (flow
control credit out, per unit), 11 (`DIR_CNNCT`), 10 (`TRITON`), 9 (`R4K`) and 8 (`BIG_ENDIAN`); Linux names the same.
A scan of every doubleword load of STATUS in the PROM and the kernel for a mask that includes bit 15 found none
(masks seen: PROM `0xf0`, `0x800`; kernel `0xf`, `0x10`, `0x400`, `0x200`, `0x2000`, `0x3fff`, `0xff`, `0x107`, and
single low bits). The diagnostic program's register test masks bits 15:8 out. The one STATUS read held, from an Octane2 with HEART revision F
and one processor, returned `0x8118` after firmware start-up (observed, one board; [the HEART page](../../devices/heart/README.md)): bit 15 set,
bit 8 set, bit 4 set, widget 8. So bit 15 is set on a revision F part at that point. Whether it is set on a revision D part, whether it is
a power-on value or set by firmware, and what it means are unknown: no held software tests it, so a model that returns it set for revision F
and clear for D is a guess for D. What would settle it: a HEART specification, or STATUS captures from a revision D and a dual machine.

**Revision 4 against revision F.** The IRIX header defines revisions A to D as field values 1 to 4
(`HEART_REV_A` to `HEART_REV_D`); the PROM prints the letter as `'A' + rev - 1` in its `system` command, so field value
6 would print "F". The only software that branches on revision is: the PROM arms the power interrupt and the master's
mask only when the revision is later than A (SRC), and the kernel's coherency work-arounds, which the source compiles only with a build flag; whether the 6.5.30 build has them
was not checked in the binary. Software does distinguish F (field value 6) from D (4) in two places, both in the IRIX 6.5.7 PROM
memory sizing: before revision 6 HEART cannot use four-bank 64 Mbit DIMMs (the PROM invalidates such a bank), and from revision 6
the column and row address signals CA9 and RA13 are tied together in the maximum bank configuration, so the PROM halves a size it
finds aliased. Earlier thresholds are revision 2 (memory-map expectations) and 3 (interrupt level allocation, work-arounds).
Whether STATUS differs between D and F is **unknown**: no held program reads a bit that would differ, and the Octane2 capture of
the widget status read after firmware set-up (`0x8118`, bit 15 set) is revision F only. Settled by reading STATUS (`0x80`) and the widget identification
word on a revision D and a revision F machine, single and dual. The Origami datasheet notes that the owner's captures are all revision 4 (D); the page
[devices/heart](../../devices/heart/README.md) already records that nothing transfers across revisions.

## G2. Processor-disable bits, MODE 63:60

Bit `60+n` for processor n (`HM_PROC_DISABLE(n)` in SRC; the PROM computes `1 << (60+i)` at PROM@0xbfc15f7c and
PROM@0xbfc15f80).

**Reset value.** Inferred 0 for all four. Reasoning: the processor-1 code at the reset vector polls ISR and so must be
running before anything sets a bit (PROM@0xbfc008e0); the master's first action in that block is to set the other
processors' bits (PROM@0xbfc00918), which the source comment gives as stopping the slave's polling from loading the
bus. A variant of the same code avoids setting a bit on a processor that is already disabled, so a bit that is
already set is not the normal state at that point. Not a read of a reset value; the register is never read by a
program before the first write. A model should start with 0.

**What a set bit does.** Inferred: the processor stops taking part in bus activity and keeps its internal state; HEART
does not hold it in reset.

- The source gives the reason as cutting the bus traffic of the slave's polling, with the slave
  spinning in a loop that reads HEART registers. No reset language is used (SRC, PROM@0xbfc00918).
- In the main firmware's start-up, the master sets the bit of a processor that is waiting in `slave_processor_spin`, a
  loop inside a C function, and later clears the bit and sends an IPI; the same processor then returns from that loop
  with its stack and variables intact and carries on (PROM@0xbfc32fdc sequence; SRC). A processor released from reset
  would restart at the reset vector instead and run the first-stage slave code again; that code jumps to the main
  firmware's start, which would poll for a second IPI nobody sends. So the design only works if a disabled processor
  resumes. Inferred, not shown by a specification.
- The kernel also sets the bit (`cpu_disable`, SRC) on a processor that did not come up after a launch; the processor
  may be running at that moment.
- Whether the stalling acts on SysAD grant, on request acceptance, or on the processor's clock is unknown. A model that
  stops fetching from the disabled CPU's thread until the bit clears matches every use seen.

**Clearing.** A write that clears the bit lets the processor continue. No program checks that it started; the PROM
instead waits for a flag the processor itself writes (see G3).

**Writes the PROM makes on a dual board, in order** (RPROM addresses; FPROM copy addresses in brackets)

1. First-stage start, master only, before any diagnostic: `MODE |= ((STATUS & 0xf0) ^ own_present_bit) << 56`, which
   sets the disable bit of every other present processor (PROM@0xbfc00918 to PROM@0xbfc00930 [PROM@0xbfc306d0 to
   PROM@0xbfc306e8]). One read-modify-write of the whole register.
2. First-stage start-up, once memory is ready and the main firmware image checks out: `MODE &= 0x0fff_ffff_ffff_ffff`,
   clearing all four (PROM@0xbfc15ed8 to PROM@0xbfc15eec), followed by an IPI to all processors and a jump to the main
   firmware. If the main firmware image is not valid, the PROM stays in the first stage and prints that it is starting
   recovery; the disable bits stay as they were.
3. Main firmware start (same as 1) [PROM@0xbfc306d0].
4. Main firmware, for each other present processor in turn: clear its bit (PROM@0xbfc15f7c to PROM@0xbfc15f94
   [PROM@0xbfc32fdc to PROM@0xbfc32ff8]), wake it, wait up to 1 s for its started flag; on timeout set the bit again
   and move on (PROM@0xbfc160e8). There is no bit set after a successful start in
   the build shipped: the source sets it only when `MAXCPU` exceeds 2, and the shipped loops run to 2 (`li 2`
   bound at PROM@0xbfc15f24 and PROM@0xbfc33020).
5. After the cache diagnostics, in the master only: `MODE |= 0xf<<60 ^ own bit`, disabling all other processors again
   to cut bus traffic while the PROM switches to cached execution and clears memory (SRC; present in both copies).
   Then, after the environment is read: clear the bit of every present processor that did not fail its cache test,
   and wake it (so the slave goes on to run the idle loop).
6. If the NVRAM CPU-disable mask has a processor's bit set, the master sets that processor's disable bit once more,
   after writing its own MPCONF record (SRC; magic compare at PROM@0xbfc15c04 reads the mask).
7. The PROM `disable` command sets a bit immediately for another processor (SRC).
8. The IRIX kernel sets a bit for a processor that failed to launch (`cpu_disable`, SRC); it never clears one.

Items 1, 2 and 4 are checked in both PROM copies as noted. Items 5 to 8 are source-derived; the shipped binaries were
not read for each of them (the main-firmware start-up that implements 5 and 6 sits in the FPROM copy from about
`0xbfc32b00`; the NVRAM compare constant `0xb210` is at PROM@0xbfc32bd8 and PROM@0xbfc15c04).

**Not a bus-error mask.** Nothing indicates that the bit masks interrupts; the processor is simply not active.

## G3. How the second processor starts

Both processors come out of reset and run the PROM from the reset vector (`0xbfc00000` jumps to `0xbfc003c0`).
Software expectation with a binary basis: the slave branch exists at the very start of the first-stage start-up
(PROM@0xbfc00878) and the slave polls HEART from there, so the slave must run at the same time as the master. The
document says only that HEART sets itself up for one or two processors during reset (OTR p.2-16). Whether processor 1
begins at the same clock edge as processor 0 is unknown.

**Role decision, every processor, first instructions** (PROM@0xbfc00878 to PROM@0xbfc008a0 [PROM@0xbfc30650 to
PROM@0xbfc30678]): read PRID (`0xaff50000`), form `1 << (id+4)`, read STATUS (`0xaff00080`) and mask `0xf0`. If any
present processor has a lower number, this one is a slave.

**Slave, first stage** (PROM@0xbfc008a8 to PROM@0xbfc00914):

1. Build a private stack top, `0x9000_0000_20ff_f000 - (id << 15)`.
2. Poll ISR (`0xaff10030`, doubleword) until bit `46+id` is set. This is the raw ISR, not masked. No timeout.
3. Load the doubleword at physical `0x2000` through the uncached window (`0x9000000000002000`). If it is not zero,
   write CLR_ISR (`0xaff10028`) with the IPI bit in the branch delay slot and jump to the address loaded. If it is
   zero, jump to the first-stage C start-up without clearing the bit (the C code clears it).

The first stage of the main firmware (copy at `0xbfc30650`) has the same poll but jumps straight to its C start-up
with no `0x2000` check (PROM@0xbfc306b8 to PROM@0xbfc306c0).

**Master, first stage:** disable the other processors (G2 step 1); run the I/O, memory and diagnostic set-up, then the
C start-up (PROM@0xbfc15870). In its master branch (PROM@0xbfc15e80): zero the word at `0x2000`
(PROM@0xbfc15e9c, in a branch delay slot); if the flash holds a valid main firmware: store the address of the
relaunch stub in that word (`0xffffffff9fc00634`, the cached alias of the stub at `0xbfc00634`; PROM@0xbfc15ecc), clear all four disable bits, wake all processors, and jump
to the stub, which jumps to the main firmware (PROM@0xbfc00634). The wake routine (PROM@0xbfc156a4; FPROM copy
PROM@0xbfc339b0) is, for each processor other than the caller that is present and not disabled: write SET_ISR with
bit `46+i`, then poll ISR until that bit clears or until the timeout, which is `ms * 12500` counts of the 12.5 MHz
HEART counter (PROM@0xbfc156bc to PROM@0xbfc156c4). A timeout of zero means "no limit" (the limit becomes `0xfffffffffffff`
counts, about 11 years). The slave clears the bit as its acknowledgement, so the wake is a handshake.

**Slave, second stage** (the main firmware's start-up, PROM@0xbfc15938 branch to PROM@0xbfc15940 and following):

1. Clear its own IPI bit (CLR_ISR). That is the acknowledgement the master's wake waits for.
2. Initialise caches, set a "diagnostics started" word for itself at an address in kseg1, run the secondary and
   primary cache diagnostics, set a "diagnostics done" word. The words are per-processor 32-bit entries in PROM data;
   the slave's stores that initialise them are at PROM@0xbfc15964 to PROM@0xbfc15978 (one set to 1, the others cleared).
   Which word is "started" and which "done" comes from the source.
3. Park in `slave_processor_spin`: poll ISR for its IPI bit, forever (SRC).

**Master, main firmware**, for each other present processor i (PROM@0xbfc32fb0 to PROM@0xbfc330a8; same shape at
PROM@0xbfc15f44 to PROM@0xbfc16040):

1. Clear disable bit `60+i`.
2. Wake processor i with no timeout (the handshake above).
3. Wait until the "started" flag for i is nonzero, or until COUNT passes `COUNT + 12,500,000` (one second;
   PROM@0xbfc33010 to PROM@0xbfc33034).
4. On timeout set the disable bit again and go on without it. The shipped PROM prints nothing then (the message strings
   are compiled out; they are not in the image).
5. Otherwise wait with no timeout for the "done" flag.
6. If the master failed its own cache diagnostics and this processor passed, make this processor the master.
7. After the loop: wake all processors once more with no timeout (PROM@0xbfc330a0; PROM@0xbfc16040).

**Park point.** After the PROM has finished start-up the slave runs `slave_loop` (SRC, PROM `init_prom_soft`): it sets
`idle_flag = 1` in its own MPCONF record and polls the record's `launch` word every millisecond; a nonzero value is a
function to call with `lnch_parm` (on the supplied stack if `stack` is nonzero), after which it may call `rendezvous`.
So CPU 1 parks polling its MPCONF record, not a HEART register. The IRIX kernel's later slave loop does the same with a
tight loop and a ready flag (SRC `slave_loop`).

**What the PROM writes into MPCONF, and when.** Each processor, after TLB set-up and after the master has been chosen,
writes only its own record at `0x600 + 128*id` (SRC; PROM first-stage C start-up): `pr_id` from CP0 PRId,
`phys_id = virt_id = id`, `scache_size` from the R10000 Config secondary-cache-size field, and **last** the magic
`0xBADDEED2`. Every field is a 32-bit store. The master writes `fanloads` in record 0 later, after probing graphics
(its first value zero, then adding 1000 for a full fan). The master also clears all low memory with the bus-error-safe
clear before those writes (SRC). Whether the slave's record write precedes the master's reading of it is not enforced;
the kernel checks the magic and a ready flag (SRC `allowboot`, K@0xa800000020012a68).

**When CPU 1 never answers.**

- First-stage relaunch: the master's wake is called with no timeout. If CPU 1 is present, not disabled, and never clears
  its IPI bit, the master spins on ISR forever (PROM@0xbfc15f9c: `jal 0xbfc156a4` with `1<<i` and a zero timeout).
- Main firmware: the master waits one second for the started flag, sets the disable bit and runs single-processor.
  The wake that precedes the wait has no timeout, so the same hang can occur before the one-second wait begins.
- The final wake of all processors also has no timeout (PROM@0xbfc330a0). The step in `init_prom_soft` that
  wakes them again after the memory clear uses a 10 ms limit and resets the machine on failure (SRC).
  A model should always acknowledge the IPI promptly.
- A slave in the PROM's boot-handoff code waits 6 seconds (75,000,000 counts) for the master's IPI and then sets
  MODE bit 22 to reset the machine (SRC).
- IRIX: after setting each slave's `launch` word the kernel waits up to 500,000 microseconds per slave, plus 5 ms, then
  prints a note, disables the processor and panics ("Cannot start without all CPUs") (K@0xa800000020012b74 constant
  `0x7a120` = 500,000; K@0xa800000020012bd0 `li 5000`).

**Model consequence.** To run the stock PROM both CPUs must execute from the reset vector together; CPU 1 must clear its
own IPI bit when it sees it (the bit is observable by the master); the start flag word must be written by CPU 1 within
about a second of the disable bit clearing; CPU 1 must stay idle while its disable bit is set.

## G4. `bootmaster` and the CPU-disable NVRAM variable

(SRC, with the shipped addresses below; strings `bootmaster` at file offsets `0x18f60` and `0x92208`.)

- Initial master: the lowest-numbered present processor.
- It can change once, after the cache diagnostics, if the master failed and another passed.
- After the environment is read, if `bootmaster` holds a digit `0` to `1`, that processor is present and passed its cache
  diagnostics, it becomes master and the previous master stops being master (SRC, then PROM@0xbfc15c04 and
  PROM@0xbfc15cf0). The old master drops out of cached execution, the new master turns cached execution on and moves
  the bus-error enable: for a two-processor board it copies the old master's mask to the new one with bus-error vector
  `59+id` swapped in, and leaves only `59+old` in the old master's mask (code at PROM@0xbfc15cf0 to PROM@0xbfc15d1c uses
  `id ^ 1`). Only two processors are supported by that swap.
- So the PROM **can boot from processor 1**: GDA's master-processor word records it, and processor 1 runs the rest of
  start-up and the boot. The kernel takes `master_procid` from the processor it is running on (`mlreset` stores `getcpuid`'s result,
  K@0xa800000020012510 to K@0xa800000020012518); the source expects 0 on a machine without the
  second processor module, but nothing in the code requires 0.
- NVRAM CPU-disable value: two bytes in NVRAM; magic `0xB210` in bits 15:4 (mask `0xfff0`); bits 3:0 are one disable
  flag per processor. The PROM ignores the value if the magic does not match (PROM@0xbfc15c04: `li 0xb210`,
  `andi 0xfff0`). The master sets the disable bit of each flagged non-master processor after it has written its MPCONF
  record, so it does not run IRIX; the flagged processor's MPCONF record is still written. The `disable` command refuses
  to disable the only enabled processor and moves `bootmaster` first if it names the one being disabled.

## G5. Interrupt fan-out

**Pin map (established).** The five HEART levels drive five CPU interrupt pins. Level 4 (vectors 63 to 51) is Cause bit
14, hardware pin IP6, not IP7. Level 3 (vector 50, the HEART timer) is bit 13, IP5; level 2 (49 to 32) IP4; level 1 (31
to 16) IP3; level 0 (15 to 0) IP2. IP7 is the R10000's own Count/Compare and performance-counter interrupt. Evidence:

- Linux names them in its header, comments "IP6", "IP5", "IP4", "IP3", "IP2" for levels 4 to 0 (LNX heart.h lines
  283 to 287).
- The IRIX header lists the same grouping but numbers pins from one: its level 4 is "IBIT7" and "IP7", its timer "IBIT6",
  and its R10000 clock "IBIT8", counting from one, so "IBIT7" is the second-highest of the eight pins, Cause bit 14
  (inferred from Linux and the binary, not stated by the header). The binary agrees: the probe routines treat Cause bit 14 as "bus error
  pending" (chips HEART page, "Probe an address that may not answer"; `badaddr` in K), and the bus-error vectors are
  level 4.
- The IRIX comment and the Linux comment on this point conflict; this page resolves the conflict (see the
  corrections list at the end).

**Does a bit set in two masks reach both processors?** Software expectation: yes, each processor's pins are driven
separately from the shared ISR filtered by that processor's mask.

- ISR (`0x10030`) is one 64-bit register, read the same by every processor: the PROM polls it directly for its own
  IPI bit with no mask (PROM@0xbfc008e0), and the kernel and Linux read it and apply their own mask (SRC; LNX
  `ip30_error_irq`, `ip30_normal_irq`).
- IRIX sets the heart-exception bit 63 in more than one mask: the
  per-processor initialiser `heart_mp_intr_init` (K@0xa80000002003edd4, read in full by the HEART page) arms bit 63
  for whichever processor calls it, and both processors call it. Linux sets bits 63, 58 to 51 in both CPU 0's and CPU
  1's masks (`HEART_CPU0_ERR_MASK`, `HEART_CPU1_ERR_MASK`, LNX heart.h lines 149 to 150). Both rely on level 4 reaching
  both processors' IP6 pins when such a bit is pending.
- IRIX never arms an ordinary device vector on two processors at once: before it enables a flow-control vector on one processor it
  asserts that none of the others has it (SRC; the assertion exists only in debug kernels), and `heart_imr_bits_rmw` is addressed to one
  processor at a time. Linux's irq affinity code masks the old processor's mask and sets the new one. So the model need
  not guess what happens when a device vector sits in both masks; the first-hand software never does it.

**Do levels 0 to 3 reach processors 1 to 3 at all?**

- Levels 2 and 4 reach processor 1: IRIX arms vectors `42+1`, `46+1`, `59+1` and 63 in processor 1's mask (K@0xa80000002003edd4),
  and processor 1 takes its IPI that way; the first of those is level 2, the others level 4.
- Linux registers its level 0, 1, 2 and error handlers per processor ("percpu" interrupts) and enables all four on
  processor 1 (LNX ip30-irq.c lines 318 to 328, ip30-setup.c lines 114 to 117), so levels 0, 1, 2 and 4 are expected to
  reach CPU 1.
- Level 3 (timer, vector 50) is never armed by IRIX (the timer entry in `heart_mlreset` and `heart_mp_intr_init` omits
  it) and Linux reserves the bit but does not use it. Whether it reaches CPU 1 is unknown (G7).
- Processors 2 and 3 do not exist on shipped hardware; the register file exists for four (OBSD header comment:
  "four different interrupt targets, although only the two cpus are used").

**May device interrupts be spread over both processors? Yes, one processor per vector (software expectation).** Shipped IRIX
does it on a dual Octane. At allocation it picks one target processor per device vector (`intr_spray_heuristic`,
K@0xa800000020013e50, read in full): a processor named in the device descriptor wins; otherwise the vector goes to
whichever of processors 0 and 1 has been given fewer so far (ties to 0); a processor that is disabled or restricted falls
back to the master. `do_heart_intr_alloc` stores the choice in the interrupt record (call at K@0xa80000002003f9f0, store at
K@0xa80000002003f9fc), and `heart_intr_connect` (K@0xa80000002003fac8, read in full) then calls `heart_imr_bits_rmw` with that
processor and the vector's bit (call at K@0xa80000002003fb6c), so the bit lands in exactly one IMR. The source adds that the
threaded handler runs on that processor and that a debug kernel asserts, before enabling a flow-control vector, that no other
processor's mask holds it (IRIX 6.5.7 source; not visible in the release binary). Linux does the same: its affinity hook clears the bit in the old processor's mask and sets it in
the new one (LNX ip30-irq.c, `ip30_set_heart_irq_affinity`).

- Only the error and exception vectors are ever set in two masks (IRIX bit 63; Linux 51 to 58 and 63). Their handlers tolerate
  either outcome: IRIX arbitrates through a shared in-progress map, Linux panics on the first processor to see a cause. So that
  use does not show whether HEART raises a shared bit on both processors, one of them, or by a rule.
- **Unknown (hardware): a device bit enabled in both masks.** No held software, public driver or published document says. By
  the mask-filter reading above both pins rise, which is what a model should do, but it is a reading, not a measurement.
  An OS that wants the safe contract enables each device vector in one mask and moves it by clearing the old bit first.
- What would settle it: a HEART specification page on the interrupt registers, or a capture on a dual Octane that sets a
  software-writable ISR bit (the inter-processor bits through SET_ISR) in both masks and records both processors' Cause IP4.

## G6. Masked-pending register (`0x10038`)

Inferred, with high confidence: it reads `ISR & IMR[reader]`, the mask of the processor doing the read.

- IRIX's dispatch routine `heart_intr` (K@0xa80000002003fe98, see the HEART page) reads `0x10038`, ANDs it with a mask
  argument for the pin level that fired, and dispatches the highest set vector through one shared vector table. If the
  value were the OR of all masks or only mask 0's, processor 1's pending IPI (vector 47) would not show for it, or
  processor 0 would dispatch and acknowledge processor 1's IPI. If IRIX takes processor 1's IPI through that same path (the IPI handler clears the calling processor's own
  vector bit, SRC, but I did not trace its registration), the value must be per reader. That is the basis of the
  inference; it is not proven.
- Linux and the PROM read ISR directly and AND IMR themselves; neither reads `0x10038`.
- Re-read in the 6.5.30 kernel listing: `heart_intr` ANDs `0x10038` only with the pin-level mask it was called with, never with its own processor's mask, so IRIX relies on the
  register already being filtered per reader (K@0xa80000002003fe98; [HEART page](../../devices/heart/README.md#which-vector-irix-gives-a-device-interrupt-6530-kernel-read-in-the-listing)). The grade stays inferred: relying on it is not proof of it.
- Unknown: whether the value depends on the same source as PRID (the reading processor) by hardware identification, or
  something else.
- What would settle it: a HEART specification or a capture on a dual machine with processor 0 and 1 masks different.

## G7. HEART timer (vector 50) and COMPARE

Unknown. No held program arms vector 50 in any mask or writes COMPARE.

- `heart_mlreset` and `heart_mp_intr_init` build each processor's mask from vectors 42+n, 46+n, 59+n and 63 only
  (K@0xa80000002003edd4, read in full on the HEART page); the source comment above the reset routine's final mask store says it enables the
  HEART timer, but the arithmetic has no bit 50 (the comment is the only mention). Linux reserves the bit and never uses it (LNX ip30-irq.c); it
  schedules from each processor's own CP0 Count/Compare (LNX ip30-timer.c, `plat_time_init`). OpenBSD names the bit
  `HEARTCLOCK` and does not arm it.
- IRIX does install an acknowledge routine for the level-3 pin: it writes CLR_ISR with `1 << 50`
  (K@0xa80000002001823c, `li 1; dsll32 0x12` then a store to `0xaff10028`). It is the only code that mentions the
  bit. The IRIX header's pin comment calls the R10000 count/compare pin the CPU clock and this pin a "software profiling
  clock" (SRC); how IRIX uses it was not traced.
- IRIX 6.5.7 source: the clock tick on this platform comes from each processor's own CP0 Count and Compare
  registers (the interval set-up routines write CP0 Compare), and HEART's COMPARE is only named in an assembler-symbol
  table; nothing writes it. The routine installed for the level-3 pin only acknowledges bit 50 through CLR_ISR. So IRIX
  expects no HEART timer interrupt in normal running (software expectation, established for the source read).
- COMPARE is a 24-bit register by the Linux comment and the OpenBSD name `HEART_CTR_LIMIT` ("24-bit limit value"), and
  by the diagnostic program's mask `0xffffff` (HEART page). COUNT is a 52-bit counter at 12.5 MHz.
- Which processor would receive the interrupt follows from the mask it is enabled in (G5): ISR bit 50 is global, so
  a processor whose mask has bit 50 set sees IP5. Inferred, no held code exercises it.
- Which processor receives bit 50 is **unknown** for hardware; by the mask rule it is any processor whose IMR has the bit set.
- What would settle it: a HEART specification, or a PROM-monitor test on a dual Octane that arms bit 50 in one mask,
  writes COMPARE and watches both processors' Cause IP5. None is held; this task does no hardware test.

## G8. NMI

- The source of the NMI signal is not in any held file. The PROM's handler treats a pressed-switch NMI as something that
  must be debounced for one second (counting 12.5 million counts of COUNT before looking at state), which suggests a
  button, but no document names the pin or the ASIC that drives it (PROM@0xbfc00410 to PROM@0xbfc00430, first stage; SRC
  comment describes debouncing a button). Source: unknown.
- Both processors are expected to take it. The first-stage handler assumes the master and slave run in the
  same address space; the second-stage `bev_nmi` lets the master (as recorded in the GDA) dump at once and makes any
  other processor wait two seconds (`2*HEART_COUNT_RATE`) before it dumps; and the kernel's NMI dump saves registers for
  the master at one offset and the other processor at another (SRC; `nmi_dump`, K@0xa800000020011340). The processor that
  is not the master spins when memory is not configured (SRC). Software expectation that NMI
  reaches both; not shown for hardware.
- CP0 Status bits SR.NMI and SR.SR distinguish NMI from soft reset at the reset vector; the PROM tests both (PROM@0xbfc003c0
  to PROM@0xbfc003d0, see [reset-byte-order.md](reset-byte-order.md)).

## G9. SYNC (`0x60000`) and TRIGGER (`0x40000`)

- **SYNC** is read, with the result discarded, around writes to MODE and around the correctable-memory-error scrub
  (SRC: the kernel's error and ECC test code; the HEART page lists the six read sites at K@0xa800000020025090 and
  following). The surrounding code orders a PIO read behind earlier PIO writes and the data it touches. Software
  expectation: a read from the same processor that flushes its own earlier posted accesses. Nothing shows that it
  orders anything between processors. Unknown for the second processor; every use seen discards the value, so a model may return any value.
- **TRIGGER** is written by the PROM's boot exception handlers with two doublewords, first CP0 Cause (or CacheErr
  for a cache error), then EPC (or ErrorEPC): the routine at PROM@0xbfc00d40 loads them with `mfc0 c0_cause`,
  `dmfc0 c0_epc` (PROM@0xbfc00d5c, PROM@0xbfc00d60; PROM@0xbfc00d6c, PROM@0xbfc00d70 for cache errors) and stores them to
  `0xaff40000` at PROM@0xbfc00da0 and PROM@0xbfc00da8. The source's matching handler does the same (SRC). This settles
  the open item on the HEART page (the IRIX diagnostics also show the source select field and that SYNC reads 0,
  see [the HEART page](../../devices/heart/README.md#sync-and-trigger)): the values are exception state, not a processor command. MODE bits 50:48 select the
  trigger source (power-up default "HEART exception", value 1 "register bit" among others; SRC header names), so the
  register is a test-instrumentation output, not an inter-processor primitive. Unknown: what a write does inside HEART.
  The test of bit 6 of the word at `0xbf000104` before that routine runs is not explained.

## G10. Per-processor windows and the processor number on the wire

- No per-processor alias of the PIU registers is used by any held software: every processor reaches the same block at
  physical `0x0ff00000` and reads PRID (`0x50000`) to learn its own number (PROM@0xbfc00878, `getcpuid` at
  K@0xa800000020011334, OBSD, LNX). Established that software does not need one; whether hardware offers one is unknown.
- HEART records which processor made a failing access: BERR_MISC bits 22:21, PIU_ERR bits 21:20, the failed-PIO latch
  bits 23:22, the PIO read-timeout latch bits 19:18, and a processor field in MEM_ERR (HEART page; established for the
  first four from `dobuserr_common`). So HEART tracks the issuing processor internally.
- Whether a Crosstalk request on the wire carries it is not shown. The widget error command-word latch has a source
  widget field (bits 27:24, HEART page), which would be HEART's own widget number for every processor. Unknown; a model
  only needs the internal tracking.

## G11. The dual processor module

**What published documents give.**

- The CPU is a daughtercard of the motherboard; a single-processor Octane can be upgraded to dual at any time (OTR
  p.7-4 and the preceding page's upgrade text on printed page 7-2).
- The owner's guide shows two different CPU boards: a "single processor" fixed with four captive screws, placed on the
  side of the system module nearest the connector panel, and a "dual processor" with six captive screws that is a
  larger board with its own connectors (OG pp.48 to 53, figures 2-11 to 2-16). One board holds both processors of a dual
  machine. The troubleshooting chart lists "Dual processor - secondary CPU failure" as a separate cause that replaces
  the dual processor (OG chapter 8, diagnostic chart 1).
- Standard configurations at launch (OTR Table 7.1, printed p. 7-2; the text on p. 7-1 says there are eight): single-processor `/SI` at 175 MHz with 64 MB (`WT5-1P175SI2`), `/SI` at 195 MHz with 64 MB (`WT5-1P195SI2`) and with 128 MB (`WT5-1P195SI4`), `/SSI` at 195 MHz with 128 MB (`WT5-1P195SSI4`), `/MXI` at 195 MHz with 128 MB (`WT5-1P195MXI4`); and three dual-processor models, `/SI` at 175 MHz with 64 MB (`WT5-2P175SI2`), `/SSI` at 195 MHz with 128 MB (`WT5-2P195SSI4`) and `/MXI` at 195 MHz with 128 MB (`WT5-2P195MXI4`). **established**. The R12000 and R12000A modules were a later upgrade for Octane; the upgrade booklet does not say whether dual modules existed with R12000 (007-3725-002, page 1).
- These are sales configurations, not a rule: a 175 MHz module with 128 MB is also seen. An identified OpenBSD 4.3-beta Octane console capture (Miod Vallat, retained in the Library) records 128 MiB, one R10000 reported at 174 MHz, and a `PM20175MHZ` module; 174 MHz is consistent with a nominal 175 MHz part. **observed** (that machine). Memory size alone therefore does not fix the processor speed. OpenBSD's `ip30_machdep.c` takes the CPU frequency from the ARCS `cpufreq` value and substitutes 175 MHz when it is below 100. **software expectation**.
- A published Octane inventory (Nekonomicon forum 14, thread 16728361, 2014-02-08) reports one 250 MHz R10000 revision 3.4 on a `PM10250MHZ` module, part `030-1284-002` revision A, on IP30 board `030-0887-005` revision A, with HEART revision D (numeric 4), Crossbow 1.2, 1024 MB of memory and a 1 MiB secondary cache, two QL1040B revision 2 controllers and IOC3 at PCI slot 2. **observed** (that machine; masked serial numbers). The inventory reports fitted parts, not raw chip registers or occupied DIMM sockets. The R10000 manual (v2.0, printed p. 255) defines implementation `0x09` in PRId bits 15:8 with a four-bit major and four-bit minor revision, so revision 3.4 gives PRId `0x934` (**inferred**: no raw PRId capture was supplied). Four 256 MiB banks, each a matched DIMM pair, is a guide-consistent way to reach 1 GiB, not the observed socket layout, and DIMM compatibility with board `030-0887-005` is unverified.

**One-wire record: one per module.**

- The kernel reads one record, labelled in its own comment as the "PMx0" NIC, at HEART MLAN (`0xb8 + 4` from the
  PIU base) and attaches it to the node vertex, not to a CPU vertex; the per-CPU vertices are added after, without a
  record (K@0xa800000020013854 to K@0xa80000002001385c: `lui 0xaff0; ori 0xbc` as the argument; SRC context).
- The PROM's `system` command lists NIC records for HEART, the base-I/O board, the Bridge and other widgets; it
  prints no per-CPU record; it prints HEART's record under "heart(rev X)" (SRC). The PROM's dump splits the record text at `Part:` and `NIC:` markers; the kernel parses `Part:`,
  `Revision:` and `Group:` fields out of the Bridge's record (SRC). No capture of that text
  from a dual machine is held, so the Name and Part fields are unknown; a PROM `system` listing or a one-wire dump of a dual module would settle them (the part
numbers in the hinv table below are the best available stand-in; the record is read through HEART's MicroLAN at `0xb8`). The printed board names are below.
- The processor-module NIC is therefore the record on the one-wire bus behind HEART's MicroLAN register (the PROM's
  and kernel's `0xb8` reads; the OpenBSD driver's command timings are in the HEART page). Whether HEART's bus is
  shared with the HEART package's own record, which holds the part number of the HEART board: unknown. The record
  could be the module's or the motherboard's. Established only that one record is read there.

**Printed hinv board names (observed).** On a dual machine the board line under `Location: /hw/node` reads
`PM20`, or `PM20` followed by a clock suffix. Captures print these module names with these part numbers
and revisions, each followed by `2 N MHZ IP30 Processors`:

- `PM20` 030-0890-003 rev G and rev D, with `2 195 MHZ`.
- `PM20` 030-1356-001 rev J, with `2 300 MHZ`.
- `PM20250MHZ` 030-1427-001 rev A, with `2 250 MHZ`; and `PM20250MHZ` 030-1286-002 rev C, with `2 350 MHZ`.
- `PM20300MHZ` 030-1356-001 rev J, with `2 300 MHZ`.
- `PM20360MHZ` 030-1591-001 rev B, with `2 360 MHZ`.
- `PM20400MHZ` 030-1476-001 rev D, with `2 400 MHZ`.
- `PM20600MHZ` 030-1778-001 rev C, with `2 600 MHZ` and R14000. The harvest labels this capture Octane2.

The suffix does not always match the printed CPU clock: `PM20250MHZ` 030-1286-002 sits with `2 350 MHZ`.
A single-processor module prints as `PM10400MHZ` 030-1605-002 rev A with `1 400 MHZ IP30 Processor`.

Sources: the owner's hinv harvest (gold-new set), captures light-robin
(https://just.graphica.com.au/tips/what-is-inside-that-box-sgi-hinv/#octane2-with-dual-600-mhz-cpu-and-v12),
amazed-fish (https://nekonomicon.irixnet.org/forum/14/16972/1.html), choice-filly
(https://nekonomicon.irixnet.org/forum/14/16719393/1.html), usable-goat
(https://nekonomicon.irixnet.org/forum/14/12262/1.html), tight-pig (https://forums.irixnet.org/thread-117.html),
expert-lion (https://nekonomicon.irixnet.org/forum/14/16723033/1.html), saved-duck
(https://nekonomicon.irixnet.org/forum/14/16726610/1.html), crack-falcon
(https://nekonomicon.irixnet.org/forum/14/16723603/1.html). Single-processor record: bright-skunk
(https://forums.irixnet.org/thread-3227.html).

**Processor 0 socket.** Not held. The "single processor" board sits nearest the connector panel (OG p.51). Which of the two
parts on the dual board answers PRID 0 is decided by wiring HEART sees through its per-processor request and grant
signals (OTR p.2-17); no document or capture says which physical position that is. Unknown.

**Clock, cache and PRId pairings that shipped.**

- PRId values: R10000 revision `0x09xx`, R12000 `0x0Exx`, R14000 `0x0Fxx`. The kernel compares the implementation byte of
  the PRId with 14 and 15 in `mlreset` (K@0xa80000002001249c and K@0xa8000000200124b4) and refuses a revision below 2.6
  of the R10000 (`slti 2342`, `< 0x0926`, at K@0xa800000020012b24, on the word at offset 1540 of the per-CPU record;
  that this word is the PRId is inferred, since what writes it is not traced).
- The PROM's `system` command prints the divisors from CPU 0's Config word only ("Cache speed divisor", "SysAD speed
  divisor", "n outstanding reads") plus each processor's revision; no document held says which pairs shipped beyond the hinv pairs listed above (the module name's suffix against the printed CPU
  clock), and no capture of those lines from a dual machine is held; a PROM `system` listing from each module in that list would give
  the cache and SysAD divisors, and a `hinv` plus CPU PRId read the cache size pairing. IRIX assumes the processors run at the same speed ("all cpu run
  at the same speed": the second processor's frequency, delay and `decinsperloop` values are copied from the
  master's, SRC `cboot`).
- Reset mode words: where they come from is unknown (see [reset-byte-order.md](reset-byte-order.md) section 1: HEART
  is the external agent, the module-specific fields are not set by any software). For a dual module the two parts must
  also receive them; no source says whether both get the same word. Unknown; a module's own storage and a HEART strap
  are both possible.

**Board and HEART revision needs.** Not stated. The kernel panics if a processor's revision is below R10000 2.6, and
the source's coherency warnings apply to HEART revisions A to C only (SRC). Whether an early HEART or motherboard revision
refuses a dual module is not shown. Unknown.

## G12. Coherence between the processors

Software expectation only; no document held states the protocol.

- The kernel's default cache attribute for cached user and kernel pages on IP30 is "coherent exclusive on write"
  (`racer_cachebits = PG_COHRNT_EXLWR`, SRC) and, when exactly one processor is present, it switches to plain coherent
  exclusive (`PG_COHRNT_EXCL`) to avoid needless interventions when only one processor is present (SRC; the kernel's mode
  check is the `numcpus == 1` test in `allowboot`). So the hardware does intervene between caches on a dual machine,
  and the second processor's presence is what makes shared pages require it.
- Linux sets the R10000 Config coherency field to 5 (cacheable coherent exclusive on write) "on IP30 SMP, especially for
  R14000 CPUs, otherwise instruction bus errors will occur upon reaching userland" (LNX ip30-smp.c, `ip30_smp_setup`).
- Nothing in the shipped PROM sets `HM_IO_COH_EN` (bit 14); no held program writes it. IRIX's source states that an R10000 system
  has coherent I/O, so it expects I/O coherence to be on without any write. Reset value: inferred 1; not read.
- The kernel sets HEART's memory-request-arbitration bit 20 (`HEART_MEMARB_IODIS`) around the correctable-memory-error
  scrub with a comment that it is to stop other processors' non-cached stores in the line; the surrounding comment is
  marked "XXXMP" in the source.
- CCA 3 shared data behaviour, and any difference between CCA 5 intervention and CCA 4: unknown from held evidence. The Origami repository's own CCA 5 datasheet is a model description and is not evidence here.

## G13. Reset scope of MODE bits 22 and 23

- Bit 22 (`HM_SW_RST`): the PROM's hard-reset routine ORs it in, then reads the register back to flush it
  (SRC `cpu_hardreset`; chips HEART page, binary PROM@0xbfc30b6c, and a copy at PROM@0xbfc0b35c). The source gives the reason as stopping register bits that survive a reset
  from carrying over. A slave processor that times out waiting
  for its master sets it to restart the machine, and then spins (SRC; the self-looping store of bit 22 at PROM@0xbfc30b6c to PROM@0xbfc30b84). So one
  processor's write resets the machine as a whole, master included. Established that it is the whole-system soft reset
  for software purposes; the exact set of units HEART resets is unknown.
- Bit 23 (`HM_COLD_RST`): the public Linux restart and the 4.17 PROM's Odyssey bring-up set it ([reset-byte-order.md](reset-byte-order.md) section 2). Whether it resets both processors alike is unknown.
- Resetting one CPU on its own: no held software does it and no bit in MODE selects a processor for a reset. The
  disable bits are the only per-processor MODE control. Unknown.

## G15. MODE bits 59:57 (maximum processor requests)

Unknown. IRIX's header names three adjacent three-bit fields: bits 59:57 `HM_MAX_PSR`, 56:54 `HM_MAX_IOSR` and 53:51
`HM_MAX_PEND_IOSR`, and a four-bit field 35:32 `HM_MAX_PROC_HYST`; Linux copies the names. No held program writes
them: the PROM's three read-modify-writes of MODE touch bits 4, 11, 17, 21, 22 and 60 to 63 only (PROM@0xbfc009e0 to
PROM@0xbfc00a04, PROM@0xbfc00a4c to PROM@0xbfc00a64 and the sites listed in G2 and G13), so the value in force is
whatever reset gives. The names suggest limits on outstanding processor and I/O requests, "PSR" probably "processor
system request"; that expansion is a guess. Do not confuse them with the R10000's own `PrcReqMax` mode field (mode word
bits 8:7, R10000 manual table 8-1; the PROM's `system` output prints it as "outstanding reads"), which is set by the module. What the
fields do with two processors, and their reset values, are unknown. Settled by: a HEART specification, or a read of MODE
right after reset on a dual Octane. Neither is held.
