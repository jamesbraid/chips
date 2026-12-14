# Onyx 3000 G-brick: enclosure, pipe board sets and L1

The G-brick is the graphics enclosure of the Onyx 3000 family. It holds one or two InfiniteReality
pipes, the Ktown2 board that takes their cables, a midplane, a power supply and an L1 controller. It
has no processors and no memory. This page records what the manuals say about the enclosure, the
board sets that fill a pipe, the raster manager counts and the brick's management. The pipe's
Crosstalk identity, the Ktown2 board and the cabling from a C-brick are in
[onyx3000-graphics-topology.md](graphics-topology.md) and [crosstown-ktown.md](../../devices/crosstown-ktown/README.md),
and are not repeated here.

No register of the G-brick or its Ktown2 is named in any source read, so `devices/` has no register map for it.

Each fact carries one label. **Established** means the cited page states it, or the cited capture
shows it, for that capture only. **Inferred** means it follows from cited pages, and none of them says
it. **Unknown** means the sources do not settle it. The open items are listed in
[open-questions.md](../../questions/README.md).

## Sources

- SGI, *Onyx 3000 Series Graphics System Hardware Owner's Guide*, 007-4264-002, November 2001. Cited
  as the graphics guide.
- SGI, *Origin 3000 System Architecture*, 108-0240-002. Cited as the architecture manual, by printed
  page (2-nn for chapter 2). Its page legend reads "SGI Confidential"; [bedrock-io-interface.md](../../devices/bedrock_ii/README.md)
  already cites it.
- SGI, *InfiniteReality4 Addendum to Silicon Graphics Onyx2, SGI Onyx 3000 Series, and SGI Onyx 300
  Guides*, 007-4525-001, 2002. Cited as the IR4 addendum.
- SGI, *Onyx 300 Graphics System User's Guide*, 007-4509-002. Cited as the Onyx 300 guide.
- Public IRIX forum captures of an Onyx 350 with InfiniteReality4 (`gfxinfo`, plain, `-v` and `-vv`,
  posted 2021). Thread addresses were not recorded at import.

The graphics guide, IR4 addendum and architecture manual page cites were rechecked against the PDFs (see the
corrections noted in the texture memory entries). The Onyx 300 guide cites and the forum captures were not
reopened.

Printed-to-PDF offsets: `007-4264-002` PDF page = printed page + 18; `108-0240-002` chapter 2 PDF page = printed page + 14; `007-4509-002` PDF
page = printed page + 22. The cited cabling figures (Figure 1-5, p. 16; Figure 2-3, p. 40) are drawings and were read as rendered pages, as was
Table 2-2 of `108-0240-002` (p. 2-42). The Onyx 3000 capture (an Onyx 3000 posted 2008-12-05, 12 processors, two InfiniteReality3 pipes, one behind an
I-brick and one behind an X-brick; `hinv -vm` and `gfxinfo -v`) shows no G-brick enclosure record, no widget identity of the pipe beyond the
board list and nothing behind an N-brick. A Library lookup of 2026-10-26 failed (service stopped), so no Library-wide negative is claimed for the
manuals above.

## Enclosure

- **Established** (graphics guide pp. 10, 35): the G-brick is an 18U brick. A system has G-bricks or
  V-bricks, not both (pp. 10, 63).
- **Established** (pp. 10, 39): one G-brick holds one or two pipes. A pipe is a geometry board (GE), one or
  more raster managers (RM) and a display generator (DG).
- **Established** (p. 39): the rear has 11 board slots. Ktown2 takes one, pipe 0 takes six on the right
  as seen from the rear, and pipe 1 takes four on the left.
- **Established** (p. 43): the DG is always the rightmost slot of its pipe.
- **Established** (pp. 39, 62; Onyx 300 guide p. 13): Ktown2 sits between the two pipes. Its top
  connector serves pipe 0 and its bottom connector serves pipe 1. Each connector is one Crosstown2
  connection.
- **Established** (p. 39): the G-brick plugs straight into 220 V and does not use the power bay. Its
  power switch brings up the L1 first. The on/off button then powers the boards.
- **Established** (p. 42, Figure 2-5): the midplane carries the boards, the L1, a USB connection to the
  L1, fan power and a power busbar.

- **Established** (graphics guide pp. 10, 35; architecture manual p. 2-39): the G-brick has no processors and no memory; compute and I/O come from
  C-bricks and an I-, X- or N-brick. The host reaches each pipe over a Crosstown2 cable. The guest sees the pipe as an InfiniteReality graphics
  device, not a PCI function.
- **Established as printed** (graphics guide p. 8): the I-brick has two ports that connect to a C-brick, G-brick or V-brick. Which port serves which
  peer is **unknown**.
- **Inferred** (Onyx 300 guide p. 3, architecture manual p. 2-38): a pipe needs a C-brick of its own. The Onyx 300 guide says one compute module per
  pipe; the architecture manual says each pipe needs connection to two processors, which does not say whether they share a C-brick. The V-brick's
  dedicated C-brick per pipe (graphics guide p. 62) is a different brick.
- **Inferred** (graphics guide Figures 1-4 and 1-5, pp. 15 to 16): an I- or X-brick has one Crosstown2 port facing the Ktown2 and the other facing a
  C-brick. The figures do not label the ports A and B. The architecture manual draws both XBridge Crosstown2 ports as C-brick links (Figures 2-22,
  2-23 and 2-25, pp. 2-27, 2-29, 2-33), so the two manuals draw the same ports differently.
- **Inferred**: through an I- or X-brick the XBridge crossbar forwards packets between its two Crosstown2 ports, so the pipe appears as a widget on one
  of them. The evidence is the cabling in Figures 1-4 and 1-5 (one XIO port of the brick faces the Ktown2, the other a C-brick) and the Onyx 3000
  capture (the pipe listed at widget 11 of both bricks, which is port B by the inferred numbering). The architecture manual does not show it: its
  p. 2-26 describes packets passing to XIO devices on ports 8, 9, C and D, not from port A to port B. The Onyx 350 capture puts the Ktown2 and GE16-4 at
  `xtalk/10`, widget `0xa`, which agrees with port A as a pipe position on a direct attachment (another topology). No source shows a pipe behind an
  N-brick. **Unknown**: whether the XBridge forwards between its two Crosstown2 ports; a G-brick system hardware graph would settle it.
- **Inferred** (Onyx2 identity, same basis as the Onyx2 Xtown and Ktown): the pipe's host-visible XG widget is part `0xc102`, manufacturer `0x2aa`, as on
  the Onyx2 pipe; no source shows the Onyx 3000 pipe's identity. The Ktown2 and the Crosstown2 cable present no widget of their own; a host-readable
  register would show otherwise.

## Cabling to the C-brick

The Ktown2 connectors reach a C-brick only through an I-, X- or N-brick. The C-brick reaches a V-brick
directly. These points are in [onyx3000-graphics-topology.md](graphics-topology.md), question 1.
Three points here are not:

- **Established** for the one-pipe case (graphics guide p. 15, Figure 1-4): the Ktown2 connector goes to
  an I-brick XIO port, and the brick's other port goes to the C-brick.
- **Established** for the two-pipe figure (graphics guide p. 16, Figure 1-5): pipe 0 goes to an I-brick
  port and pipe 1 goes to an X-brick port. Each of those bricks' other port goes to its own C-brick.
  Whether every two-pipe system splits its pipes this way, or two pipes may share one intermediary, is
  **unknown**.
- **Established** (graphics guide pp. 9, 58 to 60, 64, 68): an N-brick has four C-brick connectors and four
  pipe connectors. It takes up to four C-bricks and serves up to four pipes. Its rear panel labels the
  C-brick connectors 0 to 3 and the pipe connectors 0 to 3 (pp. 59 to 60). It is usable only with
  InfiniteReality pipes. Its pipes can sit in up to four G-bricks: two pipes in each of two G-bricks
  (p. 58), or one pipe in each of three G-bricks behind one N-brick (Figure 3-5, p. 68). Whether C-brick
  *n* serves pipe *n* inside the N-brick is **unknown**.

- **Established** (graphics guide pp. 8, 10, 62; architecture manual p. 2-10, Figure 2-7): the Ktown2 connector is cabled to an I-, X- or N-brick, and
  that brick is cabled to a C-brick's I/O interface over Crosstown2.
- **Conflict, unknown** (I-brick port speed): the graphics guide prints 800 MB/s each way for the I-brick (p. 8) and for the N-brick connectors (pp. 9,
  58) but 1200 MB/s for the P-brick ports (p. 9); the architecture manual prints 1200 MB/s for the I-, P- and X-brick Crosstown2 ports (pp. 2-27, 2-29,
  2-31, 2-33). A reconciled revision would settle it; neither I-brick number should be relied on.
- **Established as printed** (host ports of the intermediaries, `108-0240-002`): the I-brick's XBridge has host ports A (10) and B (11) as Crosstown2 and
  E and F serving the two PCI buses (pp. 2-27, 2-29); the X-brick's XBridge has A (10) and B (11) as Crosstown2 and ports 8, 9, C and D carrying four
  legacy XIO slots (p. 2-33). The slots serve XIO cards, not pipes. Which of A or B faces the C-brick and which the Ktown2 is **unknown**.
- **Established, N-brick internals** (N-brick Overview, revision 10/24/01, pp. 1, 3 to 4; read under the owner's ruling of 2026-10-26): the N-brick
  holds four XBridge ASICs on four boards. Each chip uses only its two Crosstown2 ports A and B; ports 8, 9, C, D, E and F are "logically
  disconnected"; the brick has no other I/O. This supersedes an earlier passive-enclosure reading. **Inferred**: each C-brick connector reaches one
  pipe connector through one chip, the C-brick on one Crosstown2 port and the pipe on the other; the overview does not print which of A or B faces
  the C-brick or which board serves which connector pair, and there is no switch between pairs. The N-brick text repeats the G-brick rule: as one faces
  the G-brick, the top Ktown2 connector is the rightmost pipe and the bottom one the leftmost.
- **Established as printed** (graphics guide p. 64, Figure 3-5 p. 68): an N-brick serves pipes in up to four G-bricks; Figure 3-5 shows one N-brick
  serving three G-bricks with one pipe each.
- **Unknown**: which intermediary an Onyx 3000 PROM prefers when more than one is cabled (a PROM trace would settle it); the XBridge port a Ktown2
  occupies behind an N-brick and the resulting widget number (widget 11 is observed for an I- or X-brick, and that it is port B is inferred).

## Pipe board sets

### InfiniteReality3, the default set

- **Established** (architecture manual p. 2-38; Onyx 300 guide p. 12): each pipe has one Ktown2
  connection, one GE16-4, RM10 boards and one DG5. The Onyx 300 guide gives an RM9 for the IR2 set.
- **Established** (architecture manual p. 2-38): each RM10 board has 256 MB of texture memory. The IR4
  addendum (p. 4) gives 80 MB of raster memory for IR3, and says texture memory rises from 256 MB to
  1024 MB "per pipe", a wording that does not say whether 256 MB is per pipe or per RM10 board.
- **Established** for the rack capture: the Onyx2 rack capture reports the IR3 raster manager part
  `030-1402-001` and texture part `030-1588-001`, and the GE16-4 part `030-1398-001`.
- **Established** (graphics guide p. 43, Table 2-1): the DG5 comes as DG5-2 (two monitor outputs),
  DG5-8 (eight outputs, through a VIO5H daughterboard), DG5-2 with GVO, DG5-2 with TVO (HD-GVO) and
  DG5-2 with DPLEX. The output count does not decide the board's host-visible identity.
- **Established** (architecture manual p. 2-38): the G-brick also accepts the older InfiniteReality and
  InfiniteReality2 board sets. No source says how they pair with Ktown2, so that is **unknown**.

- **Established** (roles of the IR3 boards: architecture manual p. 2-38; graphics guide p. 45; Onyx 300 guide pp. 12, 14): the GE16-4 has four
  processors that take OpenGL commands and vertices from the host, transform and subdivide polygons and send triangles over the triangle bus, one per
  pipe (lighting is described for the Onyx 300 GE board). The RM10 holds main graphics memory and 256 MB of texture memory and does scan conversion,
  texture mapping and the frame buffer, one to four per pipe. The DG5 reads pixels from the RMs and drives analog RGB and composite outputs. The Ktown2
  has two Crosstown2 connections, one per pipe, one board per G-brick. The IR2 set uses an RM9 (Onyx 300 guide p. 12).
- **Established for the Onyx 3000 capture** (posted 2008-12-05, two IR3 pipes): Ktown2 `030-1593-001` rev H, barcode `MHZ137`, at the I-brick pipe's
  `xtalk/11` (the X-brick pipe lists none; its `gfxinfo` prints `KT: No NIC serial number available`); GE16-4 `030-1398-002` rev B at both pipes (serials
  `KJD735` and `KJD716`); RM `030-1402-002` and texture `030-1588-002` on both pipes, two of each per pipe; `gfxinfo -v` names each pipe KONAD with four
  GEs, two RM10 boards, 256 MB texture per board and medium pixel depth, and reads DG `030-1242-001` with DGOPT `030-1511-004` on pipe 0 and DG
  `030-1055-001` on pipe 1. The Onyx2 rack capture (posted 2007-12-03, original Ktown) reports the GE16-4 as `030-1398-001` rev E, RM `030-1402-001` and
  texture `030-1588-001`. Inferred: the `-002` GE16-4 goes with the IP35 hosts (both captured ones), not with the IR3 or IR4 set; it is not universal
  (a second Onyx 350 IR4 inventory reports GE16-4 `030-1800-001` rev K). Both captures name the board RM10 even where the older model names the
  Onyx2 part RM9.

### InfiniteReality4

- **Established** (IR4 addendum pp. 3 to 4): an IR4 pipe is a GE16-4, a DG5 of at least two channels
  (DG5-2) and the RM11. It sits in the same enclosure, with the same Ktown2 between the pipes. Compared
  with IR3, the addendum says texture memory grows from 256 MB to 1024 MB per pipe and raster memory from
  80 MB to 2.5 GB per RM11 board. Upgrading is done at the pipe-component level and needs IRIX 6.5.17 or later.
- **Conflict, unknown**: the addendum states 1024 MB texture "per pipe", while each Onyx 350 capture below lists
  1024 MB on every RM11 board (one, two or four boards). The captures read as 1024 MB per board; the
  addendum's wording is the opposite unit. Which is meant by the addendum, and whether the captures'
  figure is a per-board figure or a pipe total repeated on each board, is not settled by these sources.
- **Established for the Onyx 350 captures** (another topology, behind a Ktown2 on the Onyx 350):

  | Report | RM11 boards | Texture per board | Chip words |
  | --- | --- | --- | --- |
  | `gfxinfo` | 1 | 1024 MB | no |
  | `gfxinfo -v` | 2 | 1024 MB each | yes |
  | `gfxinfo -vv` | 4 | 1024 MB each | yes, with board name, revision and group |

  All three name the pipe KONAD with four GEs and a TVO option. The `-v` and `-vv` reports list the
  parts DG5 `030-1242-001`, GE16-4 `030-1398-002` rev B, Ktown2 `030-1593-001` rev H, texture
  `030-1650-004` and RM `030-1651-004`. The `-vv` report adds `030-1651-005` and `030-1650-005` on RM2.
  In `-vv` every RM identity record is named RM10, including the RM2 part, though the header calls the
  boards RM11. The record name therefore cannot tell RM10 from RM11.
- **Inferred**: one pipe was repopulated from two RM11 boards to four between the captures. Why the
  TVO capture shows one RM is **unknown**.
- **Unknown**: whether an IR3 and an IR4 pipe can share one G-brick, or share one pipe's boards. The
  addendum describes mixing only as a pipe-component upgrade.

- **Inferred** (resolves the per-pipe wording): the addendum's "1024 MB per pipe" is a per-board figure, as the IR3 figures are: the architecture manual
  gives 256 MB on each RM10 board and the addendum calls the same 256 MB "per pipe" (p. 4). A pipe's total texture memory is then the board count
  times 1024 MB, a product no retained source prints. The captures print 1024 MB on every RM11 board.
- **Observed** (source-page labels of the Onyx 350 captures): the `-v` report is "with 1 x KTOWN2, 1 x GE16-4, 2 x RM11, 1 x DG5-2/TVO"; the one-RM report
  is "other gfxinfo report with the HDGVO port enabled"; the `-vv` report is "full hog 4 x RM11 InfiniteReality4". RM0 and RM1 carry the same serials in
  the `-v` and `-vv` reports (the basis for the repopulation reading). The `brd:`, `ge:`, `rm0:` to `rm3:` and `dg:` lines are the pipe's chip words;
  they come from matching components on another topology (an Onyx 350 behind a Ktown2) and are not an Origin 3000 capture.

### Raster manager counts per pipe

- **Established** (graphics guide p. 40, Figure 2-3; p. 39; Onyx 300 guide p. 15; IR4 addendum p. 3):
  pipe 0, on the right with six slots, takes one, two or four RMs. Pipe 1, on the left with four slots,
  takes one or two. Figure 2-3 labels pipe 0 with four RMs and pipe 1 with two. With four slots, pipe 1
  cannot hold four RMs.
- **Established as printed, conflicting** (architecture manual p. 2-38; graphics guide p. 10): these
  two say the first pipe takes one or two RMs and the second takes up to four. They do not tie "first"
  to a slot position. **Inferred**: they number the pipes the other way round from the slot rule above.
  A two-pipe `gfxinfo` with the RM count per pipe would settle it.

## L1 and management

- **Established** (graphics guide pp. 35 to 36, 129 to 130): the L1 has a two-line, 12-character display,
  an on/off switch, and service and failure LEDs.
- **Established** (graphics guide p. 129): the L1 logic is SRAM, NVRAM, flash, an MCU, an I2C bus, an ID
  EEPROM and a USB port.
- **Established** (architecture manual p. 2-40): the G-brick L1 reaches the L2 controller over USB. It
  shares the L1 family of the C-, R-, I-, P- and X-brick.
- **Established as printed** (graphics guide, configuration pages 63 to 68): every documented G-brick
  configuration includes an L2. A single rack connects the L1 to the L2's L1 port directly. A multirack
  system with two or more G-bricks goes through a USB hub. The page for the hub is not recorded at
  import.
- **Established** (graphics guide p. 127): the L2 is optional in an Onyx 3200 in a short rack and standard
  in tall racks with C-bricks.
- **Conflicting** (graphics guide Table 6-1, pp. 128 to 129; architecture manual Table 2-2, p. 2-42). Table
  6-1 says the G-brick L1 monitors voltage, controls fan speed, drives the LEDs and watches the on/off
  switch. It does not margin voltages, monitor temperature or the 48 V input, read ID PROMs, or watch
  the reset and NMI switches. Table 2-2 marks the G-brick for voltage margining, temperature and
  input-power monitoring, and ID PROM reads, and leaves VRM control and the reset and NMI switches
  unmarked. The two tables disagree on three G-brick rows: voltage margining, temperature and
  input-power monitoring, and ID PROM reads. Each is **unknown** for the G-brick.
- **Established as printed** (architecture manual p. 2-41, Figure 2-30): the Crosstown2 cable carries RS-422
  signals for the L1 links of I/O bricks to C-bricks. The same chapter shows the G-brick L1 linked to the
  L2 over USB. It shows no G-brick-to-I/O-brick management link, so whether one exists is **unknown**.
- **Unknown**: the G-brick L1's revision, brick type string, serial and module addressing, request and
  reply encoding, how USB enumerates it, and whether a Crosstown2 cable carries management signals for
  a pipe. How the G-brick L1 is managed in an Onyx 3200 with no L2 is also **unknown**.

The common L1 protocol is in [devices/l1/README.md](../../devices/l1/README.md).

- **Established as printed** (graphics guide p. 131): the V-brick and N-brick L1s reach the L2 through their connection to the C-brick, which connects to
  the R-brick and on to the L2; the G-brick's L1 USB connection goes directly to an L2's L1 port in a single rack, or through a USB hub in a multirack
  system with two or more G-bricks (pp. 63 to 68). The System Controllers manual `108-0241-001` was not read by either source and would settle the open
  L1 rows. No L1 reply or identity may be invented to make discovery pass.

## What PROM 6.210 and IRIX 6.5.30 do with a G-brick

Read by disassembly of the stock IP35 PROM 6.210 and the IRIX 6.5.30 IP35 kernel objects (software behaviour, not hardware).

| Fact | Grade | Evidence and limit |
|---|---|---|
| No PROM or kernel routine read has a case for a G-brick type letter, upper- or lowercase. The letter switches cover `#` to `Y` uppercase; a G-brick letter would get a `WEIRDIO` board record, an `Unexpected I/O brick type` line and, in the kernel's bridge attach, `Unknown bricktype`. | established for the routines read | The PROM's link-speed check, board-record naming and crossbar arbitration; the kernel's XBridge and PIC attach, letter folding, module-id packing and brick naming. These routines see the letter of the brick cabled to the C-brick, which for a G-brick system is the I-, X- or N-brick, so a G-brick letter reaches none of them in a documented topology. |
| No PROM L1 request site was found addressing a graphics brick's own L1. | inferred | The PROM's L1 cross-reference lists local, attached-I/O, concrete rack-and-bay and, for the flash bulk-transfer requests `0x3001` to `0x3003`, L2 destinations; none names a graphics brick. Where each concrete request takes its rack and bay was not traced. The G-brick's L1 reaches the L2 over USB, a path the PROM does not use. |
| The PROM uses the attached-modules request `0x000c` only to find which of the bridge's two Crosstown2 ports, `0xa` or `0xb`, faces a compute brick. It folds `&` to `N` and `6` to `C`, packs the first two of the four pairs into module ids and tests each for the compute class: exactly one compute entry makes that port the master; none prints `FAIL`. For class `N` the PROM takes an N-brick branch and sends no `0x000c` at all. | established | The arbitration routine. A pipe's entry matters only by being not compute-class, and a letter the packer does not know fails its lookup and also counts as not compute, so the letter given for the G-brick does not change the result. The request is sent only for a class-0 brick whose I/O brick is not an N-brick (a brick answering `N` or `&` takes its own branch). |
| Whether the pipe's KLCONFIG graphics record depends on any brick letter. | unknown | The PROM's strings for graphics records (`kona`, `Warning: Unknown GFX board (0x%x) at Module %M Slot %d`) suggest the widget identity selects it; that path was not read. |

Unknown: what a real I-brick or N-brick L1 answers to `0x000c` (ports,
letters, reply shape): an I-brick or N-brick L1 transcript or a PROM trace on hardware would settle it.
