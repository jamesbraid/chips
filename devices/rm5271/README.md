# RM5271: the QED processor on the O2's 300 MHz module

This page records what is known of the QED RM5271 as fitted to the O2's 300 MHz module (SGI marketing name "RM5200", part `030-1493-001`): the identity words, the caches, the clock and strap codes, and the places where the data sheet, the public drivers and the listings disagree. It sits beside [devices/r5000](../r5000/README.md), which covers the R5000 line the RM5271 extends, and [the O2 CPU module page](../../platforms/ip32/cpu-modules.md), which compares the four O2 modules and settles the conflicts that cross parts. Ratings are the three the platform page defines: established, inferred and unknown.

Also searched as: RM5271, RM5200, RM52xx, RM52X0, RM5270, QED RM5271, PMC-Sierra RM52X0, "R5000 class (RM5271)", O2 300 MHz module, `030-1493-001`, PRId implementation `0x28`, `0x000028a0`, Linux `PRID_IMP_NEVADA`, 300 MHz O2 `hinv` revision 10.0.

No raw Config word from a running RM5271 O2 is held, so every Config field below is a reading, not a read.

## Sources

- QED, *RM5271 Microprocessor with External Cache Interface*, document revision 1.3 (February 2000), RM5271-DS0012000001, 24 pages. Cited "DS" by page. It has no PRId, Config, FCR0, reset-value or CACHE operation table; it points to the RM5200 family manual for them, which is not held.
- SGI 007-3998-002 and 007-3998-003 (module upgrade instructions), the O2+ data sheets 3104a and 3104.
- Listings and boot prints named per row. Public drivers: Linux `db2ddb871435`, OpenBSD `2df91d80c104`, NetBSD `07004b2a9dac`.
- The O2 PROM and IRIX IP32 kernel readings in [prom-r5000.md](../../software/firmware/ip32/prom-r5000.md) and the crime repository's `software/kernel/r5000.md`.

## Identity

| Fact | Rating | Source |
|---|---|---|
| The O2 module's processor reports PRId implementation byte `0x28`. An O2 with an old PROM prints `Not supported CPU type. PRid<impl>=0x28` when the module is fitted. | established | linux-mips list, `46D3ABA1.4070907@gentoo.org`, 2007-08-28 (quotes the PROM's console text, which carries the `0x28`); `46CFF67B.9050101@gentoo.org`, 2007-08-25 (the same owner's first report of the refusal, without the number) |
| PRId low byte `0xa0` (revision 10.0). IRIX prints `CPU: MIPS R5000 Processor Chip Revision: 10.0` and `FPU: MIPS R5000 Floating Point Coprocessor Revision: 10.0` with `1 300 MHZ IP32 Processor`. OpenBSD prints `PMC-Sierra RM52X0 CPU rev 10.0 300 MHz with RM52X0 FPC rev 10.0` from the implementation byte of PRId and of FCR0, so both implementation bytes are `0x28`. Raw PRId low 16 bits `0x28a0` and FCR0 low 16 bits `0x28a0` follow from the two prints. | established (the prints). The raw words are derived: the revision byte is the major nibble then the minor nibble in both drivers (OpenBSD `sys/arch/mips64/mips64/cpu.c:140-142` for the split, `:175` for the CPU name and `:294-295` for `RM52X0 FPC`). Bits 31:16 are not printed: unknown | IRIX hinv in comp.sys.sgi.hardware, `3A79BB3B.56D9904E@NOSPAMhome.com` (2001-02-01) and at least a dozen more listings from 1999-11-13 (`382CBF54.969C6234@sunny.er.usgs.gov`) to 2004-05-12; OpenBSD porting log part 4 (a boot of a kernel built 2007-04-25, on a 640 MB O2) |
| IRIX names the part R5000 because its kernel rewrites implementation `0x28` to `0x23` in the copy of PRId and FCR0 it keeps and prints; the revision is kept. An SGI engineer's answer to the question "why not QED RM5200" is that the kernel engineer wrote the string that way, and that the module is a QED RM5200. | established for the kernel behaviour (binary reading in the crime repository's `software/kernel/r5000.md`); unknown for the answer (one newsgroup reply) | the crime repository's `software/kernel/r5000.md`; comp.sys.sgi.hardware `3A7A765B.9020506@brussels.sgi.com` (2001-02-02) |
| SGI's own documents name the 300 MHz upgrade "R5000 class (RM5271)". SGI's press and data sheets call it "RM5200". | established for the names. That the die is an RM5271 and not another RM52xx part: inferred (the data sheet says its CP0 is logically identical to the RM5200) | 007-3998-003 p. 3; O2+ data sheet form 3104a; DS pp. 5, 8 |
| `0x28` is the RM52xx family byte in Linux (`PRID_IMP_NEVADA`, `arch/mips/include/asm/cpu.h:90`), OpenBSD (`MIPS_RM52X0`) and NetBSD (`MIPS_RM5200`); a Cobalt Qube prints `CPU revision is: 000028a0` and `FPU revision is: 000028a0` | established; the Cobalt prints are established as printed for that machine, which is not an O2 | linux-mips list, `20060217191937.GA20521@deprecation.cyrius.com` |
| PRId bits 31:16 | unknown. No full-width word from this module on an O2 is held. The Cobalt Qube's `000028a0` (row above) is zero above bit 15, on that machine only | the Cobalt print above |

## Config fields

| Fact | Rating | Source |
|---|---|---|
| IC bits 11:9 = 3 and DC bits 8:6 = 3 (32 KB each). IRIX hinv prints `Instruction cache size: 32 Kbytes` and `Data cache size: 32 Kbytes`, and the IP32 kernel sizes the primaries as `0x1000 << Config[11:9]` and `0x1000 << Config[8:6]` for implementation `0x23` and `0x28`. | established for the printed sizes. The field values are inferred: the kernel formula is established (binary reading), the link from print to field assumes the kernel's value is the one printed | same listings; the crime repository's `software/kernel/r5000.md` |
| Secondary: SC bit 17 = 0 (present) and SS bits 21:20 = 1 (1 MB). The kernel returns `0x80000 << Config[21:20]` when SC is clear and IRIX hinv prints `Secondary unified instruction/data cache size: 1 Mbyte on Processor 0` in at least a dozen distinct posts. The data sheet says Config[21:20] are mode bits 17:16 (module-supplied identifiers). | inferred. The size is observed; the field value follows from the formula | listings above; DS p. 12 Table 4; the crime repository's `software/kernel/r5000.md` |
| EC, EP, SE, K0 and every other field | unknown. No listing prints Config. The stock PROM forces K0 to 3 and the kernel sets SE; neither reads EC or EP | [prom-r5000.md](../../software/firmware/ip32/prom-r5000.md) |
| A raw Config word | unknown. Settled by a Linux or NetBSD boot with a Config print, or a PROM CP0 dump, on an RM5200 O2 | none |
| A Config reset value for an emulator: IC and DC code 3 and SS code 1 are the observed-size readings above; the R5000 map's fixed bits (bit 16 one, EM and EB one) and K0 are the R5000 manual's, not the RM5271's; BE (stream bit 8 ORed with the pin), the multiplier (stream bits 7:5 and 20) and the write-back pattern (stream bits 4:1) come from the stream by the data sheet's Table 4, but whether Config EC and EP mirror them is unknown on this part, and SB (Config 23:22, the R5000 map's secondary block size) has no stream bit and no documented value on this part | inferred, not a hardware reset value: nothing held states the RM5271's reset Config. A raw Config read after cold reset would settle it | R5000 page; DS Table 4 |

## Clock and strap codes

| Fact | Rating | Source |
|---|---|---|
| SysClock is 100 MHz, supplied on the module by a crystal and a PLL chip. The pipeline clock is 300 MHz, multiplier times 3. | inferred. The 100 MHz is a first-hand third-party report (the article's author re-programmed the module); times 3 follows by division. Repository grade: unknown, a report alone | the 600 MHz article (SGI Depot, 2003-11-16) |
| The mode stream bits that carry the multiplier are 5, 6, 7 and 20 (bit 12 enables the external cache). For times 3 the data sheet's code is bits 7:5 = `001` with bit 20 = 0. The data sheet defines a 256-bit stream with bits 255:22 reserved, so bit 25 (which the 600 MHz article says enables the RM7000C's on-chip secondary) has no meaning on the RM5271; the article also calls the stream 32 bits. | DS Table 4 established for the encoding; the stream value inferred | DS p. 12; the 600 MHz article |
| A 4.5 multiplier from a 66.67 MHz clock | unknown: no source supports it. 66.67 MHz is CRIME's own 1X clock and the CRIME timer rate, not a processor clock; see [the conflict on the platform page](../../platforms/ip32/cpu-modules.md#sysclock-divisors-against-the-6667-mhz-o2-clock) | CRIME 1.5 pp. 2-8, 5-12 |
| The stream comes from a Xilinx XC1765E-class serial PROM in an eight-lead small-outline package, soldered | unknown: one owner's report, no capture; a photograph of the part with its markings legible would settle it | the 600 MHz article; see also [cpu-module-connector.md](../../platforms/ip32/cpu-module-connector.md) |
| The 300 MHz module's secondary cache runs at 100 MHz | unknown: one user's statement quoted in a reply, no capture. It agrees with 300 MHz divided by 3 | comp.sys.sgi.hardware, `hq5Lc.4952$iK.795@newsread2.news.atl.earthlink.net` (2004-07-20) |
| Voltages: VccInt 2.5 V and VccIO 3.3 V | established for the part (data sheet first page). That the module makes the core voltage with its own regulator is unknown: one owner's report | DS p. 1; the 600 MHz article |
| The data sheet's SysClock range for the 300 MHz bin, 33.3 to 120 MHz, admits 100 MHz | established | DS p. 17 |

## Caches and TLB

| Fact | Rating | Source |
|---|---|---|
| L1: 32 KB instruction and 32 KB data, two-way, 32-byte lines, 24-bit physical tag | established for the part; established for the module's printed hinv sizes | DS p. 7; listings |
| L2: external, direct mapped, 32-byte line, block write-through, 1 MB on the module. The data sheet's text says 512 KB or 2 MB and its Table 3 says 512 KB, 1 MB or 2 MB. | 1 MB established as printed (at least twelve distinct listings; the OpenBSD log says "300MHz RM5200 processor with 1MB of L2 cache"; O2+ data sheet 3104a). The data sheet conflict is resolved for the module by that | DS pp. 1, 8, 9 |
| No tertiary cache | established for the part | DS pp. 1, 8 |
| TLB: 48 pairs, 4 KB to 16 MB pages. IRIX sets 48 entries for `0x28`. | established (data sheet); established (kernel) | DS pp. 1, 6; the crime repository's `software/kernel/r5000.md` |
| Table 3's index and tag bit ranges (virtual 11:0, physical 31:12, secondary 20:0 and 53:19) | established that it is inconsistent with the same data sheet (a 16 KB way needs 14 index bits, 53 exceeds a 36-bit address); the correct ranges are unknown. Do not use. | DS pp. 7, 9 |

## Modules, options and software

| Fact | Rating | Source |
|---|---|---|
| SGI part `030-1493-001`, "300MHZ O2 CPU MODULE, RM5200". An owner reports "030-1493-001 C" and a different layout from the 600 MHz article's photographs. The bare-board fabrication number in the article is `034-1451-004` rev A. | inferred for the part number, from three listings (a listing never makes it established; the listed strings are established as printed). The article's layout and fabrication number are one report: unknown | stock list `a47377f9.0401261309.38ca70ab@posting.google.com` (2004-01-26); `Xns92545876EBC21magadogfbgorg@207.172.3.55` (2002-07-23); `157ea0hsk4ef9n3b5mufp14odt26jhnqce@4ax.com` (2004-05-16) |
| The module is L-shaped; earlier R5000 modules were L-shaped or rectangular | established | 007-3998-002, -003 |
| PROM: 4.11 and later accept `0x28`; the earliest 300 MHz listing is PROM 4.12 and the others run 4.13 to 4.18 | established for the listings; established for 4.18 (first-stage test read); inferred for 4.11 to 4.17 (first-stage test surveyed, not read routine by routine) | [prom-r5000.md](../../software/firmware/ip32/prom-r5000.md) |
| IRIX 6.3 needs the release that includes the R10000 and the 6/99 patches; IRIX 6.5 needs its overlay | established | 007-3998-003 printed pp. 3-4 |
| Linux and OpenBSD run an R5000 kernel unchanged on the module | established for the OpenBSD boot above; the Linux/MIPS maintainer's "it will just work" is a statement, not a run | linux-mips list `20070825175712.GA7381@linux-mips.org`; OpenBSD porting log part 4 |
| SysClock, PLL and the clock-doubled Count: Linux reports twice the Count rate as the CPU clock (Linux `arch/mips/sgi-ip32/ip32-setup.c:66-74`, calibrating Count against the CRIME timer) | established | Linux |
| Errata for the RM5271: OpenBSD installs the R5000 TLB-miss workaround on RM52xx and idles with a write flush before WAIT, citing an erratum | established for OpenBSD's behaviour; unknown whether either applies to this part (the errata documents are not held) | OpenBSD `sys/arch/sgi/sgi/machdep.c:544-559`, `sys/arch/mips64/mips64/context.S:80-100` |

## Part and speed grades

| Fact | Rating | Source |
|---|---|---|
| Speed grades 200, 250, 266, 300 and 350 MHz. Ordering list RM5271-200S, -250S, -266S, -300S, -350S, in a 304-pin, 31 x 31 mm SBGA | established | DS pp. 1, 20, 23 |
| SysClock range is 33.3 to 120 MHz for the 300 MHz bin and 33.3 to 116.6 MHz for 350 MHz, with the PLL enabled | established | DS p. 17 |
| The RM7000A is "RM5271 pin compatible", and the RM5271 lists reserved pins "for RM7000 compatibility" | established | A5 p. 12 of the RM7000A sheet; DS pp. 14, 21 |

## Instruction set and FPU

| Fact | Rating | Source |
|---|---|---|
| MIPS IV, upward compatible with MIPS I to III. Superscalar: one integer and one floating-point computation instruction per cycle (asymmetric) | established | DS pp. 2, 3 |
| The part has two implementation-specific integer instructions beyond MIPS IV: multiply-accumulate (MAD, with an unsigned form that the latency table lists as MAD/U, written MADU here) and a three-operand multiply (MUL, result to a general register, high half discarded). The data sheet gives no encodings. It counts them as two, so the part has no integer MSUB, MSUBU, CLZ or CLO. What an unused SPECIAL2 word does (Reserved Instruction or otherwise) is unknown (the family manual or a run on a part would settle it). The R5000 page lists neither MAD nor MUL, so the two are differences from the R5000 | established for the two instructions; the absence of MSUB, MSUBU, CLZ and CLO is inferred from the sheet's count; the unsigned form's mnemonic MADU is inferred from the table's `MAD/U` | DS pp. 2 to 4 (the count is p. 3) |
| MAD and MADU encodings: SPECIAL2 (opcode `0x1c`) with function 0 and 1, the encodings the MIPS32 architecture later reused for MADD and MADDU. MUL: SPECIAL2 function 2, the encoding MIPS32 uses for MUL. | inferred from the MIPS32 encodings: no source in hand gives the RM5271's own. A SPECIAL2 word run on a part, or the RM5200 family manual, would settle it | DS p. 3 (names, no encodings) |
| Conditional moves, indexed floating-point addressing and floating-point multiply-add are MIPS IV features the sheet lists. PREF and PREFX are not mentioned | established for the first part; unknown for prefetch (would be settled by the RM5200 family manual) | DS p. 1 |
| WAIT enters standby mode, enables interrupts and wakes on any interrupt or the timer | established | DS pp. 11, 12 |
| A pending interrupt ends standby whatever Status IE and IM hold. The sheet says "any interrupt", names the pins that stay live in standby (Int[5:0]*, NMI*, ExtReq*, Reset*, ColdReset*) and attaches no Status condition; it also says WAIT "enables interrupts", and whether that sets IE is unknown (a WAIT run on a part with IE clear would settle it) | inferred; the IM-masked case rests on the plain reading alone | DS pp. 11, 12 |
| With IE clear and the line's IM bit set, execution resumes after WAIT: OpenBSD idles an RM52xx by clearing IE, executing `sync`, WAIT, and then restoring Status. Linux picks its interrupts-enabled wait routine for this family, so it does not depend on this. The IRIX 6.5.22 IP32 kernel writes the Status it read on entry back before its one WAIT; whether IE is set in it was not traced | inferred (from software, OpenBSD's) | OpenBSD `sys/arch/mips64/mips64/cpu.c:394-401`, `context.S:80-100`; Linux `arch/mips/kernel/idle.c` (`check_wait`); 6.5.22 miniroot `unix.IP32` at `0x80005c28` |
| IEEE 754 single and double precision, 32 64-bit floating-point registers, precise floating-point exceptions. Latency and repeat tables are in Table 2 | established | DS p. 4 |
| FCR31 field layout and reset value | unknown. The sheet names IEEE 754 operations and precise exceptions but gives no FCR31 bits. The R5000 page's FCR31 layout is NEC text and is not evidence for this part. Would be settled by the RM5200 Family User Manual (not held) or a raw FCR31 read after reset | DS p. 4 |
| Status and Cause carry extra bits for locking set A of the instruction cache and for a dedicated interrupt vector, but the data sheet gives no positions. Drivers use Status 23 (instruction lock) and 24 (data lock) and Cause 23 for the vector, with the vector at the base plus `0x200`. NetBSD's names for them are labelled "QED 52xx". Whether any O2 software sets the lock or vector bits is unknown. Searched on 2026-12-17: the stock PROM's early set-up writes Status the constant `0x34410080` (bits 23 and 24 clear) and zeroes Cause ([prom-r5000.md](../../software/firmware/ip32/prom-r5000.md)), and the IRIX 6.5.7 source defines no name for Status bits 23 or 24 or Cause bit 23, so it has no named write to them. Later PROM code and the 6.5.30 IP32 kernel binary were not scanned; a scan of both for writes to Status bits 23 and 24 and Cause bit 23 would settle it. Until a guest sets one, a model has no data-sheet layout to implement: leaving them read-only and unmodelled is inferred, and a write that tries to set one should stay observable | established that the bits exist; inferred for their positions (driver code) and, from the driver names, that the lock bits lock set A | DS pp. 1, 7, 11; NetBSD `sys/arch/mips/include/cpuregs.h:284-285`; Linux `arch/mips/kernel/traps.c:2039-2047,2223-2230`, `arch/mips/include/asm/mipsregs.h:569` |

## Address translation

| Fact | Rating | Source |
|---|---|---|
| Joint TLB, fully associative, 48 even/odd pairs (96 pages), shared by instruction and data, 64 GB physical space | established | DS pp. 1, 6 |
| Page sizes 4 KiB to 16 MiB in factors of four, set per entry from PageMask. Random replacement and Wired entries as in the family | established | DS p. 6 |
| An instruction TLB with 2 entries and a data TLB with 4 entries, each mapping 4 KiB, are filled from the JTLB and are "completely transparent" (not architecturally visible) | established | DS pp. 6, 7 |
| Address modes: user 256 GB (2 GB in 32-bit mode), kernel 1024 GB, supervisor 256.5 GB | established | DS p. 5 |
| Cache coherency attributes: uncached, non-coherent write-back, non-coherent write-through with and without write-allocate, sharable, exclusive, update. The sheet adds that coherency is not supported and that the last three should never be used | established | DS p. 6 |

## CP0 registers

Figure 3 of the data sheet (DS p. 5) lists these registers: Index 0, Random 1, EntryLo0 2, EntryLo1 3, Context 4, PageMask 5, Wired 6, BadVAddr 8, Count 9, EntryHi 10, Compare 11, Status 12, Cause 13, EPC 14, PRId 15, Config 16, LLAddr 17, XContext 20, ECC 26, CacheErr 27, TagLo 28, TagHi 29 and ErrorEPC 30. Established.

- The figure shows no Watch registers and no performance counter. Whether the part has registers 18 and 19 is unknown, as is whether it has Config select 1 (the MIPS32 Config1); absence from a figure is not a statement of absence. The stock PROM writes zero to registers 18 and 19 and, for implementation `0x28`, skips every read of them (see [prom-r5000.md](../../software/firmware/ip32/prom-r5000.md#watch-registers-on-the-r5000-route); established). So an emulator can accept those writes and raise no Watch exception without changing any software step on an O2. Would be settled by the RM5200 family manual.
- The data sheet gives no field layouts for Status, Cause, Config, PRId, ECC or CacheErr and no reset values. PRId, FCR0 and the Config cache fields have the printed or driver-derived values in the tables above, and ECC and CacheErr layouts are unknown.

## Boot-time mode stream

The part reads a 256-bit serial stream clocked at SysClock divided by 256, once after `VccOk` (DS pp. 12, 14). Bit 0 is first. Table 4 (DS p. 12), established:

| Stream bits | Meaning |
|---|---|
| 0 | reserved, zero |
| 4:1 | write-back data rate, codes 0 to 8 (`DDDD`, `DDxDDx`, `DDxxDDxx`, `DxDxDxDx`, `DDxxxDDxxx`, `DDxxxxDDxxxx`, `DxxDxxDxxDxx`, `DDxxxxxxDDxxxxxx`, `DxxxDxxxDxxxDxxx`); 9 to 15 reserved |
| 7:5 with 20 | SysClock to pipeline multiplier. Bit 20 clear: codes 0 to 7 give 2, 3, 4, 5, 6, 7, 8, 9. Bit 20 set: only codes 3, 5 and 7 are defined, 2.5, 3.5 and 4.5; the other codes give no multiplier |
| 8 | byte order, ORed with the `BigEndian` pin: 0 little, 1 big |
| 10:9 | non-block write control: R4000 compatible, pipelined, re-issue (01 reserved) |
| 11 | timer interrupt on Int[5]: 0 enables it, 1 disables it |
| 12 | enable the external secondary cache |
| 14:13 | output driver strength |
| 15 | secondary RAM type: dual-cycle or single-cycle deselect |
| 17:16 | "system configuration identifiers", software visible in Config 21:20 |
| 19:18 | reserved, zero |
| 20 | integer or half-integer multiplier set |
| 21 | external bus width: 0 is 64-bit, 1 is 32-bit |
| 255:22 | reserved, zero |

- Config 21:20 on this part are two module-supplied identifier bits (stream bits 17:16), not a documented size code as in the NEC R5000 map. The stock PROM, Linux and OpenBSD read them as the secondary size, 512 KiB shifted left by the field, so a 1 MiB module needs 1 there (established; the PROM reading the same bits on this part is inferred). Config bit 17 has no data sheet counterpart: how the part sets it is unknown.
- The stream carries no secondary-size field. Size comes from the board and from bits 17:16 only by convention.
- Config bit positions for K0, IC, DC, IB, DB, SE, SC and SS are the R5000 ones according to Linux and OpenBSD (established). EC, EP, BE and the remaining fields are unknown on this part: Linux defines R4000-style EC (30:28) and EP (27:24), but nothing in an O2 kernel reads them.
- The factory module's stream word is unknown. The multiplier is the one field with a reading (see [Clock and strap codes](#clock-and-strap-codes)); the write-back pattern, secondary enable, identifier bits, endianness and bus width are unknown.
- Byte order: stream bit 8 ORed with the pin. How an O2 sets the pin is on [the O2 byte-order page](../../platforms/ip32/reset-byte-order.md#2-r5000-rm52xx-and-rm7000-crime-11-era).

## Interrupts, timer and reset

| Fact | Rating | Source |
|---|---|---|
| Six interrupt pins Int[5:0]*, ORed with bits 5:0 of an "interrupt register"; NMI* is ORed with bit 6. An external write request can update that register | established | DS pp. 9, 11, 14 |
| The internal timer interrupt can be routed to Int[5] or disabled by stream bit 11. The Cause bit it appears as (IP7 on the R5000) is not stated | established; the Cause bit is unknown | DS pp. 12, 14 |
| A dedicated interrupt vector, enabled by a Cause bit, exists. Its layout is not given | established that it exists; layout unknown | DS p. 11 |
| Count rate against the pipeline clock, and Compare behaviour: the sheet names only an "internal timer/counter". Count at half the pipeline clock is what Linux (calibrating against the CRIME timer and reporting twice the Count rate, `arch/mips/sgi-ip32/ip32-setup.c:66-74`) and NetBSD (flag "1 Count equals 2 clock cycles", `include/locore.h:156`, `mips/mips_machdep.c:376-390`) assume, and what the PROM assumes | unknown as hardware; established that Linux, NetBSD and the PROM assume half rate | DS p. 12 Table 4 (stream bits 19:18 reserved zero, so the stream selects no Count rate); [the PROM's clock routine](../../software/firmware/ip32/prom-r5000.md#finding-the-cpu-clock), which measures Count against the CRIME timer and prints twice the result, so it assumes the half rate rather than measuring the pipeline |
| `Reset*` must be asserted for any reset; `ColdReset*` for power-on or cold reset; `Reset*` alone asserted synchronously starts a warm reset | established | DS p. 14 |
| Architectural register values after cold, soft and NMI entries, the reset vector, ErrorEPC and Status effects | unknown. The R5000 page's vector and Status rules are NEC R5000 text, not RM5271 text. Would be settled by the RM5200 Family User Manual (not held) or a raw register dump after reset | none |

## Error detection

What the data sheet says about errors (Quantum Effect Devices, *RM5271 Microprocessor*, document rev. 1.3). Established as the sheet's statements.

- Parity coverage: instruction cache per word, data cache per byte with a single parity bit on the tag, secondary cache per byte (Table 3, p. 9; pp. 7-8). No error correction is mentioned for any of them.
- The SysAD bus is protected by an 8-bit parity check bus, SysADC[7:0], valid during data cycles (pp. 9, 13). SysCmdP is reserved: unused on input and zero on output for the RM5270 (p. 13).
- The SysCmd data identifier carries a flag that the data contains an error (p. 10), so an external agent can report a bad data word to the processor.
- Registers 26 (ECC) and 27 (CacheErr) exist (Figure 3, p. 5). The sheet gives neither layout, says nothing about what a parity error does to the pipeline, and does not describe a Cache Error exception. Those are unknown; the family manual is not held.
- NMI* is ORed with bit 6 of the interrupt register (p. 14); see [Interrupts, timer and reset](#interrupts-timer-and-reset).

## CACHE operations and Config as drivers use them

| Fact | Rating | Source |
|---|---|---|
| Config as read on R5000 and RM52xx: IC bits 11:9 and DC bits 8:6 (size 4 KiB shifted left by the field), IB bit 5 and DB bit 4 (line size 16 shifted by the bit), SE bit 12, SC bit 17 (1 means no secondary), SS bits 21:20 (512 KiB shifted left by the field), K0 bits 2:0 (3 is cacheable). OpenBSD adds a hazard: after a K0 write keep five instructions (RM52xx) or ten (RM7000) clear of kseg0. The data sheet agrees on two points: mode bits 17:16 appear in Config 21:20 and mode bit 12 enables the secondary. A two-bit SS spans 512 KiB to 4 MiB while the sheet lists at most 2 MiB | established | Linux `arch/mips/include/asm/mipsregs.h:634-654`, `arch/mips/mm/c-r4k.c:1004-1017`, `arch/mips/mm/sc-r5k.c:79-90`; OpenBSD `sys/arch/mips64/mips64/cache_r5k.c:87-91,293-313` |
| CACHE operations drivers issue, as op-field codes: `0x00` Index Invalidate (I), `0x01` Index Writeback Invalidate (D), `0x0d` Create Dirty Exclusive (D), `0x14` Fill (I), `0x11` Hit Invalidate (D), `0x15` Hit Writeback Invalidate (D), `0x19` Hit Writeback (D), and `0x17` Page Invalidate (S) in 4 KiB steps over the external secondary (OpenBSD marks it "Only RM527[0-1]"). NEC's R5000 table (*VR5000, VR10000 Instruction User's Manual*, August 2000, printed p. 17, Table 1-27; the R5000, not the RM5271) lists the same encodings plus Flash (S) at `0x03` and Index Load and Store Tag for I, D and S. The RM5271's own list is not held: the codes above are the ones a driver is seen to use, not a complete list | established | OpenBSD `cache_r5k.c:67-82,193-210`; Linux `cacheops.h:50-51,78`, `sc-r5k.c:21-32` |

## More on the caches

| Fact | Rating | Source |
|---|---|---|
| Primary instruction cache: virtually indexed, physically tagged, word parity, 24-bit physical tag, valid bit. Set A can be locked by a Status bit | established | DS p. 7 |
| Primary data cache: byte parity, write-back or write-through per page, one-entry store buffer | established | DS p. 7 |
| Secondary: external, direct-mapped, block write-through with byte parity, 32-byte lines, controller "identical to the RM5270"; write-through data never goes to it | established | DS pp. 6, 8, 9 |
| Write buffer of four 64-bit entries | established | DS p. 8 |
| CACHE operation list, CP0 secondary enable and size controls, page-invalidate and tag formats: the data sheet delegates them to the RM5200 Family User Manual, which is not held (Library searched 2026-12-13). The secondary enable is Config bit 12 and the size field Config 21:20 by driver evidence; tag formats are unknown | unknown for the full list and tag formats; established for the codes drivers use (below) | DS p. 8 |

## Differences from the R5000

Read against [devices/r5000](../r5000/README.md): PRId implementation `0x28` instead of `0x23`; the raw words `0x000028a0` for PRId and FCR0 are inferred for the O2 module, not the R5000's `0x00002321` and `0x00002310`; MAD, MADU and MUL are instructions the R5000 page does not list (WAIT is on both pages, [the R5000 page](../r5000/README.md#wait)); the Status and Cause lock and vector bits exist; the mode stream is Table 4 above (an external bus width bit 21, identifier bits 17:16 in Config 21:20, a timer routing bit 11) where the R5000 page gives Table 10-1 of another vendor; the multiplier set runs to 9 and includes half steps; the instruction TLB has 2 entries. The TLB (48 pairs, 4 KiB to 16 MiB), the 32 KiB two-way primary caches, the 36-bit physical space and the secondary controller class are unchanged. Established or inferred as the rows above state.

## Errata and workarounds

- The IDT79R5000 errata (revision 1.2, July 1996) is R5000 evidence, not RM5271 evidence. It is on [the R5000 page](../r5000/README.md#revision-differences-and-errata). Whether any item holds on the RM5271 is unknown.
- OpenBSD installs the R5000 TLB-miss workaround on RM52xx ("a documented errata for these chips") and its idle loop for R4600 to RM7000 flushes writes before WAIT, citing an erratum that standby mode mishandles bus signalling (`sys/arch/sgi/sgi/machdep.c:544-559`, `sys/arch/mips64/mips64/context.S:80-100`). Established. The errata documents are not held.
- IRIX (6.5.7 kernel source; established): the kernel installs the probing user TLB-refill handlers for implementation `0x28` as it does for `0x23` on IP32, and the generic start-up enables the probing handler for `0x28` only when a boot variable named for it asks. The long-integer conversion workaround is disabled for any implementation other than `0x23` major revision 1, so `0x28` does not run it.
- The O2 PROM's early check refuses an unrecognised implementation byte: see [Identity](#identity).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [CP0 registers](#cp0-registers), [Identity](#identity) and [Config fields](#config-fields) |
| reset values | Unknown: the architectural register values after cold, soft and NMI entry (the data sheet gives only the reset pins and the mode stream); would be settled by the RM5200 Family User Manual (not held) or a raw register dump after cold reset on a part. What the sheet does give is under [Interrupts, timer and reset](#interrupts-timer-and-reset) and [Boot-time mode stream](#boot-time-mode-stream) |
| bring-up sequence | [Boot-time mode stream](#boot-time-mode-stream); the O2 PROM side is [the PROM's use of Config](../../software/firmware/ip32/prom-r5000.md#where-the-prom-writes-config) |
| interrupts | [Interrupts, timer and reset](#interrupts-timer-and-reset) |
| DMA and descriptor formats | Not applicable: the processor has no DMA engine and no descriptors; its only inbound path is the external write to the interrupt register, under Interrupts |
| byte order | [Boot-time mode stream](#boot-time-mode-stream) (stream bit 8 ORed with the `BigEndian` pin) and [the O2 byte-order page](../../platforms/ip32/reset-byte-order.md#2-r5000-rm52xx-and-rm7000-crime-11-era) |
| error behaviour | Unknown: the ECC and CacheErr layouts and what a Cache Error exception does on this part (the sheet shows only that registers 26 and 27 exist); would be settled by the RM5200 Family User Manual (not held). What the sheet states is under [Error detection](#error-detection) |
| timing and ordering | [Interrupts, timer and reset](#interrupts-timer-and-reset) for Count and [CACHE operations and Config as drivers use them](#cache-operations-and-config-as-drivers-use-them) for the K0 write hazard |
| revision differences | [Differences from the R5000](#differences-from-the-r5000) and [Identity](#identity) |
| software expectations | [Modules, options and software](#modules-options-and-software) and [CACHE operations and Config as drivers use them](#cache-operations-and-config-as-drivers-use-them) |
| pixel formats and arithmetic | Not applicable: no pixel path; floating-point arithmetic is IEEE 754 single and double, described under [Instruction set and FPU](#instruction-set-and-fpu) |
| algorithms | [Address translation](#address-translation) (Random replacement and Wired entries) and [More on the caches](#more-on-the-caches) (parity) |
| errata and driver workarounds | [Errata and workarounds](#errata-and-workarounds) |
| board wiring | Unknown: the module's wiring of Int*[5:0], `BigEndian`, `ModeIn` and the mode PROM pads; would be settled by an R5000-family module schematic (see [the connector page](../../platforms/ip32/cpu-module-connector.md)) |

Checklist: complete

## Unknown

The strap word and Config of the factory module. Searched on 2026-12-24: the DS Table 4 stream definitions (no factory value), the PROM 4.18 Config readers ([prom-r5000.md](../../software/firmware/ip32/prom-r5000.md); EC and EP are not read on the R5000 route), the Library for an O2 RM52xx Config print (none), and the durable evidence store for O2 CPU prints (the 300 MHz print held has revision and speed only, no Config). Whether EC follows the multiplier on this part is unknown. PRId bits 31:16; every reset value; the Count rate as hardware (half the pipeline clock is what Linux, NetBSD and the IP32 kernel assume); the RM5200 family manual's CP0 and CACHE tables. The strap word and Config are settled by reading the module's mode PROM or a Config print on a running module; the Count rate by one run that measures Count against a known clock; the rest by the RM5200 family manual. The routes are also on the platform page. The RM5200 family manual was searched for in the Library on 2026-12-13 and is not held; with it, reset state, ECC and CacheErr layouts, the Cache Error exception and the full CACHE list would be settled.

## Cold read

Last read at b2da868a4cdb on 2026-12-24: 3 gaps fixed, 7 hardware-only, 15 model approximations listed below.

- PRId and FCR0 `0x000028a0` with bits 31:16 zero; page: bits 31:16 unknown. Partial: PRId bits 31:16 need a full-width word from an O2 module.
- Config reset image IC 3, DC 3, IB and DB 1, SS 1, SC 0, SB 1, K0 2, bit 16 and EM, EB set; page: reset Config unknown, SB and K0 undefined for this part. Partial: the raw Config word after cold reset.
- Count at half the pipeline clock (CCRes 2); page: hardware rate unknown. Partial: the Count rate as hardware.
- Timer interrupt drives Cause IP7, the R5000 bit; page: the Cause bit is not stated and mode stream bit 11 is not read.
- Status bits 24:23 and Cause bit 23 read zero with writes logged; the vector stays at 0x180 and IV is never set; page: layout unknown.
- Status, Cause, FCR31 and LLAddr write masks copied from the R5000 definition (Status 0xF653FFFF, Cause 0x300); page gives no layout for them.
- WAIT with IE clear resumes without taking the interrupt; page: whether WAIT sets IE is unknown. Partial: whether WAIT sets IE, by a run with IE clear.
- WAIT with the line's IM bit clear leaves the CPU halted; page (inferred) says any pending interrupt ends standby. Partial: whether a masked line ends standby.
- SPECIAL2 words other than MAD, MADU and MUL, MSUB and CLZ included, raise Reserved Instruction; page: trap behaviour unknown.
- CACHE operations have no effect and Index Load Tag reads zero; page: full CACHE list and tag formats unknown. Partial: tag formats and the full CACHE list.
- Primary and secondary caches act as coherent RAM, so a cached store is seen by an uncached read at once; contradicts the page (write-back data cache per page, secondary write-through with a four-entry write buffer).
- WatchLo and WatchHi accept writes and raise no exception; page: whether registers 18 and 19 exist is unknown.
- A guest access to Config select 1 raises Reserved Instruction, because a nonzero select needs MIPS32; the definition's Config1 value (FP, WR, MMU 47) is internal metadata only; page: not in Figure 3, existence unknown.
- Warm reset keeps registers (cfg warm_reset_preserves_registers); page: architectural reset values unknown.
- No mode stream is read: pipeline clock, EC and EP come from the machine and the caller; page: stream encoding established, the factory stream word unknown (only the multiplier has an inferred reading).
