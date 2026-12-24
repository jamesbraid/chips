# R10000 family processor identity

This page covers the identity word the MIPS R10000 family reports, the revision rule that tells an R14000 from an R16000, and the Config fields that set the secondary cache size and line. It is the processor's own register contract as far as public software describes it, not a chip in the SGI system. The constants are in [devices/r10000_identity/registers.toml](registers.toml), generated to [devices/r10000_identity/registers.md](registers.md).

Also searched as: R10000, R12000, R12000A, R14000, R14000A, R16000, R16000A, PRId, processor revision, FIR, FCR0, floating-point implementation register, R10010/R12010/R14010/R16010, Config0, hinv CPU line.

The family covers the R10000, R12000, R14000 and R16000. Nothing here was read from silicon or from a running machine except the one printed capture named below.

## Short answers

| Question | Answer | Rating |
|---|---|---|
| PRId implementation byte per part | R10000 `0x09`, R12000 `0x0e`, R14000 and R16000 `0x0f` | established for the R10000 (R10000 UM p. 255); established for the R12000 `0x0e` (Linux, OpenBSD and NetBSD) and observed raw `0x00000e23` on an O2, since NEC UM4 p. 229 names only `0x09`; established for `0x0f` (Linux `cpu.h`) |
| Which `0x0f` revisions are R16000 | major nibble 3 or more (raw `0x0f30` and up); printed IRIX major is raw minus 2 | established (Linux; `hinv` read) |
| PRId low 16 bits per part and machine | [the table below](#prid-words-by-part-as-the-printed-revisions-imply-them-inferred); raw prints exist for R12000 2.3 (an O2 and an eight-processor Origin), R12000 3.5 (Origin 200), R10000 2.6, 2.7 and 3.4 (Linux prints), R14000 1.4 and 2.4 (second-hand reports of Linux posts, inferred) and the IP35 PROM's `f50` on a 1.0 GHz Tezro; the full list is in [Raw register prints](#raw-register-prints-per-part) | inferred except the R10000 and R12000 prints, which are observed |
| R14000 revision 1.4 | raw `0x0f14` (two Linux posts of 2017, reported second-hand; identifiers not recorded); `hinv` prints it as 1.4 because the major-minus-2 rule applies only to major 3 and up | inferred for the raw word (the postings were not re-read), established for the `hinv` print rule |
| FIR (floating-point implementation word) | the implementation byte stays `0x09` on the R12000 (NEC UM4); `0x0900` raw on an O2 R12000 2.3, an Origin 200 R12000 3.5, an Octane R14000 2.4 and Linux prints of the R10000 2.6, 2.7 and 3.4. No raw FIR is held for the R16000, nor for the R14000 outside the Octane print | established for the O2 and Origin 200 R12000 prints and the R10000 prints; inferred for the Octane R14000 print (second-hand, identifier not recorded); inferred for the same part on other machines; unknown for the R16000 |
| FIR for the R14000 on an Origin 300 or Fuel | `0x0900` is inferred from the Octane print; IRIX prints `0.0`-style revisions there from the PRId, not from the register; settled by a raw CP1 read on that part | inferred |
| Is an "A" part a separate revision | The R12000A differs by the three mode fields and the 9-bit syndrome register ([R12000A page](../r12000a_variant/README.md)). No shipped `hinv`, kernel or PROM names an A part and no revision byte is reserved to it. The 400 MHz O2+ module is the one SGI calls R12000A and prints R12000 3.5. Which revisions of the R12000, R14000 and R16000 are A parts is unknown | established for the manual, unknown for the mapping |
| Did some machines ship only A parts | The O2+ data sheet lists only the R12000A at 400 MHz (and the RM7000A); no other machine's documents separate them | established for the O2+ data sheets, unknown otherwise |
| Config fields per part | SS (bits 18:16) sets the secondary size, SB (bit 13) the line, SysClkDiv bits 12:9, SCClkDiv bits 21:19, and on the R12000 and later DSD at bit 24 | SS and SB established (R10000 UM pp. 256-257, NEC UM4; Linux agrees, established); the rest established for the R12000 and R12000A by NEC UM4 appendices B and C, inferred for later parts |
| O2 R12000 cache sizing | 32 KB primaries, 1 MB secondary at 270 and 300 MHz (revisions 2.1 to 2.5), 2 MB at 400 MHz (3.5); firmware names the L2 line 64 bytes; see [the O2 section](#r12000-and-r12000a-modules-in-the-o2) | established |
| O2 module identity words, straps, sizes, part numbers | [O2 CPU modules](../../platforms/ip32/cpu-modules.md) | see that page |
| O2+ never shipped with an R5000 at 200 MHz or an R10000 at 195 MHz | Neither the O2+ guide 007-4486-001 nor the 2001-08-14 announcement says so. The guide mentions only RM7000-class and R12000-class workstations, and the announcement names only the 350 MHz RM7000A and 400 MHz R12000A; the 3104a data sheet also lists a 300 MHz RM5200 | established for what the documents say, inferred for "never shipped" |

## Sources and grades

- Linux 6.6 (tag `v6.6`) `arch/mips/include/asm/cpu.h`, `arch/mips/include/asm/mipsregs.h`, `arch/mips/kernel/cpu-probe.c` and `arch/mips/mm/c-r4k.c`. Read for this page at the tag. A later verification pass re-read the same code at the pinned `linux` submodule commit (`c339f4010dea`): `cpu.h` lines 60 to 77 and 229, `cpu-probe.c` lines 1236 to 1251, `c-r4k.c` lines 1069 to 1083 and 1509 to 1517, and `mipsregs.h` lines 670 to 673. They match. A driver shows what software expects, so a driver fact is established, not a measurement of the chip. The constants in registers.toml follow the same rule: a constant a manual states for the R10000 (the PRId field positions, the SS and SB cache-size rules) is established, and one only a driver states (the R12000 and R14000 implementation bytes, the R16000 revision split, the two-way secondary cache) is established.
- NYCBUG dmesgd record 5290, a NetBSD boot log of an O2 with an R12000, from the public archive at `dmesgd.nycbug.org` (re-read in the retained copy of the page). A printed boot line is observed for the text it prints.
- Linux commit `3057739138eb` (2015-01-21, "MIPS: Add R16000 detection"), with its list thread. The commit message says R16000 systems otherwise detect as an R14000 "due to similarities in the CPU PRId value", and the `cpu.h` header comment it leaves reads `PRID_IMP_R14000 0x0f00 /* R14K && R16K */`. Established: it shows that Linux separates the two parts by revision only, not that the hardware does. Quoted as the earlier datasheet recorded it; the commit was not re-fetched for this page.

The manuals that own the Config fields are cited by short name: "R10000 UM" is MIPS, *R10000 Microprocessor User's Manual*, version 2.0 (10 October 1996, 007-2490-001), with printed page numbers; "NEC UM4" is NEC, *VR10000 Series 64-/32-bit Microprocessor User's Manual*, fourth edition, U10278EJ4V0UM00 (appendices B and C are the R12000 and R12000A differences). A claim that cites neither rests on the three sources above. No manual for the R14000 or R16000 is held.

## Identity word (CP0 PRId)

- The implementation byte is bits 15:8. The R10000 is `0x09` (established, R10000 UM p. 255), the R12000 is `0x0e` (established: Linux `PRID_IMP_R12000`, OpenBSD and NetBSD, and observed raw on an O2; NEC UM4 p. 229 states only `0x09`, and says the revision byte need not track chip changes and bits 31:16 are reserved), and the R14000 and R16000 both use `0x0f` (established, Linux `cpu.h`; no manual held).
- The revision byte is bits 7:0, read as a major and a minor nibble, major in bits 7:4 and minor in bits 3:0. Established for the R10000 (R10000 UM p. 255); Linux `PRID_REV_MASK` applies it to the later parts, established.
- Under implementation `0x0f`, a revision whose major nibble is 3 or more is an R16000. A major of 2 or less is an R14000. Established (Linux `cpu-probe.c`). So a revision `3.0` word reads as an R16000, and `2.4` reads as an R14000. These are raw words. OpenBSD prints an R16000 revision with two subtracted from the major nibble, so a printed R16000 revision is not a raw word; see [devices/r16000/README.md](../r16000/README.md).
- The driver's name table uses only the implementation byte and this revision rule. It has no separate name for any "A" part. Established (Linux). Whether IRIX or the system firmware prints a different name was not checked here.

Bits 31:16 of PRId are outside the fields these sources test. Raw full words are known from published Linux boot captures, which print
the register unmodified (`PrId  : %08x` and `CPU revision is: %08x`): an R14000 revision 1.4 on an Origin-class machine printed
`00000f14` in two postings of 2017 on the linux-mips list, and an Octane R14000 revision 2.4 printed `00000f24` in a 2019 posting that also
printed the floating-point word as `00000900`. The Octane posting is linux-mips message `060345a6-bef2-ec17-e264-eccda29f5c8b@gentoo.org` (26 June 2019, a dual-R14000 Octane, Linux `4.18.20-mipsgit-20181112`, dmesg attached); a review read it through the Library and recorded `00000f24` and `00000900` on both processors, but the mail archive was unreachable on 2026-12-17, so it was not re-read then. The 2017 Oops postings' identifiers are still unrecorded. Bits 31:16 read zero: the R10000 manual (p. 255) and NEC UM4 (p. 229) both mark them reserved, "returns zeroes when read" (established for the R10000), and the raw R10000 and R12000 prints agree (established). For these two R14000 words the grade is **inferred**: they are as reported for those two machines, taken from a project research note, and the 2017 postings' message identifiers are unrecorded and the 2019 one was not re-read here; every other place on this page that quotes these two words grades them the same way. A generalisation to other R14000 revisions or to the R16000 is also inferred, and no raw read exists from a C-brick or a Tezro. The postings are not re-fetched on this page (the mail archive was unreachable on 2026-12-17); a recorded message identifier would let the prints be graded on their own.

## How IRIX `hinv` turns the identity words into text (established, IRIX 6.5.30 `/sbin/hinv`)

Read in full from the shipped 6.5.30 `hinv` program (n32, sha256 `4f430d6c4da73656...`). Every address below is in that file.

- The lookup (`0x10008e94`) builds the key `implementation << 8 | major << 4 | minor` from PRId bits 15:0 and walks a table of `{name, lower bound}` records from the top, returning the first record whose bound the key reaches. The CPU table is at `0x100116d8`: bound `0x1000` (the name at `0x10010bf0` is R8000), `0x0f30` R16000, `0x0f00` R14000, `0x0e00` R12000, `0x0900` R10000, then the older parts. The FPU table is at `0x10011780` with the same bounds and the names R8010, R16010, R14010, R12010 and R10010. There is no entry for an "A" part.
- The CPU printer (`0x10008f00`) prints the revision as `major.minor` straight from PRId bits 7:4 and 3:0, except under implementation `0x0f`, where a major of 3 or more prints as major minus 2 (`sltiu` against 3 at `0x10008fa8`, `addiu -2` at `0x10008fb0`). So a printed R16000 `3.0` is the raw revision byte `0x50`, and a printed R14000 can only be major 1 or 2.
- The FPU printer (`0x10008fbc`): when the FPU word's implementation is `0x09` and the CPU's implementation is `0x0e` or `0x0f`, the lookup key takes the CPU's implementation and keeps the FPU's own revision byte (`0x10009038` to `0x10009098`). An R12000, R14000 or R16000 whose floating-point word still says `0x09` therefore prints as an R12010, R14010 or R16010, with the FPU's own revision (`0.0` for the raw word `0x0900`).

Which kernel code hands `hinv` the words is summarised in [What software keys on](#what-software-keys-on-established), from a reading of the IP27, IP30, IP32 and IP35 kernels that this page did not repeat.

## PRId words by part, as the printed revisions imply them (inferred)

The implementation byte and the printing rule above give the raw PRId low 16 bits of each part from the revision a `hinv` listing prints. This is **inferred** for every row: it applies the software-expectation print rule to a printed revision, and the IRIX 6.5.7 source for the Indigo2 IMPACT (IP28) fills the CPU inventory entry from a plain CP0 PRId read and the FPU entry from the raw FPU revision register, as the IP32 path does (established, source; the IP28 6.5.30 binary was not read) (the IP32 objects were: [What IRIX 6.5.30 on IP32 expects](#what-irix-6530-on-ip32-expects-of-the-r10000-family-established)). Machine columns come from published `hinv` postings, collected secondhand for this section and not re-cited by message identifier here (settle by citing them; see Unknown below). Rows with a raw word printed by software are marked.

| Part and printed revision | PRId low 16 bits | Seen printed on | Raw word printed by software |
|---|---|---|---|
| R10000 2.4, 2.5, 2.6, 2.7 | `0x0924`, `0x0925`, `0x0926`, `0x0927` | Indigo2 IMPACT, O2, Octane, Origin 200 | `0x00000926` (Origin 200), `0x00000927` (Octane), Linux prints |
| R10000 3.1, 3.4 | `0x0931`, `0x0934` | Octane, Origin 200, Origin 2000, Onyx2, O2 (3.4) | `0x00000934` (Octane, 2022 Linux print) |
| R12000 2.1, 2.3, 2.5 | `0x0e21`, `0x0e23`, `0x0e25` | O2, Octane, Origin 200, Origin 2000, Onyx2 | `0x0e23` on an O2 (NetBSD print, above) and on Origin-class machines (Linux prints) |
| R12000 3.3, 3.5 | `0x0e33`, `0x0e35` | Octane, Octane2, Origin 2000, Onyx2, Origin 3000, O2 (3.5) | `0x0e35` on a 360 MHz Origin 200 (Linux print, below) |
| R14000 1.4 | `0x0f14` | Origin 2000, Onyx2 (500 MHz) | `0x00000f14`, two 2017 Linux Oops prints |
| R14000 2.3, 2.4 | `0x0f23`, `0x0f24` | 2.3: Fuel (500 MHz), Octane (550 MHz); 2.4: Octane and Octane2 (500, 600 MHz), Fuel (600 MHz), Origin 300 (500, 600 MHz) | `0x00000f24` on an Octane (2019 Linux print); none held for the Origin 300 |
| R16000 2.1, 2.2, 3.0 | `0x0f41`, `0x0f42`, `0x0f50` | Origin 350, Onyx 350, Onyx4, Tezro | `f50` printed by the IP35 PROM on a 1.0 GHz Tezro ([R16000 page](../r16000/README.md)) |

Notes. The Fuel PROM and the Origin 300 PROM carry the R14000 revisions as `f23` and `f24` in their own printed CPU records, which agrees with the rows above (inferred; the Fuel and Origin 300 PROM images are not available). The one IP35 PROM read in full (6.210, see [the R16000 page](../r16000/README.md#identity-word-and-printed-revisions)) prints the raw PRId with no mask, which supports `f23` and `f24` being the PRId low halfword; the Fuel and Origin 300 images would settle it by reading their CPU-record fill, and the FIR they carry (if any) the same way. The floating-point word is `0x0900` in the raw prints in [Raw register prints](#raw-register-prints-per-part). For every other part it is **unknown** or inferred: the Octane and O2 inventory path reads the floating-point implementation register directly and prints `0.0` for the revision, and the Origin, Fuel and Tezro path copies the CPU word into the FPU line, so those prints say nothing about the raw register (established; see [What software keys on](#what-software-keys-on-established)). A model of any of these parts presents `0x0900` as a labelled choice, not as a measurement.

## Printed identity on one O2

NYCBUG record 5290 prints, for an O2 with an R12000 booted from a NetBSD netboot:

- `MIPS R12000 CPU (0xe23) Rev. 2.3`, so the PRId low 16 bits were `0x0e23` on that machine. Established for that print.
- `with unknown FPC type (0x900) Rev. 0.0`, so the floating-point word was `0x0900`, revision byte zero. Established for that print. NetBSD had no name for that word, so its FPU table does not list it.
- `1024KB/64B 2-way set-associative write-back L2 data cache`. The size and the 64-byte line are the values as printed. Whether NetBSD took them from Config or from the firmware's component tree was not checked, so this capture does not establish which Config fields held those values.

One capture of one machine. It does not show what other revisions or clocks print.

## Secondary cache fields in Config

The Linux driver reads the secondary cache from Config for every family member through the same case list (R10000, R12000, R14000 and R16000):

- Size: bits 18:16 (the SS field). The size is `512 KB << SS`, so SS 0 is 512 KB, SS 1 is 1 MB, SS 2 is 2 MB and SS 3 is 4 MB. Established for the R10000 (R10000 UM pp. 256-257); Linux `c-r4k.c` agrees, established for the later parts.
- Line: bit 13 (the SB bit). The line is `64 << SB` bytes, so 64 bytes when SB is 0 and 128 bytes when SB is 1. Established for the R10000 (R10000 UM pp. 256-257); Linux agrees, established for the later parts.
- Associativity: the driver sets two ways for every family member. Established (Linux `c-r4k.c`).

The driver applies these fields to the R16000 with no separate case. That is established. No capture of an R16000 line size was checked here.

## What software keys on (established)

Role-level findings from the shipped IRIX 6.5.30 and PROM binaries (IP27, IP30 and IP35 boot sets, the `hinv` program and the IP27, IP30 and IP35 PROMs). Every row is what the software does with the words, not what the hardware guarantees.

| Consumer | Test it makes | Effect |
|---|---|---|
| `hinv` CPU name | looks up the key `implementation << 8 \| major << 4 \| minor` in a descending table of lower bounds (`0x0f30` R16000, `0x0f00` R14000, `0x0e00` R12000, `0x0900` R10000, then older parts); the FPU table has the same bounds (R16010, R14010, R12010, R10010) | name text; no entry exists for an A part |
| `hinv` FPU name (6.5.30; older releases print `R10010` for R12000 and R14000 CPUs on IP30) | if the FPU word's implementation is `0x09` and the CPU's is `0x0e` or `0x0f`, the lookup uses the CPU's implementation with the FPU's own revision byte | an R12000, R14000 or R16000 whose FIR still says `0x09` prints R12010, R14010 or R16010 |
| IRIX inventory source of the FPU word | on the IP27, IP31 and IP35 kernel path both the CPU and FPU entries are filled from the CPU PRId; on the IP29, IP30 and IP32 path the FPU entry is filled from a raw read of the FPU implementation/revision register | FPU revision equals the CPU's on Origin, Onyx, Tezro, Fuel; it prints `0.0` on Octane and O2 |
| secondary-cache single-bit-error handling (IP27 and IP35 kernels) | for a PRId matching `0x0e3x` (R12000 major revision 3, any minor) or implementation `0x0f`, reads the last syndrome from performance control 0 bits 31:23; other CPUs take the older path that decodes the CacheErr state | the A-only syndrome register, selected by revision. The IP30 kernel and the IP32 objects have no such read, so the Octane, Octane2 and O2 are unaffected. The IRIX 6.5.7 source tests only the `0xe3x` word before it reads the field (the implementation-`0x0f` arm is from the 6.5.30 binaries alone). The IP28 kernel was not read |
| error-policy setup | per-CPU policy bits chosen by implementation `0x09`, `0x0e` (with a separate case for `0x0e3x`) and `0x0f` | policy only |
| performance-counter interface | implementations `0x0e` and `0x0f` share one counter-set description; `0x09` has its own. The event field in a control register is bits 8:5 (four bits, 16 events) on the R10000 (R10000 UM Figure 14-22, p. 264; NEC UM4 Table 11-22, p. 240) and bits 9:5 (five bits, 32 events, with four counters) on the R12000 (NEC UM4 Table 11-27 and text, pp. 250-251), both established; the kernel's `0x0e` and `0x0f` path adds 16 to the event field of counter 1, which only makes sense for a five-bit field (established), so the R14000 and R16000 use the R12000 width (inferred) | R12000, R14000 and R16000 look alike |
| other consumers | the branch diagnostic read is for `0x0e` and `0x0f`; the MFHI software workaround is installed for `0x09` only; a zero FPU word skips FP initialisation; the hub-node inventory warns when the recorded PRId is below `0x0926` (R10000 2.6) | not A-related; `0x0926` is the lowest supported R10000 stepping |
| PROM CPU-record fill (IP27 and IP35) | stores PRId low 16 bits, MHz and cache size in the CPU record; for implementation `0x0f` with the DDR bit set it halves the cache clock | only implementation `0x0f` is special |
| PROM monitor banners | IP30 prints `R10K`, `R12K` or `R14K Revision: M.m` from implementation `0x09`, `0x0e`, `0x0f` and the raw major and minor; IP27's flash editor offers "R10K/R12K" and "R14K"; IP35 names the R16000 when the major is 3 or more and prints major minus two | no A names anywhere |

Consequences for the A question, all inferred: R14000A and R16000A cannot be told from the R14000 and R16000 by any software path, since IRIX and the PROMs treat every implementation `0x0f` part alike and the IP27 and IP35 handler expects the syndrome register on all of them (established, not hardware evidence that the register exists); for the R12000 the only guest-visible split is revision major 3, which agrees with NEC Appendix C putting the register on the A die; SGI's 360 MHz parts (named R12000 in the Origin 3000 guide and R12000A in the Octane2 launch release) and 400 MHz R12000A parts all print revision 3.5 and cannot be separated by software.

## What the A parts are

| Claim | Evidence | Rating |
|---|---|---|
| The Origin 3000 configuration guide (printed p. 28) describes the R12000A as 0.25-micron CMOS with an 8 MB secondary cache | Origin 3000 Internal Technical Configuration Guide 108-0266-001 | established as the guide's statement | 
| SGI sold R12000A parts at 400 MHz (Origin 3000 launch, O2+, Octane2 module). For 360 MHz SGI used both names: R12000 (Origin 3000 guide, Octane module table) and R12000A (Octane2 launch release) | SGI Origin 3000 Series Internal Technical Configuration Guide 108-0266-001 (marketing codes and processor text), SGI O2 upgrade notice 007-4323, the Octane module table, Usenet | established for each statement; the naming is inconsistent |
| SGI sold R14000A parts: the Fuel at 500 MHz (press release), Octane 550 and 600 MHz modules (module table), and the Origin 3900 ("16 MIPS R14000A", Usenet-quoted release). The Origin 3000 guide calls the 500 MHz part plain R14000. No source names the Origin 300 or the Fuel 600 MHz part | as listed | established for the cited uses; unknown for the Origin 300 and Fuel 600 MHz names |
| SGI used R16000A once: the 2003 Cx-brick data sheet ("R16000 or R16000A", no rule, form 3399, 10 August 2003). A 2004 Usenet poster wrote "800MHz R16000A" for the Fuel and Tezro (a customer's wording); a 2005 customer post quotes an SGI quotation with "R16000B 1GHz" | as listed | established that the names appear as quoted; the rule is unknown |
| The one Origin 2000/Onyx2 R14000 listing prints 1.4; the parts SGI called R14000A (Fuel, Octane) print 2.3 or 2.4. A Usenet post equates "R14000A" with "R14000 at 500MHz" | the matrix below | inferred (a single 1.4 record) |
| For the R12000, SGI's A name lands on revision 3.5 at 400 MHz, and revision 3.5 also appears at 350 and 360 MHz where SGI's sources disagree on the name | the matrix | established; the cause is unknown |
| For the R16000 there is no clean split: revisions 2.2 and 3.0 both exist at 800 MHz | the matrix | unknown |
| A retained Octane2 record and the `hinv` of an Octane carry module part numbers that the module list gives as R12000A 400 MHz (`030-1476`, dual) and R14000A 600 MHz (`030-1778`, dual). The 400 MHz module prints R12000 3.5 and the 600 MHz module R14000 2.4 | the Octane module list and the two board lines | established for these two modules |
| NEC's A die differs from the R12000 in speed, 1.9 V core, an added SysClkDiv code (12), HSTL output modes, plastic BGA, a JTAG reset pin and the nine-bit last-secondary-error syndrome. Only the divisor code and the syndrome are programmer-visible | NEC UM4 Appendix C | established; [the R12000A page](../r12000a_variant/README.md) owns the detail |
| NEC's note that revision values need not identify die changes applies; the match between "NEC A die" and "IRIX reads the syndrome from revision 3" is not shown | NEC UM4 pp. 229, 281 | inferred |

What would settle the open rows: a part marking or SGI product record (module part number with its printed `hinv` line) for each module; an SGI statement of which revisions are A parts; or a raw PRId, FIR, Config0 and performance-control-0 read from a module whose SGI name is known.

## Machine and part matrix

One row per distinct tuple seen in published `hinv` listings (owners' posts and Usenet). The secondary-cache size is what `hinv` prints, not a Config0 read. Boards: IP28 Indigo2 IMPACT R10000, IP32 O2, IP30 Octane and Octane2, IP27 Origin 200/2000/Onyx2 (IP31 and IP29 are variants), IP34 Fuel, IP35 Origin 300/350/3000, Onyx 350 and 4, Tezro (IP53, IP59). Each row is observed as printed text; PRId derivations for IP28 and IP32 were read from the IP32 kernel objects and are inferred for IP28.

| Machine (board) | Part and revision | Clock | Secondary cache | SGI name where known |
|---|---|---|---|---|
| Indigo2 IMPACT R10000 (IP28) | R10000 2.4, 2.5, 2.6 | 175, 195 MHz | 1 MB | R10000 |
| Indigo2 IMPACT R10000 (IP28) | R10000 2.5 | 250 MHz | 2 MB | R10000 |
| O2 (IP32) | R10000 2.5, 2.6, 2.7 | 150, 174, 175, 195 MHz | 1 MB | R10000 |
| O2 (IP32) | R10000 3.4 | 225, 250 MHz | 1 MB | R10000 |
| O2 (IP32) | R12000 2.3 | 270, 300 MHz | 1 MB | R12000 |
| O2 (IP32) | R12000 3.5 | 400 MHz (one post prints 401) | 2 MB | R12000A (O2+) per SGI upgrade notice 007-4323 |
| Octane (IP30) | R10000 2.6, 2.7, 3.1 | 175, 195 MHz | 1 MB | R10000 |
| Octane (IP30) | R10000 3.4 | 225, 250 MHz | 1 MB, 2 MB on some 250 MHz | R10000 |
| Octane and Octane2 | R12000 2.3 | 300 MHz | 2 MB | R12000 |
| Octane and Octane2 | R12000 3.5 | 360 MHz | 2 MB | R12000 (module table) or R12000A (Octane2 launch release) |
| Octane and Octane2 | R12000 3.5 | 400 MHz | 2 MB | R12000 and R12000A are separate module part numbers; which a listing belongs to is unknown |
| Octane and Octane2 | R14000 2.3 | 550 MHz | 2 MB | R14000A module |
| Octane and Octane2 | R14000 2.4 | 500, 600 MHz | 2 MB | 600 MHz: R14000A module; no 500 MHz Octane module is in the module list |
| Origin 200 (IP27, IP29) | R10000 2.6 | 180 MHz | 1 MB | R10000 |
| Origin 200 (IP29) | R10000 3.4 | 225 MHz | 2 MB | R10000 |
| Origin 200 | R12000 2.3 | 270 MHz | 4 MB | R12000 |
| Origin 2000, Onyx2 (IP27, IP31) | R10000 3.4 | 250 MHz | 4 MB | R10000 |
| Origin 2000, Onyx2 | R12000 2.3, 2.5 | 270, 300 MHz | 4 or 8 MB | R12000 |
| Origin 2000, Onyx2 | R12000 3.5 (one 3.3) | 350, 360, 400 MHz | 4 MB (350, 360), 8 MB (400) | R12000 |
| Origin 2000, Onyx2 | R14000 1.4 | 500 MHz | 8 MB | R14000 |
| Origin 3200/3400 (IP35) | R12000 3.5 | 400 MHz | 8 MB | R12000A at launch (108-0266-001) |
| Origin 3000 C-brick | R14000 | 500 MHz | 8 MB | R14000 (108-0266-001); no IP35 listing |
| Fuel (IP34) | R14000 2.3 | 500 MHz | 2 MB | R14000A (press release) |
| Fuel (IP34) | R14000 2.4 | 600 MHz | 4 MB | not stated; observed on one Fuel (OpenBSD dmesg, "R14000 CPU rev 2.4 600 MHz", 4096 KB L2); no held print shows a 600 MHz Fuel as 2.3 |
| Fuel (IP34) | R16000 2.2 | 800 MHz | 4 MB | a 2004 poster's "800MHz R16000A", not an SGI statement |
| Origin 300 (IP35) | R14000 2.4 | 500 MHz | 2 MB | not stated |
| Origin 300 (IP35) | R14000 2.4 | 600 MHz | 4 MB | not stated |
| Origin 350, Tezro (IP53) | R16000 2.1 | 600, 700 MHz | 4 MB (Tezro); 8 MB (an Origin 350 at 700 MHz) | R16000 |
| Onyx 4, Tezro (IP53) | R16000 2.2 | 800 MHz | 8 MB (Onyx 4), 4 MB (Tezro) | R16000 |
| Onyx 350 (IP53) | R16000 3.0 | 800 MHz | 8 MB | R16000 |
| Onyx 350, Tezro (IP59) | R16000 3.0 | 1.0 GHz | 16 MB | "R16000B 1GHz" (2005 post quoting SGI) |
| Origin 3900, Cx-brick | R16000 or R16000A | not stated | not stated | form 3399 p. 2 |

One owner-reported 195 MHz revision 2.7 Octane shows PM10 `030-0888-004` revision B, IP30 `030-0887-003` revision F, HEART D, Crossbow 1.2 and 256 MiB of memory; a separate terminal inventory reports one 195 MHz revision 2.7 CPU and 128 MiB without naming the boards. Neither report contains a raw CP0 read. Established as printed.

- Secondary-cache size is a machine option, not a part property: R14000 2.4 appears with 2 MB at 500 MHz and 4 MB at 600 MHz; R12000 2.3 prints 1 MB in the O2, 2 MB in the Octane, 4 MB in the Origin 200 and 4 or 8 MB in the Origin 2000.
- Revision 3.0 prints for both 800 MHz R16000 parts (8 MB, IP53) and the 1 GHz part, and 2.2 prints for 800 MHz parts with 4 and 8 MB. Clock and cache do not determine the revision. The Tezro R16000 populations are on [the R16000 page](../r16000/README.md).

## Raw register prints per part

Raw means a register value printed unmodified by software that reads it (Linux prints PRId with `PrId  : %08x` and `CPU revision is: %08x` and the CP1 word as `FPU revision is: %08x`; its secondary-cache line is computed from Config0). The postings are public mailing-list messages whose identifiers were not recorded; the R10000 and R12000 prints are rated established as printed text, and the R14000 prints, which reached this page only second-hand, are rated inferred. Printed means `hinv` or PROM text from which the word follows by the revision rule. NEC (UM4 p. 229) reads PRId bits 31:16 as zero, so each word is the 16-bit value with four leading zeros; the raw prints agree for the R10000 2.6, 2.7 and 3.4 and the R12000 2.3 and 3.5, and the second-hand R14000 1.4 and 2.4 reports agree too.

| Part (machine) | PRId | FIR | Config0 L2 size, line | Rating |
|---|---|---|---|---|
| R10000 2.6 (Origin 200) | `0x00000926` | `0x00000900` | 1 MB, 128 B (SS 1, SB 1) | established raw (2003 and 2004 Linux prints) |
| R10000 2.7 (Octane) | `0x00000927` | `0x00000900` | 1 MB, 128 B | established raw (2005 print; a 2015 print has no FPU line) |
| R10000 3.4 (Octane) | `0x00000934` | `0x00000900` | 1 MB, 128 B | established raw (2022 print) |
| R10000 2.5 to 3.4 (O2) | `0x0925` to `0x0934` | `0x0900` | 1 MB printed | PRId low 16 bits and FIR low byte are software expectations: the IP32 kernel objects record the raw words and `hinv` prints from them (a Linux O2 print gives `R10000 V2.6 FPU V0.0`, established); FIR implementation byte inferred |
| R12000 2.3 (Origin, 270 MHz, two CPUs) | `0x00000e23` | `0x00000900` | 4 MB, 128 B (SS 3, SB 1) | established raw (2005 print) |
| R12000 2.3 (Origin, 300 MHz, eight CPUs) | `0x00000e23` | `0x00000900` | 8 MB, 128 B (SS 4, SB 1) | established raw (2019 print) |
| R12000 2.3 (O2) | `0x00000e23` | `0x00000900` | 1 MB; line 64 B from the PROM's component tree | PRId and FIR observed raw (NetBSD print, 2020; names no clock); SS 1 and SB 0 inferred because NetBSD takes size and line from the PROM, not Config |
| R12000 3.5 (Origin, 360 MHz) | `0x00000e35` | `0x00000900` | 4 MB, 128 B | established raw (2005 print) |
| R12000 3.5 (Octane2) | `0x00000e35` | `0x00000900` | 2 MB printed | PRId and FIR observed as the kernel-inventory state words of one running Octane2, not a direct register read; Config SB unknown |
| R12000 2.1, 3.5 (O2) | `0x0e21`, `0x0e35` | `0x0900` | 1 MB, 2 MB printed | low 16 bits are software expectations through the IP32 kernel path; no raw O2 3.5 print, so inferred |
| R14000 2.4 (Octane) | `0x00000f24` | `0x00000900` | 2 MB, 128 B (SS 2, SB 1) | inferred (a 2019 Linux print, message `060345a6-bef2-ec17-e264-eccda29f5c8b@gentoo.org`, read by an earlier review but not re-read here; the FIR line comes from a custom kernel whose source is not retained) |
| R14000 2.4 (Origin 300) | `0x00000f24` | inferred `0x0900` | 2 MB or 4 MB printed | PRId printed; FIR inferred |
| R14000 2.3 (Fuel 500 MHz, Octane 550 MHz) | `0x00000f23` | inferred | 2 or 4 MB printed | PRId printed |
| R14000 1.4 (Origin 2000) | `0x00000f14` | inferred | 8 MB printed | PRId inferred (second-hand report of Linux Oops prints, 2017; identifiers not recorded) |
| R16000 2.1, 2.2, 3.0 | `0x0f41`, `0x0f42`, `0x0f50` | unknown | 4, 8 or 16 MB printed | PRId printed; `f50` printed by the IP35 PROM on four 1.0 GHz Tezro processors; FIR and Config unknown |

Answers: the R16000 has implementation `0x0f` like the R14000, and every source splits the two only by the major revision nibble (R16000 when above two). The FIR implementation byte stays `0x09` on the R12000 and R14000, so a model must not give them `0x0e` or `0x0f` in CP1. The raw primary cache sizes read as 32 KB two-way on every machine with a capture (IC = DC = 3).

## Config0 fields per part

Fields are from the Config layout in NEC UM4 p. 230 and the R10000 manual. A dash means no source found.

| Field | R10000 | R12000 | R14000 | R16000 | Source |
|---|---|---|---|---|---|
| IC, DC (31:29, 28:26) | 3 | 3 | 3 | 3 | established hardwired for the R10000 and R12000 (NEC); IRIX on IP32 sizes the primary caches from them, expecting 32 KB; raw prints of 32 KB on Octane R10000 and R14000 and Origin R12000; inferred for the R16000 |
| SS (18:16) | 1 (1 MB) on Origin 200 and Octane | 3 (4 MB) and 4 (8 MB) on Origin | 2 (2 MB) on the 600 MHz Octane | - | board population, not part; observed raw. IRIX on IP32 sizes the secondary cache as 512 KB << SS |
| SB (13) | 1 on Origin 200 and Octane | 1 on Origin; Octane unknown; O2 2.3 inferred 0 | 1 on Octane 2.4 | unknown | established raw prints of the L2 line size |
| K0 (2:0) | loaded from SysAD[2:0] | loaded from SysAD[2:0] | not checked | not checked | a mode bit (R10000 UM Table 8-1, p. 164; NEC UM4 p. 230), so the reset value is whatever the board drives and no part-level reset value exists: established for the R10000 and R12000, inferred for the later parts. IRIX on IP32 clears bits 2:0 and sets 5 for implementations `0x09`, `0x0e` and `0x0f`; the O2 PROM leaves 3. Established. A model without a board word has to choose a K0 and 3 (cacheable noncoherent, the O2 PROM's value) is the choice with a held source (inferred). Linux IP30 uses attribute 5 for SMP. A raw Config read at reset, before any PROM write, would settle a board's value |
| EC (12:9) SysClkDiv, SC (21:19) SCClkDiv | mode bits from SysAD | mode bits from SysAD | not checked | not checked | the fields and their code tables are defined by R10000 UM Table 8-1 (p. 165) and NEC UM4 Tables B-1, B-2 and C-1 (pp. 346, 357): the code is the PClk divisor (R10000 EC 1 to 7 are divide by 1, 1.5, 2, 2.5, 3, 3.5, 4; SC 1 to 5 are divide by 1, 1.5, 2, 2.5, 3; EC 3 and SC 3 are both divide by 2). Established for the R10000 and R12000. The value per board is the board's word and no raw print or module word is held for the O2 or Octane. The Origin 200 PROM word `0x1211a785` decodes to EC 3 and SC 2 (established, [the Config page](../r10000_config/README.md#where-the-mode-word-comes-from-by-board)). A model that has no board word may default both to 3, which is only a fallback (inferred) |
| DN (4:3), PM (8:7), CT (5), PE (6), SK (14), DSD or BE0 (24), BE (15) | mode bits from SysAD | mode bits from SysAD; bit 24 is DSD | not checked | not checked | defined by the same tables for the R10000 and R12000 (established); no raw print and no shipped software that prints them, and IRIX on IP32 reads none of them. Per-module values: unknown, settled by the module's mode-bit serial PROM contents (not in the retained SGI manuals) or a raw Config read at reset |

## What IRIX 6.5.30 on IP32 expects of the R10000 family (established)

Read from the shipped IP32 boot-set objects; no release other than 6.5.30 was read.

1. The kernel does not distinguish R12000 revision 2.x from 3.x anywhere in the IP32 set. Every CPU-type decision tests only PRId bits 15:8 against `0x09`, `0x0e`, `0x0f` and the other families' values (`0x04`, `0x20`, `0x21`, `0x23`, `0x27`, `0x28`); the comparisons on the revision byte are the R4400's, the R5000's and one that selects the R10000's counter layout.
2. There is no read of performance control 0 bits 31:23 on IP32, so an R12000 below 3.0 and one at 3.x take the same error path.
3. The counter-layout selector reads PRId: for `0x09`, major below 3 is layout 1 and 3 or more is layout 2; for `0x0e` and `0x0f` it is layout 4 for every revision. The overflow interrupt checks two counters on the R10000 and four on `0x0e` and `0x0f`; for counter 1 on those two the kernel adds 16 to the event field before writing the control value.
4. The MFHI software workaround is set for implementation `0x09` only. The R10000-family exception set-up is the same for all three implementations.
5. Early in start-up, for `0x09`, `0x0e` and `0x0f`, the kernel clears Config K0 and sets 5 (cacheable coherent exclusive on write), preserving every other field; sizes the primary caches as `1 << (12 + IC)` and `1 << (12 + DC)` bytes; and takes the secondary cache size as `512 KB << SS`. It never reads SB; for this family it leaves its secondary line mask at 64 bytes. So an R12000 with 1 MB must read SS = 1 and one with 2 MB SS = 2.
   Counter detail for point 3: CP0 register 25 selects 0 and 2 for control and 1 and 3 for data on the R10000, and 0, 2, 4, 6 for control and 1, 3, 5, 7 for data on `0x0e` and `0x0f`. For a counter whose data value is negative the kernel tests bit 4 of that counter's control value, adds 16 to bits 15:5 of the control value for counter index 1 on `0x0e` and `0x0f`, and the performance-interrupt set-up zeroes control registers 2 and 3 on those two implementations. None of it is keyed on revision. Point 5: for the R10000 family the kernel also skips the later secondary-size routine that other families go through, leaving the line mask at the fixed value 63. The IP32 inventory was checked by reading all 22 reads of CP0 register 15 in the object set and bucketing the roughly 250 calls of the PRId accessor; that no other site tests revision is inferred from the bucketing.
6. For every implementation below `0x23` the kernel assumes 64 TLB entries, 54 of them random, and writes Wired as ten.

The difference between a revision 2.3 part (1 MB cache) and a 3.5 part (2 MB cache) that the IP32 kernel can observe is the Config0 SS value and the printed PRId, never a revision branch.

## Behaviour by part: refused uncached stores and CACHE operations

Sources: R10000 manual v2.0 (PDF pages 118, 220, 221, 311, 376), NEC UM4 (PDF pages 102, 270, 316, 353, 357, 358), Linux `c-r4k.c` and `r4kcache.h`. No R14000 or R16000 manual or errata is held.

- An uncached store leaves the processor as a double, single or partial-word write request, which has no completion response; the manuals say a write error cannot be reported precisely. A Bus Error arises only when a block read, upgrade or word read gets an ERR response, or when a word read's data has an uncorrectable error. So a store the system refuses is neither precise nor reported: the processor never learns of it. An uncached store-conditional that is refused: the manual is silent. Established for the R10000 and, with the same text in NEC UM4, for the R12000 family.
- The R10000 defines 21 CACHE operations (Table 10-1): Index Invalidate (I); Index Writeback Invalidate (D, S); Index Load Tag, Index Store Tag, Index Load Data, Index Store Data (I, D, S); Hit Invalidate (I, D, S); Hit Writeback Invalidate (D, S); and Cache Barrier. Create Dirty Exclusive, Hit Writeback, Fill (I) and the Hit Set Virtual variations are not supported. For Index Load and Store Tag on the secondary cache, TagLo carries STag0 (physical address bits 35:18) in bits 31:14, SState in 11:10, VIndex in 8:7 and ECC in 6:0; TagHi carries MRU in bit 31 and STag1 (physical bits 39:36) in bits 3:0; every other bit is reserved, written zero and read zero (R10000 manual Figure 14-30, NEC Figure 11-31). That is a mask of `0x8000_000f_ffff_cdff` over TagHi:TagLo. The layout is fixed in both manuals and does not depend on the secondary cache size, although both allow 512 KiB to 16 MiB. What the silicon returns in the STag0 bits a large cache never uses is not stated. Established for the R10000.

| Part | Refused uncached store | CACHE op set and secondary tag layout |
|---|---|---|
| R10000 | posted, no exception | as above. Established |
| R12000, R12000L | same as the R10000 | same tag layout; one documented difference: Index Writeback Invalidate (D) also clears the primary data tag to zero. Established for the text (NEC UM4 pp. 316, 102, 270, 353; Appendix B lists no change to uncached stores or the other ops) |
| R12000A | same as R12000 | same; the syndrome in performance control 0 bits 31:23 is not captured on CACHE reads. Established (NEC Appendix C) |
| R14000 | same as R12000 | same as R12000. Inferred: the part descends from the R12000 and no source records a change; Linux and OpenBSD treat the four parts as one case, established that does not enter the rating |
| R16000 | same as R14000 | same as R14000. Inferred |

Unknown: whether the R14000 and R16000 keep the Bus Error rule and the CACHE op set, settled by an R14000 or R16000 manual or errata, or a TagLo/TagHi readback after Index Store Tag; whether the unused STag0 bits read zero with a 4, 8 or 16 MiB cache, settled by a walking-ones Index Store Tag and Index Load Tag probe on such a part; whether IRIX 6.5.30 branches on implementation around CACHE ops, settled by a by-address read of its cache-flush and error paths. OpenBSD's R10000-family cache code (header names R10000, R12000, R14000, R16000) issues only Index Invalidate (I) and Index Writeback Invalidate (D, S) and never touches the tag registers, so it cannot settle the tag layout.

## TLB register widths and partial LWR by part

The TLB, EntryHi, EntryLo and FrameMask layouts, with the grade per part, are on [the TLB page](../r10000_tlb/README.md) (established for the R10000, inferred for the R12000 to R16000; the R14000 and R16000 TLB entry count rests on Linux alone, established). Partial LWR in 64-bit mode (bits 63:32 when bit 31 is not loaded) is permitted either way by the architecture and no manual states the R10000-family result for any part: unknown for all five, settled by an errata sheet or a user-mode test on a part; see [the CP0 page](../r10000_cp0/README.md#partial-word-load-lwr-in-64-bit-mode).

## Reset and bring-up use of the identity words

- PRId and FIR are read-only descriptors, so a reset does not change them (inferred from their read-only definition). Config bits 24:0 are loaded from the boot mode word and IC and DC read 3; no other Config field resets from a documented value ([the R12000A page](../r12000a_variant/README.md#reset-values)). A read of Config after firmware has initialised it is not a reset value.
- Software chooses its code path from the implementation byte (and, for the syndrome read, revision major 3): see [What software keys on](#what-software-keys-on-established). The PROMs write Config K0 (the O2 PROM leaves 3, IRIX sets 5).

## Errata and revision-specific behaviour

The MIPS Technologies *R10000 Errata, Processor Revision 2.3, 2.4 and 2.5* (18 July 1996) lists ten items. Established for what the list says; each is an R10000 behaviour, the revisions apply to the R10000 only, and later revisions are not held.

| # | Item | Revisions affected | Work-around |
|---|---|---|---|
| 1 | an interrupt that arrives while an uncached load that gets a bus error is executing is taken before the bus error (order only; a retry loop is possible if the agent interrupts on every bus error) | 2.6 and earlier; fixed in 3.0 | none, except disabling interrupts during uncached loads |
| 2 | performance-counter problems: integer ops counted when issued and aborted; prefetch not counted as load issued; MADD and reciprocal-square-root counted twice; load/store counted each retry; branches counted at decode; loads not counted on a cycle a store graduates; a different virtual-coherency event | 2.6 and earlier; improved in 3.0 | none |
| 3 | an upgrade answered with a data response (a conflict between two upgrades with duplicate tags and CohPrcReqTar = 0) can stop the R10000 writing back the store that caused the upgrade | 2.5 and earlier; fixed in 2.6 | NACK the upgrade instead of sending a data response |
| 4 | glitch in the compare logic invalidates an instruction-TLB entry that should survive; performance only, but non-deterministic for lock-stepped processors | 2.4 and earlier; fixed in 2.5 | flush the ITLB before writing the JTLB |
| 5 | boundary-scan chain loses its first bit after a Pause-DR re-entry | 2.6 and earlier; fixed in 3.0 | avoid the Pause-DR state |
| 6 | a store-conditional that needs an upgrade and receives an Error response invalidates the primary line and fails, instead of taking a data bus error (also LLD/SCD); livelock if a system returns Error persistently | 2.6 and earlier; fixed in 3.0 | avoid persistent Error responses |
| 7 | an external invalidate sent one to three cycles before the ACK of an upgrade can cause a protocol error or a hang on a later access | 2.5 and earlier; fixed in 2.6 | send the invalidate after the ACK, or not 1 to 3 cycles before it |
| 8 | an intervention can run before the refill of a read it follows, answering Invalid for a line that ends up valid | 2.5 and earlier; fixed in 2.6 | keep the ACK of a read at least 15 cycles from an intervention for the same address |
| 9 | a prefetch to an address whose speculative request got an Error response can lose or misplace an exception | 2.5 and earlier; fixed in 2.6 | do not prefetch addresses that can return Error |
| 10 | a second reference to an address whose speculative request got an Error response can take the bus error as its own | 2.5 and earlier; fixed in 3.0 | have the bus-error handler allow for a different reference type to the same address |

The R10000 manual version 1.1 errata adds that speculative execution is architecturally visible to non-coherent systems: a speculated load or instruction fetch to a cached address can start a block read to a "wild" address, and a speculated and aborted store that misses refills its line and marks it dirty, so a later write-back can overwrite non-coherent DMA data. Suggested remedies in the errata: NACK reads to load-sensitive I/O, a cache barrier or CP0 instruction before unsafe stores, uncached TLB attributes for I/O, turning off KX to disable xkphys, conditional-move or branch-likely guards. It also corrects the R10000 counter event table (events renamed; the table reflects silicon 3.0 and later). Established for the R10000.

No errata list is held for the R12000 to R16000. IRIX installs the MFHI software workaround for implementation `0x09` only (established); no workaround is recorded for the later parts.

## Unknown, and what would settle it

- **Which revision each part and clock prints.** The revision list per part comes from public `hinv` postings. For the O2 modules the postings are cited by message identifier in [the O2 section below](#r12000-and-r12000a-modules-in-the-o2); the machine columns of the matrix above were collected secondhand and have no message identifiers. Settled by citing the postings with their message identifiers.
- **Raw PRId and FIR words by machine.** Only the raw words in [Raw register prints](#raw-register-prints-per-part) are printed in held sources; every other PRId in the matrix is derived from a printed revision. The two R14000 raw words (`00000f14`, `00000f24`) came from a research note citing linux-mips postings that were not re-fetched, so they stay inferred everywhere on this page; the 2019 Octane word's message identifier is now recorded above, and re-reading that message when the mail archive is reachable would let it be graded established; the 2017 postings still need their identifiers. Settled by Linux or NetBSD boot lines that print the raw words on an Octane, Fuel, Origin 300 and Tezro, or by the identifiers.
- **Whether the R12000 revision 3 parts have a secondary-cache syndrome field in performance control 0, and whether any system software reads it.** NEC UM4 Appendix C gives the field to the R12000A, and IRIX's IP27 and IP35 kernels read it on `0x0e3x`; whether every revision 3 die carries it is not shown. Settled by a raw performance-control-0 read on a revision 3 part.
- **Floating-point word for the R16000 and for R14000 parts other than the Octane print.** No raw R16000 FPU word was read. Printed FPU names and revisions for the 1.0 GHz R16000 are in [devices/r16000/README.md](../r16000/README.md). Settled by a Linux or BSD boot line that prints the FPU revision from a raw read on that part.
- **Config fields other than SS and SB** (clock-ratio fields, K0 reset, mode bits): see [Config0 fields per part](#config0-fields-per-part). The firmware tables give mode words for later parts: the Origin 300 500 MHz row, mode word `0x009aa985` (Config readback `0x6c9aa985`: EC 4 divide by 2.5, SC 3 divide by 2, SS 2, SB 1, BE 1), is on [the R14000 page](../r14000/README.md#config-words-at-500-and-600-mhz-in-the-ip35-prom), and the IRIX flash updater's 700 MHz R16000 record `0x569cad85` (machine input `0x009cad85`: EC 6 divide by 3.5, SC 3, SS 4, SB 1, BE 1) is on [the R16000 page](../r16000/README.md#reset-mode-word-in-the-irix-flash-updater). They are firmware table values, not reset values read from a part, and the decode applies the R10000/R12000 field tables to later parts: established for the words, inferred for the decode. Settled by a raw Config read or a boot line that prints it, per module, or the module's mode-ROM contents.
- **CACHE operation differences and the unused STag0 bits on the R14000 and R16000, and the partial-LWR result on every part**: see [Behaviour by part](#behaviour-by-part-refused-uncached-stores-and-cache-operations) and [the TLB and LWR section](#tlb-register-widths-and-partial-lwr-by-part).
- **The IP28 identity path in the IRIX 6.5.30 kernel.** The IP32 objects were read, and the 6.5.7 IP28 source hands the raw PRId and FPU revision words to the inventory (established). Whether the 6.5.30 IP28 binary does the same is not confirmed; settled by reading its inventory-entry routine.
- **Which SGI part numbers are A dies, and whether A is a die, bin or test grade.** Settled by SGI part records, marking photographs or an SGI statement.
- **Errata for revisions after 2.5 and for the R12000 to R16000.** Not held. Settled by those lists.

## R12000 and R12000A modules in the O2

Early PROM set-up and Linux (established, O2): the early stages test the implementation byte only to separate the R5000, RM7000 and R5200-class parts from the rest; every other implementation, R10000 and R12000 alike, takes one R10000-family path. It sets Config K0 to 3, loops secondary-cache index invalidates with a stride of 128 bytes when Config SB is set and 64 bytes when clear, and sweeps the primary caches in 32-byte steps; no R10000 versus R12000 branch exists in the stages read, and the sweep's upper bound was not traced. This is a single unreviewed reading, inferred. No Config print exists for any O2 R10000-family CPU: Linux offers `SYS_HAS_CPU_R10000` for IP32 only `if BROKEN` (`arch/mips/Kconfig`), so a current kernel gives no dmesg; the one Linux O2 line held above prints PRId and FPU revision only. The PROM's CPU name table, indexed by the implementation byte only, maps `0x09`, `0x0e`, `0x23`, `0x27`, `0x20`, `0x21` and `0x04` to their names and everything else, including `0x0f`, to an unnamed placeholder; the revision byte is never consulted. Whether an R14000 or R16000 works in an O2 is unknown.

This section adds what real O2s print for the R12000 modules and what the evidence says about their clocks and mode bits. The four O2 modules (RM5271, RM7000A, R12000, R12000A) are compared on [the O2 CPU module page](../../platforms/ip32/cpu-modules.md), which also settles the conflicts that cross parts. Ratings are the six defined there (established, inferred, unknown). No raw Config word from an O2 R12000 is held.

Sources: NEC, *VR10000 Series 64-/32-bit Microprocessor User's Manual*, fourth edition, March 2001, U10278EJ4V0UM00 ("NEC UM4"; appendices B and C are the R12000 and R12000A differences) and the first-edition data sheet U12703EJ1V0DS00; SGI, *CRIME 1.5 Specification*, revision 0.3 (2 June 1997) ("CRIME 1.5"); SGI notice 007-4323-001 and the O2+ data sheets; the listings named per row.

| Fact | Rating | Source |
|---|---|---|
| IRIX hinv on an O2 prints `CPU: MIPS R12000 Processor Chip Revision: 2.3` with `FPU: MIPS R12010 Floating Point Chip Revision: 0.0`, `Secondary unified instruction/data cache size: 1 Mbyte on Processor 0` and 32 Kbytes of each primary cache, at 270 MHz (PROM 4.12 on 1999-12-09, 4.13 on 2000-03-29 and 2002-08-16, 4.15 on 2001-12-03) and at 300 MHz (PROM 4.13 on 2000-04-18, 4.14 on 2001-01-09, 4.16 on 2003-05-11, 4.17 on 2004-06-21) | established | comp.sys.sgi.admin `384FC7CF.8BA604AC@akhphd.au.dk`, `38E1A2D1.356014BB@staff.met.co.nz`, `3A5B10A2.530D01BE@iag.uni-stuttgart.de`; comp.sys.sgi.marketplace `3D5D1015.5090801@tin.it`, `38FC84CE.623F1DD4@madness.net`, `7f0efdca.0305111349.58c8182d@posting.google.com`; comp.sys.sgi.hardware `3C0C0B49.E9CEBACA@bigredswitch.co.uk`; `C94F931D92788D4EBD498B740AA5F7E106B0AB@dcsher01.tranzyme.com` |
| One 300 MHz listing prints revision 2.1 (posted 1999-05-23, no PROM or cache line); one listing prints revision 2.5 at 250 MHz with 1 Mbyte, PROM 4.18 and IRIX 6.5.22f (posted 2004-01-12 by a reseller) | established as printed text. The 2.5 listing is one seller's post and was not corroborated | comp.sys.sgi.hardware `7i8cm4$slc$1@nnrp1.deja.com`; comp.sys.sgi.marketplace `M8IMb.4882$eq.492@bignews6.bellsouth.net` |
| The 400 MHz module prints `Revision: 3.5`, `2 Mbytes` of secondary cache and 32 Kbytes primaries (PROM 4.14 on 2001-12-17, where the clock prints as 401 MHz; 4.13 on 2003-07-15 at 401; 4.18 on 2003-06-18, 2004-12-13 and 2005-08-17) | established | comp.sys.sgi.marketplace `Pine.SUN.3.96.1011217191539.10328F-100000@eskimo.com`; comp.sys.sgi.hardware `bf16l3$gji$1@grandcanyon.binc.net`, `3EF0B387.A9B7D1E0@machtnix.net`, `Xonvd.36522$up1.5166@text.news.blueyonder.co.uk`, `43037C7A.5ECE561B@baigar.de` |
| The PROM's own `hinv` of a 300 MHz module prints `Processor: 300 Mhz R12000, with FPU`, 32 Kbytes of each primary cache and `Secondary cache size: 1024 Kbytes` | established | comp.sys.sgi.marketplace `66ce502.0112310816.a225ccb@posting.google.com` (2001-12-31) |
| NetBSD on a 2.3 module prints `MIPS R12000 CPU (0xe23) Rev. 2.3 with unknown FPC type (0x900) Rev. 0.0`, `64 TLB entries`, `32KB/64B 2-way set-associative L1 instruction cache`, `32KB/32B ... write-back L1 data cache` and `1024KB/64B 2-way ... L2 data cache`. The L2 numbers come from the firmware's component tree, not Config. | established for the print; the L2 line inferred as Config SB = 0 | NYC*BUG dmesgd record of 2020-01-03 |
| A 360 MHz R12000 revision 3.5 in an Origin 200 prints `CPU revision is: 00000e35` and `FPU revision is: 00000900`. Same printed revision as the 400 MHz O2 module, different machine. | established for the Origin 200; inferred for the O2 module's raw word | linux-mips list `20050305150227.GA27220@spartan.ac.BrockU.CA` (2005-03-05) |
| PRId implementation `0x0e` against NEC's figure showing `0x09`: the O2 reads `0x0e`. NEC's text gives `0x09` for the R10000 only, and the FCR0 implementation byte stays `0x09` on the R12000. | established (O2 print) | NEC UM4 pp. 229, 281; NetBSD print above |
| No RM5271, RM7000A or R12000 module's SysClock is 66.67 MHz, the CRIME clock. CRIME 1.5 gives 66.67 MHz as CRIME's own 1X clock (§2.2.2, p. 2-8), lists processor bus clocks of 87.5, 97.5, 90, 100, 100 and 100 MHz for 175, 195, 225, 250, 300 and 400 MHz processors (Table 5-2, p. 5-12) and the SysClkDiv codes 3, 4 and 5 for dividers 2, 2.5 and 3 (Table 8-1, p. 8-5). NEC tables give 100 MHz at divider 3 and 300 MHz, and 100 MHz at divider 4 and 400 MHz (UM4 Table B-1 p. 346, Table C-1 p. 357). | established for the tables. Inferred for the shipped modules: 300 MHz uses divider 3 (SysClkDiv `0101`), 400 MHz uses divider 4 (`0111`); the 270 MHz module has no row (90 MHz at divider 3 reuses the 225 MHz row's clock, 67.5 MHz at divider 4 is the other legal reading): unknown | CRIME 1.5; NEC UM4 |
| SCClkDiv: CRIME 1.5 recommends code 2 (divider 1.5). That is 200 MHz at 300 MHz and 266.7 MHz at 400 MHz (UM4 Tables B-2, C-2), above the 200 MHz SSRAM limit in the first-edition data sheet (p. 1), so the 400 MHz module probably uses code 3. | inferred | CRIME 1.5 p. 8-5; NEC UM4 pp. 346, 357 |
| The CRIME 1.5 reference mode word has SCBlkSize 1 (32 words), SCSize 1 (1 MB), bits 24:22 reserved zero and a 64-bit serial ROM on the CPU board, with the ROM said to be programmed per speed so each processor gets its divisors. That predates the R12000's DSD bit. | established for the document; the shipped modules' words unknown | CRIME 1.5 pp. 8-2 to 8-5 |
| DSD: Config[24] is a boot-selected read-only mode bit and Status[24] turns it on in kernel mode (UM4 pp. 181-183, 347). OpenBSD sets Status.DSD for every R12000 O2 (`sys/arch/sgi/sgi/ip32_machdep.c:151-156`; `SR_DSD` at `sys/arch/mips64/include/mips_cpu.h:61`) and its author wrote that R12000 systems should run with it set all the time (OpenBSD porting log part 4, 2007-04-23). No module's Config[24] is printed. | Status.DSD set by a guest: established. The module's Config[24]: unknown | as stated |
| An OpenBSD boot of an O2 R10000 revision 2.7 at 195 MHz prints `cpu0: cache L1-I 32KB D 32KB 2 way, L2 1024KB 2 way`, taken from Config IC, DC and SS (`sys/arch/mips64/mips64/cache_r10k.c:66-80`). | established for that R10000 module; not an R12000 print | NYC*BUG dmesgd record of 2013-01-08 |
| SGI part numbers: `030-0994-001` (270 MHz R12000 for the O2), `030-0993-001` (300 MHz R12000 for the O2), `030-1529-004` (400 MHz for the O2, 2 MB). The R12000A upgrade needs a replacement CPU support bracket (007-4323-001 p. 1). | family inferred for each (the stock list, the bukosek O2 table and the 4dwm index); `-001` inferred for `030-0994-001` and `030-0993-001` (stock list and index); `-004` inferred for `030-1529-004` (stock list and index); `-003` has one source. The list names no processor for `030-1529-004`, and the 4dwm index says R12000A for it. Established for the notice | stock list `a47377f9.0401261309.38ca70ab@posting.google.com` (2004-01-26); bukosek O2 table (Bukošek, *SGI O2 - Hardware Collection*, "Processor options"); 4dwm index (the Library's disposition table for the missing 4dwm root, records 21, 22, 27, 28) |
| R12000A: SGI's O2+ data sheet names the 400 MHz part R12000A; IRIX prints it as R12000 revision 3.5. NEC's A part adds a 9-bit syndrome field and divider code `1100`, reserved on the R12000 (UM4 pp. 346, 357-358). Which revisions are A parts is not shown by any print. | established for the sheets; the mapping unknown | O2+ data sheets 3104, 3104a; NEC UM4 |

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Identity word (CP0 PRId)](#identity-word-cp0-prid), [Secondary cache fields in Config](#secondary-cache-fields-in-config) and [Config0 fields per part](#config0-fields-per-part); constants in [registers.md](registers.md) |
| reset values | [Reset and bring-up use of the identity words](#reset-and-bring-up-use-of-the-identity-words) |
| bring-up sequence | [What IRIX 6.5.30 on IP32 expects](#what-irix-6530-on-ip32-expects-of-the-r10000-family-established) (early start-up) and [the O2 PROM set-up](#r12000-and-r12000a-modules-in-the-o2) |
| interrupts | Not applicable: PRId, FIR and the Config size fields are read-only descriptors of the part and raise no interrupt; the syndrome register that IRIX polls on A parts is on [the R12000A page](../r12000a_variant/README.md#interrupts) |
| DMA and descriptor formats | Not applicable: the identity registers describe the processor; there is no bus master or descriptor |
| byte order | [Config0 fields per part](#config0-fields-per-part) (BE, bit 15, is the mode-word endianness bit; its value per module is unknown) |
| error behaviour | [Behaviour by part: refused uncached stores and CACHE operations](#behaviour-by-part-refused-uncached-stores-and-cache-operations) |
| timing and ordering | Not applicable: reading an identity register has no ordering or timing effect; the timing differences between parts are on [the R12000A page](../r12000a_variant/README.md#timing-and-ordering) |
| revision differences | [What the A parts are](#what-the-a-parts-are), [Machine and part matrix](#machine-and-part-matrix) and [Raw register prints per part](#raw-register-prints-per-part) |
| software expectations | [What software keys on](#what-software-keys-on-established) and [What IRIX 6.5.30 on IP32 expects](#what-irix-6530-on-ip32-expects-of-the-r10000-family-established) |
| pixel formats and arithmetic | Not applicable: identity words, no pixels or arithmetic; FP arithmetic differences are on [the R12000A page](../r12000a_variant/README.md#floating-point-arithmetic) |
| algorithms | [Identity word (CP0 PRId)](#identity-word-cp0-prid): the revision rule that separates the R14000 from the R16000, and the `hinv` key and lookup in [the hinv section](#how-irix-hinv-turns-the-identity-words-into-text-established-irix-6530-sbinhinv) |
| errata and driver workarounds | [Errata and revision-specific behaviour](#errata-and-revision-specific-behaviour) |
| board wiring | Not applicable: the identity words have no pins or interrupt routing. What each module's mode ROM drives into Config is unknown (see [Unknown, and what would settle it](#unknown-and-what-would-settle-it) and [the O2 CPU module connector](../../platforms/ip32/cpu-module-connector.md)); module rows are in [Machine and part matrix](#machine-and-part-matrix) and [O2 CPU modules](../../platforms/ip32/cpu-modules.md#the-four-modules-in-one-table) |

Checklist: complete

## Cold read

Last read at 31e299e75343 on 2026-12-24: 3 gaps fixed, 7 hardware-only, 6 model approximations listed below. Partial: the 2019 Octane message `060345a6-bef2-ec17-e264-eccda29f5c8b@gentoo.org` was not re-read (the Library's mail backend was unreachable on 2026-12-24), and the 2017 Oops postings have no recorded identifiers.

- R14000 PRId `0x0f24` is the second-hand Octane word, and the bare R14000 model uses it.
- Without a board mode word the R14000 model reads Config0 SS 2 (2 MB) and SB 0 (64-byte line) while its secondary cache uses 128-byte lines; the page reports SB 1 on an Octane R14000 2.4.
- R16000 FIR is `0x0900` as a model choice; the page calls it unknown.
- The R16000 model requires a board mode word with SS 3 to 5 and SB 1 (4 to 16 MB, 128-byte lines); the page calls SB unknown on the R16000.
- Partial LWR keeps the upper word on all four modelled parts, a model choice; the page calls the result unknown.
- Bare R10000 Config0 sets EC and SC to 3; the page calls that a fallback, and the Origin 200 board word decodes to SC 2.
