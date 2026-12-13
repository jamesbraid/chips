# RM7000A: the PMC-Sierra processor on the O2+'s 350 MHz module

This page records what is known of the PMC-Sierra RM7000A as fitted to the O2+'s 350 MHz module: the identity words a real machine printed, the caches, the clock and strap codes, and how the data sheet, the public drivers and the listings disagree. It sits beside [devices/rm5271](../rm5271/README.md), whose module it shares a board with, and [the O2 CPU module page](../../platforms/ip32/cpu-modules.md), which compares the four O2 modules and settles the conflicts that cross parts (the SysClock reading and the Cause vector bit). Ratings are the six the platform page defines.

**Short answers.** The O2+ RM7000A module has 16 KB instruction and 16 KB data primary caches (not 32/32; that is the RM5200 module), a 256 KB on-chip secondary and a 1 MB external tertiary (observed, PROM hinv). PRId reads `0x00002733` on an RM7000 O2 (implementation byte `0x27`, revision 3.3; observed, Linux boot print) and FCR0 `0x00002720`. The implementation bytes `0x09` and `0x0e` are the R10000 and R12000, not the RM7000A; see [the PRId `0x09` against `0x0e` section](../../platforms/ip32/cpu-modules.md#prid-implementation-byte-0x09-against-0x0e).

No raw Config word from a running RM7000A O2 is held.

## Sources

- PMC-Sierra, *RM7000A Microprocessor with On-chip Secondary Cache Data Sheet*, PMC-2002227 issue 5 (August 2002), 61 pages. Cited "A5" by page. The cover says "Preliminary" and the page headers say "Released". It lists 300, 350 and 400 MHz parts. It has no PRId, Config or FCR0 table and sends the reader to the RM7000 family manual, which is not held.
- PMC-Sierra, *RM7000 Microprocessor*, PMC-2002175 issue 1 (January 2001), 200 to 300 MHz parts. Cited "R1".
- SGI O2+ data sheet form 3104; 007-3998-003 (RM7000 upgrade instructions).
- Listings and boot prints named per row. Public drivers: Linux `db2ddb871435`, OpenBSD `2df91d80c104`, NetBSD `07004b2a9dac`.

## Identity

| Fact | Rating | Source |
|---|---|---|
| A 350 MHz RM7000 O2's PROM `hinv` prints `Processor: 350 Mhz RM7000, with FPU`, 16 Kbytes primary instruction and data caches, `Secondary cache size: 256 Kbytes`, `Ternary cache size: 1024 Kbytes` and 512 Mbytes of memory. The same machine's `/proc/cpuinfo` prints `cpu model : RM7000 V3.3  FPU V2.0`, `BogoMIPS : 350.20`, `tlb_entries : 48`, `extra interrupt vector : no` and `hardware watchpoint : no`. | observed | linux-mips list, `4687DCE2.8070302@gentoo.org`, 2007-07-01 (quoted again in `468825BE.6090001@gmx.net`) |
| A Linux boot on an RM7000 O2 prints `CPU revision is: 00002733 (RM7000)` and `FPU revision is: 00002720`. The owner of the 350 MHz module above posted it in 2012, lists "SGI IP32/O2 RM7000 @ 350MHz" as his only RM7000 O2 in 2020, and the revisions printed in 2007 (3.3 and 2.0) are the ones the raw words give (0x33, 0x20). So PRId `0x00002733` and FCR0 `0x00002720` are the words of the 350 MHz module. | observed for the words. That they come from the same module as the 2007 listing is inferred, from the owner and the matching revisions | linux-mips list `4FE6195F.7030505@gentoo.org` (2012-06-23); `7cbd08b1-2841-7ffc-eab8-410a77eae083@gentoo.org` (2020-03-01) |
| Implementation byte `0x27` is the RM7000 family: Linux `PRID_IMP_RM7000` (`arch/mips/include/asm/cpu.h:89`, `arch/mips/kernel/cpu-probe.c:1199-1213`), OpenBSD `MIPS_RM7000`, NetBSD `MIPS_RM7000` | software expectation | the three trees |
| Revision major 3 means an RM7000A: OpenBSD prints "RM7000" below major 2 and "RM7000A" from 2 (`sys/arch/mips64/mips64/cpu.c:178-183`), NetBSD's comment says rev 2.0 has 64 TLB entries and six extra interrupts. The data sheet calls the 350 MHz grade RM7000A and Issue 1 stops at 300 MHz. | software expectation for the split; inferred that 3.3 on the module is the data sheet's RM7000A | OpenBSD, NetBSD; A5 p. 11; R1 p. 9 |
| FCR0 revision does not follow PRId revision. An RM7065 600 MHz embedded board prints `00002753` and `00002750`; the 600 MHz O2 conversion prints PRId revision 5.1 and FPU revision 5.0 in IRIX hinv (`CPU: QED RM7000 Processor Chip Revision: 5.1`, `FPU: QED RM7000 Floating Point Coprocessor Revision: 5.0`). | observed for each | linux-mips list `CACoURw6oCNKHh7o9N_kE6uryfpu57sQqA-p2fq6hKnsikO5KgA@mail.gmail.com` (2012-06-11); the 600 MHz article |
| IRIX names `0x27` "QED RM7000" and does not rewrite it | observed (the 600 MHz article's listing); the kernel rewrite is for `0x28` only (CRIME workspace R5000 kernel page) | as stated |
| PRId bits 31:16 | unknown. Zero on every word printed | none |

## Config fields

| Fact | Rating | Source |
|---|---|---|
| IC bits 11:9 = 2 and DC bits 8:6 = 2 (16 KB each, four-way). The PROM hinv prints 16 Kbytes for each and drivers read the sizes from these fields: `0x1000 << field`. | inferred. Sizes are observed; the PROM's own routine for this CPU was not read and the IRIX kernel sizes the primaries from the same fields for `0x27` | PROM hinv above; OpenBSD `cache_r5k.c`, Linux `arch/mips/mm/c-r4k.c`; CRIME workspace R5000 kernel page |
| Tertiary present (TC bit 17 = 0), size field SI/TS bits 21:20 = 1 (1 MB, `512 KB << 1`). OpenBSD says this is usually how an RM7000 that upgrades an RM52xx or R5000 reports its L3, "such as the SGI O2". Linux does not trust the field and probes the tag wrap instead. | software expectation; the value 1 inferred from the printed 1024 Kbytes | OpenBSD `sys/arch/mips64/mips64/cache_r5k.c:357-375`; Linux `arch/mips/mm/sc-rm7k.c:187-230` |
| On-chip secondary: SC bit 31 = 0 (present), SE bit 3 enable; tertiary enable TE bit 12. The data sheet's mode bit 25 enables the on-chip secondary and mode bit 12 the tertiary. | software expectation (drivers), established (mode bits) | OpenBSD `cache_r5k.c:93-100`; A5 p. 44 |
| JTLB 48 pairs: Linux counts 48 on the module (Linux tests Info bit 29 for every RM7000 PRId, with no revision check, `arch/mips/kernel/cpu-probe.c@db2ddb871435:1199-1213`), so the factory stream has mode bit 24 clear | observed for the count; inferred for the stream bit | cpuinfo above; A5 p. 44 |
| EC, EP, K0 and every other field; any raw Config word | unknown. Settled by a Config print on an RM7000A O2 | none |

## Clock and strap codes

| Fact | Rating | Source |
|---|---|---|
| SysClock is 100 MHz from a crystal and a PLL chip on the module, the board is the same fabrication number (`034-1451-004` rev A) as the RM5271-300 board, and the pipeline clock is 350 MHz, times 3.5 | inferred. The 100 MHz is a third-party report (the article says the 350 MHz donor board was upgraded to a 400 MHz part by the same procedure); times 3.5 follows by division. Repository grade: unknown, a report alone | the 600 MHz article |
| Mode stream code for times 3.5: bits 7:5 = `101` with bit 20 = 1 (the half-integer set; A5's codes 3, 5 and 7 give 2.5, 3.5 and 4.5). 350 / 100 = 3.5. 350 / 66.67 = 5.25 is no multiplier, so the 66.67 MHz CRIME timer rate is not this module's SysClock. | inferred | A5 p. 44; CRIME 1.5 pp. 2-8, 5-12 |
| Count runs at 175.1 MHz: BogoMIPS 350.20 comes from Count measured against the CRIME timer at an assumed 66,666,500 Hz. A 100.06 MHz SysClock at times 3.5 gives 350.2 MHz. | observed for the Count measurement; the multiplier is inferred and not settled by it, because 350.2 MHz is also 70 MHz times 5 | cpuinfo above; Linux `arch/mips/sgi-ip32/ip32-setup.c:66-73` |
| The module's L3 runs at 100 MHz on the board | unknown: one user's statement quoted in a reply, no capture | comp.sys.sgi.hardware `hq5Lc.4952$iK.795@newsread2.news.atl.earthlink.net` (2004-07-20) |
| The stream source is a Xilinx XC1765E-class serial PROM, the regulator sets the core voltage (2.5 V for the RM5271 board, changed by two resistors to run a 1.2 V RM7000C) | unknown: one owner's report, no capture; a photograph of the part would settle the PROM | the 600 MHz article |
| Nothing is printed of write-back pattern, driver strength, bits 17:16 or bit 26 | unknown | none |

## Caches and TLB

| Fact | Rating | Source |
|---|---|---|
| L1: 16 KB instruction and 16 KB data, four-way, 32-byte lines | established for the part, observed for the module as hinv sizes | A5 pp. 11, 14, 25, 26; PROM hinv |
| The 32 KB and 32 KB claim in the earlier design matrix has no source for the RM7000 family. It matches the RM5200/300 module, which Usenet and the 600 MHz article describe as 32K/32K with a 1 MB L2 against the RM7000's 16K/16K, 256K L2 and 1 MB L3. | 32/32 refuted for this part | comp.sys.sgi.hardware `hq5Lc.4952$iK.795@newsread2.news.atl.earthlink.net`; the 600 MHz article; A5; R1 pp. 21, 22 |
| L2: 256 KB on chip, four-way, 32-byte line, write-back | established for the part; 256 Kbytes observed on the module | A5 pp. 28, 30; PROM hinv |
| L3: external, direct mapped, block write-through, 1 MB on the module (the data sheet allows 512 KB to 8 MB) | observed (PROM hinv "Ternary"; the RM7000C 600 MHz hinv "1 Mbyte" is the same board slot); established for the O2+ data sheet 3104 "1MB tertiary cache" | A5 pp. 29, 30 |
| Linux's 2009 O2 patch fixed the O2 L3 at 1 MB (`tcache_size (1024*1024)`) and a maintainer asked for a probe instead | software expectation | linux-mips list `20090427102524.GA19143@linux-mips.org` |
| TLB 48 pairs by default and 64 by mode bit 24; the module runs 48 | established for the options; observed 48 on the module | A5 pp. 22-23, 44; cpuinfo above |

## Modules, options and software

| Fact | Rating | Source |
|---|---|---|
| SGI sold the O2+ with an "RM7000A 350 MHz, 256 KB L2, 1 MB tertiary cache" (form 3104, with 256 MB to 1 GB of SDRAM); form 3104a lists an RM5200 300 MHz in the same slot. The bukosek O2 table gives the RM7000 350 MHz family as `030-1733-00x`, and one 4dwm index row gives `030-1733-002` (see [the platform page](../../platforms/ip32/cpu-modules.md#part-numbers-and-factory-options-seen)). The stock list has no `030-1733` number. | established for the sheets' text; family inferred from two listings; `-002` unknown from one | O2+ data sheets 3104 and 3104a; bukosek O2 table (Bukošek, *SGI O2 - Hardware Collection*, "Processor options"; see the platform page); 4dwm index (the Library's disposition table for the missing 4dwm root, record 26) |
| The RM7000 upgrade needs IRIX 6.5.12 or later installed first. The shipped IP32 PROM tests for `0x27` from 4.14 on. | established (installation instructions); inferred for the PROM survey | 007-3998-003 p. 1; [prom-r5000.md](../../platforms/ip32/prom-r5000.md) |
| An owner reports 300 MHz RM7000 O2 modules ("hinv correctly outputs the CPU type (300MHz RM7000)", called pre-production in a reply) | unknown: user statements, no pasted print and no raw words; not a factory offering | comp.sys.sgi.marketplace `bssrdu$10pas$1@ID-22005.news.uni-berlin.de` (2003-12-30) |
| Bash and the Gentoo init scripts failed with illegal instruction, bus error and breakpoint traps on this module under Linux 2.6; a maintainer's explanation is the RM7000's fetch of several instructions and an exception for opcodes it dislikes even when not executed | observed as reports; the explanation is software expectation | `4687DCE2.8070302@gentoo.org`; linux-mips list `20070704192208.GA7873@linux-mips.org` |
| Count at half the pipeline clock | software expectation (Linux, NetBSD, IRIX calibration) | as the RM5271 page |
| Errata for the RM7000A | unknown. Drivers cite errata 31 and 38 (Linux `arch/mips/mm/c-r4k.c:909-935`, OpenBSD `sys/arch/mips64/mips64/context.S:80-100`); the documents are not held | software expectation |

## Cause register vector bit

A5 Table 11 (p. 41) puts IV at Cause bit 24 with IP[15:0] at 23:8. Linux's dedicated-vector bit is 23 (`arch/mips/include/asm/mipsregs.h:569`) and is enabled only for the RM52xx entry (`arch/mips/kernel/cpu-probe.c:1191-1198`), not for the RM7000. The data sheet's watch text says Cause[25:24] where Table 11 puts W2 at 26 and W1 at 25. Nothing on an O2 is shown to set either. The full reading is on [the platform page](../../platforms/ip32/cpu-modules.md#cause-vector-bit): bit 24 for this part by the data sheet, **established** for the table and **unknown** for use.

## Unknown

The factory strap word and Config; the module's board revision and the suffix of its part number; an IRIX hinv for a 350 MHz module; the family manual's CP0 and CACHE tables; Info and the imprecise-error registers' contents; every reset value.
