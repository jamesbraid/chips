# R16000 processor

This page covers the MIPS R16000 as the public sources describe it: the identity word, how printed revisions relate to the raw identity word, the printed FPU and cache lines of the 1.0 GHz and 700 MHz parts, what public software expects of the part, and what is unknown. The identity constants are in [devices/r10000_identity/registers.toml](../r10000_identity/registers.toml), generated to [devices/r10000_identity/registers.md](../r10000_identity/registers.md). The register layouts of the R10000 family are on the other pages linked from [README.md](../../README.md).

Also searched as: R16000, R16K, R16000A, 700 MHz, 800 MHz, 1 GHz, IP53, IP59, Origin 350, Tezro, C-brick, PIMM, Config0, tap, processor tap, cache clock, `f50`, `f41`, `f42`.

Nothing here was read from silicon or from a running machine. No R16000 processor manual is cited, so each claim is either inferred, or a printed line whose meaning for the part is inferred.

## Sources and grades

- Linux at the `references/code/linux` pin (`c339f4010dea`): `arch/mips/include/asm/cpu.h` (line 77, `PRID_IMP_R14000` covers R14K and R16K), `arch/mips/kernel/cpu-probe.c` (lines 1236-1251) and `arch/mips/mm/c-r4k.c` (lines 374-390). Lines checked at that pin. A driver shows what software expects, so its statements about the part are inferred.
- OpenBSD at the `references/code/openbsd` pin (`7011342f6a72`): `sys/arch/sgi/sgi/sginode.c` (lines 262-274, the KLCONFIG CPU record) and `sys/arch/mips64/mips64/cpu.c` (lines 140-142, 195-201 and 312-318, the revision print). The earlier line ranges for commit `9117996` could not be reproduced and are dropped. `sys/arch/mips64/mips64/cache_r10k.c` (lines 19-28 and 60-80) was re-read for the cache claim below. Inferred.
- Printed boot output. The 1.0 GHz Tezro captures are already cited in [platforms/ip35/ip35-prom-cpu-config-table.md](../../platforms/ip35/ip35-prom-cpu-config-table.md). A 2009 OpenBSD boot log of a 1 GHz Origin 350 (Miod Vallat's "Origin 350 support" post to sgi@openbsd.org, 11 October 2009, as reproduced in his OpenBSD/sgi story, part 5), and a 700 MHz Origin 350 forum post in nekonomicon thread 16729141, are the other two. All three were read in their retained copies and match the table below, except where noted. A printed line is established as text. What it says about the part is inferred, because firmware may print data that it did not read from the processor.
- SGI, *Origin 350 Server System User's Guide*, 007-4566-001, printed pages 75 and 114-118, lists processor and memory populations for the IP53 compute module. The populations were not extracted here.

## Short answers

| Question | Answer | Rating |
|---|---|---|
| How is the printed tap formed (including bit 22) | Config0 bits 28:25 give the low four bits and bit 22 gives bit 4. A 1 GHz Tezro prints `Tap 0x15`: bits 28:25 = 5, bit 22 set | established (the PROM's own printers and a Tezro capture); see [the speed table](../../platforms/ip35/ip35-prom-cpu-config-table.md) |
| Which tap values does the PROM accept for an R16000 | The CPU PROM checks no tap value. The BaseIO monitor's interactive configuration editor does. For a CPU entered as R16K it accepts 0 to 5, 8 to 13, 16 to 21 and 24 to 29; 6, 7, 14, 15, 22, 23, 30 and 31 print "undefined tap setting 0x%x"; 32 and above are not applied. For R10K/R12K and R14K it accepts 0 to 5 and 8 to 13, prints "undefined tap setting" for 6, 7, 14 and 15, prints "invalid tap setting for this CPU type" for 17 and above, and ignores 16 and negative values. The R16K path writes the low four bits to Config0 bits 28:25 and bit 4 of the value to bit 22; the other types write only bits 28:25 | established (IP35 PROM 6.210 BaseIO monitor; [validator page](../../platforms/ip35/prom-cpu-config-validator.md#the-configuration-editors-tap-rules)) |
| What PROM, IRIX and the L1 expect of PRId and Config0 | **CPU PROM:** the early check writes the flashed word to Config, reads it back and compares bits 15:0 and then bits 24:16 of the two words, so Config0 is checked against the flash record and not against a PRId-derived value; a mismatch stores `0xb4` to two per-slice registers and disables the processor (`0x1fc006ac` to `0x1fc006fc`, PROM 6.210). The one use of PRId found is the banner print (`dmfc0` at `0x1fc03ce4`); the other callers of its CP0 reader that pass register 15 were not all traced, so a PRId comparison elsewhere in the PROM is not ruled out. **BaseIO configuration editor:** accepts or rejects a tap by the processor type typed in, never by PRId ([tap rules](../../platforms/ip35/prom-cpu-config-validator.md#the-configuration-editors-tap-rules)). **IRIX 6.5.30:** the IP35 kernel reads Config only to size the caches (six read sites; see the speed-table page) and has no expectation of a Config0 value; the `hinv` program names the part from PRId (implementation `0x0f`, major 3 or more prints as R16000, with major minus 2 as the printed revision). **L1:** the L1 image (IRIX 6.5.30, `l1.bin`) has no string naming a processor type, PRId or Config0 (string search, with `cpu` strings present as a positive control), and its host request set carries CPU presence and enable only ([L1 requests](../../software/firmware/snprom/l1-requests.md)). | established for the early Config compare, the editor, the kernel's Config reads and the L1 string search; unknown whether any other PROM routine compares PRId; settled by listing every call of the PROM's CP0 reader with register 15 |
| What marks CPUs 1 to 3 "failed early init" | the early flash check above, applied per processor: a processor whose read-back Config differs from the flashed word in those bits is disabled | established for the check; that it is the check behind the "CPU failed early init" message is inferred; which field differed on a given machine is unknown |
| Which systems carried an 800 MHz R16000 C-brick | SGI documents name "R16KA 700 MHz and 800 MHz" for the C-brick (007-4576-006 p. 17); no document held lists the systems, the PIMM part, the tap or the cache size | unknown; settled by a `hinv` of an 800 MHz C-brick or its PIMM part list |
| PIMM part number, processor and FPU revision of an 800 MHz C-brick PIMM | the only R16000 C-brick part number held is `030-1823-001` (600 MHz, built as an R14000A per 007-4364-008 p. 8) | unknown for 800 MHz |
| Tap and cache size of an 800 MHz C-brick PIMM | the speed table has 800 MHz rows with tap `0xa` (4 MiB and 8 MiB) and with tap `0xb`; which a C-brick PIMM presents is not recorded | unknown |
| What the PROM does with the class-0 row | The table lookup (`0x1fc1f3a0` in the CPU PROM, `0x130d6550` in the BaseIO monitor) picks its row index from bits 15:12 of the board word: `0x2000` gives `0x30` plus the low nibble, `0x4000` gives `0x20` plus the low nibble, `0x8000` gives `0x10` plus the low byte, and any other value (class 0 included) takes the first low nibble from the bottom that is not `0xf`. Which of the 29 rows a C-brick's class-0 word selects is not recorded | established for the selection rule ([validator page](../../platforms/ip35/prom-cpu-config-validator.md)); the C-brick board word is unknown |

## Identity word and printed revisions

- The implementation byte is `0x0f`, shared with the R14000. A revision whose major nibble is 3 or more is an R16000 (Linux `cpu-probe.c` line 1237: `((processor_id >> 4) & 0x0f) > 2`), and the Linux rule is in [devices/r10000_identity/README.md](../r10000_identity/README.md). Established for Linux.
- OpenBSD prints an R16000 with two subtracted from the major revision nibble (`cpu.c` lines 195-201; for the FPU line, `cpu.c` lines 312-318 subtract two only when the CPU and FPU words are equal). Established for OpenBSD at the pin; the meaning for the raw word is inferred from its print code (`R10K_R16000_DISPLAY_MAJOR_OFFSET` in the defs). Under this rule the printed 3.0 of a 1.0 GHz part is raw major nibble 5, so its raw word is `0x0f50`. A printed 2.1 is raw major nibble 4, so its raw word would be `0x0f41`.
- The OpenBSD print takes its CPU and FPU revisions from firmware KLCONFIG records, not from a CP0 or CP1 read. A printed revision therefore shows what firmware wrote to KLCONFIG. Inferred.
- A printed 2.x does not read as an R14000 once the offset is applied. The Linux test on raw `0x0f41` gives major nibble 4, which is an R16000. The R14000 example in [devices/r10000_identity/README.md](../r10000_identity/README.md) (`2.4` reads as R14000) is about raw words only. Do not run a printed revision through that raw test.
- The raw `0x0f50` value for the 1.0 GHz part (`R10K_R16000_PRID_1GHZ`) is inferred. The PROM banner prints `f50` for four processors on a public Tezro capture. The held IP35 PROM 6.210 (unpacked segment sha256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`, load address `0x1fc00000`) prints that field from a raw read: the master path at `0x1fc6a1c8` calls the CP0 reader with register 15, whose dispatch lands at `0x1fc03ce0` (`jr ra`), with `dmfc0 v0, c0_prid` (`$15`) in its delay slot at `0x1fc03ce4`, and the result goes to the console formatter at `0x1fc6a1d0` to `0x1fc6a1d4` with no mask or adjustment between (the slave path at `0x1fc6af50` is the same). **Established** for that image. The capture carries no image hash; its banner (6.210, built Aug 26 2004) and payload length `0x1686a8` match the held image, so the capture's `f50` being the full CP0 word is **inferred**, not established. No raw read on a part exists, and nothing here transfers it to the 700 or 800 MHz parts.
- The other raw-revision candidates are weaker. A printed 2.1 (600 and 700 MHz Origin 350 posts) and a printed 2.2 (800 MHz Tezro) give `0x0f41` and `0x0f42` only through the OpenBSD subtract-two rule, which is a decoding of KLCONFIG, not of a raw word: inferred. Two PROM prints of raw `f42` exist (a Fuel on PROM 6.211 and a four-processor graphics blade on PROM 6.210); they show the printed text, not the clock or L2 size. Whether `0x0f41` is uniform across 700 MHz parts is **unknown**: the Tezro 700 MHz listings print 2.1, but a 700 MHz board of part `030-1868-002` (an Onyx-class host board in a public listing) prints 2.2, so one raw word does not cover every 700 MHz board. Settled by a raw PRId print from each 700 MHz board population.

## Printed identity by population

| Population | Printed by | What it prints | Grade |
| --- | --- | --- | --- |
| 1.0 GHz Tezro, node board printed as "IP35 Node Board" (the capture does not print IP59), PROM 6.210 | PROM banner and `hinv -v` | R16000 revision 3.0; banner revision `f50` on four processors; 16 MB secondary cache at 333 MHz, tap 0x15 | Printed line, inferred meaning |
| 1.0 GHz Tezro, same capture | `hinv -v` | FPU named R16010FPC, revision 3.0 | Printed line, inferred meaning |
| 1 GHz Origin 350, OpenBSD boot log of 2009 | OpenBSD attach | R16000 revision 3.0; 32 KiB two-way L1 instruction and data caches; 16 MiB two-way L2; FPU revision 10.11 | Printed line, inferred meaning |
| 700 MHz Origin 350, 8 MiB L2, after a module swap | PROM (forum post, thread 16729141) | R16000 revision 2.1 on four processors | Printed line, inferred meaning |
| 600 MHz Origin 350, 4 MiB L2, original module (same post) | PROM (same post) | Two R16000 processors, revision 2.1 | Printed line, inferred meaning |

The two 1 GHz FPU prints disagree: 10.11 on the OpenBSD Origin 350 and R16010FPC revision 3.0 on the Tezro. Nothing here explains the difference.

The PROM that printed revision 2.1 in the forum post has not been shown to use the OpenBSD decoding. So raw `0x0f41` for the 700 MHz part is a candidate only. The 1.0 GHz values fit the offset rule, but that fit does not prove it.

## What public software expects

- Linux treats implementation `0x0f` parts as MIPS IV, with a 64-entry TLB, an FPU, 32 floating-point registers, counter and watch support, and LL/SC. Inferred. The 64-entry TLB count is the `R10K_R16000_TLB_ENTRIES` constant.
- Linux treats the R16000 secondary cache as inclusive (`c-r4k.c`, lines 374-390). Inferred. No hardware check was made.
- OpenBSD uses the R10000-family cache operations for the R16000. It reads the primary and secondary sizes and the secondary line size from Config0 rather than assuming one board's population. Inferred (`cache_r10k.c` header names the R16000; `Mips10k_ConfigCache`, lines 60-80, derives all three sizes and the L2 line size from Config0).
- SGI's *SpeedShop User's Guide*, 007-3311-011, printed page 61, groups the R12000, R14000 and R16000 in its hardware-counter table (Table 4-3, printed page 61; checked) in its hardware-counter event table. The event numbering is covered in [devices/r14000_perf_counters/README.md](../r14000_perf_counters/README.md).

## Config0 reset words

The PROM speed table has one row per candidate part ([the table](../../platforms/ip35/ip35-prom-cpu-config-table.md)), read in full in PROM 6.210 at offset `0x152020`; the electrical mode bits the processor latches at reset are bits 24:0 of the flashed word, and tap sits above them (bits 28:25 plus bit 22). Rows whose cache size, clock and tap match the printed tap and L2 of an R16000 population, with the mode bits (bits 24:0) beside them (**inferred**: nothing in the table names the processor type, so the match rests on the printed tap and L2 size):

| Population | Row, offset | Word | Bits 24:0 | Tap |
| --- | --- | --- | --- | --- |
| 700 MHz, 4 MiB L2 | 26, `0x1521c0` | `0x589bad85` | `0x009bad85` | `0xc` |
| 800 MHz, 4 MiB L2 | 20, `0x152160` | `0x549baf85` | `0x009baf85` | `0xa` |
| 800 MHz, 8 MiB L2 | 21, `0x152170` | `0x549caf85` | `0x009caf85` | `0xa` |
| 900 MHz, 8 MiB L2 | 28, `0x1521e0` | `0x569cb185` | `0x009cb185` | `0xb` |

Rows 17 and 26 share bits 24:0 and differ only in tap, so the 700 MHz mode bits do not by themselves say which of the two a part uses; the printed `Tap 0xc` picks row 26. These are firmware table values, not values read from a part, and nothing here shows reset latches them into Config0 unchanged.

The 700 MHz, 200 MHz bus, 8 MiB reset word that the IRIX 6.5.30 flash updater holds is the same word as row 10 of the PROM speed table, `0x569cad85`. See [platforms/ip35/ip35-prom-cpu-config-table.md](../../platforms/ip35/ip35-prom-cpu-config-table.md). That is a firmware table value. It is not a reset value read from a part, and nothing here shows that reset latches it into Config0. The 1.0 GHz word is unknown, as that page explains.

## Unknown, and what would settle it

- **Raw CP0 PRId and CP1 revision for each population.** Settled by a raw read at reset, before firmware runs, on a part of each population. A printed line does not settle it.
- **Config0 reset latching and writable mask.** Whether reset loads Config0 bits 24:0 from the mode word, as the R12000 manual describes for its own part, is unknown for the R16000. Settled by a reviewed R16000 processor specification, or by a raw Config0 read after cold reset on a part, paired with the board's flash configuration.
- **The 800 MHz print.** One source says an 800 MHz IP53 part prints revision 3.0. Another says 800 MHz prints 2.2. These conflict and are not resolved here. Settled by a printed 800 MHz boot line with its source.
- **The two 1 GHz FPU prints.** 10.11 and R16010 revision 3.0 disagree. Settled by a raw CP1 read, or a boot line for each module that names its firmware.
- **R16000A.** No population here is shown to be an R16000A, and the raw identity of any R16000A is not known. Settled by a processor specification or a printed raw identity.
- **Soft Reset effect on Config0 and WatchLo/WatchHi.** Unknown, as it is for the R14000 in [devices/r14000/README.md](../r14000/README.md). Settled by reading these registers after a soft reset, not after a cold reset, on a part.
- **Differences from the R14000.** Cache diagnostics, exception handling, performance counters and reset differences are not established. The R14000 rules are not carried over to the R16000 without a source for each one.
- **Secondary-cache syndrome field in performance control 0, bits 31:23.** The R12000A manual names it for the R12000A only, and no R16000 record exists here. Settled by an R16000 specification or a fault-injection read on a part. See [devices/r12000a_variant/README.md](../r12000a_variant/README.md).
- **Secondary-cache line size.** Linux reads it from Config for this part, but no printed Config line of an R16000 was checked. Settled by a printed Config line from a part.
- **Which IP53 and IP59 variants the machine accepts.** Settled by the Origin 350 manual pages named above and by inventory captures of processor revision, speed and cache size.

## Search for a public R16000 manual (September 2026)

No revision-labelled manufacturer manual for the R16000 (or a VR16000) was found. This is a result of the routes tried, not proof that none exists. The routes, as a prior search note records them (carried from that note; not re-run here):

- Library searches over files, code and mail for `R16000` completed with no manual. The queries `VR16000 user manual` and `VR16000 R16000 User's Manual Config0` returned no hits in any of the three, and the names `VR16000` and `VR14000` returned none. An attempted web lookup failed at name resolution, so no live web result is claimed.
- A public Linux mailing-list exchange on the R10K family and the `wait` instruction (March 2017, message-id `20170328142502.GC5734@linux-mips.org`) records a participant's inability to find R14000 or R16000 manuals. The observation is dated and does not establish current absence.
- The sibling manual NEC, *VR10000 Series 64-/32-bit Microprocessor User's Manual*, fourth edition, March 2001, document `U10278EJ4V0UM00` (VR10000, VR12000 and VR12000A coverage) is a design lead only. No R16000 Config0 claim is taken from it, and the VR12000A manual does not bridge the revision gap by itself.

**Not established, and the order in which it can be.** The raw CP0 PRId and the Config0 cold-reset word of an Origin 350 processor, each field's power-on value, the `mtc0` writable and read-as masks, and behaviour across soft reset remain **unknown**. A value read at a firmware monitor or by an operating system is a post-firmware state unless a trace shows no earlier Config0 write, and firmware-selected cache and mode fields are firmware programming, not processor reset defaults. The routes, in order: a public R16000 or VR16000 manual with document number and edition, checked against an independent public driver; a raw PRId and Config0 capture from the exact part (this confirms only the state at the capture point); a reset-time trace before the first Config0 write (this separates silicon reset from firmware set-up); a controlled per-bit write, read and restore test, which needs hardware approval under the repository rules.
