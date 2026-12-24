# R16000 populations: what SGI documents per product and what published listings print

SGI documents 4 MB of secondary cache per R16000 in the Origin 350, Onyx 350 and Tezro, while published listings print 4, 8 and 16 MiB caches and revisions 2.1, 2.2 and 3.0 on several boards, so the printed revision follows neither clock nor cache size.

[README.md](README.md) holds the identity word, the printed revision rules and the 1.0 GHz prints; this page adds the product-document populations and the board-by-board listing table. Grades follow [AGENTS.md](../../AGENTS.md): a printed line is **established** for that machine, and what it says about the part is **inferred**.

## What SGI documents

| Product | Statement | Source |
|---|---|---|
| Origin 350 | Two or four 64-bit MIPS processors per compute module; 600 and 700 MHz configurations (Table 2-1); 4 MB secondary cache each; MIPS IV | 007-4566-001, printed pp. 75, 83, 114-116 |
| Onyx 350 | Two or four processors per module; the IP53 base module supports a 4 MB L2 | 007-4632-001, printed pp. 48, 51, 55 |
| Onyx family data sheet | Processor type 64-bit MIPS R16000; Onyx 350 entry: two or four CPUs per compute module, 4 MB DDR secondary cache per CPU; no clock rate or silicon revision | SGI data sheet 3468 (2003-03-25), PDF p. 4 |
| Tezro | Up to four 800 MHz processors with 4 MB L2, tower and rack | SGI product sheet 3487, p. 1 |
| Tezro tower and rack | One, two or four R16000, 64 KiB on-chip plus 4 MB external cache; the rack guide gives no clock | 007-4564-001 p. 27; 007-4643-003 pp. 21, 28 |

**Established** as the documents' statements. None gives a silicon revision. The Origin 350 and Onyx 350 guides do not say the two compute modules are the same assembly; the matching counts and cache size are **inferred** to indicate it.

## Listings by board

Each row is one published machine or system. "Rev" is the printed CPU revision; the FPU is printed as R16010 or R16010FPC where the listing does.

| Board (assembly, revision) | Clock | Rev | L2 | System | Grade |
|---|---|---|---|---|---|
| IP53 4-CPU `030-1868-001` -C | 700 MHz | 2.1 | 4 MB at 350 MHz | Origin 350, 16 CPUs on four modules (IRIX `hinv -vm`, 2009) | established |
| IP53 4-CPU `030-1868-001` -C | 700 MHz | 2.1 (FPU 2.1) | 4 MiB at 350 MHz, tap 0xc | Tezro deskside, 4 CPUs (2021) | established |
| (assembly not printed) | 600 MHz, two CPUs | 2.1 | 4 MB at 300 MHz | Origin 350 as first posted (2014) | established |
| the same module after a swap to a four-processor 700 MHz module from another owner | 700 MHz | 2.1 | 8 MB at 350 MHz | Origin 350, Bedrock rev 2 at 200 MHz, 2 GB (2014) | established |
| IP53 4-CPU `030-1956-002` -C | 800 MHz | 2.2 | 4 MB | Tezro (IRIX `hinv -vm`, 2018) | established |
| IP53 4-CPU `030-2013-001` -D | 800 MHz | 3.0 | 8 MiB at 400 MHz | Onyx 350, module `001c01` of six, PROM 6.211 (2021) | established |
| IP35 node boards (assembly not printed) | 800 MHz | 2.2 | 8 MB | eight-node Onyx4, 32 CPUs (PROM 6.210, 2014) | established |
| `030-1868-001` -C and `030-1868-002` -A, two nodes ([README.md](README.md) puts the 2.2 on the `-002` board; this source does not record which node holds which) | 700 MHz | 2.1 (four CPUs) and 2.2 (four CPUs) | 4 MiB | two-node Onyx4, 16 GiB | established |
| IP59 4-CPU `030-1989-003` -D | 1 GHz | 3.0 | not printed | the G2N node board of a rebuilt prototype (2021) | established |
| a 1 GHz Tezro board | 1 GHz | 3.0 (FPU R16010FPC 3.0) | 16 MiB at 333 MHz, tap 0x15 | Tezro deskside (see README) | established |
| (OpenBSD attach) | 1 GHz | 3.0 (FPU 10.11) | 16 MiB two-way | Origin 350 (2009, see README) | established |

What this table settles from the 800 MHz question open in [README.md](README.md): the two 800 MHz prints are different boards, not a contradiction. The Tezro board `030-1956-002` -C prints 2.2 with a 4 MB cache; the Onyx 350 board `030-2013-001` -D prints 3.0 with an 8 MiB cache at 400 MHz; the eight-node Onyx4 prints 2.2 with 8 MB. So at 800 MHz a printed 2.2 occurs with both 4 and 8 MB caches, a printed 3.0 occurs with 8 MiB, and neither clock nor cache size fixes the revision (established sets; a rule from three boards is **not** drawn). The 700 MHz parts likewise print 2.1 on boards `030-1868-001` -C and 2.2 on `030-1868-002` -A, matching the README's remark that a raw word does not cover every 700 MHz board.

R16000 revision, R16010 FPU revision and node-board part and revision are three separate fields; a board part does not set the revision.

## Node-board parts as printed in retained inventories

One row per board part and the tuple it prints; every module of one part prints the same tuple, with one exception noted below. Counts are boards seen in retained IRIX `hinv`, PROM inventory and L1 listings. Established. The PRId low byte for each printed revision follows the printing rule in the README (established), not a raw read.

| Board | Part | Revisions | Boards | CPU | Cache, clock, tap | CPU revision | Seen in |
|---|---|---|---|---|---|---|---|
| IP53 4-CPU | `030-1868-001` | C | 12 | 700 MHz | 4 MB, 350 MHz, `0xc` | 2.1 | Origin 350, Onyx 350, Tezro, Onyx 4 host |
| IP53 4-CPU | `030-1868-002` | A | 1 | 700 MHz | 4 MB, 350 MHz, `0xc` | 2.2 | Onyx 4 host |
| IP53 4-CPU | `030-1812-002` | C | 1 | 700 MHz | 8 MB, 350 MHz, `0xa` | 2.1 | Onyx 350 |
| IP53 4-CPU | `030-1956-002` | B, C | 2 | 800 MHz | 4 MB, 400 MHz, `0xa` | 2.2 | Tezro |
| IP53 4-CPU | `030-1956-003` | A | 1 | 800 MHz | 4 MB, 400 MHz, `0xa` | 2.2 | Onyx 350 |
| IP53 4-CPU | `030-1959-002` | A, B | 9 | 800 MHz | 8 MB, 400 MHz, `0xa` | 2.2 | Origin 350, Onyx 350, Onyx 4 host |
| IP53 4-CPU | `030-1959-003` | C | 5 | 800 MHz | 8 MB, 400 MHz, `0xa` | 2.2 | Origin 350, Tezro |
| IP53 4-CPU | `030-2013-001` | D | 1 | 800 MHz | 8 MB, 400 MHz, `0xa` | 3.0 | Onyx 350 |
| IP53 2-CPU | `030-1863-001` | D | 1 | 600 MHz | 4 MB, 300 MHz, `0xc` | 2.1 | Onyx 350 |
| IP53 2-CPU | `030-1869-001` | C, D | 4 | 700 MHz | 4 MB, 350 MHz, `0xc` | 2.1 | Origin 350, Tezro |
| IP53 2-CPU | `030-2029-001` | D | 1 | 800 MHz | 4 MB, 400 MHz, `0xa` | 3.0 | Origin 350 |
| IP59 4-CPU | `030-1989-003` | A to D | 9 | 1.0 GHz | 16 MB, 333 MHz, `0x15` | 3.0 | Origin 350, Onyx 350, Tezro |
| IP59 2-CPU | `030-2059-002` | A (C from an L1 row only) | 1 | 1.0 GHz | 16 MB, 333 MHz, `0x15` | 3.0 | Tezro rack |

- The PROM's fallback table holds `0x589bad85` at row 26 and `0x549baf85` at row 20 (stored selection 2 on both). The IRIX 6.5.30 flash updater (`usr/sbin/flash`, SHA-256 `718e0ea5a60a37c78f585faf0baea8dc5f950e6ec9960b91e73461a151fcc253`) carries the same two words at file offsets `0x19f00` and `0x19ea0`. Established.
- The exception to "one tuple per part" is one `030-1868-001` revision C board in a Tezro `hinv -vm`, which differs from the others of its part.
- Among Tezro parts the low byte `0x50` is the 1.0 GHz part only; revision 3.0 also prints on 800 MHz Onyx 350 and Origin 350 boards (`030-2013-001`, `030-2029-001`), none seen in a Tezro, so the printed value does not identify the clock outside a Tezro. Revision 2.2 (`0x42`) is a Tezro part at 800 MHz with 4 or 8 MB; the one 700 MHz 2.2 board seen is an Onyx 4 host board (`030-1868-002`). No Tezro at 700 MHz prints 2.2, and no 700 MHz Tezro prints 3.0.
- Two more PROM prints show raw revision `f42` with no `hinv` in the same capture: a Fuel in PROM 6.211 and a four-processor graphics blade in PROM 6.210. They establish the printed word for those boards, not the clock or L2. A published notes page lists Fuel `hinv` sets of 500 MHz R14000 2.3, 600 MHz R14000 2.4, 700 MHz R16000 2.2, 800 MHz R16000 2.2 and 900 MHz R16000 3.0, so an `f42` Fuel is most likely a 700 or 800 MHz part. The 600 MHz Fuel is R14000 2.4 on the identity page, matching the notes page and an OpenBSD print of a 600 MHz Fuel (established on that one machine).
- No 600 MHz Tezro appears in the archive. The 600 MHz IP53 boards seen are `030-1863-001` in an Onyx 350 and a two-processor Origin 350 module (assembly not printed); SGI's published Tezro speed options of 600, 700, 800 and 1000 MHz were not checked here.
- FIR is unknown for every R16000 revision: no raw print exists, and IRIX's printed FPU revision is a PRId copy on this platform. `0x0900` would be a compatibility value, not a measurement. One datum points the other way: OpenBSD on a 1.0 GHz Origin 350 prints FPU revision 10.11 from the firmware's FPU record; if that record carries the FIR revision byte the 1.0 GHz FIR would carry `0xab`, but whether the record is a FIR copy is unknown.

## What the OpenBSD display path adds (inferred, from the public consumer; carried from prior notes)

- The 1 GHz OpenBSD attach prints CPU and FPU revisions from firmware KLCONFIG records. With the print decoder's subtract-two rule, CPU revision 3.0 constrains the KLCONFIG processor-ID field's low 16 bits to `0x0f50` (the README has this) and FPU revision 10.11 constrains the FPU record's low byte to `0xab`. The FPU type assignment from the FPU record is disabled in that code and the displayed type is copied from the CPU type, so the printed name "R16000 FPU" is not an FPU identity. Neither is a raw CP0 or CP1 read.
- The cache consumer decodes Config0 as: primary instruction cache size from bits 31:29, primary data cache size from bits 28:26, secondary size from bits 18:16 and secondary line size from bit 13. For 32 KiB, 32 KiB and 16 MiB that implies post-initialization fields 3, 3 and 5. The capture does not print Config0 or the L2 line size (64 or 128 bytes both permitted by the consumer), and nothing here is a reset value.
- Linux treats the R16000 secondary cache as inclusive in its full-cache flush path (already in the README).

## Unknown

| Item | Route |
|---|---|
| Which clock, cache and revision combinations SGI shipped as stock versus owner upgrades | a published SGI configuration or parts list naming the CPU module part per option; the guides give 600 and 700 MHz for the Origin 350 and 800 MHz for the Tezro, no revisions |
| An Onyx 350 clock and revision as sold | a published unmodified Onyx 350 listing; the one capture is a six-module owner system |
| Config0 reset word and writable mask, raw PRId and FCR0 per population | see [README.md](README.md) |

## Sources

- SGI, *Origin 350 Server System User's Guide*, 007-4566-001, printed pp. 75, 83, 114-116; *Onyx 350 Visualization System User's Guide*, 007-4632-001, printed pp. 48, 51, 55; *Tezro* tower and rack guides 007-4564-001 p. 27 and 007-4643-003 pp. 21, 28; data sheets 3468 (Onyx family, 2003-03-25) and 3487 (Tezro).
- Published IRIX and PROM listings on public forums for the systems in the table (threads 16722385, 16729141, 785, 16728909, 2263, 3009 and the Onyx 4 two-node thread 16725354).
- OpenBSD `sys/arch/sgi/sgi/sginode.c`, `sys/arch/mips64/mips64/cpu.c` and `cache_r10k.c` (pins as in the README; field decode carried from a prior note, not re-read here).
