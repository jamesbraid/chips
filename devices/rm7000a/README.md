# RM7000A: the PMC-Sierra processor on the O2+'s 350 MHz module

This page records what is known of the PMC-Sierra RM7000A as fitted to the O2+'s 350 MHz module: the identity words a real machine printed, the caches, the clock and strap codes, and how the data sheet, the public drivers and the listings disagree. It sits beside [devices/rm5271](../rm5271/README.md), whose module it shares a board with, and [the O2 CPU module page](../../platforms/ip32/cpu-modules.md), which compares the four O2 modules and settles the conflicts that cross parts (the SysClock reading and the Cause vector bit). Ratings are the six the platform page defines.

**Short answers.** The O2+ RM7000A module has 16 KB instruction and 16 KB data primary caches (not 32/32; that is the RM5200 module), a 256 KB on-chip secondary and a 1 MB external tertiary (established, PROM hinv). PRId reads `0x00002733` on an RM7000 O2 (implementation byte `0x27`, revision 3.3; established, Linux boot print) and FCR0 `0x00002720`. The implementation bytes `0x09` and `0x0e` are the R10000 and R12000, not the RM7000A; see [the PRId `0x09` against `0x0e` section](../../platforms/ip32/cpu-modules.md#prid-implementation-byte-0x09-against-0x0e).

Also searched as: RM7000A, RM7000, RM7K, RM7065, QED RM7000, PMC-Sierra RM7000A, O2+ 350 MHz module, `030-1733`, PRId implementation `0x27`, `0x00002733`, FCR0 `0x00002720`, Linux `PRID_IMP_RM7000`, `cpu model : RM7000 V3.3`, 16 KB L1, 256 KB on-chip secondary, 1 MB tertiary, Info register, IntControl, CFC0, CTC0.

No raw Config word from a running RM7000A O2 is held.

## Sources

- PMC-Sierra, *RM7000A Microprocessor with On-chip Secondary Cache Data Sheet*, PMC-2002227 issue 5 (August 2002), 61 pages. Cited "A5" by page. The cover says "Preliminary" and the page headers say "Released". It lists 300, 350 and 400 MHz parts. It has no PRId, Config or FCR0 table and sends the reader to the RM7000 family manual, cited "UM" (below).
- PMC-Sierra, *RM7000 Microprocessor*, PMC-2002175 issue 1 (January 2001), 200 to 300 MHz parts. Cited "R1".
- QED, *RM7000 Family User Manual*, revision 2.0 (1999), RM7000-UM0012009909, 337 pages. Cited "UM" by printed page. It is not in the Library (title and number searched on 2026-12-17: no hit): the only copy is a private PDF held outside this repository, not yet ingested, so a reader cannot open the cited pages from here. Its Config, PRId, Cause, Count, reset and CACHE statements are therefore transcribed in [Family manual facts](#family-manual-facts) with their printed pages. The Config, PRId, Cause, Interrupt Control, CP0 register-map and boot-stream tables below were re-read against that copy and agree with the printed pages named. It documents revision 1.x and 2.x silicon and predates the RM7000A data sheet, so its application to the RM7000A part is inferred. [Family manual facts](#family-manual-facts) holds what it settles.
- SGI O2+ data sheet form 3104; 007-3998-003 (RM7000 upgrade instructions).
- Listings and boot prints named per row. Public drivers: Linux `db2ddb871435`, OpenBSD `2df91d80c104`, NetBSD `07004b2a9dac`.

## Identity

| Fact | Rating | Source |
|---|---|---|
| A 350 MHz RM7000 O2's PROM `hinv` prints `Processor: 350 Mhz RM7000, with FPU`, 16 Kbytes primary instruction and data caches, `Secondary cache size: 256 Kbytes`, `Ternary cache size: 1024 Kbytes` and 512 Mbytes of memory. The same machine's `/proc/cpuinfo` prints `cpu model : RM7000 V3.3  FPU V2.0`, `BogoMIPS : 350.20`, `tlb_entries : 48`, `extra interrupt vector : no` and `hardware watchpoint : no`. | established | linux-mips list, `4687DCE2.8070302@gentoo.org`, 2007-07-01 (quoted again in `468825BE.6090001@gmx.net`) |
| A Linux boot on an RM7000 O2 prints `CPU revision is: 00002733 (RM7000)` and `FPU revision is: 00002720`. The owner of the 350 MHz module above posted it in 2012, lists "SGI IP32/O2 RM7000 @ 350MHz" as his only RM7000 O2 in 2020, and the revisions printed in 2007 (3.3 and 2.0) are the ones the raw words give (0x33, 0x20). So PRId `0x00002733` and FCR0 `0x00002720` are the words of the 350 MHz module. | established for the words. That they come from the same module as the 2007 listing is inferred, from the owner and the matching revisions | linux-mips list `4FE6195F.7030505@gentoo.org` (2012-06-23); `7cbd08b1-2841-7ffc-eab8-410a77eae083@gentoo.org` (2020-03-01) |
| Implementation byte `0x27` is the RM7000 family: Linux `PRID_IMP_RM7000` (`arch/mips/include/asm/cpu.h:89`, `arch/mips/kernel/cpu-probe.c:1199-1213`), OpenBSD `MIPS_RM7000`, NetBSD `MIPS_RM7000` | established | the three trees |
| OpenBSD prints "RM7000" below revision major 2 and "RM7000A" from 2 (`sys/arch/mips64/mips64/cpu.c:178-183`); NetBSD's comment says rev 2.0 has 64 TLB entries and six extra interrupts. The data sheet calls the 350 MHz grade RM7000A and Issue 1 stops at 300 MHz. The module reads major 3, so it is an RM7000A by both. The family manual covers silicon 1.x and 2.x, so the revision-2 rules in [Family manual facts](#family-manual-facts) are the ones to carry to 3.3; whether major 3 changed any of them is unknown | established for the split; inferred that 3.3 on the module is the data sheet's RM7000A and follows the manual's revision-2 rules | OpenBSD, NetBSD; A5 p. 11; R1 p. 9 |
| FCR0 revision does not follow PRId revision. An RM7065 600 MHz embedded board prints `00002753` and `00002750`; the 600 MHz O2 conversion prints PRId revision 5.1 and FPU revision 5.0 in IRIX hinv (`CPU: QED RM7000 Processor Chip Revision: 5.1`, `FPU: QED RM7000 Floating Point Coprocessor Revision: 5.0`). | established for each | linux-mips list `CACoURw6oCNKHh7o9N_kE6uryfpu57sQqA-p2fq6hKnsikO5KgA@mail.gmail.com` (2012-06-11); the 600 MHz article |
| IRIX names `0x27` "QED RM7000" and does not rewrite it | established (the 600 MHz article's listing); the kernel rewrite is for `0x28` only (crime repository `software/kernel/r5000.md`) | the 600 MHz article; crime repository `software/kernel/r5000.md` |
| PRId bits 31:16 | unknown. Zero on every word printed | none |

## Config fields

The family manual states the Config layout (see [Family manual facts](#family-manual-facts)); the field positions in this table agree with it, so those positions are established for the RM7000 family and the software-expectation grades below concern which values a module holds.

| Fact | Rating | Source |
|---|---|---|
| IC bits 11:9 = 2 and DC bits 8:6 = 2 (16 KB each, four-way). The PROM hinv prints 16 Kbytes for each and drivers read the sizes from these fields: `0x1000 << field`. | inferred. Sizes are observed; the PROM's own routine for this CPU was not read and the IRIX kernel sizes the primaries from the same fields for `0x27` | PROM hinv above; OpenBSD `cache_r5k.c`, Linux `arch/mips/mm/c-r4k.c`; crime repository `software/kernel/r5000.md` |
| Tertiary present (TC bit 17 = 0). Bits 21:20 are SI, a system identifier the CPU ignores; OpenBSD reads them as a tertiary size, `512 KB << field`, so a field of 1 means 1 MB. OpenBSD says this is usually how an RM7000 that upgrades an RM52xx or R5000 reports its L3, "such as the SGI O2". Linux does not trust the field and probes the tag wrap instead. | established (the size reading of SI is OpenBSD's convention, not the manual's); the value 1 inferred from the printed 1024 Kbytes | OpenBSD `sys/arch/mips64/mips64/cache_r5k.c:357-375`; Linux `arch/mips/mm/sc-rm7k.c:187-230` |
| On-chip secondary: SC bit 31 = 0 (present), SE bit 3 enable; tertiary enable TE bit 12. The data sheet's mode bit 25 enables the on-chip secondary and mode bit 12 the tertiary. | established (drivers), established (mode bits) | OpenBSD `cache_r5k.c:93-100`; A5 p. 44 |
| JTLB 48 pairs: Linux counts 48 on the module (Linux tests Info bit 29 for every RM7000 PRId, with no revision check, `arch/mips/kernel/cpu-probe.c@db2ddb871435:1199-1213`), so the factory stream has mode bit 24 clear | established for the count; inferred for the stream bit | cpuinfo above; A5 p. 44 |
| EC, EP, K0 and every other field; any raw Config word | unknown. Settled by a Config print on an RM7000A O2 | none |

## Clock and strap codes

| Fact | Rating | Source |
|---|---|---|
| SysClock is 100 MHz from a crystal and a PLL chip on the module, the board is the same fabrication number (`034-1451-004` rev A) as the RM5271-300 board, and the pipeline clock is 350 MHz, times 3.5 | inferred. The 100 MHz is a third-party report (the article says the 350 MHz donor board was upgraded to a 400 MHz part by the same procedure); times 3.5 follows by division. Repository grade: unknown, a report alone | the 600 MHz article |
| Mode stream code for times 3.5: bits 7:5 = `101` with bit 20 = 1 (the half-integer set; A5's codes 3, 5 and 7 give 2.5, 3.5 and 4.5). 350 / 100 = 3.5. 350 / 66.67 = 5.25 is no multiplier, so the 66.67 MHz CRIME timer rate is not this module's SysClock. | inferred | A5 p. 44; CRIME 1.5 pp. 2-8, 5-12 |
| Count runs at 175.1 MHz: BogoMIPS 350.20 comes from Count measured against the CRIME timer at an assumed 66,666,500 Hz. A 100.06 MHz SysClock at times 3.5 gives 350.2 MHz. | established for the Count measurement; the multiplier is inferred and not settled by it, because 350.2 MHz is also 70 MHz times 5 | cpuinfo above; Linux `arch/mips/sgi-ip32/ip32-setup.c:66-73` |
| The module's L3 runs at 100 MHz on the board | unknown: one user's statement quoted in a reply, no capture | comp.sys.sgi.hardware `hq5Lc.4952$iK.795@newsread2.news.atl.earthlink.net` (2004-07-20) |
| The stream source is a Xilinx XC1765E-class serial PROM, the regulator sets the core voltage (2.5 V for the RM5271 board, changed by two resistors to run a 1.2 V RM7000C) | unknown: one owner's report, no capture; a photograph of the part would settle the PROM | the 600 MHz article |
| Nothing is printed of write-back pattern, driver strength, bits 17:16 or bit 26 | unknown | none |

## Caches and TLB

| Fact | Rating | Source |
|---|---|---|
| L1: 16 KB instruction and 16 KB data, four-way, 32-byte lines | established for the part, observed for the module as hinv sizes | A5 pp. 11, 14, 25, 26; PROM hinv |
| The 32 KB and 32 KB claim in the earlier design matrix has no source for the RM7000 family. It matches the RM5200/300 module, which Usenet and the 600 MHz article describe as 32K/32K with a 1 MB L2 against the RM7000's 16K/16K, 256K L2 and 1 MB L3. | established that 32/32 is not this part's size; A5 and R1 give 16/16 | comp.sys.sgi.hardware `hq5Lc.4952$iK.795@newsread2.news.atl.earthlink.net`; the 600 MHz article; A5; R1 pp. 21, 22 |
| Linux's own 2001 RM7000 port once fixed the primary cache sizes at 16 KiB, which agrees with the data sheets; drivers now read the sizes from Config IC and DC. This is a driver's fixed value, not a measurement | established | linux-mips list message `Pine.LNX.3.96.1011027164718.27541C-100000@wakko.deltatee.com`, 2001-10-27 |
| L2: 256 KB on chip, four-way, 32-byte line, write-back | established for the part; 256 Kbytes observed on the module | A5 pp. 28, 30; PROM hinv |
| L3: external, direct mapped, block write-through, 1 MB on the module (the data sheet allows 512 KB to 8 MB) | established (PROM hinv "Ternary"; the RM7000C 600 MHz hinv "1 Mbyte" is the same board slot) for the O2+ data sheet 3104 "1MB tertiary cache" | A5 pp. 29, 30 |
| Linux's 2009 O2 patch fixed the O2 L3 at 1 MB (`tcache_size (1024*1024)`) and a maintainer asked for a probe instead | established | linux-mips list `20090427102524.GA19143@linux-mips.org` |
| TLB 48 pairs by default and 64 by mode bit 24; the module runs 48 | established for the options; observed 48 on the module | A5 pp. 22-23, 44; cpuinfo above |

## Modules, options and software

| Fact | Rating | Source |
|---|---|---|
| SGI sold the O2+ with an "RM7000A 350 MHz, 256 KB L2, 1 MB tertiary cache" (form 3104, with 256 MB to 1 GB of SDRAM); form 3104a lists an RM5200 300 MHz in the same slot. The bukosek O2 table gives the RM7000 350 MHz family as `030-1733-00x`, and one 4dwm index row gives `030-1733-002` (see [the platform page](../../platforms/ip32/cpu-modules.md#part-numbers-and-factory-options-seen)). The stock list has no `030-1733` number. | established for the sheets' text; family inferred from two listings; `-002` unknown from one | O2+ data sheets 3104 and 3104a; bukosek O2 table (Bukošek, *SGI O2 - Hardware Collection*, "Processor options"; see the platform page); 4dwm index (the Library's disposition table for the missing 4dwm root, record 26) |
| The RM7000 upgrade needs IRIX 6.5.12 or later installed first. The shipped IP32 PROM tests for `0x27` from 4.14 on. | established (installation instructions); inferred for the PROM survey | 007-3998-003 p. 1; [prom-r5000.md](../../software/firmware/ip32/prom-r5000.md) |
| An owner reports 300 MHz RM7000 O2 modules ("hinv correctly outputs the CPU type (300MHz RM7000)", called pre-production in a reply) | unknown: user statements, no pasted print and no raw words; not a factory offering | comp.sys.sgi.marketplace `bssrdu$10pas$1@ID-22005.news.uni-berlin.de` (2003-12-30) |
| Bash and the Gentoo init scripts failed with illegal instruction, bus error and breakpoint traps on this module under Linux 2.6; a maintainer's explanation is the RM7000's fetch of several instructions and an exception for opcodes it dislikes even when not executed | established (the owners' reports) for the explanation | `4687DCE2.8070302@gentoo.org`; linux-mips list `20070704192208.GA7873@linux-mips.org` |
| Count at half the pipeline clock | inferred from software (Linux, NetBSD and IRIX calibration). The family manual says Count runs at the pipeline frequency, so the hardware rate is unknown; see [Count and Compare](#family-manual-facts) | as the RM5271 page |
| Errata for the RM7000A | unknown. Drivers cite errata 31 and 38 (Linux `arch/mips/mm/c-r4k.c:909-935`, OpenBSD `sys/arch/mips64/mips64/context.S:80-100`); the documents are not held | established that the drivers cite them; the errata themselves unknown |

### Driver expectations for CACHE codes, interrupt control and hazards

What public drivers assume on the RM7000, beyond the identity and Config words above. Software expectations: they show what a guest does, not what the part does.

| Fact | Rating | Source |
|---|---|---|
| CACHE op-field values Linux and OpenBSD use on this part: tertiary Page Invalidate `0x16`, tertiary Index Load Tag `0x06` and Index Store Tag `0x0a`, secondary Index Store Tag `0x0b` (to initialise the on-chip secondary), Index Writeback Invalidate (S) `0x03`, Hit Invalidate (S) `0x13`, Hit Writeback Invalidate (S) `0x17`, Hit Writeback (S) `0x1b`, Fill (I) `0x14`, Create Dirty Exclusive (D) `0x0d`. Each is the cache number in bits 1:0 and the operation in bits 4:2, so they agree with the family manual's operation table above (checked here). | established | Linux `arch/mips/include/asm/cacheops.h`, `mm/sc-rm7k.c`; OpenBSD `mips64/cache_r5k.c` |
| OpenBSD defines the Interrupt Control mask as IM bits 13:8, timer bit 12 and performance bit 13, and TE as `0x80`; Cause timer pending is bit 20 (IP12) and performance pending bit 21 (IP13). The TE define's comment says "Timer on INT11", which contradicts IP12 and the data sheet and is probably stale. Access is CFC0 and CTC0 register 20. | established; agrees with A5 on registers, TE, IP12 and IP13 | OpenBSD `sys/arch/mips64/include/mips_cpu.h` |
| Hazards the drivers carry: ten nops after some MTC0 on revision 1.x parts "due to a flaw", four nops around TLB instructions (twice the R5000 count), and a `sync` before WAIT with interrupts masked, citing RM7000 erratum 38 (bus signalling in standby). Linux runs a start-up instruction-cache tag clear citing erratum 31 ("the icache is screwed at startup") and also uses four nops before a TLB write. The errata documents are not held, so the instruction-cache contents after reset are unknown. | established | OpenBSD `mips64/include/asm.h`, `mips64/context.S`; Linux `mm/c-r4k.c`, `mm/tlbex.c` |
| Count rate: NetBSD flags the RM7000 with "1 Count equals 2 clock cycles"; Linux's O2 start-up reports twice the Count rate as the CPU clock. | established | NetBSD `mips/mips_machdep.c`; Linux `arch/mips/sgi-ip32/ip32-setup.c` |

## Cause register vector bit

A5 Table 11 (p. 41) puts IV at Cause bit 24 with IP[15:0] at 23:8. Linux's dedicated-vector bit is 23 (`arch/mips/include/asm/mipsregs.h:569`) and is enabled only for the RM52xx entry (`arch/mips/kernel/cpu-probe.c:1191-1198`), not for the RM7000. The data sheet's watch text says Cause[25:24] where Table 11 puts W2 at 26 and W1 at 25. Nothing on an O2 is shown to set either. No public driver tests the watch-pending flags either: Linux's `CAUSEF_WP` is bit 22, the MIPS32 watch-pending bit, not an RM7000 W1 or W2, and the OpenBSD, NetBSD and IRIX 6.5.7 sources were searched on 2026-12-17 and define none, so the public drivers cannot settle the position. The full reading is on [the platform page](../../platforms/ip32/cpu-modules.md#cause-vector-bit): bit 24 for this part by the data sheet, **established** for the table and **unknown** for use. The family manual's Cause table (UM p. 189) also puts IV at bit 24 with IP[15:0] at 23:8 and says IV is cleared on reset and moves the interrupt base to offset `0x200`; established for the family. It puts the watch bits at 27 and 26, not 26 and 25.

## Family manual facts

QED, *RM7000 Family User Manual*, revision 2.0 (1999), document RM7000-UM0012009909, 337 pages, cited "UM" by printed page. Not in the Library; see Sources. It documents the RM7000 at silicon revisions 1.x and 2.x (PRId revision byte `0x10` and `0x20`) and carries a revision-2 appendix. The module reads 3.3, so what holds for the RM7000A is the family manual's statement carried forward: A5 sends the reader to this manual for CP0 and CACHE detail (A5 pp. 30, 41, 51), which makes the applicability inferred. Each row is established as the manual's statement.

**PRId and Config** (UM pp. 115-117). PRId: implementation byte `0x27` in bits 15:8, revision in 7:0 as a major nibble then a minor nibble, bits 31:16 reserved and read zero. The manual warns that revision numbers do not always follow chip changes. Config:

| Bits | Field | Meaning in the manual |
|---|---|---|
| 31 | SC | secondary cache present when 0; loaded from stream bit 25 |
| 30:28 | EC | system clock ratio from stream bits 7:5, codes 0 to 7; the multiplier each code gives is in the table below |
| 27:24 | EP | write-back data pattern from stream bits 4:1 |
| 23:22 | SB | secondary block size, fixed at 8 words (code 1) |
| 21:20 | SI | system configuration identifier from stream bits 17:16; the CPU is not affected by them and the system designer picks the encoding |
| 19:18 | EW | SysAD width, fixed 64-bit (code 0) |
| 17 | TC | tertiary cache present when 0; loaded from stream bit 12 |
| 16 | CLK | value of stream bit 20: 1 means half-integer multipliers (revision 2 and later) |
| 15 | BE | big-endian: stream bit 8 ORed with the `BigEndian` pin |
| 14 | EM | ECC mode; fixed to parity (1) |
| 13 | EB | block ordering; fixed to sub-block (1) |
| 12 | TE | tertiary cache enable, software writable |
| 11:9 | IC | primary instruction cache size is 2^(12+IC) bytes; fixed to 16 KiB (IC = 2) |
| 8:6 | DC | primary data cache size 2^(12+DC); fixed to 16 KiB (DC = 2) |
| 5, 4 | IB, DB | line size, fixed to 32 bytes |
| 3 | SE | secondary cache enable, software writable |
| 2:0 | K0 | kseg0 coherency algorithm, software writable |

EC code to pipeline multiplier (UM Table 10.2 and A5 Table 16, pp. 44-45; stream bit 20, shown as Config CLK, picks the column). Established:

| EC code (stream bits 7:5) | CLK = 0 | CLK = 1 |
|---|---|---|
| 0 | 2 | none defined |
| 1 | 3 | none defined |
| 2 | 4 | none defined |
| 3 | 5 | 2.5 |
| 4 | 6 | none defined |
| 5 | 7 | 3.5 |
| 6 | 8 | none defined |
| 7 | 9 | 4.5 |

Fields at 31:13 and 11:3 other than the software ones are read-only status loaded from the stream; the software-writable bits (12, 3:0) are undefined after reset. The manual says Config must be initialised before the caches are used, and that caches must be written back and reinitialised after a line size changes. Revision 2 added bit 16 (CLK); Linux, OpenBSD and the table under [Config fields](#config-fields) agree with these positions. The manual does not tie the on-chip secondary enable (SE, bit 3) to stream bit 25 beyond SC.

**Info** (CP0 set 0 register 7, UM p. 120 and Appendix F): present from revision 2. Read-only except AE. BM bit 28 (stream bit 15), DS 27:26 (stream bits 14:13; 00 67%, 01 50%, 10 100%, 11 83%), NP bit 25 (stream bit 26, overlapping reads), WP 24:23 (stream bits 10:9), DW 22:17 and IW 16:11 and SW 10:5 (the cache set counts; the only defined value is 000100, four sets), SS 4:1 (secondary size; the only defined value is 0010, 256 KiB), AE bit 0: writing 1 globally enables interrupts and writing 0 disables them, atomically, and it reads zero. Bits 31:29 read zero. Linux tests Info bit 29 as the 64-entry JTLB flag; the manual lists bits 31:29 as reserved zero, so that bit is unexplained by this manual and may belong to a later revision.

**Status** (UM pp. 117-119). Fields: XX 31 (MIPS IV in user mode), CU 30:28, CO 27 (lets user mode run Hit Writeback and Hit Writeback Invalidate CACHE operations), FR 26, RE 25, DS 24:16, IM 15:8, KX 7, SX 6, UX 5, KSU 4:3, ERL 2, EXL 1, IE 0. DS holds BEV 22, SR 20, CH 18 (hit or miss of the last secondary CACHE hit operation), CE 17, DE 16. A5 states Status is unchanged from the RM5200 family.

**Cause** (UM pp. 188-189): BD 31, CE 29:28, W2 27, W1 26, IV 24, IP[15:0] 23:8, ExcCode 6:2. IV enables the new interrupt features and moves the interrupt base to offset `0x200`; it is cleared on reset. This puts IV at bit 24 and the watch bits at 27 and 26. A5's table puts them at 26 and 25, a conflict between the two documents on the watch bits; the IV position agrees with the ruling in [Cause register vector bit](#cause-register-vector-bit). IP bits: IP13 performance counter, IP12 timer (if the Interrupt Control TE bit is set), IP[11:2] Int*[9:0] (IP7 holds either Int*5 or the timer, by stream bit 11), IP[1:0] the software interrupts.

**Count and Compare** (UM pp. 183-184). Count is 32-bit and counts "at the CPU pipeline frequency" whether or not instructions retire. Compare is written to clear the interrupt. A match sets IP7 if stream bit 11 is 0, or IP12 if TE is set. The manual's "pipeline frequency" conflicts with the half-rate Count the Linux boot print implies on a 350 MHz module (BogoMIPS 350.20 from a measured Count of 175.1 MHz). Unknown which holds: the manual's wording may be loose, or the module's pipeline clock may differ from its grade. Would be settled by one run that reads Config (for the multiplier code and the stream's half-integer bit) and measures Count against a known clock.

**Reset state** (UM pp. 111-112, 195, 200-201). Power-on and cold reset reset all state machines; warm reset preserves state, with caches only as good as whatever miss sequence was interrupted. The manual's reset exception pseudo-code sets Random to its upper bound, Wired, Count, Compare, Context, XContext, Cause, BadVAddr, TagLo, TagHi, ECC, CacheErr, Interrupt Control, IPLLo, IPLHi, PerfCount, PerfControl, Watch1, Watch2, WatchMask, DErrAddr0 and DErrAddr1 to zero, loads SC, EC, EP, TC and BE from the stream, sets ErrorEPC to the PC, BEV 1, SR 0, ERL 1, CO 0, and starts at `0xffffffffbfc00000`. The prose for the same exception (UM pp. 200-201) says every register is undefined except SR clear, ERL and BEV set, the stream-loaded Config bits, Random and Wired. The manual contradicts itself. This page uses the prose for the registers the prose names and the pseudo-code only where the prose is silent, as follows. Status SR clear, ERL set and BEV set: both passages agree (established). Random at its upper bound and Wired: the prose says they are defined and the pseudo-code gives their values, so the pseudo-code value is taken (established as the manual's statement). Config stream-loaded bits: both agree. Every other register (Count, Compare, Context, Cause, TagLo, ECC, CacheErr and the rest): the pseudo-code says zero, the prose says undefined, so this page records them as undefined and rates any zero an inferred choice, because a model that zeroes them cannot be told from hardware by anything held. Unknown which binds for those; settled by a raw register dump straight after cold reset. Soft reset: all register contents are preserved except ErrorEPC (restart PC) and Status ERL, BEV and SR (all set); all cache and bus state machines are reset, so cache and memory state become undefined. NMI keeps cache and bus state. The vector is the reset vector for all three, in unmapped uncached space.

**CACHE operations** (UM pp. 256-258). Bits 17:16 of the instruction pick the cache (0 I, 1 D, 2 T tertiary, 3 S secondary) and bits 20:18 the operation, so the op field the assembler takes is the operation shifted left by two with the cache number:

| Operation (bits 20:18) | Caches | What it does |
|---|---|---|
| 0 Index Invalidate | I | set the block invalid |
| 0 Index Writeback Invalidate | D, S | write back a dirty block and invalidate (the secondary writes back only if Dirty Exclusive; it writes the address from its tag; the primary data cache is not affected) |
| 0 Flash Invalidate | T | invalidate the whole tertiary in one operation by asserting `TcCLR*` |
| 1 Index Load Tag | all | read the tag at the index into TagLo and TagHi, ignoring parity errors |
| 2 Index Store Tag | all | write the tag from TagLo and TagHi |
| 3 Create Dirty Exclusive | D | set the tag to the address and the state to Dirty Exclusive without a memory read, writing back a dirty victim first |
| 4 Hit Invalidate | I, D, S | invalidate the block if it matches. The secondary form also invalidates the matching primary data block and sets or clears Status CH |
| 5 Hit Writeback Invalidate | D, S | write back if dirty and invalidate; the secondary form includes modified primary data and sets or clears CH |
| 5 Fill | I | fill the primary instruction block from the secondary cache or memory |
| 5 Page Invalidate | T | 128 Index Store Tag operations over a page-aligned page, interrupts deferred; TagLo state bits zero invalidates |
| 6 Hit Writeback | D, S, I | write back a dirty (or, for I, any) hit block; the secondary form changes Dirty Exclusive to Clean Exclusive and sets or clears CH |

Index operations take the set and block from the virtual address: a 16 KiB four-way primary uses bits 11:5 for the block and 13:12 for the set; the 256 KiB secondary uses bits 15:5 and 17:16; the direct-mapped tertiary uses physical address bits up to its size and has no set. With Status CE set, Hit Writeback, Hit Writeback Invalidate, Index Writeback Invalidate and Fill use virtual address bits 4:3 to pick the doubleword whose parity is modified. In user or supervisor mode CACHE needs CU0 or CO: both clear gives Coprocessor Unusable, CU0 set and CO clear gives Reserved Instruction, and CO set permits only Hit Writeback and Hit Writeback Invalidate. The result of an operation or cache combination not in the table, of a secondary or tertiary operation when that cache is absent, or of an uncached address, is undefined. TLB refill and invalid exceptions can occur on any CACHE operation, so index operations should use unmapped addresses. This is the complete list (the codes drivers use, `0x16`, `0x0b`, `0x03` and the others, are all in it).

**Cache locking** (UM p. 76): ECC register bit 27 is the instruction lock enable (activated by CACHE Fill), 26 the data lock enable (by load or store) and 25 the secondary lock enable (by Fill or load or store); ECC bit 28 selects set A (0) or B (1). Only sets A and B can be locked. A locked line is unlocked by clearing its lock bit with Index Store Tag or by invalidating it.

**Revision 2 against revision 1** (UM Appendix F, pp. 291-294):

- JTLB from 48 to 64 entries; Index, Wired and Random widen to 0 to 63. For binary compatibility, stream bit 24 clear still presents 48 entries.
- PRId revision byte `0x10` to `0x20`. The manual's sample code reads the revision byte to find the entry count and compares it with exactly `0x20`, so it would count 48 entries on a later revision even with bit 24 set.
- Config bit 16 added (CLK, the value of stream bit 20).
- PREF: on revision 1 every hint loads; on revision 2 hint 30 (PrepareForStore) allocates the line in the primary data cache with zeros on a miss, with no memory transaction, writing back a dirty victim; hint 31 and 29:0 load. On a hit it does nothing.
- Info register added.
- PerfControl counter-source changes: code `0x08` is slip cycles on 1.x and external cache misses on 2.x; codes `0x18` to `0x1e` are new on 2.x (slip cycles from multiplier busy, CP0 slips, pending-load slips, write buffer full stalls, cache instruction stalls, multiplier stalls, pending-load stalls).
- Silicon revision from the package marking: `RM7000-sssQ` is 1.x; with a suffix, the letter `E` in the Z position marks revision 2.x.

## Error behaviour

Established as the family manual's statement (UM pp. 175-178, 191-194), with A5 silent.

- **Parity.** Parity is checked at the output of the primary data and instruction arrays on hits and at the secondary, primary and secondary tag outputs. Data-array parity is not checked on primary or secondary writebacks, so a primary data parity error on a writeback sends the bad data on to the secondary or tertiary cache or memory. All parity errors take the cache error vector at offset `0x100`.
- **Precise or imprecise.** Instruction-related parity errors (an instruction cache hit or an uncached instruction fetch) are precise: ErrorEPC holds the address and the CacheErr index field is valid. Data-related parity errors are imprecise: from a non-blocking primary data miss from the secondary cache or the system interface, a data cache hit, an uncached data fetch, or a secondary tag error on a primary writeback. For those the CacheErr index is not valid and the address is in DErrAddr0 or DErrAddr1, marked by E0 and E1.
- **CacheErr** (set 0 register 27, read-only): ER 31 (0 instruction, 1 data), EC 30 (0 primary, precise, IDX valid; 1 secondary or system interface, E1 or E0 marks a valid DErrAddr, IDX invalid), ED 29 (data field error), ET 28 (tag field error), EE 26 (system interface error on the first doubleword), EB 25 (a data error in addition to the instruction error; flush the data cache after fixing), EI 24 (a secondary data ECC error while refilling the primary on a store miss; the handler must first do an Index Store Tag to invalidate the bad primary data), E1 23 and E0 22 (the matching DErrAddr is valid), IDX 21:3 (physical address bits 21:3 of the reference). Bits 27 and 2:0 are reserved.
- **ECC register** (set 0 register 26): PAR 7:0 holds the parity bits read or written by Index Load and Store Tag, written into the primary data cache on a store when Status CE is set (instead of the computed parity) and substituted for computed instruction parity by Fill; EA1 23:20 and EA0 19:16 hold physical address bits 35:32 of the matching DErrAddr; bits 28:25 are the lock controls. The secondary form has one parity bit for the doubleword.
- **Bus errors** are reported only on the first doubleword received (a later report is ignored) and take the general vector `0x180`. Instruction bus errors (an instruction miss or uncached fetch) and blocking data fetches are precise. A non-blocking primary data load miss or an uncached non-blocking access can be imprecise, which sets CacheErr EC and uses the DErrAddr registers.
- Status DE disables parity and ECC exceptions.
- The O2 board's own error wiring (which CRIME or MACE error reaches the processor as a bus error) is on the O2 platform pages and not repeated here.

## Part and applicability

| Fact | Rating | Source |
|---|---|---|
| RM7000A: 0.18 micron, 300, 350 and 400 MHz grades. Ordering list RM7000A-300T, -350T, -400T, -350TI, in a 304-pin, 31 x 31 mm TBGA | established | A5 pp. 11, 60 |
| RM7000A is "RM5271 pin compatible"; the RM5271 lists reserved pins "for RM7000 compatibility". An RM5271 and an RM7000A swap on one module board is plausible and the aftermarket report describes one | established for the statement; inferred for SGI's board | A5 p. 12; RM5271 DS pp. 14, 21 |

## ISA, CP0 and FPU

| Fact | Rating | Source |
|---|---|---|
| "MIPS IV superset". Symmetric dual issue (F and M pipes), five-stage integer pipeline. MAD, MADU and three-operand MUL as in the RM5271. The data sheet gives the MAD and MADU names only; the encoding (SPECIAL2 functions 0 and 1) is inferred, and GNU binutils lists `mad` and `madu` for the R4650 family only | established for the instructions; inferred for the encoding | A5 pp. 11, 15 to 19 |
| PREF and PREFX are supported. A prefetch that would take a memory-management or address error is a NOP. The hint either fetches normally or allocates and zero-fills a line on a primary data miss (hint 30, see [Family manual facts](#family-manual-facts)) | established | A5 p. 37 |
| Conditional moves and floating-point multiply-add, single-cycle for single precision | established | A5 pp. 11, 20 |
| WAIT enters standby and wakes on INT[9:0]*, NMI*, a timer interrupt, Reset* or ColdReset* | established | A5 p. 42 |
| Fourteen vectored interrupts: ten external, two internal (timer and performance counter), two software | established | A5 p. 11 |
| Two CP0 register sets. Set 0 is the data space used by MFC0 and MTC0, with 29 of 32 registers implemented: numbers 21, 23 and 31 are the three reserved ones. Set 1 is a control space used by CTC0 and CFC0, with 5 of 32 implemented: 18, 19, 20, 26 and 27, the rest reserved. What MFC0 or MTC0 does to a reserved register is not documented: unknown, settled by a read of register 21 on a part | established for the counts (A5 p. 21) and the reserved numbers (UM Table A.1 and A.2, pp. 271-272); unknown for the access behaviour | A5 pp. 15, 21 |
| Set 0 beyond the RM5271's list: Info 7, PerfCtrl 22, WatchMask 24, PerfCount 25, Watch1 18, Watch2 19. Set 1: IPLLO 18, IPLHI 19, IntControl 20, Imprecise Error 1 26, Imprecise Error 2 27. Count 9, Compare 11, ECC 26, CacheErr 27, TagLo 28, TagHi 29 and ErrorEPC 30 as the family. The imprecise-error registers (DErrAddr0 at set 1 register 26, DErrAddr1 at 27) hold PA[31:0] of the data address of the last imprecise parity or bus error, are read-only and are read with CFC0; the address bits 35:32 are in ECC register fields EA0 (bits 19:16) and EA1 (bits 23:20) (UM pp. 177-178, 191, 194) | established for the list; established as the family manual's statement for the imprecise-error registers (A5 does not describe their contents) | A5 pp. 21, 22 |
| Memory-management CP0 is "logically identical to the RM5200 Family"; Status "has not changed" from it | established | A5 pp. 21, 40 |
| Cause: BD 31, CE 29:28, W2 26, W1 25, IV 24, IP[15:0] 23:8, EXC 6:2 (A5 Table 11). The watch text says Cause[25:24]. The family manual puts W2 at 27 and W1 at 26 | established for IV at bit 24 (A5 table and the manual agree). Unknown for the watch bits: three positions are given: W1 25 and W2 26 (A5's table, and the manual's Watch1 and Watch2 text, UM p. 190), bits 25:24 (A5's text) and W1 26 with W2 27 (the manual's Cause table). A captured Watch trap on an RM7000A, with Cause read back, would settle it | A5 pp. 38, 41; UM p. 188 |
| Watch1 and Watch2: bit 63 store, 62 load, 61 instruction, bits 35:2 physical address. WatchMask holds a power-of-two range mask per register; the packing in Table 9 is ambiguous in the text. Physical-address compares. Load or store watch uses the R4000 Watch exception (Cause code 23); an instruction watch is a new exception with Cause code 16 | established | A5 p. 38 |
| Performance counter: PerfCount is 32-bit and interrupts when bit 31 sets, on INT13 with IM13. PerfControl bits 4:0 pick an event, bit 8 counts kernel mode, bit 9 user mode, bit 10 enables | established | A5 pp. 38 to 40 |
| The text says "twenty-two event types" while Table 10 lists codes `0x00` to `0x1E` (31). No event-count rule is stated | unknown: the text and the table disagree in both issues; an event-count rule is not stated | A5 pp. 38, 39; R1 pp. 33, 34 |
| Interrupt Control: IM is the field at bits 15:8, of which only IM[13:8] are defined (13 performance counter, 12 timer when TE is set, 11 to 8 Int*[9:6]) and 15:14 are reserved; TE bit 7; Spacing bits 4:0. IPLLO and IPLHI hold 4-bit priorities. Vector spacings `0x000`, `0x20`, `0x40`, `0x80`, `0x100`, `0x200` for ICR[4:0] = 0, 1, 2, 4, 8, `0x10`. Base offset `0x200` plus a priority-derived offset | established | A5 pp. 40 to 42; UM pp. 218-219 |
| NMI* is ORed into interrupt register bit 15, or bit 6 "in R5000 compatibility mode". Ten external pins INT[9:0]* are ORed into bits 9:0. How compatibility mode is selected is unknown (probably IV) | established; selection unknown | A5 p. 48 |
| CACHE operation names A5 mentions: Fill_I, Hit-Writeback-Invalidate, Hit-Invalidate. The full list is in [Family manual facts](#family-manual-facts) | established | A5 pp. 31, 32 |
| Count rate, Compare behaviour and reset vectors: A5 names only "internal timer/counter". The family manual says Count runs at the pipeline frequency; the Linux measurement implies half. See [Family manual facts](#family-manual-facts) | unknown as hardware: the two sources differ, and a Count measured against a known clock on a module whose Config word is read in the same run would settle it | A5 p. 42 |

## Address translation

| Fact | Rating | Source |
|---|---|---|
| Joint TLB, fully associative, 48 pairs by default and 64 pairs by boot mode bit 24. A 64 GB physical space. The module runs 48: Linux `/proc/cpuinfo` prints `tlb_entries : 48` | established for the options; observed 48 on the module, so the factory stream's bit 24 is clear (inferred) | A5 pp. 22, 23, 44 |
| Page sizes 4 KiB to 16 MiB in factors of four; Wired and random replacement | established | A5 p. 24 |
| ITLB 4 entries and DTLB 4 entries, 4 KiB each, transparent (the RM5271's ITLB has 2) | established | A5 p. 25 |
| Cache attribute per page: uncached, write-back, write-through with and without write-allocate, and write-back with secondary and tertiary bypass (Fast Packet Cache). The attribute field encoding is not given | established that it exists; unknown encoding | A5 pp. 24, 27 |
| Address modes as the RM5271: user 256 GB, kernel 1024 GB, supervisor 256.5 GB | established | A5 p. 22 |

## Boot-time mode stream

A5 Table 16 (pp. 44, 45) and UM Table 10.2 (pp. 113-114) give a 256-bit serial stream clocked at SysClock divided by 256 and read once after `VccOk` (A5 pp. 43, 49). Bits shared with the RM5271 keep their meaning: 0 reserved, 4:1 write-back pattern 0 to 8, 7:5 multiplier with bit 20 choosing the integer or half-integer set (half-integer codes 3, 5, 7 give 2.5, 3.5, 4.5), 8 endianness ORed with the `BigEndian` pin, 10:9 non-block writes, 14:13 driver strength, 17:16 system configuration identifiers visible in Config 21:20. Established. New or changed:

| Stream bit | RM7000A meaning | Rating |
|---|---|---|
| 11 | 0: internal timer routed to IP7. 1: external INT5* routed to IP7. Issue 1 words this differently | established |
| 12 | enable the external tertiary cache | established |
| 15 | tertiary RAM type: dual-cycle or single-cycle deselect | established |
| 20 | half-integer multiplier set when 1 | established |
| 24 | JTLB size: 0 is 48 pairs, 1 is 64 | established |
| 25 | on-chip secondary cache: 0 disable, 1 enable | established |
| 26 | 1 enables two outstanding reads with out-of-order return | established |
| 19:18 | reserved, must be zero | established (A5 Table 16) |
| 23:21 | reserved zero; the RM5271's external bus width bit 21 is gone | established |
| 255:27 | reserved zero | established |

The module's stream and Config word are unknown. In particular SI has no established reset value: a 1 MiB tertiary reads as 1 under OpenBSD's formula, but that is a convention (the CPU ignores SI) and the module's strap is unknown.

PROM 4.18 routine `0x81006b0c` is the RM7000 cache set-up. It is 620 bytes, and the generated listing gives the same address and size for its 4.14 entry; the 4.14 bytes were not compared. Established from the 4.18 disassembly (image sha256 `11230c35`):

- Config reads: `0x81006b28` (saved in a0 and passed to the Config extraction routine at `0x81005b14`), `0x81006b94`, `0x81006bc0`, `0x81006c0c`, and `0x81006c4c` (a0 again, for the SC, TC and SI tests).
- Config writes, three in all: `0x81006bac` sets bit 3, `0x81006bf8` clears bit 3, and `0x81006c38` clears bit 12 (TE). Bit 3 is set only while the secondary tags are cleared, so it is zero on return. The bit names follow the family manual's Config table as transcribed above, so they are inferred for this part.
- CACHE: one instruction, `0x81006bec`, `cache 0xb,-32(t0)`. Operation field 2 is Index Store Tag and cache 3 is the secondary. It runs over `0x80000000` to `0x80040000` in 32-byte steps (8192 lines), after TagHi and TagLo are zeroed at `0x81006b7c` and `0x81006b80`. No primary, Hit or Page operation appears in the routine.
- Sizes stored to the firmware's variables, not written to Config: with SC clear, 256 KB and a 32-byte line; with TC clear, 512 KB shifted left by SI and a 32-byte line. The routine also fills a ten-entry pointer table at `0x810600c8` with `0x81005e20`.

The routine jumps to its uncached alias `0xa1006b7c` (`0x81006b58` to `0x81006b68`) before it touches TagHi and TagLo.

## Caches

| Fact | Rating | Source |
|---|---|---|
| Primary instruction cache 16 KB, four-way, 32-byte lines, 24-bit physical tag plus control bits, valid bit and parity, word parity on data, per-line locking | established | A5 pp. 11, 14, 25, 26 |
| Primary data cache 16 KB, four-way, 32-byte lines, byte parity, non-blocking with two outstanding misses, write-back, write-through or bypass per page | established | A5 pp. 14, 26, 27 |
| On-chip secondary 256 KB, four-way, block write-back, 32-byte lines, doubleword parity, index physical bits 15:0, tag physical bits 35:16, not inclusive of the primaries (orphan lines allowed) | established | A5 pp. 28, 30 |
| External tertiary: direct-mapped, block write-through, byte parity, 512 KB to 8 MB, index physical bits 22:0, tag 35:19, on TcLine[17:0] plus control pins, enabled by stream bit 12; "operates identical to the secondary cache of the RM527x" with larger sizes. 22:0 is the index of an 8 MB cache; smaller sizes using fewer bits is inferred. A5's Table 6 gives this one index and tag range for all sizes, so the tag overlaps the index above 512 KB | established | A5 pp. 29, 30 |
| Primary cache tables give index virtual bits 11:0 and tag physical 35:12, consistent with 4 KiB per way (the RM5271 sheet's table is not) | established | A5 p. 30 |
| Primary caches are "virtually indexed and physically tagged" with an effective physical index and so no virtual aliases. Issue 1 calls the data cache physically indexed | established for Issue 5; Issue 1 words the data cache differently, and both describe alias-free behaviour with 4 KiB per way | A5 pp. 25, 26; R1 pp. 21, 22 |
| Lock controls: ECC register bits 25 (secondary), 26 (data), 27 (instruction) lock enable, bit 28 set select (0 is set A, 1 is B). Only sets A and B lock | established | A5 p. 31 (Table 7); UM p. 76 |
| Hit-Writeback-Invalidate and Hit-Invalidate penalty cycles | established, timing only | A5 p. 32 |
| Four-entry write buffer | established | A5 p. 32 |

## Interrupts and timer

| Fact | Rating | Source |
|---|---|---|
| The timer interrupt moves from IP7 to a separate pending bit IP12 when TE (Interrupt Control bit 7) is set. Stream bit 11 decides whether the timer or external INT5* feeds IP7. To use both, stream bit 11 = 1 and TE = 1 | established | A5 pp. 40, 41, 44; UM p. 217 |
| The performance counter interrupt needs Status.IE = 1 and IM13 set. Issue 1 says "not set" | established for Issue 5; Issue 1 differs | A5 p. 40 |
| Count rate. The PROM assumes pipeline clock = 2 x Count for every CPU: it measures Count against the CRIME timer and prints twice the result (`0x81003208`, `0x81003314`; [prom-r5000.md](../../software/firmware/ip32/prom-r5000.md)). Linux's BogoMIPS 350.20 comes from Count at 175.1 MHz (see [Clock and strap codes](#clock-and-strap-codes)). The family manual says Count counts at the pipeline frequency (UM pp. 183-184, transcribed in [Family manual facts](#family-manual-facts)). The two disagree, and which holds is unknown. Searched: A5 pp. 41-45 (read on 2026-12-24; no Count statement), the PROM routine, and the Linux listing above. The PROM and Linux assumptions are established from software, not from the manual | unknown |
| Ten external inputs INT[9:0]*, NMI*. Which of them the O2+ board wires is unknown | established; wiring unknown | A5 p. 48 |

## Reset

`Reset*` is required for any reset; `ColdReset*` is for power-on or cold reset; a synchronous `Reset*` alone starts a warm reset; the stream is read once after `VccOk` (A5 pp. 43, 49; UM pp. 111-112). Established. The architectural register values after each entry are under [Family manual facts](#family-manual-facts), where the manual's pseudo-code and prose disagree.

## Issue 1 against Issue 5

| Item | Issue 1 (RM7000, January 2001) | Issue 5 (RM7000A, August 2002) |
|---|---|---|
| Parts | 200, 250, 266, 300 MHz; over 500 Dhrystone MIPS at 300 MHz; 600 MFLOPS (R1 p. 9) | 300, 350, 400 MHz, 0.18 micron; over 720 Dhrystone MIPS at 400 MHz; 800 MFLOPS (A5 pp. 11, 60) |
| Stream bit 11 | 0 enables the timer interrupt on IP[5], 1 disables it (R1 p. 38) | 0 routes the timer to IP7, 1 routes INT5* to IP7 (A5 p. 44); the history lists changes in Issues 2 and 4 (A5 p. 4) |
| TE bit | "Timer Exclusive": set moves the timer to INT[12], clear ORs it into INT[7] (R1 p. 35) | "Timer Enable": TE = 1 routes the timer to IP12 (A5 p. 41) |
| Performance interrupt | IM13 "not set" enables it (R1 p. 34) | IM13 set enables it (A5 p. 40) |
| Priority range | text says 0 to 13 inclusive, then priority 0 highest and 15 lowest (R1 p. 36) | 0 to 15 inclusive (A5 p. 41) |
| Data cache wording | physically indexed and physically tagged (R1 p. 22) | virtually indexed, physically tagged (A5 p. 26) |
| Instruction cache | "first MIPS RISC microprocessor to support cache locking on a per line basis" (R1 p. 21) | statement removed (A5 p. 26) |
| Same in both | 16 KB, 16 KB, 256 KB, four-way, 32-byte lines; tertiary 512K to 8M; 48 or 64 JTLB pairs, four-entry ITLB and DTLB; watch and performance registers; ten external interrupts; Table 6 and Table 16 apart from bit 11 | as listed |

Where the issues disagree, the Issue 5 row describes the RM7000A. A part with an older mask may have behaved as Issue 1 says; that is unknown. An Issue 1 field description must not be mixed into an RM7000A model.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Family manual facts](#family-manual-facts) (PRId, Config, Info, Status, Cause, Count, CACHE operations), [ISA, CP0 and FPU](#isa-cp0-and-fpu) and [Config fields](#config-fields) |
| reset values | Unknown: the value of every register after reset other than Status SR, ERL and BEV, Random (its upper bound), Wired (zero) and the Config bits loaded from the stream, which the manual's Reset exception text states; its pseudo-code gives zero for most of the rest while the same text calls them undefined; would be settled by a raw register dump straight after cold reset on an RM7000 or RM7000A. See [Family manual facts](#family-manual-facts) and [Reset](#reset) |
| bring-up sequence | [Boot-time mode stream](#boot-time-mode-stream) and [Reset](#reset); the PROM side is [the PROM's use of Config](../../software/firmware/ip32/prom-r5000.md#where-the-prom-writes-config) |
| interrupts | [Interrupts and timer](#interrupts-and-timer) and [Cause register vector bit](#cause-register-vector-bit) |
| DMA and descriptor formats | Not applicable: the processor has no DMA engine and no descriptors; an external write request is the only inbound path, and it writes only the Interrupt register (address cycle with SysAD[6:4] = 0; enables in SysAD[31, 25:16] and values in SysAD[15, 9:0], UM section 14.7, p. 223) |
| byte order | [Boot-time mode stream](#boot-time-mode-stream) (stream bit 8 ORed with `BigEndian`; Config BE) and [the O2 byte-order page](../../platforms/ip32/reset-byte-order.md#2-r5000-rm52xx-and-rm7000-crime-11-era) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Family manual facts](#family-manual-facts) (Count and Compare; CACHE operation ordering and the interrupt deferral on Page Invalidate) and [Caches](#caches) for the penalty cycles |
| revision differences | [Issue 1 against Issue 5](#issue-1-against-issue-5) and the revision 2 list under [Family manual facts](#family-manual-facts) |
| software expectations | [Modules, options and software](#modules-options-and-software) and [Identity](#identity) |
| pixel formats and arithmetic | Not applicable: no pixel path; floating-point multiply-add and conditional moves are listed under [ISA, CP0 and FPU](#isa-cp0-and-fpu) |
| algorithms | [Address translation](#address-translation) (Wired and random replacement) and [Caches](#caches) (set and line locking) |
| errata and driver workarounds | [Modules, options and software](#modules-options-and-software) (the driver workarounds citing errata 31 and 38) and the silicon revision differences under [Family manual facts](#family-manual-facts); the PMC-Sierra errata documents themselves are not held (Library searched 2026-12-13) |
| board wiring | Unknown: which of INT[9:0]* the O2+ board wires and the module's mode PROM and strap pads; would be settled by an O2+ module schematic (see [the connector page](../../platforms/ip32/cpu-module-connector.md)) |

Checklist: complete

## Unknown

The factory strap word and Config. Searched on 2026-12-24: PROM 4.18 (the stream is read by the hardware, not the PROM; the Config readers are listed above and in [prom-r5000.md](../../software/firmware/ip32/prom-r5000.md)), A5 Table 16 pp. 44-45 (definitions only), the Library for an RM7000 O2 print or Config (no hit), and the durable evidence store for O2 CPU prints (none from a 350 MHz module). Not searched: the O2+ service manual 007-3998-003 beyond its title, and a module schematic. The model needs EP, SE, TE, SI and the multiplier from it; the module's board revision and the suffix of its part number; an IRIX hinv for a 350 MHz module; the Count rate as hardware (the family manual and the PROM and Linux assumptions disagree; see the Count row above); which of the manual's two reset statements binds (see [Family manual facts](#family-manual-facts)); how Config and Info read on the RM7000A at revision 3.x against the manual's revision 2.x. The RM7000 family manual (revision 2.0) is a private copy outside this repository (see [Sources](#sources)); the tables transcribed from it settle the CP0, CACHE and imprecise-error layouts for the family; a manual for the RM7000A itself was not found in the Library on 2026-12-13.

## Cold read

Last read at b2da868a4cdb on 2026-12-24: 2 gaps fixed, 5 hardware-only, 15 model approximations listed below.

- PRId `0x00002733` and FCR0 `0x00002720` are reset words tied to the 350 MHz module by inference, not established for this module.
- Config reset gives K0 3 and EC 0, where the page calls both unknown, and leaves SB, EM and EB zero, where the family manual summary here has each fixed at 1. Partial: the reset values of K0 and EC.
- Config writes reach K0, SE and TE only, matching the software-writable bits (12 and 3:0) in the family manual summary here; that these hold on revision 3.3 is inferred, and the QEMU manual page calls the part's write mask unknown.
- Cause IV (bit 24) and IP[15:8] read zero, and Cause writes set only the two software bits; the page gives IP[15:0] at bits 23:8 as established.
- Info (CP0 set 0 register 7) reads zero; the page gives SS 0010 and four cache sets as defined from revision 2. Partial: whether revision 3.3 Info carries those fields.
- CFC0 and CTC0 on registers 18, 19, 20, 26 and 27 store every bit with no effect from IntControl, priorities or spacing; other numbers raise Reserved Instruction. Partial: reserved-register access on the part.
- Watch1, Watch2, WatchMask, PerfCtrl and PerfCount store values, but raise no watch exception and count nothing; the page gives those behaviours as established.
- Watch1, Watch2, WatchMask, PerfCtrl, PerfCount and the control set reset to zero; the page leaves these reset values unknown. Partial: their reset values on the part.
- Count advances at half the clock input; the page rates that inferred and the hardware rate unknown. Partial: the hardware Count rate.
- WAIT honours IM and resumes with IE clear; the page lists the wake sources but not whether a masked line ends standby. Partial: whether a masked interrupt line ends standby.
- CACHE operations are no-ops and Index Load Tag returns no stored tag; the page gives the operations' effects as established.
- The secondary and tertiary caches are coherent RAM with no write-back, tag or non-inclusion behaviour; the page gives their organisation as established.
- MSUB, MSUBU, CLZ and CLO raise Reserved Instruction; the page names none of them, so their presence on the part is unknown.
- MAD and MADU use SPECIAL2 functions 0 and 1, an encoding the page rates inferred. Partial: whether binutils grants the RM7000 the R4650 flag, which the page's "R4650 family only" omits; not checked here.
- Reset and warm reset follow the R5000 definition; the page leaves reset values unknown apart from Status SR, ERL and BEV, Random, Wired and the stream-loaded Config bits. Partial: the reset values the R5000 definition sets.
