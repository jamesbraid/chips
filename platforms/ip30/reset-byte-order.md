# Octane: what sets the CPU's byte order at reset, and whether firmware can change it

Question answered: where the R10000, R12000 and R14000 in the Octane (IP30) get their byte order and mode bits at reset, what part HEART plays, whether firmware can choose little-endian for the next reset without changing hardware, and whether SGI ever ran the Octane little-endian.

Sources, in the repository's evidence order. (1) The public IRIX source tree (`irix-657m-src`): `irix/kern/sys/RACER/heart.h`, `irix/kern/sys/RACER/IP30.h`, `stand/arcs/lib/libsk/ml/heart.c`, `stand/arcs/lib/libsk/ml/IP30.c`, `stand/arcs/IP30prom/csu.s`, `stand/arcs/IP30prom/sable/sable.base.key`. (2) The shipped PROM image `IP30prom.bin` from the IRIX 6.5.30 media (879,312 bytes, sha256 `ee4722ca…`), read for the reset path and every Config access. (3) *MIPS R10000 Microprocessor User's Manual*, version 2.0, chapter 8 and section 14.14. (4) The *CRIME 1.5 Specification*, revision 0.3, only for what it says about the R10000 protocol (it names HEART once, for the SysAD signalling). No HEART specification is held: [devices/heart](../../devices/heart/README.md) runs no-spec, so every statement about what HEART does is from software or the R10000 manual. Nothing was read from a physical machine.

Grades: **established**, **inferred**, **unknown**, as in [AGENTS.md](../../AGENTS.md). No little-endian Octane capture is held, so nothing here is observed.

## Short answers

| Question | Answer | Grade |
|---|---|---|
| Where do the processor's mode bits come from? | The R10000 takes its mode word from an external agent on SysAD at power-on and cold reset (R10000 manual 8.2, 8.3). On the Octane that agent is HEART. Where HEART gets the word is not in any held document. | established for the R10000 protocol; inferred that HEART is the agent; unknown for the word's source |
| Is byte order a HEART register? | HEART's STATUS register has a bit named for big-endian (bit 8), next to bits that say the processor is an R4000-class or a Triton-class part. IRIX defines it; no IRIX source or PROM code tests it. Nothing writes it. | established that the name and position exist; inferred that it only reports |
| Does any firmware set or flip byte order? | No. The PROM and the standalone library never read Config bit 15, never test STATUS bit 8, and never write a byte-order control. | established for the PROM image and source read; scan-based for the PROM image, see section 2 |
| Can firmware choose little-endian for the next reset with no hardware change? | No path is known. | unknown; no held source, header, PROM or kernel contains one |
| Is little-endian a supported configuration? | IRIX's own header for the platform says little-endian ordering "is not addressed". SGI's chip simulator for the platform has a `native_endian` setting fixed to `big`. | established |

## 1. The mode word and HEART

- The R10000 does not read a mode stream on its own pins. At a power-on or cold reset an external agent drives the 64-bit mode word on SysAD, holds it two clocks, then asserts the grant; after the clocks settle it pulses the response-valid and finally releases reset (R10000 manual 8.2, 8.3). The cold-reset section says it exists to "possibly alter the mode bits". Established.
- Mode bit 15 (`MemEnd`, 1 = big-endian) is Config bit 15; Config bits 24:0 are taken directly from the mode word (R10000 manual, table 8-1 and 14.14). Established.
- The same R10000 protocol is what the O2's CRIME 1.5 implements, from a serial ROM on the CPU board ([O2 page](../ip32/reset-byte-order.md)). CRIME's spec says its SysAD I/O cells are HSTL "similar to the Heart chip in the Octane implementation". HEART is the Octane's processor interface and memory controller, so it is the chip that fills CRIME's role there. Inferred; nothing held states that HEART loads the mode word.
- Where the word comes from on the Octane (a ROM on the CPU module, a fixed pattern in HEART, strap pins) is **unknown**. The IRIX source for this platform contains no mode-ROM code, no mode-word constant and no routine that touches one.
- The nearest software evidence is SGI's own simulator configuration for the platform. Its base key file sets `Kseg0CA`, `SCCorEn`, `coh_proc_req_tar`, `dcache_linesize`, `dev_num`, `native_endian`, `proc_eliminate_req`, `proc_req` and `scc_divide_by_x`, which are the R10000 mode-word fields by other names, with `native_endian big` among them (`stand/arcs/IP30prom/sable/sable.base.key`). So byte order is, in SGI's own model of the board, a field of the mode word set at reset. Inferred for the real board, since this is a model's setting; established that the simulator treats it that way.

## 2. What HEART and the PROM expose about byte order

- STATUS (`+0x80`; software only reads it, [devices/heart](../../devices/heart/README.md)) in `heart.h`: bit 8 `BIG_ENDIAN`, bit 9 `R4K`, bit 10 `TRITON`, bits 7:4 per-processor active, bits 3:0 widget id. Only the last two groups have uses elsewhere in [devices/heart](../../devices/heart/README.md). Established for the names and positions (header), inferred that the endian bit reports the mode-word bit.
- The only code in the standalone library that reads STATUS for a processor-type test uses `R4K` and `TRITON` (`stand/arcs/lib/libsk/ml/heart.c`: if neither is set, set the I/O-coherence and system-state error enables; else set the "bad system read" error enable because an R4000-class part does not speculate). No code in the public tree reads `BIG_ENDIAN`. Established for the tree. For the shipped binaries, the [HEART census](../../devices/heart/census/fields.tsv) lists the masks and shifts applied to STATUS loads: bits 3:0, 7:4 and 11, and shifts by 0, 4 and 24; none selects bit 8. Inferred (a mask scan, not a reading of every caller).
- HEART MODE has a software-reset bit (22, `SW_RST`) and a cold-reset bit (23, `COLD_RST`). The PROM's and the standalone library's reset routines set bit 22, never bit 23 (`cpu_hardreset` in `stand/arcs/lib/libsk/ml/IP30.c`, the flash-update path in `sflash.c`, the PROM's slave-timeout path in `csu.s`); bit 23 appears only in a name table. Whether a `SW_RST` store re-runs the mode-word load is **unknown**: the CRIME analogue loads on a cold reset and not on a soft one, but HEART's behaviour is not documented. See [devices/heart](../../devices/heart/README.md) for the access sequence.
- Reset path in the shipped PROM: the vector at `0xbfc00000` jumps to `0xbfc003c0`, which tests the Status soft-reset and NMI bits (both set goes to the NMI path at `0xbfc003e0`); otherwise `0xbfc00710` repeats the test and falls through to `0xbfc00728`, where `li 2` then `mtc0 Config` (`0xbfc0072c`) writes Config with K0 = uncached. A second copy of that store is at `0xbfc30504`. Five more Config stores exist, all keeping bit 15 untouched: read-modify-write setters that put 3 or 2 in K0 (`0xbfc17644`, `0xbfc17660` and the copies at `0xbfc4b554`, `0xbfc4b570`) and a store of the whole value 3 at `0xbfc309b4`. Established (read in the listing). Every one of the 23 `mfc0 Config` sites (seven of them read into `$zero`) in the image was checked for a bit-15 test within the next six instructions (a scan, not a proof); none has one. No Config store in the image sets or clears bit 15, which is read-only anyway.
- The PROM source's verbose start-up prints Config and PRId (`csu.s`); that is for display, not a test.

## 3. Evidence that SGI ran the Octane little-endian

- None. `IP30.h` says the platform headers assume 64-bit compilation and that "little endian bit/word ordering is not addressed". The simulator key above is the only byte-order setting in the tree and it is `big`. Established.
- The platform's PROM build rules include the same build-wide endian selector as the other boards (`stand/arcs/commondefs`, `ENDIANdefs`), but the IP30 PROM start-up and platform library source (`IP30prom/*.s`, `*.c`, `lib/libsk/ml/IP30*.c`, `heart.c`) have no `MIPSEL` conditionals, unlike the IP22 PROM, and the shared byte-order command is excluded by a conditional (`stand/arcs/lib/libsk/cmd/endian_cmd.c` is built only for R4000 machines that are not IP30 or IP32). Established.
- The SGI-employee statement about NT-capable machines (1995, see the [IP22 page](../ip22/reset-byte-order.md)) names Indigo2, Indy and Indigo; the Octane is later (1997). It does not apply.

## What remains unknown

- The source of the R10000 mode word on the Octane's CPU module and whether any part of it is software-writable. Route: a CPU module schematic or HEART specification; neither is held. A physical read of HEART STATUS bit 8 would only report the current mode and would not show a write path, so it is not proposed.
- Whether `SW_RST` or `COLD_RST` re-loads the mode word.
- Whether the shipped kernel or monitor ever read STATUS bit 8 (the census masks say no; no caller was read one by one).
- Whether SGI built a little-endian Octane at all. Nothing held says so.

Sibling pages: [IP22 and IP24](../ip22/reset-byte-order.md), [IP32 (O2)](../ip32/reset-byte-order.md).
