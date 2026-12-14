# Indigo R4000 (IP20)

The R4000 Indigo workstation: the processor board, its memory, its slots and the pages that describe them. IP20 is the board; the
R3000 Indigo is IP12 and shares only some chips (see the [MC page](../../devices/mc/README.md#ip12-r3000-indigo)).

Pages for this board:

- [address-map.md](address-map.md): physical map, and the order in which the PROM programs the MC.
- [interrupts.md](interrupts.md): which device drives which INT2 bit.
- [gio.md](gio.md): GIO32 slots, product-ID probing, graphics-board probes, arbitration.
- [prom-software.md](prom-software.md): what PROM 4.0.5D (and the changes in 4.0.5G) does.
- [serial.md](serial.md): the three Z85C30 chips, the console, keyboard and mouse.
- [keyboard-mouse.md](keyboard-mouse.md): the keyboard's key numbers, control bytes, reset handshake, layout ids and repeat, and the mouse packet.
- [graphics-dma.md](graphics-dma.md): how the Express (GR2) driver uses the MC graphics DMA engine: GIO port address, modes `0x54`/`0x56`, geometry, completion polling.
- [vme.md](vme.md): why IRIX prints "VME bus: adapter 0" on an Indigo that has no VME slot, and what makes it stop.
- [audio.md](audio.md): the DSP56001 audio block as the host sees it: HPC1 DSP registers and SRAM, the PROM's probe and boot chime, what a model needs.
- [audio-microcode.md](audio-microcode.md): what the IRIX microcode and the DSP diagnostics do to the HPC1 DSP registers, HAL1, the SSI and the timer: interrupts, start-up polls, transmit rate decode, folded DMA and the unexplained bits.
- [audio-rings.md](audio-rings.md): the ring protocol between the IRIX audio driver and the microcode: layouts, who moves which index, the `intreq` and `fillpt` interrupt rule, command and reply words.
- [audio-dsp56001.md](audio-dsp56001.md): the DSP56001 against a 56300-family core: the priority register, the SCI timer and the factory sine, mu-law and A-law ROM contents.
- Chips on the board: [MC](../../devices/mc/README.md), [INT2](../../devices/int2/README.md), [HPC1](../../devices/hpc1/README.md),
  [WD33C93](../../devices/wd33c93/README.md), [DP8573A clock](../../devices/dp8573a/README.md).

## Short answers

- **Clocks and RAM (R4000 Indigo, IP20).** R4000 at a 50 MHz master clock, 100 MHz internal (R4400: 75 and 150 MHz); 8 KiB + 8 KiB primary caches (16 KiB each on the R4400); 1 MiB unified secondary cache; three SIMM groups of four, 4 MiB smallest bank, 384 MiB largest total. Grades in [Board facts](#board-facts); the machine's `hinv` shows "100 MHZ IP20" and "150 MHZ IP20".
- **Real-time clock part (DP8573 or DP8572A).** The software contract is the DP8573A register map (IRIX and the PROM name it
  8573, and use none of the DP8572A-only registers), so a model implements the DP8573A. The marking of the chip fitted on the R4000
  board is **unknown**: the only held schematic is the R3000 Indigo's, which names a DP8572A. Unknown: whether the R4000 board reuses
  that part, would be settled by an IP20 schematic or bill of materials, or a photograph of the clock chip. Detail and the differences
  between the two parts: [DP8573A clock](../../devices/dp8573a/README.md#dp8572a-against-dp8573a).
- **What `Config` and the tag probe must return for "1 Mbyte".** `Config.SC` (bit 17) = 0 is all the kernel reads; `Config.SS` and `Config.SB` are never tested by the sizing code (SS = 0 joint, SB = 3 for 128-byte lines is **inferred** for the hardware). The secondary tag array must answer Index Load Tag as in [secondary cache sizing](#secondary-cache-sizing-established). Tag fields: PTag bits 31:13, state 12:10, virtual index 9:7, ECC 6:0 ([tag table](#secondary-tag-and-cache-ops-r4000-manual)).
- **Page colours.** The kernel always uses eight colours (mask 7 with 4 KiB pages), whatever the cache sizes; see the end of [Secondary tag and CACHE ops](#secondary-tag-and-cache-ops-r4000-manual).

## Board facts

Labels follow [AGENTS.md](../../AGENTS.md). Sources: *R4000 manual* is the MIPS R4000 Microprocessor User's Manual, second edition
(page numbers are the manual's own); *Owner's Guide* is IRIS Indigo Workstation Owner's Guide 007-9065-050; *MC spec* is the MC chip
specification, revision 1.15; *IRIX source* is the public tree; *PROM* is 4.0.5D `070-8116-004`, listing addresses (4.0.5G `070-8116-005` where marked); *hinv captures* are four published `hinv` listings of R4000 Indigos (two with a
100 MHz R4000, two with a 150 MHz R4400); *Usenet* posts are cited by message-id.

### Processor

| Fact | Value | Grade, source |
|---|---|---|
| CPU on the base board | MIPS **R4000 with a secondary cache** (R4000SC), on a replaceable module on the CPU board; later modules carry an R4400 (same board, same PROM family). | **established**: Owner's Guide p. 145 ("the CPU module is the large elevated module"; the procedure is for the R4000 family board) and pp. 172–173 (conformity declarations naming "R4400 75 MHz processor" on p. 172 and "R4000 50 MHz processor" on p. 173; a marketing name, not a clock measurement); every held `hinv` capture shows a secondary cache. The no-secondary-cache variant (R4000PC) is not shown by any source: **unknown** that one shipped. Firmware does handle it (see Caches). |
| Chip revisions seen | R4000 revision 2.2 and 3.0 (FPU "R4010", revision 0.0); R4400 revision 5.0. | **observed**, `hinv` captures. The kernel keeps a jump workaround below revision 3 (the IP20 kernel board code, established). |
| MasterClock | **50 MHz** on the R4000 module; 75 MHz on the 150 MHz R4400 module. | **established** for the 50 MHz R4000 (MC spec p. 2, "currently a 50 MHz bus", and 5.7 p. 30, "50 MHz (20 ns)"; the PROM's measured-clock table has 50 MHz; Owner's Guide p. 173 names the 50 MHz model; kernel comment "50MHZ R4000": 20 timer ticks per 1024 instructions, the kernel delay-loop code, public IRIX source); 75 MHz for the R4400: **established** from the Owner's Guide model name and `hinv` ("150 MHZ"). |
| PClock (internal) | MasterClock × 2: **100 MHz** (R4000), 150 MHz (R4400). | **established**: R4000 manual p. 229 ("PClock at twice the frequency of MasterClock"); IRIX doubles the measured master clock for R4000 to report the rating (`cpu_mhz_rating`, the kernel delay-loop code; the hinv inventory call uses `2 * cpufreq`, in the IP20 board code). `hinv` shows "100 MHZ IP20" and "150 MHZ IP20". |
| System-interface (SysAD) clock | **50 MHz** = PClock ÷ 2 on the 100 MHz R4000 (`Config.EC` = 0). For the R4400 at 150 MHz the MC stays at 50 MHz, so `Config.EC` = 1 (÷ 3). | the MC's clock is **established** at 50 MHz (MC spec 5.7, p. 30, and 5.13, p. 33: CPU memory timing counts "20 ns" clocks). The RPSS divider `0x0104` giving a 100 ns tick at that rate rests on the comment "100ns counter for 50Mhz MC" in the IP20 PROM source (start-up code) (line 333 of the public IRIX tree): public IRIX source only, a QEMU manual page must not cite it. The divisor values are **inferred**: the divisor field is boot-mode strapping (R4000 manual p. 91, Table 4-12) that no Indigo firmware reads. |
| How the PROM measures the speed | Times a short loop against 8254 counter 2 (not the RTC), which counts at 1 MHz. The loop is copied to RAM and run from its cached alias. It is run 11 times at most (one attempt and ten retries) until the elapsed count is 20 to 400 ticks inclusive; then it rounds to a table of master clocks (8, 12, 16, 20, 25, 30, 33, 36, 40, 50, 66, 75 MHz at `0xbfc53d80`). When no attempt lands in range it falls back to 75 MHz, printing "Can't determine CPU speed". Stored as the `cpufreq` variable that `hinv` reads. | **established**: PROM `0xbfc2b7e0` (table `0xbfc53d80`, fallback word `0xbfc53dac`, which is the 75 MHz entry; the routine at `0xbfc2ca70` is copied to `0xa8745400` and entered through its cached alias; the accept test and the retry counter are at `0xbfc2b884` to `0xbfc2b8ac`; the timed loop programs counter 2 (control `0xb4`, count `0x2710` = 10000), spins in a two-instruction `bgtz`/`addiu` loop whose counter starts at 0x200 and is decremented in the delay slot, so the branch is tested 513 times and the loop is 513 iterations, 1026 instructions, not 512 and 1024; it then latches the counter and returns 10000 minus the count; the whole block runs twice and the second pass is the measurement; the result is `(1000000 / ticks) << 10`, so the formula still treats the loop as 1024 instructions, matched to the nearest table entry; 20 ticks give 51.2 MHz and so 50). The success branch is taken only while the retry count is below ten, so an in-range count on the eleventh attempt still prints the failure message (read from `0xbfc2b884` to `0xbfc2b8ac`; **established** from the code, no machine is known to need it). 4.0.5G has the identical routine at `0xbfc32820`. Public the PROM's standalone library source (CPU frequency measurement) (4.0.5G has the same table at `0xbfc5ac30`, with 67 MHz in place of 66 MHz). A model must make the timed loop take about 20 timer microseconds for the 50 MHz result, or the 75 MHz fallback shows. The 150 MHz R4400 would run 1024 instructions in about 14 µs, below the 4.0.5D lower limit, so the fallback gives the right answer there by accident: **inferred**. |
| How the kernel measures speed | Not read from the PROM. The kernel times 8254 counter 2 against CP0 Count itself: it programs counter 2 with control `0xb4` and count `0x0164` (356), reads Count, then repeatedly latches the counter (control `0x80`) and reads its low and high bytes until the high byte is 0 (so at least 101 counter ticks have passed), reads Count again, and stops the counter (control `0xb8`). Frequency = (Count delta) x (1000000 / elapsed ticks, integer), rounded to the nearest of 8, 12, 16, 20, 25, 30, 33, 36, 40, 50, 67, 75 and 100 MHz; a 50 MHz result is the `100 MHZ` of `1 100 MHZ IP20 Processor` (the doubling is the row above; it was not re-read in this binary). | **established** [binary], IRIX 5.3 IP20 `kernel.o`: `_cpuclkper100ticks` `0x1000d078`, `findcpufreq` `0x100010b8` (callers `timestamp_init` `0x10009088`, `initmasterpda` `0x1001d91c`), table of 13 words at `0x1007e4b0`; the IRIX 6.5 IP20 `kernel.o` has the same code (`_cpuclkper100ticks` `0xe9f8`, `findcpufreq` `0x8c48`, offsets in the relocatable's `.text`). The 8254 sits at `0x1fb801f0`..`0x1fb801ff` (counter 2 data `+0xb`, control `+0xf`, big-endian lanes). The PROM's own 33 MHz on a model is its separate instruction-loop timing and does not reach the kernel. |

### Caches

| Fact | Value | Grade, source |
|---|---|---|
| Primary caches | **8 KiB instruction + 8 KiB data** on the R4000; 16 KiB each on the R4400. | **established**: R4000 manual p. 6 and p. 92, Table 4-12 (`IC`, `DC` fields); `hinv` captures; the PROM computes the sizes from `Config` (`0xbfc07564`, `0xbfc07594`; [PROM page](prom-software.md#caches-established)). |
| Primary line size | 16 bytes assumed by the PROM (mask 15); `Config.IB` and `DB` are boot-mode strapping selecting 16 or 32 bytes. The kernel reads them (the kernel CPU error-handling code, `get_config() & CONFIG_IB`). | PROM use **established**; the strapped value on the Indigo module **unknown**: the PROM would have mis-set lines on a 32-byte module, so 16 is **inferred**. |
| Secondary cache | **1 MiB, unified** (`Config.SS` = joint), one per CPU. | **observed**, `hinv` captures (every published R4000 and R4400 Indigo listing found, e.g. Usenet `alnr2m$ta$1@netlx020.civ.utwente.nl` and `3CF68638.2D0D141C@machtnix.net`, reads "Secondary unified instruction/data cache size: 1 Mbyte"; none differs); firmware and kernel each size it by a tag probe, so the size is read, not fixed: the PROM tries 1 MiB doubling to 4 MiB (`0xbfc07660`) and the kernel 128 KiB doubling to 4 MiB; see [Secondary cache sizing](#secondary-cache-sizing-established). The R4000 allows 128 KiB to 4 MiB (manual p. 33). |
| No secondary cache | `Config.SC` (bit 17) = 1. The PROM returns 0 and prints " no S-cache"; the kernel tests the same bit. | **established** (`0xbfc07660`, the kernel CPU error-handling code); whether any Indigo shipped without: **unknown**. |
| Secondary line size | Strapped in `Config.SB` (4, 8, 16 or 32 words). The PROM starts from 128 bytes and sets the MC high-water mark from the value read (`cpuctrl0.mc_hwm` formula on the [MC page](../../devices/mc/README.md)). | **unknown** for the Indigo module; no held capture shows `cpuctrl0` or `Config` after reset. Route: a PROM-console or `hinv -v` print of the cache line, or the module's data sheet. |

### Secondary cache sizing (established)

Both IRIX kernels and both PROMs size the secondary cache with the same tag probe and read nothing about it from anywhere else. A model that
clears `Config.SC` and has no secondary tag state makes the kernel report **128 Kbytes** (its first trial size), not 1 Mbyte, and the PROM report 1 MiB.

| Fact | Grade, source |
|---|---|
| Inputs: only `Config` bit 17 (`SC`: set means no secondary cache, size 0) and the cache-op/TagLo behaviour below. Not read by the sizing code: `Config.SS`, `Config.SB`, any PROM-passed value, the ARCS tree (the kernel's only ARCS lookup is the audio component, [vme.md](vme.md)), an environment variable. The line size is a constant 128 bytes (`scache_linemask` = `0x7f`), not probed. | **established** [binary] |
| Kernel: `config_cache` calls `size_2nd_cache` from its uncached alias and stores the result in `boot_sidcache_size`, `icache_size` and `dcache_size`; the inventory entry (class memory, type secondary-unified) carries `boot_sidcache_size` in bytes and `hinv` divides by 1024. IRIX 5.3 IP20 `kernel.o` (sha256 `499ce905...`): `config_cache` `0x100002e0`, `size_2nd_cache` `0x100003b0`, inventory add in `main` at `0x1001eca4`. IRIX 6.5 IP20 `kernel.o` (sha256 `d67a044d...`): `config_cache` `0x8094`, `size_2nd_cache` `0x817c`, same sequence. | **established** [binary] |
| PROM: the same routine, trial size starting at **1 MiB** (`lui` of `0x10`), at `0xbfc07660` (4.0.5D, called from `0xbfc07604`) and `0xbfc0a230` (4.0.5G, called from `0xbfc0a1d4`). Its result is used only by the PROM (line-size and bus high-water setup, the PROM's own `hinv`, its cache nodes); the kernel does not take it. Earlier text here and in the [PROM page](prom-software.md#caches-established) said 64 KiB: that misread `lui 0x10` (`0x100000`) as `0x10000`. | **established** [binary] |
| The probe, in order. (1) Fill: for `s` = trial size, doubling while `s` is at most 4 MiB, do an ordinary cached load at `0x88000000 + s` (physical `0x08000000 + s`). (2) Set TagLo and TagHi to 0 and issue Index Store Tag to the primary instruction cache (`cache 8`), the primary data cache (`cache 9`) and the secondary data cache (`cache 0xb`) at `0x88000000`. (3) For `s` = trial size, doubling: Index Load Tag on the secondary cache (`cache 7`) at `0x88000000 + s`, three nops, read TagLo; if TagLo is 0 the size is `s`, else double and repeat; stop with 4 MiB if `s` reaches it. Kernel trial size 128 KiB; PROM 1 MiB. The cache op numbers are the R4000 manual's (bits 17:16 pick the cache, bits 20:18 the op: 2 = Index Store Tag, 1 = Index Load Tag). | **established** [binary], addresses above |
| What the model must return to get 1 Mbyte. The secondary data cache has 1 MiB of tag state, one tag per 128-byte line, indexed by the low 20 address bits. Index Store Tag writes TagLo into the indexed tag; Index Load Tag reads it into TagLo and the index wraps, so `0x88000000 + 1 MiB` selects the same tag as `0x88000000`. An ordinary cached load that misses fills its tag with a nonzero value (valid state, physical tag), so after step (1) the tags at offsets 128 KiB, 256 KiB and 512 KiB are nonzero while the tag at offset 0 was just stored as 0: the kernel's trials 128 KiB, 256 KiB and 512 KiB read nonzero and 1 MiB reads 0. A model whose Index Load Tag always returns 0 stops at the first trial, so 128 KiB. A model with a 4 MiB array would return 4 MiB. The `Config` value needs only bit 17 clear; bits 11:9 and 8:6 give the primary sizes, `1 << (field + 12)`, so field value 1 for the 8 KiB caches. | trial logic **established** [binary]; the requirement that a load fills a nonzero tag is **inferred** from the probe: it is the only source of the nonzero reads, and real boards report 1 Mbyte. Which tag bits a real fill sets is **unknown** (the probe tests only zero against nonzero). |

Qtest discriminator: with the secondary tags cleared to 0 by Index Store Tag at `0x88000000`, a cached load at `0x88020000` then Index Load Tag at `0x88020000` reads a nonzero TagLo, and Index Load Tag at `0x88100000` reads 0.
CPU speed discriminator: from the counter 2 load of `0x0164` to the first latch that reads high byte 0, CP0 Count advances 50 per counter tick (50 MHz master clock against the 1 MHz counter), so the kernel rounds to 50 and `hinv` shows 100 MHZ.

### Memory

| Fact | Value | Grade, source |
|---|---|---|
| Layout | **Three** banks, each four identical SIMMs; 12 sockets in three groups labelled A, B and C, SIMMs numbered S1 to S4 in each. MC bank 0 is group C, bank 1 is group B, bank 2 is group A; the MC's fourth bank is not wired to a socket. | **established** for three groups and their order: Owner's Guide p. 45 ("room for up to 12 SIMMs", groups A, B, C, "at least four SIMMs ... S1A, S2A, S3A, S4A", "four of the same type into each group"); IRIX `log_perr` has three table rows (bank 0 → `S1C S3C S2C S4C`, bank 1 → group B, bank 2 → group A); the PROM's failed-SIMM report loop runs three times with letter `'C' - bank` (`0xbfc032d4` sets `'C'`, `0xbfc032dc` bound 3, `0xbfc03288` routine); the PROM message "No usable memory found. Make sure you have a full bank (4 SIMMs)". The MC supports four ([MC](../../devices/mc/README.md)); the PROM still probes bank 3 (loop bound 4 at `0xbfc00ac4`) and finds nothing: **inferred**. This corrects the "four banks" wording in the address map. |
| SIMM lane to socket | The four 32-bit lanes of a 128-bit line map to sockets as lane 0 → S1, lane 1 → S3, lane 2 → S2, lane 3 → S4. | **established**: kernel `log_perr` table order and the PROM's report (flag `0x8000` → S1, `0x4000` → S3, `0x2000` → S2, `0x1000` → S4 at `0xbfc03314`–`0xbfc03378`; the flags are the lane tests on the [MC page](../../devices/mc/README.md)). |
| SIMM type | 72-pin, 36 bits wide (32 data + 4 parity), fast page mode, 60 or 70 ns; not interchangeable with the R3000 Indigo's SIMMs. EDO unsupported. | Owner's Guide p. 41 (the two families use different SIMMs); the rest from Usenet `7e37t2$lev$1@canopus.cc.umanitoba.ca`: **inferred** (a user's statement); the MC spec (p. 16) names 36-bit SIMMs and asks for 80 ns DRAM for the chip's family. |
| Sizes per bank | 4, 8, 16, 32, 64 or 128 MiB, from four SIMMs of 256K×36, 512K×36, 1M×36, 2M×36, 4M×36 or 8M×36 (1, 2, 4, 8, 16 or 32 MB each). The PROM and kernel accept exactly these (size codes 0 to 31, `mc.h`). | **established** for the encoding (MC spec 5.12, p. 32; PROM sizing; `mc.h`); which SIMM sizes SGI shipped for the Indigo: **inferred**. Usenet reports 4 MB SIMMs (16 MiB bank) as the base fit and 32 MB SIMMs (128 MiB bank) as the largest (`6235ua$m17$1@jura.cc.ic.ac.uk`, `7e37t2$lev$1@canopus.cc.umanitoba.ca`). The `hinv` captures show 96, 128, 224 and 256 MB: all sums of the sizes above. |
| Rules | A bank is four SIMMs of one size; banks may differ. Larger banks go at lower addresses; a bank's base must be a multiple of its size. The PROM sorts and programs this. | **established**: MC spec 5.12 (p. 32–33); PROM placement at `0xbfc00f64` ([MC page](../../devices/mc/README.md#memory-sizing-and-the-bank-registers-software-expectation)). |
| Minimum | One full bank: **4 MiB** by the MC and PROM; 16 MiB base configuration reported on a shipped board. | 4 MiB **established** (MC spec p. 16 "minimum system is four 256Kx36 simms"); the 16 MB base configuration is Usenet `6235ua$m17$1@jura.cc.ic.ac.uk`: **observed**, one report. A sensible default for a model is 32 MiB (one 32 MiB bank is not a shipped fit by any source; two banks of 16 MiB are): **unknown**, a choice. |
| Maximum | **384 MiB** (three banks of 128 MiB). 256 MiB at the low window plus up to 128 MiB at the high window; IRIX caps the high window at 128 MiB (`mc.h`, `SEG1_SIZE`). | **established**: IRIX `mc.h` and the IP20 kernel board code (`szmem`); the PROM 4.0.5D fails with 384 MiB, 4.0.5G does not (the [address map](address-map.md) and MC page, Usenet `3DF1F502.D82C6820@machtnix.net`); Usenet `7e37t2$lev$1@canopus.cc.umanitoba.ca`. The MC specification's 512 MiB (four banks) is the chip's limit, not the board's. |
| Parity | Parity checked on every word; reporting enabled by the PROM and kernel only from board revision 2 up (the [MC page](../../devices/mc/README.md#indigo-against-indy-and-indigo2)). | **established**. |

### Secondary tag and CACHE ops (R4000 manual)

Source: MIPS R4000 Microprocessor User's Manual, second edition (Joe Heinrich, 1994; SGI 007-2489-001), printed page numbers. It gives the tag layout and op encoding, not a sizing algorithm.

| Fact | Grade, source |
|---|---|
| TagLo on a secondary operation: STagLo bits 31:13 (PA 35:17), SState 12:10, VIndex 9:7 (VA 14:12), ECC 6:0. TagHi is undefined. | **established**, Figure 4-19 and Table 4-13, pp. 93–94. The in-array tag packs the fields differently (ECC 31:25, state 24:22, PIdx 21:19, tag 18:0; Figure 11-6, p. 252). Do not copy one layout onto the other. |
| SState: 0 invalid, 4 clean exclusive, 5 dirty exclusive, 6 shared, 7 dirty shared; 1 to 3 reserved. | **established**, Figure 11-6, p. 252. |
| No S-cache size field. Config (Table 4-12, pp. 91–92) and the boot-mode fields (Table 9-1, pp. 222–223) carry none; the size is found by probing. | **established**, by the field lists. |
| Config.SB (bits 23:22): 0 = 4 words, 1 = 8, 2 = 16, 3 = 32, so 16, 32, 64 or 128 bytes. Hardware sets bits 31:6 at reset; software cannot change them (p. 90). SB comes from boot-mode serial bits 9:10 (SCBlkSz). | **established**, Table 4-12 and Table 9-1. |
| Other S-cache Config fields: SS (bit 21) 0 joint, 1 split by SCAddr(17); SW (bit 20) 0 is the 128-bit path; SC (bit 17) 0 is present. | **established**, Table 4-12; bit numbers from the widths in Figure 4-16, p. 90. |
| CACHE op = 4 × code + cache, with cache 0 I, 1 D, 2 SI, 3 SD. Index Load Tag is code 1 (7 for SD, 6 for SI); Index Store Tag is code 2 (0xb for SD, 0xa for SI). Index Store Tag ignores the P and ECC fields and computes ECC itself. | **established**, Appendix A pp. A-42 to A-44; p. 93. The PROM and kernel ops above (8, 9, 0xb, 7) match. |
| Index selection: a secondary cache of 2^C bytes with 2^L-byte lines is indexed by PA(C-1:L). For 1 MiB and 128-byte lines that is PA(19:7). | **established**, the index rule on p. A-42; the 1 MiB value is derived. |
| Virtual coherency: an exception when a primary miss hits the S-cache and VA(14:12) differs from PIdx. Software avoids it by using one virtual index per physical line. | **established**, p. 133 and the PIdx field, p. 252. That VA(14:12) gives 8 colours of 4 KiB pages is **inferred** from the field width. |

The manual gives no tag-walk algorithm. From the index rule, the index wraps at the cache size, so a tag at address A + size reads the tag at A: a walk finds the size where that happens. The probe above is that walk, testing zero against nonzero; it is **established** in the binaries, and the wrap argument is **inferred** from the index rule.

The Indigo's line size is **unknown**. The software constants point to 128-byte lines: the kernel's `scache_linemask` and the PROM's default of 128 bytes. If the hardware line is 128 bytes, SB reads 3 (32 words); that is **inferred**. The PROM writes CPUCTRL0 from SB (16 << SB bytes, or 16 when SC is set; see [the PROM page](prom-software.md#caches-established)), so a capture of the MC CPUCTRL0 after reset would show SB. No held capture has one.

What the kernel does with the size: `config_cache` stores it in `boot_sidcache_size` (and in the primary-cache size variables the inventory prints), and `initmasterpda` reads it for the per-CPU data. It does **not** use it for page colours. The kernel sets the colour mask in `mlreset` to the largest primary-cache size an R4000 can have, 32 KiB, divided by the page size, minus one: **7** for 4 KiB pages, eight colours, selected by virtual and physical address bits 14:12 (the bits that raise a virtual-coherency exception). The mask does not depend on the secondary size or the primary size actually fitted. **Established** (IRIX source; the linked value is not in the object). A model needs only the Index Load Tag behaviour above and `Config.SC` = 0 to get "1 Mbyte" printed.

### What this changes in a model

- Offer three SIMM groups, not four; a four-bank layout makes the PROM probe an empty bank 3, which a model must answer as "no SIMM
  responds" for the lane test, as the [MC page](../../devices/mc/README.md#sizing-memory-exactly-as-the-prom-expects-a-model-checklist)
  already requires of an empty bank.
- Report 8 KiB primary caches, a 1 MiB joint secondary cache, `Config.SC` = 0 for an R4000SC; PRId revision 2.2 or 3.0. The joint secondary cache must also answer the tag probe ([Secondary cache sizing](#secondary-cache-sizing-established)), or IRIX reports 128 Kbytes. A PROM audio probe that fails makes IRIX print a VME bus line ([vme.md](vme.md)).
- The 8254 counter that the PROM times against must run at 1 MHz, and the 513-iteration loop must take about 20 ticks, or the PROM prints
  the wrong speed (75 MHz fallback) without failing. A model whose instruction rate is not tied to the 8254 clock gets
  counts outside 20 to 400 and always lands on the fallback (model behaviour, not a hardware fact).

## Open

[questions/ip20-gio.md](../../questions/ip20-gio.md), [the MC open list](../../devices/mc/README.md#open), [the INT2 open list](../../devices/int2/README.md#open), [the HPC1 open list](../../devices/hpc1/README.md#open),
[questions/ip20-prom-software.md](../../questions/ip20-prom-software.md); the board-fact unknowns above (secondary line size,
whether an R4000PC shipped, the strapped primary line size) are listed in [questions/ip20-gio.md](../../questions/ip20-gio.md).

## Review (2026-11-23)

Independent review of commits 25505d6d (this page) and the bank-count edits it made to `address-map.md` and `devices/mc/README.md`, against
both PROM images (capstone disassembly cross-read with `objdump` tables; Ghidra was not run), the MC spec, the Owner's Guide and the public
IRIX source. Outcome: the CPU-speed measurement (table `0xbfc53d80` in 4.0.5D and `0xbfc5ac30` in 4.0.5G, range 20 to 400, ten retries,
75 MHz fallback, 20 ticks for 50 MHz), three SIMM groups A/B/C (the failed-SIMM loop bound 3 at `0xbfc032dc`, letter `'C' - bank`, the
`simm_map[3][4]` table in the public library source, Owner's Guide p. 45), the 4 MiB minimum (MC spec p. 16) and 384 MiB maximum confirmed;
corrected here: the Owner's Guide page numbers (p. 145 and pp. 172–173, not p. 144 and p. 176), and the clock facts now say which rest on the
MC spec and which on the public IRIX source alone. The R4000SC 8 + 8 KiB and 1 MiB figures remain `observed`/`established` as graded (hardware
reports and the manual). Unverified: the primary and secondary line sizes and whether an R4000PC shipped (kept in the questions page).
