# R10000 family processor identity

This page covers the identity word the MIPS R10000 family reports, the revision rule that tells an R14000 from an R16000, and the Config fields that set the secondary cache size and line. It is the processor's own register contract as far as public software describes it, not a chip in the SGI system. The constants are in [devices/r10000_identity/registers.toml](registers.toml), generated to [devices/r10000_identity/registers.md](registers.md).

Also searched as: R10000, R12000, R12000A, R14000, R14000A, R16000, R16000A, PRId, processor revision, FIR, FCR0, floating-point implementation register, R10010/R12010/R14010/R16010, Config0, hinv CPU line.

The family covers the R10000, R12000, R14000 and R16000. Nothing here was read from silicon or from a running machine except the one printed capture named below.

## Short answers

| Question | Answer | Rating |
|---|---|---|
| PRId implementation byte per part | R10000 `0x09`, R12000 `0x0e`, R14000 and R16000 `0x0f` | established (Linux `cpu.h`; NEC UM4 for the R12000) |
| Which `0x0f` revisions are R16000 | major nibble 3 or more (raw `0x0f30` and up); printed IRIX major is raw minus 2 | established (Linux; `hinv` read) |
| PRId low 16 bits per part and machine | [the table below](#prid-words-by-part-as-the-printed-revisions-imply-them-inferred); raw prints exist only for R12000 2.3 (O2), R12000 3.5 (Origin 200), R14000 1.4 and 2.4 (Linux posts) and the IP35 PROM's `f50` on a 1.0 GHz Tezro | inferred except those prints |
| R14000 revision 1.4 | raw `0x0f14` (Linux posts, 2017); `hinv` prints it as 1.4 because the major-minus-2 rule applies only to major 3 and up | established for the post, inferred for other 1.4 parts |
| FIR (floating-point implementation word) | the implementation byte stays `0x09` on the R12000 (NEC UM4); `0x0900` raw on an O2 R12000 2.3 and an Origin 200 R12000 3.5. No raw FIR is held for the R10000, R14000 or R16000 | established for those two prints, otherwise unknown |
| FIR for the R14000 500 MHz part | unknown; settled by a raw CP1 read on that part | unknown |
| Is an "A" part a separate revision | The R12000A differs by the three mode fields and the 9-bit syndrome register ([R12000A page](../r12000a_variant/README.md)). No shipped `hinv`, kernel or PROM names an A part and no revision byte is reserved to it. The 400 MHz O2+ module is the one SGI calls R12000A and prints R12000 3.5. Which revisions of the R12000, R14000 and R16000 are A parts is unknown | established for the manual, unknown for the mapping |
| Did some machines ship only A parts | The O2+ data sheet lists only the R12000A at 400 MHz (and the RM7000A); no other machine's documents separate them | established for the O2+ data sheets, unknown otherwise |
| Config fields per part | SS (bits 18:16) sets the secondary size, SB (bit 13) the line, SysClkDiv bits 12:9, SCClkDiv bits 21:19, and on the R12000 and later DSD at bit 24 | SS and SB established (Linux, NEC UM4); the rest established for the R12000 and R12000A by NEC UM4 appendices B and C, inferred for later parts |
| O2 R12000 cache sizing | 32 KB primaries, 1 MB secondary at 270 and 300 MHz (revisions 2.1 to 2.5), 2 MB at 400 MHz (3.5); firmware names the L2 line 64 bytes; see [the O2 section](#r12000-and-r12000a-modules-in-the-o2) | observed |
| O2 module identity words, straps, sizes, part numbers | [O2 CPU modules](../../platforms/ip32/cpu-modules.md) | see that page |
| O2+ never shipped with an R5000 at 200 MHz or an R10000 at 195 MHz | Neither the O2+ guide 007-4486-001 nor the 2001-08-14 announcement says so. The guide mentions only RM7000-class and R12000-class workstations, and the announcement names only the 350 MHz RM7000A and 400 MHz R12000A; the 3104a data sheet also lists a 300 MHz RM5200 | established for what the documents say, inferred for "never shipped" |

## Sources and grades

- Linux 6.6 (tag `v6.6`) `arch/mips/include/asm/cpu.h`, `arch/mips/include/asm/mipsregs.h`, `arch/mips/kernel/cpu-probe.c` and `arch/mips/mm/c-r4k.c`. Read for this page at the tag. A later verification pass re-read the same code at the pinned `linux` submodule commit (`c339f4010dea`): `cpu.h` lines 60 to 77 and 229, `cpu-probe.c` lines 1236 to 1251, `c-r4k.c` lines 1069 to 1083 and 1509 to 1517, and `mipsregs.h` lines 670 to 673. They match. A public driver file is established for what the driver does. A driver shows what software expects, so a driver fact is a statement about software, not a measurement of the chip.
- NYCBUG dmesgd record 5290, a NetBSD boot log of an O2 with an R12000, from the public archive at `dmesgd.nycbug.org` (re-read in the retained copy of the page). A printed boot line is established for the text it prints.

The MIPS R10000 manual and the NEC VR10000/VR12000 manual are the usual owner of the Config fields. Where this page cites them (the NEC fourth edition, "NEC UM4", appendices B and C), it says so; otherwise a claim rests on the two sources above. No manual for the R14000 or R16000 is held.

## Identity word (CP0 PRId)

- The implementation byte is bits 15:8. The R10000 is `0x09`, the R12000 is `0x0e`, and the R14000 and R16000 both use `0x0f`. Established (Linux `cpu.h`).
- The revision byte is bits 7:0, read as a major and a minor nibble. Established (Linux `PRID_REV_MASK`).
- Under implementation `0x0f`, a revision whose major nibble is 3 or more is an R16000. A major of 2 or less is an R14000. Established (Linux `cpu-probe.c`). So a revision `3.0` word reads as an R16000, and `2.4` reads as an R14000. These are raw words. OpenBSD prints an R16000 revision with two subtracted from the major nibble, so a printed R16000 revision is not a raw word; see [devices/r16000/README.md](../r16000/README.md).
- The driver's name table uses only the implementation byte and this revision rule. It has no separate name for any "A" part. Established for Linux. Whether IRIX or the system firmware prints a different name was not checked here.

Bits 31:16 of PRId are outside the fields these sources test. Raw full words are known from published Linux boot captures, which print
the register unmodified (`PrId  : %08x` and `CPU revision is: %08x`): an R14000 revision 1.4 on an Origin-class machine printed
`00000f14` in two postings of 2017 on the linux-mips list, and an Octane R14000 revision 2.4 printed `00000f24` in a 2019 posting that also
printed the floating-point word as `00000900`. So bits 31:16 read zero on both (**inferred**: the words are as printed on those two machines, taken from a project research note, and the postings' message identifiers are unrecorded). A generalisation to other R14000 revisions or to the R16000 is also inferred, and no raw read exists from a C-brick or a Tezro. The postings were not re-fetched for this page (the mail archive was unreachable); a recorded message identifier would let the prints be graded on their own.

## How IRIX `hinv` turns the identity words into text (established, IRIX 6.5.30 `/sbin/hinv`)

Read in full from the shipped 6.5.30 `hinv` program (n32, sha256 `4f430d6c4da73656...`). Every address below is in that file.

- The lookup (`0x10008e94`) builds the key `implementation << 8 | major << 4 | minor` from PRId bits 15:0 and walks a table of `{name, lower bound}` records from the top, returning the first record whose bound the key reaches. The CPU table is at `0x100116d8`: bound `0x1000` (the name at `0x10010bf0` is R8000), `0x0f30` R16000, `0x0f00` R14000, `0x0e00` R12000, `0x0900` R10000, then the older parts. The FPU table is at `0x10011780` with the same bounds and the names R8010, R16010, R14010, R12010 and R10010. There is no entry for an "A" part.
- The CPU printer (`0x10008f00`) prints the revision as `major.minor` straight from PRId bits 7:4 and 3:0, except under implementation `0x0f`, where a major of 3 or more prints as major minus 2 (`sltiu` against 3 at `0x10008fa8`, `addiu -2` at `0x10008fb0`). So a printed R16000 `3.0` is the raw revision byte `0x50`, and a printed R14000 can only be major 1 or 2.
- The FPU printer (`0x10008fbc`): when the FPU word's implementation is `0x09` and the CPU's implementation is `0x0e` or `0x0f`, the lookup key takes the CPU's implementation and keeps the FPU's own revision byte (`0x10009038` to `0x10009098`). An R12000, R14000 or R16000 whose floating-point word still says `0x09` therefore prints as an R12010, R14010 or R16010, with the FPU's own revision (`0.0` for the raw word `0x0900`).

Which kernel code hands `hinv` the words (see the notes after the table) was not re-read for this page.

## PRId words by part, as the printed revisions imply them (inferred)

The implementation byte and the printing rule above give the raw PRId low 16 bits of each part from the revision a `hinv` listing prints. This is **inferred** for every row: it applies the established print rule to a printed revision, and the kernels of the Indigo2 IMPACT (IP28) and O2 (IP32) were not read to confirm they hand `hinv` the raw word. Machine columns come from published `hinv` postings, collected secondhand for this section and not re-cited by message identifier here (settle by citing them; see Unknown below). Rows with a raw word printed by software are marked.

| Part and printed revision | PRId low 16 bits | Seen printed on | Raw word printed by software |
|---|---|---|---|
| R10000 2.4, 2.5, 2.6, 2.7 | `0x0924`, `0x0925`, `0x0926`, `0x0927` | Indigo2 IMPACT, O2, Octane, Origin 200 | none |
| R10000 3.1, 3.4 | `0x0931`, `0x0934` | Octane, Origin 200, Origin 2000, Onyx2, O2 (3.4) | none |
| R12000 2.1, 2.3, 2.5 | `0x0e21`, `0x0e23`, `0x0e25` | O2, Octane, Origin 200, Origin 2000, Onyx2 | `0x0e23` on an O2 (NetBSD print, above) |
| R12000 3.3, 3.5 | `0x0e33`, `0x0e35` | Octane, Octane2, Origin 2000, Onyx2, Origin 3000, O2 (3.5) | `0x0e35` on a 360 MHz Origin 200 (Linux print, below) |
| R14000 1.4 | `0x0f14` | Origin 2000, Onyx2 (500 MHz) | none |
| R14000 2.3, 2.4 | `0x0f23`, `0x0f24` | 2.3: Fuel (500 MHz), Octane (550 MHz); 2.4: Octane and Octane2 (500, 600 MHz), Origin 300 (500, 600 MHz) | none held |
| R16000 2.1, 2.2, 3.0 | `0x0f41`, `0x0f42`, `0x0f50` | Origin 350, Onyx 350, Onyx4, Tezro | `f50` printed by the IP35 PROM on a 1.0 GHz Tezro ([R16000 page](../r16000/README.md)) |

Notes. The Fuel PROM and the Origin 300 PROM carry the R14000 revisions as `f23` and `f24` in their own printed CPU records, which agrees with the rows above (inferred; those PROM images were not re-read for this page). The floating-point word is `0x0900` for the two raw prints (O2 R12000 2.3, Origin 200 R12000 3.5). For every other part it is **unknown**: the Octane inventory path is reported to read the floating-point implementation register directly and to print `0.0` for the revision, and the Origin, Fuel and Tezro path to copy the CPU word into the FPU line, so those prints say nothing about the raw register (inferred; the kernel inventory code was not read for this page). A model of any of these parts presents `0x0900` as a labelled choice, not as a measurement.

## Printed identity on one O2

NYCBUG record 5290 prints, for an O2 with an R12000 booted from a NetBSD netboot:

- `MIPS R12000 CPU (0xe23) Rev. 2.3`, so the PRId low 16 bits were `0x0e23` on that machine. Established for that print.
- `with unknown FPC type (0x900) Rev. 0.0`, so the floating-point word was `0x0900`, revision byte zero. Established for that print. NetBSD had no name for that word, so its FPU table does not list it.
- `1024KB/64B 2-way set-associative write-back L2 data cache`. The size and the 64-byte line are the values as printed. Whether NetBSD took them from Config or from the firmware's component tree was not checked, so this capture does not establish which Config fields held those values.

One capture of one machine. It does not show what other revisions or clocks print.

## Secondary cache fields in Config

The Linux driver reads the secondary cache from Config for every family member through the same case list (R10000, R12000, R14000 and R16000):

- Size: bits 18:16 (the SS field). The size is `512 KB << SS`, so SS 0 is 512 KB, SS 1 is 1 MB, SS 2 is 2 MB and SS 3 is 4 MB. Established (Linux `c-r4k.c` and `mipsregs.h`).
- Line: bit 13 (the SB bit). The line is `64 << SB` bytes, so 64 bytes when SB is 0 and 128 bytes when SB is 1. Established (Linux `c-r4k.c` and `mipsregs.h`).
- Associativity: the driver sets two ways for every family member. Established (Linux `c-r4k.c`).

The driver applies these fields to the R16000 with no separate case. That is a software expectation. No capture of an R16000 line size was checked here.

## Unknown, and what would settle it

- **Which revision each part and clock prints.** The revision list per part comes from public `hinv` postings. For the O2 modules the postings are cited by message identifier in [the O2 section below](#r12000-and-r12000a-modules-in-the-o2); the machine columns of the table above were collected secondhand and have no message identifiers here. Settled by citing the postings with their message identifiers.
- **Whether the R12000 revision 3 parts have a secondary-cache syndrome field in performance control 0, and whether any system software reads it.** Not checked. Settled by the processor manual section for those revisions and by reading the IRIX kernel's cache-error path.
- **Floating-point word for the R16000 and for parts other than the one O2 print.** No raw R16000 FPU word was read. Printed FPU names and revisions for the 1.0 GHz R16000 are in [devices/r16000/README.md](../r16000/README.md); they come from firmware display data, and the two prints disagree. Settled by a Linux or BSD boot line that prints the FPU revision from a raw read on that part.
- **Config fields other than SS and SB** (the clock-ratio fields, K0, and the mode bits). No Linux or BSD print of them was checked. Settled by a raw Config read or a boot line that prints it, per part.
- **Refused uncached stores, CACHE operation differences, TLB register widths and partial-word loads per part.** The R10000 manual covers the R10000. The other parts are not covered here. Settled by the owning processor manual for each part, or by a register readback on the part.

## R12000 and R12000A modules in the O2

This section adds what real O2s print for the R12000 modules and what the evidence says about their clocks and mode bits. The four O2 modules (RM5271, RM7000A, R12000, R12000A) are compared on [the O2 CPU module page](../../platforms/ip32/cpu-modules.md), which also settles the conflicts that cross parts. Ratings are the six defined there (established, observed, software expectation, inferred, approximation, unknown). No raw Config word from an O2 R12000 is held.

Sources: NEC, *VR10000 Series 64-/32-bit Microprocessor User's Manual*, fourth edition, March 2001, U10278EJ4V0UM00 ("NEC UM4"; appendices B and C are the R12000 and R12000A differences) and the first-edition data sheet U12703EJ1V0DS00; SGI, *CRIME 1.5 Specification*, revision 0.3 (2 June 1997) ("CRIME 1.5"); SGI notice 007-4323-001 and the O2+ data sheets; the listings named per row.

| Fact | Rating | Source |
|---|---|---|
| IRIX hinv on an O2 prints `CPU: MIPS R12000 Processor Chip Revision: 2.3` with `FPU: MIPS R12010 Floating Point Chip Revision: 0.0`, `Secondary unified instruction/data cache size: 1 Mbyte on Processor 0` and 32 Kbytes of each primary cache, at 270 MHz (PROM 4.12 on 1999-12-09, 4.13 on 2000-03-29 and 2002-08-16, 4.15 on 2001-12-03) and at 300 MHz (PROM 4.13 on 2000-04-18, 4.14 on 2001-01-09, 4.16 on 2003-05-11, 4.17 on 2004-06-21) | observed | comp.sys.sgi.admin `384FC7CF.8BA604AC@akhphd.au.dk`, `38E1A2D1.356014BB@staff.met.co.nz`, `3A5B10A2.530D01BE@iag.uni-stuttgart.de`; comp.sys.sgi.marketplace `3D5D1015.5090801@tin.it`, `38FC84CE.623F1DD4@madness.net`, `7f0efdca.0305111349.58c8182d@posting.google.com`; comp.sys.sgi.hardware `3C0C0B49.E9CEBACA@bigredswitch.co.uk`; `C94F931D92788D4EBD498B740AA5F7E106B0AB@dcsher01.tranzyme.com` |
| One 300 MHz listing prints revision 2.1 (posted 1999-05-23, no PROM or cache line); one listing prints revision 2.5 at 250 MHz with 1 Mbyte, PROM 4.18 and IRIX 6.5.22f (posted 2004-01-12 by a reseller) | observed as printed text. The 2.5 listing is one seller's post and was not corroborated | comp.sys.sgi.hardware `7i8cm4$slc$1@nnrp1.deja.com`; comp.sys.sgi.marketplace `M8IMb.4882$eq.492@bignews6.bellsouth.net` |
| The 400 MHz module prints `Revision: 3.5`, `2 Mbytes` of secondary cache and 32 Kbytes primaries (PROM 4.14 on 2001-12-17, where the clock prints as 401 MHz; 4.13 on 2003-07-15 at 401; 4.18 on 2003-06-18, 2004-12-13 and 2005-08-17) | observed | comp.sys.sgi.marketplace `Pine.SUN.3.96.1011217191539.10328F-100000@eskimo.com`; comp.sys.sgi.hardware `bf16l3$gji$1@grandcanyon.binc.net`, `3EF0B387.A9B7D1E0@machtnix.net`, `Xonvd.36522$up1.5166@text.news.blueyonder.co.uk`, `43037C7A.5ECE561B@baigar.de` |
| The PROM's own `hinv` of a 300 MHz module prints `Processor: 300 Mhz R12000, with FPU`, 32 Kbytes of each primary cache and `Secondary cache size: 1024 Kbytes` | observed | comp.sys.sgi.marketplace `66ce502.0112310816.a225ccb@posting.google.com` (2001-12-31) |
| NetBSD on a 2.3 module prints `MIPS R12000 CPU (0xe23) Rev. 2.3 with unknown FPC type (0x900) Rev. 0.0`, `64 TLB entries`, `32KB/64B 2-way set-associative L1 instruction cache`, `32KB/32B ... write-back L1 data cache` and `1024KB/64B 2-way ... L2 data cache`. The L2 numbers come from the firmware's component tree, not Config. | observed for the print; the L2 line inferred as Config SB = 0 | NYC*BUG dmesgd record of 2020-01-03 |
| A 360 MHz R12000 revision 3.5 in an Origin 200 prints `CPU revision is: 00000e35` and `FPU revision is: 00000900`. Same printed revision as the 400 MHz O2 module, different machine. | observed for the Origin 200; inferred for the O2 module's raw word | linux-mips list `20050305150227.GA27220@spartan.ac.BrockU.CA` (2005-03-05) |
| PRId implementation `0x0e` against NEC's figure showing `0x09`: the O2 reads `0x0e`. NEC's text gives `0x09` for the R10000 only, and the FCR0 implementation byte stays `0x09` on the R12000. | observed (O2 print) | NEC UM4 pp. 229, 281; NetBSD print above |
| No RM5271, RM7000A or R12000 module's SysClock is 66.67 MHz, the CRIME clock. CRIME 1.5 gives 66.67 MHz as CRIME's own 1X clock (§2.2.2, p. 2-8), lists processor bus clocks of 87.5, 97.5, 90, 100, 100 and 100 MHz for 175, 195, 225, 250, 300 and 400 MHz processors (Table 5-2, p. 5-12) and the SysClkDiv codes 3, 4 and 5 for dividers 2, 2.5 and 3 (Table 8-1, p. 8-5). NEC tables give 100 MHz at divider 3 and 300 MHz, and 100 MHz at divider 4 and 400 MHz (UM4 Table B-1 p. 346, Table C-1 p. 357). | established for the tables. Inferred for the shipped modules: 300 MHz uses divider 3 (SysClkDiv `0101`), 400 MHz uses divider 4 (`0111`); the 270 MHz module has no row (90 MHz at divider 3 reuses the 225 MHz row's clock, 67.5 MHz at divider 4 is the other legal reading): unknown | CRIME 1.5; NEC UM4 |
| SCClkDiv: CRIME 1.5 recommends code 2 (divider 1.5). That is 200 MHz at 300 MHz and 266.7 MHz at 400 MHz (UM4 Tables B-2, C-2), above the 200 MHz SSRAM limit in the first-edition data sheet (p. 1), so the 400 MHz module probably uses code 3. | inferred | CRIME 1.5 p. 8-5; NEC UM4 pp. 346, 357 |
| The CRIME 1.5 reference mode word has SCBlkSize 1 (32 words), SCSize 1 (1 MB), bits 24:22 reserved zero and a 64-bit serial ROM on the CPU board, with the ROM said to be programmed per speed so each processor gets its divisors. That predates the R12000's DSD bit. | established for the document; the shipped modules' words unknown | CRIME 1.5 pp. 8-2 to 8-5 |
| DSD: Config[24] is a boot-selected read-only mode bit and Status[24] turns it on in kernel mode (UM4 pp. 181-183, 347). OpenBSD sets Status.DSD for every R12000 O2 (`sys/arch/sgi/sgi/ip32_machdep.c:151-156`; `SR_DSD` at `sys/arch/mips64/include/mips_cpu.h:61`) and its author wrote that R12000 systems should run with it set all the time (OpenBSD porting log part 4, 2007-04-23). No module's Config[24] is printed. | Status.DSD set by a guest: software expectation. The module's Config[24]: unknown | as stated |
| An OpenBSD boot of an O2 R10000 revision 2.7 at 195 MHz prints `cpu0: cache L1-I 32KB D 32KB 2 way, L2 1024KB 2 way`, taken from Config IC, DC and SS (`sys/arch/mips64/mips64/cache_r10k.c:66-80`). | observed for that R10000 module; not an R12000 print | NYC*BUG dmesgd record of 2013-01-08 |
| SGI part numbers: `030-0994-001` (270 MHz R12000 for the O2), `030-0993-001` (300 MHz R12000 for the O2), `030-1529-004` (400 MHz for the O2, 2 MB). The R12000A upgrade needs a replacement CPU support bracket (007-4323-001 p. 1). | family inferred for each (the stock list, the bukosek O2 table and the 4dwm index); `-001` inferred for `030-0994-001` and `030-0993-001` (stock list and index); `-004` inferred for `030-1529-004` (stock list and index); `-003` has one source. The list names no processor for `030-1529-004`, and the 4dwm index says R12000A for it. Established for the notice | stock list `a47377f9.0401261309.38ca70ab@posting.google.com` (2004-01-26); bukosek O2 table (Bukošek, *SGI O2 - Hardware Collection*, "Processor options"); 4dwm index (the Library's disposition table for the missing 4dwm root, records 21, 22, 27, 28) |
| R12000A: SGI's O2+ data sheet names the 400 MHz part R12000A; IRIX prints it as R12000 revision 3.5. NEC's A part adds a 9-bit syndrome field and divider code `1100`, reserved on the R12000 (UM4 pp. 346, 357-358). Which revisions are A parts is not shown by any print. | established for the sheets; the mapping unknown | O2+ data sheets 3104, 3104a; NEC UM4 |
