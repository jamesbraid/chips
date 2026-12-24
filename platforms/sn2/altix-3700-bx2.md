# Altix 3700 Bx2

Also searched as: Altix 3700 Bx2, CR-brick, SHub 1.2. The Bx2 uses SHub 1.2, not SHub 2 (see "SHub generation" below); the SHub 2 firmware refuses its I/O bricks.

The Bx2 replaces the C-brick with the **CR-brick**: one 4U enclosure holding up to four SHub nodes and two
router ASICs. The optional eight-port R-brick, the IX- and PX-bricks and the power bay stay. This page records what the guide prints. It holds no register
facts.

Sources: SGI, *SGI Altix 3700 Bx2 User's Guide*, `007-4377-002` (November 2004), printed pages; Linux v5.3. Grades:
see [the SN2 README](README.md). Read: contents, pp.24, 49, 50, 65, 67, 68, 71, 72, 74, 97, 101 to 103. The first revision (`007-4377-001`) was not.

## Short answer: CR-brick wiring and the rear connectors

Asked as "rear XIO connectors A/F/G/H": the four letters are **NUMAlink-4 router ports**, not XIO. The XIO channels are separate, one from node 1 and one from node 3 (the two Xtown2 channels, "Node 1 XIO" at the upper right and "Node 3 XIO" at the lower left of the rear panel). Wiring as drawn (rows of the table below): each of the four nodes has two network pins, one to router A and one to router B (node 0 to A port D and B port B, node 1 to A port C and B port E, node 2 to A port B and B port D, node 3 to B port C and A port E; nodes 0 and 1 have NI0 on router A, nodes 2 and 3 have NI0 on router B, from the L1's port table below); routers A and B are not linked to each other; each router's ports A, F, G and H go to four rear NUMAlink connectors (eight in all, upper row F, G, H, A, lower row A, H, G, F). Established for the node-to-router links and the router-port-to-midplane-box links; the line from each midplane box to a named rear connector is not drawn, so which rear connector belongs to which router is not printed: the upper row on router A and the lower on router B is **inferred** (see the Notes). It would be settled by the guide's cabling chapter or a `cfg` listing from an L2 controller of a populated CR-brick.

## Established (007-4377-002)

- The architecture is "fourth-generation NUMAflex DSM ... NUMAlink-4"; the CR-brick holds up to four processor nodes,
  each a SHub and two processors, and "two router switches" (p.49). A single rack scales to 64 processors; the single
  system image is 256 processors at first release, and the guide gives "up to 6 TB" for a 512-processor system and
  says larger single-system-image configurations may be offered later (p.49).
- The CR-brick is 4U (6.67 in), 48 VDC and about 1300 W (p.74). It has up to eight Itanium 2 processors, 48 DIMM slots
  (12 per node), up to eight internal and up to eight external NUMAlink channels, two 1.2 GB/s (each direction) Xtown2 I/O
  channels, a USB port to the system controller, a serial console port, one L1 with an LCD display, and three
  hot-pluggable fans (pp.65, 67).
- Inside, the node electronics join two **NL4 router ASICs**; each router ASIC reaches four rear-panel connectors
  (the guide calls them "Dnet connectors"), eight in all. Two XIO ports, from node boards 1 and 3, come out at the rear (p.72). The rear-panel figure labels
  ports F, G, H and A in an upper and a lower row, and the two XIO outputs "Node 1 XIO" and "Node 3 XIO" (p.72
  Figure 5-4).
- Processors in a brick share a frequency; DIMMs go in groups of four per node board (p.74).
- The optional **R-brick** is an eight-port router (p.97) in the NUMAlink-4 fabric (p.49). The guide calls it a
  "metarouter" brick (p.55). Its ports are numbered 1 to 8 and lettered A to H (Figure 8-3, p.102). Ports 1, 6, 7 and 8
  (A, F, G, H) connect the R-brick to other R-bricks (p.101). Ports 2 to 5 (B to E) normally connect it to CR-bricks,
  and in larger systems to R-bricks (p.101). Each link runs at 3.2 GB/s each way (Table 8-2, p.103).
- The USB-to-Ethernet placement table (Table 2-2, p.24) lists R-brick slots at 128 processors (rack 001, U-23), 256
  (rack 002, U-17; rack 003, U-23) and 512 (rack 003, U-05 and U-35; rack 009, U-05 and U-35). Those rows are table
  entries. The table places adapters, so the router count is **inferred**: one R-brick at 128 processors, two at 256
  and four at 512.
- IX-brick, PX-brick, R-brick and power bay chapters follow (contents, p.viii); the L1 and L2 emulator operation is
  Chapter 2.

Brick contents are in [bricks.md](bricks.md); module ids and the hardware map in [brick-identity.md](brick-identity.md).

## The 512-processor fabric (dual-plane fat tree): not printed

**Unknown.** The user's guide prints no inter-brick wiring for the 256- or 512-processor Bx2, and does not use the words
"fat tree" or "dual plane" for it. What it prints (007-4377-002): a 64-processor example (Figure 3-2, p.47), up to 512
processors with one IX-brick per 256 (p.47), R-brick ports 1, 6, 7 and 8 for R-brick to R-brick links and 2 to 5 for
CR-bricks or R-bricks in larger systems (p.101), and the R-brick slot rows of Table 2-2 (p.24). The router counts from that
table (four R-bricks at 512 processors) are inferred, as above. With 64 CR-bricks of eight rear connectors each and four
8-port R-bricks, most CR-brick links must go to other CR-bricks (arithmetic, inferred). The Origin 3900 fabric is
different in kind: 24 R-bricks at 512 processors in two planes, each Cx-brick cabled to one level-2 R-brick per plane
([3900 cabling](../bricks/origin3900-cabling.md#3-the-brick-level-graph-at-each-size)). So the two cannot be shown to
agree; nothing held supports a Bx2 two-plane tree. A Bx2 cabling guide, or the `sn_topology` listing or L2 `cfg` output of
a 512-processor system, would settle it.

## Internal wiring (Figures 3-3 and 5-2)

Figure 5-2 (p.68, "CR-brick Block Diagram") is the drawing traced here. Figure 3-3 (p.50) shows the same wiring; I
compared the two by eye and did not trace 3-3 separately. Figure 5-4 (p.72) is the rear panel. No figure prints a link
speed or lane count. The layout as drawn:

- Node 0 (top left) and Node 1 (top right) sit on the top board. Node 3 (bottom left) and Node 2 (bottom right) sit on the
  bottom board.
- Router A is on the top board and router B on the bottom board, with a white midplane band between them.
- The band carries two rows of port boxes. The upper row holds Rtr A 0 to Rtr A 3, with XIO 0 at its right end. The
  lower row holds Rtr B 0 to Rtr B 3, with XIO 1 at its left end.
- Each router has ports A to H. Ports B, C, D and E carry node links. Ports A, F, G and H go to the midplane row.
- Each node has two NI pins, and each router reaches every node. Each node has one link to each router.
- No drawn line joins router A to router B, and none joins an Rtr A box to an Rtr B box.

TB1 to TB4 are labels added here for the two-cell connector boxes (TB1 and TB2 on the top board, TB3 and TB4 on the
bottom); the figure prints no names for them. Every link drawn, with its grade. "Unknown" marks the items I could not
settle from the figure.

| # | From | Port or pin | To | Figure, page | Grade |
|---|---|---|---|---|---|
| 1 | Node 0 | NI0 | Router A, port D | 5-2, p.68 | established |
| 2 | Node 0 | NI1 | Router B, port B, via top connector TB1 right cell, dashed midplane line (row 22), bottom connector TB3 right cell | 5-2, p.68 | established (endpoints); unknown (dashed segment) |
| 3 | Node 1 | NI0 | Router A, port C | 5-2, p.68 | established |
| 4 | Node 1 | NI1 | Router B, port E, via top connector TB2 right cell, dashed midplane line (row 24), bottom connector TB4 right cell | 5-2, p.68 | established (endpoints); unknown (dashed segment) |
| 5 | Node 2 | NI1 | Router A, port B, via TB2 left cell, dashed midplane line (row 23), TB4 left cell | 5-2, p.68; L1 port table | established (endpoints, pin); unknown (dashed segment) |
| 6 | Node 2 | NI0 | Router B, port D, direct to the bottom connector | 5-2, p.68; L1 port table | established |
| 7 | Node 3 | NI0 | Router B, port C, direct to the bottom connector | 5-2, p.68; L1 port table | established |
| 8 | Node 3 | NI1 | Router A, port E, via TB1 left cell, dashed midplane line (row 21), TB3 left cell | 5-2, p.68; L1 port table | established (endpoints, pin); unknown (dashed segment) |
| 9 | Router A | port A | Rtr A 3 | 5-2, p.68 | established |
| 10 | Router A | port F | Rtr A 0 | 5-2, p.68 | established |
| 11 | Router A | port G | Rtr A 1 | 5-2, p.68 | established |
| 12 | Router A | port H | Rtr A 2 | 5-2, p.68 | established |
| 13 | Router B | port A | Rtr B 3 | 5-2, p.68 | established |
| 14 | Router B | port F | Rtr B 0 | 5-2, p.68 | established |
| 15 | Router B | port G | Rtr B 1 | 5-2, p.68 | established |
| 16 | Router B | port H | Rtr B 2 | 5-2, p.68 | established |
| 17 | Node 1 | XIO (red) | XIO 0, right end of the upper midplane row | 5-2, p.68; rear p.72 | established; board connector path unknown |
| 18 | Node 3 | XIO (red) | XIO 1, left end of the lower midplane row, through a bottom-left board connector | 5-2, p.68; rear p.72 | established |
| 19 | Node 0 | XIO (red) | top board connector right of Node 0's pins; no further line drawn | 5-2, p.68 | unknown |
| 20 | Node 2 | XIO (red) | bottom board connector left of Node 2's pins; no further line drawn | 5-2, p.68 | unknown |
| 21 | top TB1 left cell | dashed | bottom TB3 left cell, same x | 5-2, p.68 | unknown (dashed line meaning) |
| 22 | top TB1 right cell | dashed | bottom TB3 right cell, same x | 5-2, p.68 | unknown (dashed line meaning) |
| 23 | top TB2 left cell | dashed | bottom TB4 left cell | 5-2, p.68 | unknown (dashed line meaning) |
| 24 | top TB2 right cell | dashed | bottom TB4 right cell | 5-2, p.68 | unknown (dashed line meaning) |
| 25 | Rear upper row: Port F, G, H, A upper | none drawn | no drawn element in 5-2 | 5-4, p.72 | unknown |
| 26 | Rear lower row: Port A, H, G, F lower | none drawn | no drawn element in 5-2 | 5-4, p.72 | unknown |

Notes on the table:

- Rows 21 to 24 are the four dashed verticals through the midplane. Each runs straight down at the x position of a top
  connector cell and the bottom cell beneath it. The figure has no legend for dashed lines and the text does not mention
  them. The dashed rows are read as midplane paths only because they are drawn that way. Rows 2, 4, 5 and 8 depend on this
  reading.
- The rear connectors (rows 25 and 26) are drawn but not joined to anything in 5-2. The guide does not say which router
  or which Rtr box feeds each one. The letters match the router port letters. p.72 calls the rear connectors "Dnet connectors", four per router ASIC.
  The guide does not say that the upper row is router A and the lower row is router B.
- p.67 gives up to eight external NUMAlink channels, two per node. Figure 5-2 draws no rear connector on a node. Every node pin
  goes to a router, and the rear connectors hang off router ports. How the eight rear connectors map onto "two per node"
  is unknown.
- Nodes 0 and 2 carry red XIO lines that end at board connectors (rows 19 and 20). p.71 and p.72 bring out only nodes 1
  and 3. What the two stubs connect to is unknown.
- Pin labels: the NI0 and NI1 labels on nodes 0 and 1 sit next to the pins in rows 1 to 4 and read as printed. The labels
  on nodes 2 and 3 could not be matched to pins with confidence from the figure; the L1's port table settles them (rows 5
  to 8, [below](#the-l1s-view-of-the-links-and-routers)).
- Speeds, from the text only: the rear NUMAlink connectors run at 3.2 GB/s each direction (p.71). The two Xtown2 XIO
  channels run at 1.2 GB/s each direction (p.67, p.71). p.67 counts up to eight internal NUMAlink channels, two per node, which
  matches the eight node pins drawn.
- Not read for this section: the guide's cabling and R-brick chapters may show the rear mapping and the dashed lines.
  Check those before settling rows 21 to 26.

## Notes

- The "NL4 router ASIC" is named in the guide and is a separate part from the SHub; no document held gives its
  registers. Established that it exists in the CR-brick; unknown what its port registers look like.
- The CR-brick rear has NUMAlink connectors A, F, G and H, upper and lower, eight in all (p.71; Figure 5-4, p.72; the
  CR-brick overview on p.55 says eight NUMAlink-4 router ports). Which of them pairs with which R-brick port (B to E)
  is not stated. The figure's order, read from the French edition of the same guide (007-4377-002, printed p.72, same figure): upper row left to right Port F, Port G, Port H, Port A; lower row left to right Port A, Port H, Port G, Port F. "Node 1 XIO" sits at the upper right, above the upper Port A, and "Node 3 XIO" at the lower left, below the lower Port A (established as drawn). Which row belongs to which router ASIC is not drawn (**unknown**). **Inferred:** the upper row is router A's and the lower row router B's. Router A is on the top board and router B on the bottom (Figure 5-2; the L1 names them `RTR T` and `RTR B`), Node 1's XIO port, on the top board, comes out at the upper right and Node 3's, on the bottom board, at the lower left, and the lower row's order is the upper one's mirrored, as a second board turned over would give. The L1 holds no cable map: its port table ([below](#the-l1s-view-of-the-links-and-routers)) names each router's A, F, G and H with no far end, and no cable string was found in the program. An L2 `cfg` or `linkstat` listing from a cabled CR-brick, or the guide's cable tables, would settle it.
- The CR-brick is the first brick in these guides with two I/O ports (nodes 1 and 3) from four nodes; the other nodes
  have no external I/O port. Established as drawn.
- **SHub generation: SHub 1.2, established by the guide's own figure.** Figure 3-3 (printed p.50, "Functional Block Diagram of CR-brick", 007-4377-002; the same drawing is Figure 5-2 on p.68) labels all four nodes "SHUB 1.2" and "IP57 Node Card" and shows XIO and NI ports on each. The vendor's `README.snprom` (snprom 10.54) lists the Altix 3700 Bx2 for `shub1snprom.bin` and not for `shub2snprom.bin`, which agrees. Three more facts point the same way: the guide gives the CR-brick two XIO ports (nodes 1 and 3, p.72) and the SHub 2 PROM refuses XIO ("SHUB2 does not support XIO I/O."); the SHub 1 PROM image carries the NUMAlink 4 router code (`nl4r_*`), so SHub 1 plus NL4 routers is a shipped combination; and SGI's 1 December 2004 Linux patch that adds SHub 2 calls it "a future SGI chipset" (message `20041201203852.GA26131@sgi.com` on linux-ia64), while the Bx2 guide is dated November 2004. Dates alone do not decide the generation. "1.2" means the first-generation programming model, chip revision field 3: the SAL 5.04 runtime prints "SHub 1.1" for revision 2, "SHub 1.2" for revision 3 and "SHub 1.x" for any other value (`shub_hwperf_object_info`, see [the PROM identity note](../../software/firmware/snprom/boot-sequence.md)), and Linux treats revision 2 or lower as the 1.1 chip that needs workarounds (`v5.3:arch/ia64/sn/kernel/setup.c` lines 203 to 213). Revision 2 would be a 1.1 chip, so a model of the Bx2 reports revision 3. Two steps here are inferred: that the figure's "1.2" is the same scheme as the PROM's name, and that the revision the PROM names (bits 31:28 of the word at node offset `0x1_0000_0000`) equals the one Linux tests (bits 31:28 of `SH1_SHUB_ID`, a different register). No register read from a Bx2 exists. Not captured from a running machine; the generation flag the PROM returns to Linux would still confirm it (see [altix-3000.md](altix-3000.md#shub-generation)).

## The L1's view of the links and routers

**Established** from the CR-brick L1's own tables (L1 1.62.1; sysco `software/firmware/l1/arm-vortix-channels-1.62.1.md`). Its
port table names every node link as router board, node and NI pin (`T RTR N0 NI0`, `B RTR N0 NI1` and so on). All eight router
ports match the eight links of Figure 5-2 with `T` as router A and `B` as router B, and it settles what the figure does not print:

| Node | NI0 | NI1 |
|---|---|---|
| 0 | router A, port D | router B, port B |
| 1 | router A, port C | router B, port E |
| 2 | router B, port D | router A, port B |
| 3 | router B, port C | router A, port E |

The one L1 answers both routers: same rack, bay and type, slot 0, slab 4 for router A and 5 for router B. The port table names no
far end for the routers' external ports (A, F, G, H), so it is not a cable map.

## Console and reset, as the L1 does them

**Established** (L1 1.62.1; sysco `software/firmware/l1/arm-vortix-console-reset-1.62.1.md`). A started L1 sits at its own command
processor; Ctrl-D enters console mode, Ctrl-T leaves it and Enter returns. In console mode it prints the output of all four nodes
in arrival order with no node tag, and otherwise discards it. A brick reset holds the SHubs and then the two routers, and releases
the routers and then the SHubs; the L1 itself is not reset and keeps its console state.

A CR-brick L1 with no stored settings reports **rack 0, bay 0, partition 0** (established, sysco
`software/firmware/l1/sn2-l1-settings-defaults-1.62.1.md`). A module named `001c01` is one whose rack and bay were set.

## L1 identity and PROM handling (firmware reading)

- **Type letter `@`, inferred.** The controller firmware (L1 1.34.2 to 1.62.1; sysco `software/firmware/l1/arm-brick-identity-1.62.1.md`) has one brick
  family that sets up four IP57 nodes (`SHUB N0` to `N3`) and two NL4 routers and eight processors: Vortix. Its identity routine (ARM `l1`, `brickInit` `0x31c40`
  in the 1.62.1 Linux L1) stores type `@` (0x40) when a second-pass board record names `VORTIX_PWR`; a `VORTIX_L1` record at `0xff` only sets the subtype byte and sends the routine to record `0xfe`; the ColdFire name table prints `@` as `C (Vortix)`.
  No string names a CR-brick, so the tie rests on the node and router counts matching Figure 3-3. A `c` or `5` answer is excluded for this brick (`5` is the two-node IP41 module).
- **No Bx2 image.** The L1 comes only in shared containers; the ARM packages carry Vortix, the ColdFire packages do not (the one IP57 caller there uses one node).
- **PROM.** SAL 5.04 has no IP57 or system-type branch found (the SHub-revision tests are listed in [the PROM section](../../software/firmware/snprom/boot-sequence.md#node-board-identification-ip41-ip57-others); they are not keyed on type); it folds `@` to `c` and, unlike an `o` brick, takes none of the type-keyed side paths. What differs from the
  Altix 350 is data (node count, slabs, routers present, the IX and PX bricks on the XIO ports). See [the PROM identification section](../../software/firmware/snprom/boot-sequence.md#node-board-identification-ip41-ip57-others).

## Source checks

Checked against 007-4377-002 printed pages, and matching: p.49 (fourth-generation NUMAflex, NUMAlink-4, two router switches per CR-brick, up to four nodes of SHub plus two processors, 64 processors per rack, 256 at first release, "a maximum of 256 processors on a single-system image (SSI) at initial release. Larger SSI configurations may be offered in the future", and "up to 6 TB (terabytes) for a 512 processor system"); p.65 (4U); p.67 (eight processors, 48 DIMM slots, eight internal and eight external NUMAlink channels, two 1.2-GB/s Xtown2 channels, USB, console, L1 with LCD, three fans); p.72 (two NL4 router ASICs, XIO ports from nodes 1 and 3, Figure 5-4 labels, the eight rear connectors called "Dnet connectors", four per router ASIC); p.74 (4U, 6.67 in, 48 VDC about 1300 W, groups of four DIMMs per node board, same processor frequency).

Open:

- The 512-processor limit is not called a future limit by the guide. Only the 6 TB figure for 512 processors is printed, and the SSI note says larger configurations may come later.
