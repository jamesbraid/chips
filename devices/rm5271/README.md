# RM5271: the QED processor on the O2's 300 MHz module

This page records what is known of the QED RM5271 as fitted to the O2's 300 MHz module (SGI marketing name "RM5200", part `030-1493-001`): the identity words, the caches, the clock and strap codes, and the places where the data sheet, the public drivers and the listings disagree. It sits beside [devices/r5000](../r5000/README.md), which covers the R5000 line the RM5271 extends, and [the O2 CPU module page](../../platforms/ip32/cpu-modules.md), which compares the four O2 modules and settles the conflicts that cross parts. Ratings are the six the platform page defines (established, observed, software expectation, inferred, approximation, unknown).

No raw Config word from a running RM5271 O2 is held, so every Config field below is a reading, not a read.

## Sources

- QED, *RM5271 Microprocessor with External Cache Interface*, document revision 1.3 (February 2000), RM5271-DS0012000001, 24 pages. Cited "DS" by page. It has no PRId, Config, FCR0, reset-value or CACHE operation table; it points to the RM5200 family manual for them, which is not held.
- SGI 007-3998-002 and 007-3998-003 (module upgrade instructions), the O2+ data sheets 3104a and 3104.
- Listings and boot prints named per row. Public drivers: Linux `db2ddb871435`, OpenBSD `2df91d80c104`, NetBSD `07004b2a9dac`.
- The O2 PROM and IRIX IP32 kernel readings in [prom-r5000.md](../../platforms/ip32/prom-r5000.md) and the CRIME workspace's R5000 kernel page.

## Identity

| Fact | Rating | Source |
|---|---|---|
| The O2 module's processor reports PRId implementation byte `0x28`. An O2 with an old PROM prints `Not supported CPU type. PRid<impl>=0x28` when the module is fitted. | observed | linux-mips list, `46D3ABA1.4070907@gentoo.org`, 2007-08-28 (quotes the PROM's console text, which carries the `0x28`); `46CFF67B.9050101@gentoo.org`, 2007-08-25 (the same owner's first report of the refusal, without the number) |
| PRId low byte `0xa0` (revision 10.0). IRIX prints `CPU: MIPS R5000 Processor Chip Revision: 10.0` and `FPU: MIPS R5000 Floating Point Coprocessor Revision: 10.0` with `1 300 MHZ IP32 Processor`. OpenBSD prints `PMC-Sierra RM52X0 CPU rev 10.0 300 MHz with RM52X0 FPC rev 10.0` from the implementation byte of PRId and of FCR0, so both implementation bytes are `0x28`. Raw PRId low 16 bits `0x28a0` and FCR0 low 16 bits `0x28a0` follow from the two prints. | observed (the prints). The raw words are derived: the revision byte is the major nibble then the minor nibble in both drivers (OpenBSD `sys/arch/mips64/mips64/cpu.c:140-142` for the split, `:175` for the CPU name and `:294-295` for `RM52X0 FPC`). Bits 31:16 are not printed: unknown | IRIX hinv in comp.sys.sgi.hardware, `3A79BB3B.56D9904E@NOSPAMhome.com` (2001-02-01) and at least a dozen more listings from 1999-11-13 (`382CBF54.969C6234@sunny.er.usgs.gov`) to 2004-05-12; OpenBSD porting log part 4 (a boot of a kernel built 2007-04-25, on a 640 MB O2) |
| IRIX names the part R5000 because its kernel rewrites implementation `0x28` to `0x23` in the copy of PRId and FCR0 it keeps and prints; the revision is kept. An SGI engineer's answer to the question "why not QED RM5200" is that the kernel engineer wrote the string that way, and that the module is a QED RM5200. | established for the kernel behaviour (binary reading in the CRIME workspace); observed for the answer | CRIME workspace R5000 kernel page; comp.sys.sgi.hardware `3A7A765B.9020506@brussels.sgi.com` (2001-02-02) |
| SGI's own documents name the 300 MHz upgrade "R5000 class (RM5271)". SGI's press and data sheets call it "RM5200". | established for the names. That the die is an RM5271 and not another RM52xx part: inferred (the data sheet says its CP0 is logically identical to the RM5200) | 007-3998-003 p. 3; O2+ data sheet form 3104a; DS pp. 5, 8 |
| `0x28` is the RM52xx family byte in Linux (`PRID_IMP_NEVADA`, `arch/mips/include/asm/cpu.h:90`), OpenBSD (`MIPS_RM52X0`) and NetBSD (`MIPS_RM5200`); a Cobalt Qube prints `CPU revision is: 000028a0` and `FPU revision is: 000028a0` | software expectation; the Cobalt prints are observed for that machine, which is not an O2 | linux-mips list, `20060217191937.GA20521@deprecation.cyrius.com` |
| PRId bits 31:16 | unknown. Zero on every word printed by an RM52xx board | none |

## Config fields

| Fact | Rating | Source |
|---|---|---|
| IC bits 11:9 = 3 and DC bits 8:6 = 3 (32 KB each). IRIX hinv prints `Instruction cache size: 32 Kbytes` and `Data cache size: 32 Kbytes`, and the IP32 kernel sizes the primaries as `0x1000 << Config[11:9]` and `0x1000 << Config[8:6]` for implementation `0x23` and `0x28`. | observed for the printed sizes. The field values are inferred: the kernel formula is established (binary reading), the link from print to field assumes the kernel's value is the one printed | same listings; CRIME workspace R5000 kernel page |
| Secondary: SC bit 17 = 0 (present) and SS bits 21:20 = 1 (1 MB). The kernel returns `0x80000 << Config[21:20]` when SC is clear and IRIX hinv prints `Secondary unified instruction/data cache size: 1 Mbyte on Processor 0` in at least a dozen distinct posts. The data sheet says Config[21:20] are mode bits 17:16 (module-supplied identifiers). | inferred. The size is observed; the field value follows from the formula | listings above; DS p. 12 Table 4; CRIME workspace R5000 kernel page |
| EC, EP, SE, K0 and every other field | unknown. No listing prints Config. The stock PROM forces K0 to 3 and the kernel sets SE; neither reads EC or EP | [prom-r5000.md](../../platforms/ip32/prom-r5000.md) |
| A raw Config word | unknown. Settled by a Linux or NetBSD boot with a Config print, or a PROM CP0 dump, on an RM5200 O2 | none |

## Clock and strap codes

| Fact | Rating | Source |
|---|---|---|
| SysClock is 100 MHz, supplied on the module by a crystal and a PLL chip. The pipeline clock is 300 MHz, multiplier times 3. | inferred. The 100 MHz is a first-hand third-party report (the article's author re-programmed the module); times 3 follows by division. Repository grade: unknown, a report alone | the 600 MHz article (SGI Depot, 2003-11-16) |
| The mode stream bits that carry the multiplier are 5, 6, 7 and 20 (bit 12 enables the external cache). For times 3 the data sheet's code is bits 7:5 = `001` with bit 20 = 0. The data sheet defines a 256-bit stream with bits 255:22 reserved, so bit 25 (which the 600 MHz article says enables the RM7000C's on-chip secondary) has no meaning on the RM5271; the article also calls the stream 32 bits. | DS Table 4 established for the encoding; the stream value inferred | DS p. 12; the 600 MHz article |
| A 4.5 multiplier from a 66.67 MHz clock | not supported. 66.67 MHz is CRIME's own 1X clock and the CRIME timer rate, not a processor clock; see [the conflict on the platform page](../../platforms/ip32/cpu-modules.md#sysclock-divisors-against-the-6667-mhz-o2-clock) | CRIME 1.5 pp. 2-8, 5-12 |
| The stream comes from a Xilinx XC1765E-class serial PROM in an eight-lead small-outline package, soldered | unknown: one owner's report, no capture; a photograph of the part with its markings legible would settle it | the 600 MHz article; see also [cpu-module-connector.md](../../platforms/ip32/cpu-module-connector.md) |
| The 300 MHz module's secondary cache runs at 100 MHz | unknown: one user's statement quoted in a reply, no capture. It agrees with 300 MHz divided by 3 | comp.sys.sgi.hardware, `hq5Lc.4952$iK.795@newsread2.news.atl.earthlink.net` (2004-07-20) |
| Voltages: VccInt 2.5 V and VccIO 3.3 V | established for the part (data sheet first page). That the module makes the core voltage with its own regulator is unknown: one owner's report | DS p. 1; the 600 MHz article |
| The data sheet's SysClock range for the 300 MHz bin, 33.3 to 120 MHz, admits 100 MHz | established | DS p. 17 |

## Caches and TLB

| Fact | Rating | Source |
|---|---|---|
| L1: 32 KB instruction and 32 KB data, two-way, 32-byte lines, 24-bit physical tag | established for the part; observed for the module as hinv sizes | DS p. 7; listings |
| L2: external, direct mapped, 32-byte line, block write-through, 1 MB on the module. The data sheet's text says 512 KB or 2 MB and its Table 3 says 512 KB, 1 MB or 2 MB. | 1 MB observed (at least twelve distinct listings; the OpenBSD log says "300MHz RM5200 processor with 1MB of L2 cache"; O2+ data sheet 3104a). The data sheet conflict is resolved for the module by that | DS pp. 1, 8, 9 |
| No tertiary cache | established for the part | DS pp. 1, 8 |
| TLB: 48 pairs, 4 KB to 16 MB pages. IRIX sets 48 entries for `0x28`. | established (data sheet); software expectation (kernel) | DS pp. 1, 6; CRIME workspace R5000 kernel page |
| Table 3's index and tag bit ranges (virtual 11:0, physical 31:12, secondary 20:0 and 53:19) | inconsistent with the same data sheet (a 16 KB way needs 14 index bits, 53 exceeds a 36-bit address). Do not use. | DS pp. 7, 9 |

## Modules, options and software

| Fact | Rating | Source |
|---|---|---|
| SGI part `030-1493-001`, "300MHZ O2 CPU MODULE, RM5200". An owner reports "030-1493-001 C" and a different layout from the 600 MHz article's photographs. The bare-board fabrication number in the article is `034-1451-004` rev A. | observed (printed strings) | stock list `a47377f9.0401261309.38ca70ab@posting.google.com` (2004-01-26); `Xns92545876EBC21magadogfbgorg@207.172.3.55` (2002-07-23); `157ea0hsk4ef9n3b5mufp14odt26jhnqce@4ax.com` (2004-05-16) |
| The module is L-shaped; earlier R5000 modules were L-shaped or rectangular | established | 007-3998-002, -003 |
| PROM: 4.11 and later accept `0x28`; the earliest 300 MHz listing is PROM 4.12 and the others run 4.13 to 4.18 | observed for the listings; software expectation for 4.11 (survey, not read routine by routine) | [prom-r5000.md](../../platforms/ip32/prom-r5000.md) |
| IRIX 6.3 needs the release that includes the R10000 and the 6/99 patches; IRIX 6.5 needs its overlay | established | 007-3998-003 printed pp. 3-4 |
| Linux and OpenBSD run an R5000 kernel unchanged on the module | observed for the OpenBSD boot above; the Linux/MIPS maintainer's "it will just work" is a statement, not a run | linux-mips list `20070825175712.GA7381@linux-mips.org`; OpenBSD porting log part 4 |
| SysClock, PLL and the clock-doubled Count: Linux reports twice the Count rate as the CPU clock (Linux `arch/mips/sgi-ip32/ip32-setup.c:66-74`, calibrating Count against the CRIME timer) | software expectation | Linux |
| Errata for the RM5271 | unknown. OpenBSD installs the R5000 TLB-miss workaround on RM52xx and its idle loop flushes writes before WAIT, citing an erratum (`sys/arch/sgi/sgi/machdep.c:544-559`, `sys/arch/mips64/mips64/context.S:80-100`). The errata documents are not held. | software expectation |

## Unknown

The strap word and Config of the factory module; PRId bits 31:16; every reset value; the Count rate as hardware (half the pipeline clock is what Linux, NetBSD and the IP32 kernel assume); the RM5200 family manual's CP0 and CACHE tables. The routes are on the platform page.
