# DM3 placement: Tezro, Onyx 350 and Origin 3000

Status: **first full pass, not independently reviewed.** Grades and sources are defined in the [README](README.md).
This page answers, for each host: which XIO slot, which widget number, whether a bridge is in the path, what the
PROM and the kernel read to recognise the board, and what the host programs into the widget. Where no source reaches,
it says so and [questions.md](questions.md) names the smallest read-only test.

## Summary

| Host | Slot | Widget number | Bridge | Grade |
|---|---|---|---|---|
| Tezro tower, 2 or 4 processors | the interface board's second XIO slot (the first is the VPro graphics board) | 13 | none: a direct XIO widget on the PIC crossbar's port 13 | slot established (GT pp. 29, 38, 42, checked against the PDF); widget 13 observed in the Library capture and two inventory records; "port 13" and "no bridge" inferred |
| Tezro tower, 1 processor | none: the one-processor interface board has one XIO slot, taken by the VPro board | not applicable | not applicable | established (GT p. 29 note: one XIO slot; p. 42: "2-or 4-processor workstations only") |
| Tezro rackmount | none named: the rackmount guide's PCI board list has no XIO video board | unknown | unknown | host support established (G3 p. xiii, checked against the techpubs mirror PDF); the slot and widget are unknown |
| Onyx 350 | the special slot on the back of the module's PCI riser, the slot that otherwise holds a graphics or "digital media" board | 12 | none: a direct XIO widget behind the module's PIC | slot established (GO, checked); widget 12 observed in four listings; "no bridge" inferred |
| Origin 350 | not documented | not documented | not documented | unknown; no capture, no guide text |
| Origin 3000 and Onyx 3000 | not documented; the DM2/DM3 guide says only that "an SGI field installer" installs it | candidates 8, 9, 12, 13 if it is in an X-brick | an X-brick's XBridge routes it; no PCI bridge | **unknown**; the X-brick candidate is inferred |
| Octane2 (the DM2, for comparison) | XIO slot C or D of the tri-module | 9 or 10 (observed) | none | observed for rev G and rev H; G2 not checked |

## 1. How the board is recognised

### 1.1 PROM, KLCONFIG and the hardware graph

The IP35 PROM (PR) walks the crossbar's links 8 to 15 and dispatches on the widget part read from each. Part
`0xc102` goes to the handler at image address `0x1fc4adf4`, read in full (the same handler serves a pipe that is a
node's own widget 0). Every step below is **software expectation**:

1. Widget control word (`+0x24`): bits 15:12 and 3:0 cleared; bits 3:0 set to the widget's own number (taken from
   bits 27:24 of the widget's address); bits 13:12 set (`0x3000`).
2. Reads the configuration word (`+0x64`) and masks bits 2:0. Value **0** builds a graphics board record (the
   InfiniteReality, IMPACT and VPro path). Value **1** builds a second kind of board record: the PROM reads the
   board's one-wire identity text through the port at `+0x98`, allocates a board record, stores board type byte
   `0x69` at record offset 5, copies the name text (at most 31 characters) into the record, and adds a component of
   structure type 31 (calls at `0x1fc4ae94` to `0x1fc4af38`). Any other value prints `Note: Found gfx widget with unknown subsystem` and builds nothing.

The PROM page [prom-kona-widget-discovery](../../software/firmware/ip35/prom-kona-widget-discovery.md) reads the same
handler for the graphics side and records that the value-1 branch was **inferred** to be the video board. This
page confirms it from the driver: the shipped kernel driver refuses to attach unless `+0x64` bits 2:0 equal 1
(README section 2). The diagnostic program of the same software set also prints `XG CONFIG REG subsystem is NOT 1`
and treats anything else as a fault. So the DM3 must read 1 there. Software expectation (driver, diagnostic and PROM
agree); hardware meaning of the field is **unknown**.

The kernel then attaches `xtdigvid_` to part `0xc102` (README section 1), creates a character device vertex named
`xtdigvid` (mode 0666) on the widget's vertex, adds the inventory entry (class 12, type 14), registers the one-wire
reader as the vertex's NIC accessor, and in `xtdigvid_init_board` creates two more vertices, `pipe1` then `pipe0`, as
siblings under the widget. `ioconfig` later adds `/hw/video/xt-digvid/<unit>` and `<unit>p<pipe>` links. A guest
therefore shows the board at `/hw/module/<m>/IXbrick/xtalk/<widget>` and, once `ioconfig` has run,
`/hw/video/xt-digvid/0`. Software expectation (K35 `xtdigvid_attach`, `xtdigvid_vertex_create`,
`xtdigvid_init_board`; K35's `xtdigvid_reg` adds `video/xt-digvid` under the hardware-graph root).

### 1.2 What `hinv` printed on real machines

Published `hinv -mv` listings, reduced to the board lines. Barcodes are left out. Each row with a source is **observed**,
for that machine only. A row marked unsourced is **unknown** until a capture is found.

| Machine and module | Path | Board line | Source (Library cache paths are under the cache root) |
|---|---|---|---|
| Tezro tower, 4 processors, module `001c01` (the Library listing; two Tezro records in the inventory store carry this assembly at widget 13, [tezro-v12-placement](../../platforms/ip35/tezro-v12-placement.md)) | `/hw/module/001c01/IXbrick/xtalk/13` | `XT-DIGVID Board: ... part 030-1927-003 rev B`; the same listing has the V12 (`ODY128B1_2`, `030-1884-002`) at `xtalk/12` and the interface board (`WS_INT_53`, `030-1881-007`) at `xtalk/11` and `xtalk/15` | `graphics/odyssey-kona-service-search-20260815/graphica-hinv.html`, line 269, Tezro listing (barcode NDJ045) in the article "What is inside that box? - SGI hinv" (https://just.graphica.com.au/tips/what-is-inside-that-box-sgi-hinv/). Path, part and the other boards confirmed. No post ID (article). The "two listings" claim is unsourced |
| Onyx 350, module `001c02` (the second module of a multi-module system) | `/hw/module/001c02/IXbrick/xtalk/12` | `XT-DIGVID Board: ... part 030-1927-004 rev A`, with the NIC lines `Group ff Capability ffffffff Variety ff Laser 0000009846c9`. Module `001c01` of the same system carries a V12 at `xtalk/12`; both modules have `2U_INT_53` at `xtalk/15` | `forum/irixnet-thread-3009.html` (irixnet forum thread 3009, "What to do with some lonely O350's?"), post 21255 (07-22-2021), lines 325 to 341; the same board, barcode NSY227, is repeated in post 21319 (line 1206). Also in the graphica article at lines 447 and 886. Path, part, NIC line and the neighbouring boards confirmed |
| Onyx 350, modules `001c24` and `001c30` of a larger system with an InfiniteReality4 pipe on module `001c22` (`xtalk/10`) | `/hw/module/001c24/IXbrick/xtalk/12`, `/hw/module/001c30/IXbrick/xtalk/12` | `XT-DIGVID Board: ... part 030-1928-004 rev A` | **Unsourced; not verified.** No `XT-DIGVID` or `030-1928-004` line in the Library cache. The only `030-1928` hit is a parts reference (`reference/sgi-pca-numbers.html`, line 6838) that gives `030-1928-003` for XT-DIGVID. Grade: unknown |
| Octane2 (the DM2) | `/hw/node/xtalk/9` or `/hw/node/xtalk/10` | `part 030-1653-002 rev G` (`xtalk/9`) or `rev H` (`xtalk/10`). `030-1653-003 rev C` and the rev H NIC line `Laser 00000059a1a5` are **unsourced** (no cache hit) | Rev G: `graphics/odyssey-kona-service-search-20260815/graphica-hinv.html`, Octane2 listing (barcode MHC189). Rev H: `hinv/okqubit-birthday.txt`, line 11 (barcode MJC585; that file has no NIC line) |

Every listing that has the board also prints `XT-DIGVID Multi-standard Digital Video: controller 0, unit 0, version 0x0`.
In every Onyx 350 listing the expansion module that holds the DM3 has no graphics pipe on its own XIO side: the
board takes the place a V12 or an InfinitePerformance board would, which fits the guide's statement that "digital
media options ... may substitute for individual graphics pipes" (GO p. 6, PDF page 28, the NUMAlink configuration list; checked against the PDF text). Inferred: only one
of {graphics board, DM3} per module.

## 2. Tezro

- **Established (GT, 007-4564-001 pp. 29, 38, 42, 43; read in the techpubs mirror PDF, printed page = PDF page - 22).** The tower's interface board has two XIO slots on two- and
  four-processor workstations: "one for the VPro graphics board, and one for the DMediaPro DM3-to-VBOB board" (p. 29).
  A one-processor workstation has one XIO slot. The option list says "DMedia DM3-to-VBOB board (2-or 4-processor
  workstations only)" (p. 42). PCI bus 4 slot 2 shares a chassis opening with the second XIO slot, so a DM3 and a PCI
  board in that PCI slot exclude each other (p. 38). The graphics options list "DMediaPro DM3 HD & SD Graphics Video
  I/O XIO" and say the VBOB is included with it (p. 43).
- **Observed** in the Library capture (section 1.2) and in two inventory records ([tezro-widgets](../../platforms/ip35/tezro-widgets.md)): widget 13, with the V12 at 12 and the two PICs at 11 and 15.
- **Inferred.** Widget numbers equal crossbar port numbers; the Tezro's port 13 is the PIC's port D, the second XIO
  slot. The board is therefore a direct widget on the crossbar: no PCI bridge, no PCI device, no PCI interrupt
  line. The widget's interrupts reach the Bedrock by the XG's own interrupt-destination words, not a PCI INTx.
- **Hub widget number.** One verbose PROM trace of a Tezro prints `HUB attached as widget 0xa` ([prom-host-xio-port](../../software/firmware/ip35/prom-host-xio-port.md),
  observed). The driver stores the interrupt target widget in bits 25:22 of the widget control word.
- **Rackmount.** The DM3 guide says the board "can be installed and used with the SGI Onyx 350 dual-head graphics system and the
  Silicon Graphics Tezro visual (deskside and rackmountable) workstations" (G3 p. xiii; the Important Information box on the same
  page says the same). Host support is **established**. The rackmount guide's PCI board list (007-4643-003, printed p. 34, PDF page 49, checked against the Library copy) is headed "some of the PCI boards that are available" and names DM8, DM10 and DM6 under media boards. It names no XIO video board, but it is a PCI list and not exhaustive, so that is not proof that the rackmount refuses one; the VPro board plugs into the PCI riser (p. 32).
  The slot and widget are **unknown**: the riser has no XIO slot drawn.

## 3. Onyx 350

- **Established (GO, 007-4632-001, printed pp. xvii and 59; PDF pages 17 and 81; checked against the PDF text).** Each compute module has "4 PCI/PCI-X card slots ... and a slot for
  an InfinitePerformance graphics board or optional digital media boards ... located on the backside of the PCI riser
  card" (p. 59). Digital media options are available with InfiniteReality and InfinitePerformance systems (p. xvii). The DM3 guide names
  the Onyx 350 "dual-head" system as a host (G3 p. xiii).
- **Observed.** Widget 12 of the module's `IXbrick` in four listings (section 1.2); the module's interface board is `2U_INT_53`
  at widget 15. The `IXbrick` name is the kernel's generic name for the PIC-based I/O side of the module.
- **Inferred.** As for the Tezro, a direct widget on the PIC crossbar (port 12), no bridge. The PIC in this module
  presents two bridge heads at widget 15 ([pic-xio-attachment-and-identity](../../platforms/ip53/pic-xio-attachment-and-identity.md)).
- **Hub widget number.** Unknown for a stock Onyx 350 module; inferred 0xb (the PROM anticipates 10 or 11 and a
  graphics widget sits at 10 on the Onyx 350 / Onyx 4 captures; see [prom-host-xio-port](../../software/firmware/ip35/prom-host-xio-port.md) section 4).
- **Software difference on this host.** For a node whose chimera type (README section 2) is 1 or 2, the interrupt
  service takes the UST from the host clock instead of from the board (see [video-paths.md](video-paths.md)
  section 8). Which of the two an Onyx 350 module with a DM3 reports is **unknown** (`'7'` gives 1, `'8'` gives 2; both take the host-derived UST).

## 4. Origin 350, Origin 3000 and Onyx 3000

- **Origin 350.** The Origin 350 guide (007-4566-001) mentions a graphics slot on the back of its riser and no DM3.
  No capture lists an `XT-DIGVID` board on an Origin 350. **Unknown.** The same driver object would run there, with
  chimera type 1.
- **Origin 3000 and Onyx 3000.** The earlier guide (G2 p. xiii) says the DM2 and DM3 are "for Silicon Graphics
  Octane2 V10 and V12 workstations and SGI Onyx 3000/Origin 3000 systems respectively" and that on those systems "the
  DMediaPro Board must be installed by an SGI field installer" (G2 p. 9). It names no brick and no slot, and G2's
  precautions section speaks only of "bricks/modules" in a rack. The later DM3 guide (G3) lists only the Onyx 350 and
  the Tezro (deskside and rackmount) and says "in the future" other systems. No published inventory of an Origin 3000 or Onyx 3000 lists an
  `XT-DIGVID` board.
- **What software shows.** The IP35 driver object (K35) is the one build for every IP35 host, and it contains a
  code path for chimera type 0, which is every node the kernel does not classify as SN12 family; the Origin 3000 compute node is **inferred** to be one (its L1 type is not one of the five characters the kernel tests). On such a node the
  board-reset case calls `xwidget_reset` and `xtdigvid_init_xg`, and UST comes from the board (README section 2).
  That shows the driver was built to run on Origin 3000 hosts; it does not show where the board sat.
- **Candidate placement, inferred.** The only XIO option brick on those systems is the X-brick: one XBridge, two
  Crosstown2 host ports, four XIO slots ([xbrick](../../platforms/bricks/xbrick.md)). Its XIO slots are on XBridge
  ports 8, 9, C and D, and the widget-to-slot table of IRIX 6.5.30 IP35 `kernel.o` (sha256 `2e847fdcadfdb958f84acf54ac91325980a0bfcce282f89b6df70da1043b47c4`; table at `.data+0x1c0`, pointer at `.srdata+0x148`; 16 rows of 17 words, a brick letter then 16 widget slots; letters `I 4 A 7 8 Q 9 0 V E P # = % X Y`) maps widgets 8, 9, 12 and 13 to slots 1, 3, 2 and
  4. Only its X and Y rows name free XIO positions. An Onyx 3000 capture shows an XIO card at `/hw/module/001c10/Xbrick/xtalk/12`. So an Origin 3000 DM3 would
  appear at `.../Xbrick/xtalk/<8|9|12|13>`, routed by the XBridge, with no PCI bridge. The Dec 2001 X-brick lists
  (007-4240-002 Table 7-1, 007-4311-002 Table 4-6) predate the DM2 and name `XT-HD` (the HD I/O option) and
  `XT-DIVO`, not `XT-DIGVID`. Whether a DM3 occupies one slot or two, and whether the X-brick's 50 W per-slot limit
  admits it, are **unknown**.
- **What a further read of the IP35 kernel adds (software expectation, nothing about the DM3 itself).** The kernel's
  widget-to-slot table has one row per I/O-brick letter. Only the X-brick and its sibling letter (`X` and `Y`) name
  XIO slots (widgets 8, 9, 12, 13 as slots 1, 3, 2, 4); the I-brick row names only the two bridge heads (widgets 14, 15)
  and there is no row for the N-brick. The IRIX DMediaPro driver package carries no placement file: its configuration
  files name the driver and the device class only. So the X-brick remains the only brick on these systems with a free XIO
  position that any shipped text names, and no shipped text, driver or capture says a DM3 sits in it. Plainly: **X-brick
  (inferred), slot and widget unknown**; nothing sharper can be shown from what is held. See
  [graphics-widget-attach.md](../../platforms/ip35/graphics-widget-attach.md) for the table.

## 5. What the host programs into the widget

All **software expectation** (`xtdigvid_init_xg`, `xtdigvid_attach`; identical constants in K30 and K35):

| Word | Offset | Value written |
|---|---|---|
| widget control | `0x24` | `(widget number & 0xf) \| (interrupt target widget << 22 & 0x3c00000) \| 0x4200`, then after the other set-up `\| 0x20000` (XG error interrupt enable) |
| interrupt destination, upper | `0x34` | `(address >> 32 & 0xffff) \| (target widget << 16 & 0xf0000)` from the kernel's interrupt object |
| interrupt destination, lower | `0x3c` | low 32 bits of that address |
| XG interrupt vectors | `0x5c` | `vector(video 0) \| vector(video 1) << 9 \| vector(error) << 18 \| 0x20100` |
| request timeout | `0x2c` | 0 |

The two video interrupt objects are asserted to have the same address and target as the error interrupt: one
destination serves all three. Expected control word before the error enable, as a test vector (**inferred**
because the target widget is): Tezro widget 13 and hub 0xa: `0x0280420d`; Onyx 350 widget 12 and hub 0xb:
`0x02c0420c`; each ORed with `0x20000` after the set-up.

The interrupt address, the target and the vectors are chosen by the kernel's `xtalk_intr_alloc`, so a model needs
no fixed values. It does need to deliver an interrupt packet to the address in `0x34`/`0x3c` carrying the vector
from `0x5c` when the status-ring conditions of [interrupts.md](interrupts.md) hold.

## 6. DMA addressing on IP35

The board addresses host memory with the address the kernel gives it, which on IP35 is the host physical address
unchanged (the Bedrock does no translation for a graphics-class widget; [xio-graphics-dma](../../platforms/ip35/xio-graphics-dma.md),
**established** for the kernel routine, **inferred** for the hardware). The driver builds the board's own 16 KiB-page
table (the map RAM, [dma.md](dma.md)) from those addresses. A map-RAM entry keeps address bits 39:14. The node number
of a Bedrock starts at physical address bit 33, so pages below 2^40 (nodes 0 to 127) are reachable. Which widget the
board's DMA requests target is held in widget control bits 25:22 or is implicit; the software cannot tell
([dma.md](dma.md) section 1, **unknown**). On IP35 the Bedrock also checks a per-node inbound widget access mask
(`hub_dma_enabled` refuses DMA for a widget whose bit is clear), which the kernel sets up before the driver attaches.

## 7. Link speed

The driver reads widget status (`0x0c`) once at attach and, when bit 5 is set, prints
`400MB/s XIO slot -- may degrade performance. Prefer 800MB/s.` (software expectation, same in K30 and K35). What
bit 5 encodes is **unknown**. The DM3 guide says the board is a "full-duplex, dual-link interface between the SGI
400-MHz Crosstalk XIO bus" and the LVDS links (G3 p. 6); the Octane2 XIO port is 400 MB/s, the X-brick XIO ports
800 MB/s ([xbrick](../../platforms/bricks/xbrick.md)). A model may leave bit 5 clear.

## 8. What a model needs per host

1. A widget of part `0xc102` and manufacturer 682 with a 16 MiB window at the chosen XIO port; the port number is the
   widget number the guest will see (13 on a Tezro, 12 on an Onyx 350; an X-brick slot number on an Origin 3000 is
   **unknown**).
2. No PCI bridge, no PCI configuration space, no PCI interrupt line.
3. The PROM-visible words: `+0x04` identification, `+0x24` control (read-modify-write by the PROM), `+0x64` with bits
   2:0 equal to 1, and the one-wire reader at `+0x98` (the 64-bit slot) that the driver reaches at `+0x9c`.
4. The NIC text with `Name:XT-DIGVID` and a `Part:` field ([firmware-load.md](firmware-load.md)).
5. The interrupt destination, vectors and error enable of section 5, delivered to the Bedrock.
6. For an IP35 guest, the chimera type the kernel derives from the L1 controller (a model of the L1 owns that, not the
   board). Type 3 (Tezro) means board-derived UST; types 1, 2, 4 and 5 mean host-derived UST; type 0 (Origin 3000
   compute node) means board-derived UST and a real widget reset.

## 9. Unknown

| Item | Route |
|---|---|
| Which brick, which XIO slots of an Origin 3000 or Onyx 3000 X-brick take the board, and the widget numbers (nothing beyond "X-brick, inferred" can be shown; section 4) | a published `hinv` of such a system with an `XT-DIGVID` board, or the X-brick option list of a revision after 2002 |
| Whether the Origin 350 can host a DM3 | the sales configuration list for that system |
| Which XIO slot and widget a DM3 uses in a Tezro rackmount | the rackmount guide's slot text, or a published `hinv` of a rackmount with an `XT-DIGVID` board |
| Whether `+0x64` bits 2:0 are strapped, fused or from a configuration register | the XG specification; a read of the register on a board |
| The widget identification word and revision | a PROM-console capture that prints it; no software reads it |
| What the 030-1927 and 030-1928 assemblies differ in | a part list or a board photograph |
| Hub widget numbers of Onyx 350 and Origin 350 modules | a verbose PROM trace or a read of the Bedrock's I/O widget control word |
