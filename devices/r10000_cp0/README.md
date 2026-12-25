# R10000 family CP0 and cache-instruction behaviour: Count, Compare, Status.EXL, partial loads, uncached access and odd CACHE offsets

Register constants are in [registers.toml](registers.toml) and [registers.md](registers.md). The TLB registers and FrameMask are on [the TLB page](../r10000_tlb/README.md). Identity is on [the identity page](../r10000_identity/README.md) and Config on [the Config page](../r10000_config/README.md).

Also searched as: coprocessor 0, CP0 registers, Cause register, Status register, interrupt pins IP2 to IP7, real-time timer, Cold Reset exception, Soft Reset, NMI, partial word load, R10000, R12000, R14000, R16000, Count, Compare, Cause.IP7, timer interrupt, Status.EXL, ERET, LWR, LWL, uncached store, CACHE instruction, index operation, way bit, `cache 0x17`.

## Sources and grades

- MIPS, *R10000 Microprocessor User's Manual*, version 2.0 ("the R10000 manual"), section and printed page cited. Established for the R10000.
- NEC, *VR10000 Series User's Manual*, fourth edition, U10278EJ4V0UM00 ("NEC UM4"), and NEC, *VR5000, VR10000 Instruction User's Manual*, U12754EJ1V0UMJ1 ("the NEC instruction manual"). Appendices B and C of the first list no change to the registers below on the R12000 or R12000A, so the R10000 text is inferred to apply (absence from a differences list).
- IRIX 6.5.7 source, for what its timer code, trap code and cache routines do. Established for the code; names used are the source's. IRIX's behaviour is established about hardware, not a measurement of it.
- Linux `arch/mips/kernel/mips-r2-to-r6-emul.c` (established).

No R14000 or R16000 manual is held, so each item below is inferred for those two parts.

## Count, Compare and Cause.IP7

- Count increments every other pipeline clock on the R10000. The manual's text says so (section 14.8, p. 244), while its figure caption says "every processor cycle". The conflict is in the manual itself. Established for the text, with the conflict noted; which statement matches silicon is unknown, and a Count-against-cycle measurement on a part (Count delta over a known number of PClk cycles) would settle it.
- Cause.IP7 is set when Count equals Compare, and its timer source is cleared whenever Compare is written. Established (section 14.8). A Compare write clears only the timer source: IP7 stays set while a performance-counter overflow is still pending (NEC UM4 p. 325). The manual specifies equality only. It gives no "greater than" or half-space test, so a Compare written already behind Count simply waits for Count to wrap round and match, 2^32 counts later. Rating: **inferred** from the equality wording; no manual text says what happens at a past value. **Unknown** whether the match is sampled once per Count increment (so a write that sets Compare equal to the new Count is seen at once or at the next increment). A scope or a Count/Compare write test on silicon would settle both. Until then a model has to pick: comparing continuously, so that a write leaving Compare equal to Count raises IP7 at once, is the simpler reading and no held IRIX code depends on the other one (inferred: it differs from a per-increment sample only for a write that makes Compare equal to the current Count, which a per-increment sample would not see until the next increment or the next wrap).
- There is no timer-interrupt enable bit in boot mode (the R4400 has one). The only way to disable the timer interrupt is to clear Status.IM[7], and the timer interrupt shares IM[7] with the performance-counter overflow interrupt, so masking one masks the other. Established (section 14.8, printed p. 244, which states exactly this).
- Does this match the Origin Hub's real-time comparator? No split is documented for either. The CP0 comparison is a 32-bit equality (established, section 14.8). The Hub comparator is a separate 64-bit compare against the Hub's own counter, and IRIX's code avoids writing a compare at or behind the counter, which the Hub page reads as a compare that fires only when the counter reaches the value, not a half-space test (inferred; whether it is equality or greater-or-equal is unknown). Details and the settling test are in [the Hub real-time counter page](../hub/real-time-counter.md#what-happens-when-the-compare-is-at-or-behind-the-counter).
- What IRIX does with a Compare that might be behind: its re-arm routine disables interrupts, reads Count and Compare, and if the time already elapsed exceeds the interval, or the next target would be under 1000 ticks ahead, it uses 1000 ticks ahead; it also sets Count back to zero and writes Compare. Early interrupts are acknowledged by writing Compare. Established, from the source. So a guest never relies on writing a past Compare.

## Status.EXL and interrupt entry

- On any exception the processor sets Status.EXL to 1. While EXL (or ERL) is set the interrupt enable bit IE is ignored: interrupts are masked. ERET clears EXL, or ERL when it is set, and returns through EPC (or ErrorEPC under ERL). Established for the R10000 (section 17.1 and the Status register description).
- While ERL is set, the 2 GiB of xkuseg that user addressing selects becomes uncached and unmapped, and user-space addresses above 2 GiB then raise Address Error (NEC UM4 chapter 13, user address-space figure and its note, p. 292). Established.
- So at the first instruction of a general exception vector, EXL is set, not clear. Established.
- Cause.IP7 is the Count/Compare match; IP2 to IP6 are the external interrupt pins as wired, IP0 and IP1 software. Whether a pending IP7 is taken is decided by Status.IM[7] and IE and EXL together. Established.
- The interrupt handling a particular IRIX build does with the Hub's re-posted interrupt level, and what a particular model run does between an LL and its SC, are questions about the model or one run, not about the CPU contract; this page does not answer them.

## LL/SC and interrupts

- LL, LLD, SC and SCD do not imply a SYNC on the R10000. Any of these between the load-linked and the store-conditional makes the store-conditional fail: an exception (an interrupt is one), ERET, a load, a store, SYNC, a CACHE operation, a prefetch, or an external intervention or invalidation of the block holding the linked address. Instruction-cache misses do not. Established (R10000 manual, instruction-latency notes in chapter 3 and the ERET description, section 14.30).
- So an enabled interrupt can be taken between an LL and its SC; the handler's ERET and the exception itself guarantee the SC then fails and the guest retries. A model that delivers an interrupt in that window and fails the SC is correct. Whether a given interrupt does land there in a given run depends on the run.

## Partial-word load LWR in 64-bit mode

- For a 64-bit LWR (or LWL) that does not fill the register, the MIPS IV architecture lets an implementation either preserve or sign-extend bits 63:32. The NEC instruction manual says so (Table 1-36). Linux's R2-to-R6 emulation preserves them. IRIX's trap code only lists the instruction as a load and does not specify the result.
- Offset 3 in big-endian mode loads all four bytes, so that case is architecturally fixed (sign-extend from the loaded bit 31); only offsets 0 to 2 are the partial cases the implementation may treat either way. Neither the R10000 manual nor the NEC manual defines LWR itself: the R10000 manual defers to the MIPS IV book (PDF p. 32) and the NEC manual to its instruction manual, which states the two-choice rule without saying which the VR10000 takes (NEC instruction manual, printed pp. 125-126). So no retained manual selects a result for any part. Established for the rule; unknown for the part.
- LWL always loads the byte holding bit 31, so the architecture fixes it as sign-extending the merged word; only a partial LWR leaves the upper half to the implementation (inferred from the architecture text, MIPS IV Instruction Set rev 3.2, 007-2597-001, pp. A-101 to A-106, and R10000 manual v2.0 pp. 4 and 240).
- The R14000 choice is already recorded as unknown on [the R14000 page](../r14000/README.md). No source held for this page states the R10000 result.
- Per part: R10000, R12000, R12000A, R14000, R16000 all **unknown** as silicon behaviour. A register-contents test on each part (LWR into a register whose upper half is non-zero) would settle it. A model should preserve bits 63:32 of a partial LWR: it is the result SGI's diagnostic and Linux's emulation both expect, and no source expects sign extension (inferred, valid until a part is measured).
- Established for the R10000 on IP27: IRIX's online processor random-instruction diagnostic (version 1.7.1, IRIX 6.5.30m, IP27) checks executed registers and memory against its own reference simulation. In a memory-only run a model run (seed 222, 1024 instructions) that sign-filled bits 63:32 of a partial big-endian LWR differed from the diagnostic at byte offsets 0, 1 and 2 (26 differences in all, two registers and 24 memory words), while the diagnostic's simulation kept the previous upper half. So the diagnostic's reference expects preservation. Rating: established (the diagnostic is SGI's own check, but this is its simulation's expectation, not a silicon read). Linux's pre-Release-6 emulation also preserves. The single-category runs for integer, floating-point and branch operations passed, so only loads differ. The memory-only failure was identical on processors 0 and 2, and the diagnostic does not report which node homes the accessed pages.

## Uncached access and a dirty cached line

- The R10000 manual says loads and stores under the Uncached algorithm bypass the primary and secondary caches (p. 54), and that cached accesses do not probe the uncached buffer for conflicts (p. 56). It is silent on what happens when the same physical address is cached and dirty. Rating: **unknown** for the hardware result. That an uncached load sees memory and not the dirty line is a reading of the manual text (inferred). Settled by the store-then-uncached-load test under the last bullet of this section.
- The IP30 IDE diagnostic's Cached TLB subtest (IRIX 6.5.30 `ide.IP30`, SHA-256 `19d7a194...`, routine at `0xa800000020891f64`) stores `0x87654321` to physical `0x21000000` through a cached xkphys alias (algorithm 5), then `0x12345678` to the same word uncached, then loads it through a mapped algorithm 3 page and expects `0x87654321`: the uncached store neither updates nor invalidates the cached copy (stores at `0xa80000002089206c` and `0xa800000020892070`, load at `0xa800000020892078`). A second loop repeats the stores and expects a mapped uncached load to return `0x12345678`, not the older cached word. It uses one fixed physical page pair and replaces no frame number. These are software expectations (established, disassembly), not hardware evidence.
- Unknown: what the R10000 and the IP30 board return for a mixed cached and uncached access to a line held dirty in the primary data cache; would be settled by a test on an Octane with the manual's cache-tag reads before and after.

## CACHE instruction: bit 0 of the offset and address

- For the Index operations, the R10000 uses VA[0] (primary) or PA[0] (secondary) to pick the way, so bit 0 is not checked as an alignment bit and the operation raises no address error. For secondary Index operations the set is PA[cachesize-2 : blocksize]. Established (section 10.1, pp. 192-193 and the chapter 16 summary).
- Hit operations search both ways for a tag match instead of using a way bit. Established (section 10.1).
- The manual contradicts itself on alignment for CACHE (R10000 manual p. 189): bit 1 of an Index operation can raise Address Error; "all remaining" CACHE operations must have the low two bits zero or raise it; and the next sentence says a CACHE operation is never checked for alignment, only for privilege. So whether a Hit form with an odd address traps is **unknown** on hardware. That IRIX issues one (below) makes no trap the likelier reading (inferred).
- What IRIX means by bit 0 of the Hit Writeback-Invalidate: nothing is stated. In the one routine that issues the Hit form with offset 1, the Hub workaround flush, the source pairs two operations per line: a Hit Writeback-Invalidate at offset 0 and another at offset 1 on the same address, and a comment on the indexed fallback labels its second operation way 1. The Hit pair's comments say nothing about the offset. The Hit operation searches both ways for a tag match, so by the manual the odd offset selects nothing and the second operation repeats the first on the same line; the code reads as the indexed pair copied into the Hit loop. Established for the code; that bit 0 selects no way in a Hit operation is established by the manual text (section 10.1); whether the hardware also skips the alignment check is **unknown** (the manual conflict above).
- Is the odd offset used widely: for Index operations yes (offsets 0 and 1 select way 0 and way 1 in many kernel cache routines, across the Index Invalidate, Index Writeback-Invalidate, Index Load Tag, Index Store Tag, Index Load Data and Index Store Data operations, whose operation codes, with the cache-select bits clear, are 0x0, 0x0, 0x4, 0x8, 0x18 and 0x1c); for the Hit form only in that one routine. Established, from the IRIX 6.5.5 and 6.5.7 source.
- A run that halts with an address error on `cache 0x17,1(reg)` therefore hits the one routine that issues a Hit Writeback-Invalidate with offset 1. The kernel issues it, so a model that traps it on the address check breaks that routine. Whether the hardware traps it is unknown (see the odd-address item under Unknown).

## Unknown, and what would settle it

- Whether Count ticks every other PClk (the R10000 text) or every PClk (its figure caption): read Count twice around a loop of known PClk length on a part. A model using every other cycle follows the text.
- Compare behind Count and the sampling of the match: a Count/Compare write test on a part.
- LWR result per part: the LWR register test above.
- Provenance and scope of the random-instruction diagnostic's reference simulation, that is, which parts it was validated against. Unknown; it would be settled by the diagnostic's release notes naming those parts, or a log of it passing on named hardware.
- Hit CACHE with an odd address: a CACHE test on a part.
- Dirty cached line plus uncached access: a store-then-uncached-load test on a part.

## Registers and fields on this page

| CP0 register | Number | Where described |
| --- | ---: | --- |
| Index, Random, EntryLo0, EntryLo1, Context, PageMask, Wired, EntryHi, FrameMask | 0 to 6, 10, 21 | [TLB page](../r10000_tlb/README.md) |
| BadVAddr | 8 | preserved across Soft Reset, NMI and Cache Error exceptions; otherwise undefined (R10000 manual p. 244) |
| Count, Compare | 9, 11 | [Count, Compare and Cause.IP7](#count-compare-and-causeip7) |
| Status | 12 | [Status.EXL](#statusexl-and-interrupt-entry) |
| Cause | 13 | below |
| Config | 16 | [Config page](../r10000_config/README.md) |
| PRId | 15 | [identity page](../r10000_identity/README.md) |
| Diagnostic | 22 | [Diagnostic page](../r10000_diagnostic/README.md) |
| TagLo, TagHi, ECC, CacheErr | 28, 29, 26, 27 | [cache page](../r10000_cache/README.md), [secondary-cache error page](../r10000_secondary_cache_ecc/README.md) |

- **Cause.** BD is bit 31; CE bits 29:28; IP7 to IP0 are bits 15:8; ExcCode bits 6:2. Only IP1:0 are writable, as software interrupts; the rest are read-only. IP is unchanged by NMI, Soft Reset and Cache Error exceptions. ExcCode 0 is Int, 15 is FPE, 23 is WATCH. Established (R10000 manual pp. 252-253, Figure 14-13 and Table 14-13). The constant for IP7 is in [registers.md](registers.md).
- **Status.** KSU (3 is undefined, implemented as user), ERL set by Reset, Soft Reset, NMI and Cache Error, EXL set by every other exception, IE enables interrupts. The Diagnostic Status field includes TS (a TLB write introduced a duplicate-matching entry, which the hardware invalidates before the write) and NMI (distinguishes NMI from Soft Reset, both of which set SR). Established (pp. 249-251).
- **Coprocessors.** CP0 is always usable in kernel mode. If CU1 is clear every floating-point instruction raises Coprocessor Unusable. Coprocessor 2 exists only as an always-faulting definition. Established (p. 251).

## Reset values and bring-up

- **Cold reset exception.** The vector is `0xBFC00000` in 32-bit mode and `0xFFFFFFFFBFC00000` in 64-bit mode, in unmapped uncached space, so the caches and TLB need no setup. Every register is undefined except: Status SR and TS cleared and ERL and BEV set; Config loaded from the mode bits; Random at its upper bound; Wired 0; CacheErr.EW cleared; ErrorEPC holds the PC; FrameMask 0; branch-prediction bits 0; performance-counter Event field 0; pending cache errors, delayed watch exceptions and external interrupts cleared. Established (R10000 manual p. 336).
- **So Count and Compare have no defined reset value**: neither is in that list (inferred from the absence), and a physical read at reset, before any firmware write, would be the only way to see one.
- **Soft Reset and NMI.** Status.ERL follows one rule on every entry: a Cold Reset, a Soft Reset, an NMI and a Cache Error all set it, and Cold Reset, Soft Reset and NMI also set BEV (pp. 336-339). Both Soft Reset and NMI set Status.SR (Cold Reset clears it), clear TS, write ErrorEPC with the PC, and leave Cause.IP and BadVAddr unchanged; Soft Reset keeps the general, CP0 and CP1 registers and both caches, and normal operation resumes only after a cold reset. Established (pp. 163, 244, 252 and 249).
- **After cold reset all general and floating-point registers must be written before being read.** Established (p. 160).
- **Established.** The IP27 PROM 6.156 (unpacked `ip27prom` segment, SHA-256 `c2c69bf3...`) clears Compare in its first stage (`dmtc0 zero` to register 11 at `0x1fc01ecc`, in the block that zeroes the CP0 and general registers) and does not write Count there. The segment's only Count write is an entry of a write-a-CP0-register-by-number routine at `0x1fc04244`; its two direct calls pass 12 (Status, at `0x1fc1614c`) and a number chosen at run time (at `0x1fc31d1c`). IRIX 6.5.30 on IP30 sets up the clock in its clock-start routine (`0xa800000020014a2c`), which calls the counter-initialisation routine at `+0x15c`: Count is written zero and Compare a value worked out from the clock rate and tick rate, not a constant. The IP30 PROM has Count and Compare setter routines (`0x17b2c` and `0x17b38` in the image, copies at `0x5400c` and `0x54018`) but no direct call to them was found, so its initial Count and Compare are unknown; a trace of the first Count and Compare writes in a PROM run, or a Count read at the first instruction of a PROM on a part, would settle them.

## Interrupt pins by board

Cause.IP7 is always the Count and Compare match (shared with the performance-counter overflow interrupt through IM[7]). IP6 to IP2 are the five external interrupt inputs, and what drives them is the board's:

| Board | Pin assignment | Rating |
| --- | --- | --- |
| Origin 200 and 2000 (Hub) | IP2 pending register 0 AND mask, IP3 pending register 1 and cross-call, IP4 real-time compare, IP5 profiling compare, IP6 Hub error ([Hub interrupt delivery](../hub/interrupt-delivery.md)) | established (IRIX interrupt header and pending-line masks) |
| Octane (HEART) | HEART priority level 0 drives IP2 up to level 4 on IP6 ([HEART](../heart/README.md)) | established (the IRIX header; the Linux header and the kernel's probe routines agree) |
| O2 (CRIME) | CRIME interrupt bits 31, 27:22 and 5:3 drive IP2; bits 19:8 and 2:0 drive IP3; bit 28 drives IP4; bits 29 and 6 drive IP5; bits 30, 21, 20 and 7 drive IP6 (CRIME 1.5 Specification, Table 5-5, printed pages 5-18 to 5-20; [CRIME](../crime/README.md)) | established (the specification) |
| Indigo2 R10000 (IP28) | IP2 INT2 local 0, IP3 INT2 local 1, IP4 8254 counter 0 (scheduler clock), IP5 8254 counter 1 (fast clock), IP6 bus error, IP7 Count and Compare shared with the performance counters; the same assignment as the R4000 Indigo, whose INT2 sources are on [the Indigo interrupt page](../../platforms/ip20/interrupts.md#cpu-interrupt-levels-established) | established (IRIX 6.5.7 IP28 interrupt table) |

## Exceptions and errors the CPU raises

A CACHE operation never takes TLB Modified or Watch; it can take TLB Refill and TLB Invalid, Index forms included, and a privilege Address Error (R10000 manual p. 189, established). The alignment rule is under [CACHE bit 0](#cache-instruction-bit-0-of-the-offset-and-address), and the exceptions of the TLB itself on [the TLB page](../r10000_tlb/README.md). A floating-point trap is ExcCode 15 with FCSR Cause E for an unimplemented operation ([FPU page](../r10000_fpu/README.md)). Secondary-cache errors set CacheErr and take the Cache Error exception ([secondary-cache error page](../r10000_secondary_cache_ecc/README.md#cp0-cacheerr-for-a-secondary-error)). Exception codes: established (R10000 manual p. 253).

## What IRIX does with Compare on the Octane (software expectations)

IRIX 6.5.30 for IP30 writes Compare in four routines, all with interrupts masked. The first routine has two paths, so the table has five rows. The kernel (SHA-256 `7aa0748337fff564070cb2ec483023658ecef61b6cd74a710b67e7e348b1a0f6`) was scanned for every CP0 register 11 access: the four writes are in the scheduler-clock reset routine (`0xa800000020011980`, write at `+0x3c`), the trim routine (`0xa800000020011a00`, `+0x54`), the counter-initialisation routine (`0xa800000020011a80`, `+0x10`) and the latency-reset routine (`0xa800000020011a9c`, `+0x14`), and the only read outside them is an accessor at `0xa800000020026a9c`. All four were disassembled for this table. Established.

| Routine | Sequence | Margin |
| --- | --- | --- |
| scheduler-clock reset, deadline passed | read Compare, read Count, write Count zero, up to eight register instructions, write Compare | target at least 1000 ticks after the Count write |
| scheduler-clock reset, deadline not passed | read Compare, read Count, write the Count back, then either return or write Compare to the larger of the interval and 1000 | an absolute target, not necessarily 1000 ticks past the Count written back |
| trim | read Count, read Compare, up to sixteen register instructions, write Compare | at least 1000 ticks after the value read |
| counter initialisation | write Count zero, then Compare, adjacent | the caller's value |
| latency reset | write Count one, then Compare zero, adjacent | a full wrap: a disarm |

At 180 MHz 1000 ticks is 5.6 microseconds; the instructions in between take a few cycles (inferred from instruction timing, not measured). The IRIX 6.5 base and 6.5.13f IP30 kernels bound-check the trim with Count minus Compare, where 6.5.30 uses Compare minus Count, so an oversized trim wraps and writes a target behind the Count it read; 6.5.30 writes Count plus 1000 instead. Established from disassembly of the 6.5.30, 6.5.13f and 6.5-base kernels: the 6.5.13f bound check is the same Count-minus-Compare subtract as the base kernel's. These are software expectations of the equality comparator: a target a few ticks behind a fresh Count read waits a full counter wrap on hardware, which is why the margins exist.

Trim addresses in the linked kernel images (established): in the 6.5.30 kernel the trim routine is at `0xa800000020011a00` and computes Compare minus Count at `0xa800000020011a20`. In the 6.5 base kernel (SHA-256 `f6d1a3c8...`) it is at `0xa800000020005800` and computes Count minus Compare at `0xa800000020005820`. In the 6.5.13f kernel (SHA-256 `bccb37f131ac40138876e553079f9c94ad952974b89109ebe4496f6cbcdf5370`, from a 7.7.2SE system disk) it is at `0xa800000020005780` and computes Count minus Compare at `0xa8000000200057a0`, instruction for instruction the base kernel's routine. A trim larger than the current Compare wraps, and the routine then writes a target behind the Count it read; 6.5.30 writes Count plus 1000 instead. The trim is measured from the last scheduler-clock reset, which subtracts how late the clock interrupt was (inferred: a few microseconds).

Linux bounds its clock events at `0x7fffffff` ticks ahead (`arch/mips/kernel/cevt-r4k.c`), and its `machine_hang()` (`arch/mips/kernel/reset.c`) writes Compare zero after its wait loop with no Count read of its own, so whether a guest reaches the window where that write raises IP7 is not shown. Established.

## Revision differences and errata

- R10000 versus R12000: the NEC differences appendices list no change to Count, Compare, Status.EXL, LL/SC behaviour or the CACHE bit-0 rule (inferred, from absence). R12000 and later changes to Config, Diagnostic and the FPU are on their own pages.
- R14000 and R16000: no manual held; everything on this page is inferred for them.
- Manual inconsistency: the Count text says it increments every other PClk cycle and its figure caption says every processor cycle (R10000 manual p. 244). The NEC fourth-edition manual repeats both statements unchanged (p. 218), so the NEC edition, which also covers the R12000, does not settle it; which is right is unknown, listed below.
- R12000: Status bit 24 is DSD, the delay-speculative-dirty control that kernel code can set (NEC UM4 p. 224); Config bit 24 is its boot-time, read-only twin ([Config page](../r10000_config/README.md)).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers and fields on this page](#registers-and-fields-on-this-page), [registers.md](registers.md) |
| reset values | [Reset values and bring-up](#reset-values-and-bring-up) |
| bring-up sequence | [Reset values and bring-up](#reset-values-and-bring-up) |
| interrupts | [Count, Compare and Cause.IP7](#count-compare-and-causeip7), [Interrupt pins by board](#interrupt-pins-by-board) |
| DMA and descriptor formats | Not applicable: coprocessor 0 registers are not a bus master and have no descriptors |
| byte order | [Partial-word load LWR in 64-bit mode](#partial-word-load-lwr-in-64-bit-mode) |
| error behaviour | [Exceptions and errors the CPU raises](#exceptions-and-errors-the-cpu-raises) |
| timing and ordering | [Count, Compare and Cause.IP7](#count-compare-and-causeip7), [LL/SC and interrupts](#llsc-and-interrupts) |
| revision differences | [Revision differences and errata](#revision-differences-and-errata) |
| software expectations | [What IRIX does with Compare on the Octane](#what-irix-does-with-compare-on-the-octane-software-expectations) |
| pixel formats and arithmetic | Not applicable: CP0 holds no pixel or floating-point data |
| algorithms | Not applicable: the only computation is the 32-bit Count to Compare equality test, described under Count and Compare |
| errata and driver workarounds | Unknown: whether Count ticks every other cycle (the R10000 text) or every cycle (its figure caption), which both manuals print, and the hardware result of a Compare written behind Count; would be settled by a Count-against-cycle measurement and a Compare write test on a part. See [Revision differences and errata](#revision-differences-and-errata) and [Unknown, and what would settle it](#unknown-and-what-would-settle-it) |
| board wiring | [Interrupt pins by board](#interrupt-pins-by-board) |

Checklist: complete

## Cold read

Last read at 2968f71f4f19 on 2026-12-24: 5 gaps fixed, 6 hardware-only, 6 model approximations listed below.

- Count ticks every other PClk (clock divider 2 on the R10000 model), following the manual text, not its figure caption; the tick rate is unknown on silicon.
- Compare is compared continuously, so a write that leaves Compare equal to Count raises IP7 at once; per-increment sampling is unknown.
- The adjacent-write recovery and the Count-sample window can raise IP7 at a Compare write where the page infers silicon waits for a wrap.
- Cold reset sets Count to 1 and Compare to 0; the hardware leaves both undefined.
- A Hit CACHE operation with an odd address takes no Address Error; the manual contradicts itself and silicon is unknown.
- A partial LWR preserves bits 63:32 on the R10000; the silicon result is unknown.
