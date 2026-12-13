# Altix 3000 (3300 and 3700)

The Altix 3000 family is the first IA-64 NUMA generation: C-bricks of two nodes, R-brick routers, IX- and PX-brick I/O
bricks and power bays, the 3700 in 40U racks (p.79). This page records what the 2003 guide prints about the machine; the I/O
bricks are on [the Origin 3000 brick pages](../bricks/ixbrick.md) because the same enclosures serve both families. It
holds no register facts.

Sources: SGI, *SGI Altix 3000 User's Guide*, `007-4579-001` (2003), printed pages; SGI, *Linux Device Driver
Programmer's Guide, Porting to SGI Altix Systems*, `007-4520-006` (July 2005); Linux v5.3. Grades: see [the SN2
README](README.md). Cited pages of 007-4579-001: 33, 77, 79, 80, 81, 87, 99, 101, 102, 105, 107, 108, 112 to 121, 123, 135, 136, 137, 140, 141 and 142
(the R-brick chapter's overview and rear panel; the IX-brick chapter in the wiring section). Cited pages of 007-4520-006: 13,
16 to 19, 38, 52, 54 and 55. Cited pages of the IX addendum 007-4604-001: 2, 4 and 10. Cited page of the PX addendum
007-4605-001: 3. Page numbers are printed; the PDF index is 24 pages ahead for 007-4579-001 and 22 for 007-4520-006. The
addenda's printed and PDF numbers agree.
The rack chapter, the PX-brick chapter and the other brick chapters were not read.

## Short answers (3300 and 3700 node chip, internal channel, router generation, smallest cabling)

Each answer points at the section that holds the detail.

- **Node chip of the 3300 and 3700: SHub 1** (the guide's "Super-Bedrock", the driver guide's "SHub"). SGI's package text
  lists the Altix 3300 and 3700 for `shub1snprom.bin` and not for `shub2snprom.bin` (established as SGI's statement; that the
  image name means the chip generation is inferred). No held PROM image names a 3300-specific board type: the SHub 1 images
  name the compute board `IP41` only, and the SHub 2 image's accepted board values (`0x7b`, `0x200`, `0xa00`, `0xe00`) name no
  product. See [SHub generation](#shub-generation).
- **Internal channel of the C-brick: one link between the two nodes (established from the drawing).** p.81 says one
  6.4 GB/s NUMAlink 4 channel and Figure 5-2 (p.102) draws one bar between the two node chips; p.101's "two 3.2 GB/s
  channels, one per node" is the same link counted from each node's port (inferred reading). See [the C-brick bullets](#established-007-4579-001).
- **Router generation of the 3700: not printed, unknown.** The SHub 1 PROM accepts exactly two router parts, `0x3017`
  (it names it "NL3router") and `0x239` ("NL4router"), so the PROM does not reveal which one a 3700 R-brick carries
  (established for the PROM's code; [PROM section](../../software/firmware/snprom/numalink-neighbours.md#numalink-3-router-part-0x3017-what-the-prom-accepts-and-does-to-one-read-2026-11-22)).
  The guide gives the R-brick link rate as 1.6 GB/s each way (p.101, Table 8-2 p.142), the rate the Origin 3900 R-brick
  prints for its NUMAlink 3 links (`007-4653-001` Table 7-2) and half the 3.2 GB/s of the NUMAlink 4 routers (Altix 350,
  `007-4660-002` Table 6-2). That points to NUMAlink 3 for the 3700 R-brick: inferred, from a rate match only. The Bx2's
  CR-brick is NUMAlink 4 (established, [Bx2 page](altix-3700-bx2.md)). A register 0 read from a 3700 R-brick would settle
  it.
- **Two nodes in one C-brick, how their PROMs relate:** symmetric peers, no release by node 0; each runs the whole PROM,
  claims a neighbour only if its state word is still zero, and the global master is chosen by score with slab 0 first on a tie.
  See the short answer at the head of
  [the two-node section](../../software/firmware/snprom/numalink-neighbours.md#a-second-node-that-runs-its-own-prom-the-two-node-brick).
- **Smallest printed 3700 cabling:** Figure 3-4 (p.82), four C-bricks and two R-bricks, each C-brick's two nodes going to
  different R-bricks; no connector or port pairing is printed. See [routed layouts](#multi-c-brick-cabling) and
  [the NUMAlink 4 router questions](../../questions/numalink4-router-open.md).

## Established (007-4579-001)

- Two models: the **3300** and the **3700**. The 3700 has up to 512 Itanium 2 processors, at least one IX-brick per 64
  processors and at least four 8-port routers per 32 processors, in 40U racks with a power bay and PDU each (p.79).
- The **3300** has up to 12 Itanium 2 processors, one IX-brick, "no routers", one power bay and an optional L2 with no
  touch display, in a 17U rack that holds up to three C-bricks (p.77; the 17U rack is listed again on p.87).
- A coherent domain is up to 64 processors, and the whole system has one memory space of up to 2 TB (p.81).
- The **C-brick** is 3U and holds two processor nodes joined internally; each node has two processors and 16 DIMM slots
  on one custom ASIC (p.99). Processors in a C-brick must run at one frequency, and DIMMs are added in groups of eight
  (p.108). 48 VDC input, about 1125 W (p.108).
- The **R-brick** is a 2U, 8-port router brick (p.87), an 8-port crossbar. C-bricks join it by "highly specialized
  cables" (p.81).
- **R-brick ports.** Ports 1, 6, 7 and 8 take R-brick to R-brick links only; ports 2 to 5 take C-bricks or R-bricks
  (p.137, Figure 8-2). Each C-brick LINK connector (Node 0 and Node 1) joins an R-brick or another C-brick at 1.6 GB/s
  each way (p.105). The guide does not say which R-brick port a given C-brick cable uses: unknown.
- Each rack with C-bricks has an L2 controller; rack 001 carries an L2 touch display (p.79).
- The node chip is the **Super-Bedrock ASIC** (p.81; "two Super-Bedrock ASICs" on p.87). The driver guide calls the
  same role "SHub" ("two SHub chipsets", 007-4520-006 p.16).
- Memory: "commodity off-the-shelf memory DIMMs. The DIMM card is a JEDEC standard 184-pin card" (p.107). The driver
  guide's SC-brick figure labels its memory "DDR SDRAM memory" (007-4520-006 p.17, Figure 2-2). Neither guide names DDR2.
- The control cable is a "NUMAlink 3 cable": the L1 USB hub reaches four C-brick L1s over it (p.33, Table 2-1). That
  names the L1 control path, not the internal or external data channels.
- Inside the C-brick the two nodes are joined by one link (established). p.81 says "a single 6.4-GB/s NUMAlink 4
  channel"; Figure 5-2 (p.102, read from the picture) draws exactly one bar between the two node ASICs, labelled
  "6.4 GB/s"; the driver guide's Figure 2-2 (007-4520-006 p.17) draws one link between the two SHubs labelled "6.4 GB/s"
  and "Internal NUMAlink". p.101's "two internal 3.2-GB/s (each direction) NUMAlink channels (one per node)" is read as
  that same link counted from each node's port: 3.2 GB/s each way is 6.4 GB/s in total (inferred reading of p.101).
- Outside the C-brick: "two external 1.6-GB/s (each direction) NUMAlink channels (one per node)" and two Xtown2
  channels, one per node, 1.2 GB/s each direction (p.101). The guide does not name the external generation on the pages
  read. The driver guide's SC-brick has two "6.4-GB/s (each direction)" NUMAlink channels and two "2.4-GB/s" Xtown2
  channels (007-4520-006 p.17). That differs from p.101 and may be a product or revision difference; not settled.

Brick contents are in [bricks.md](bricks.md); module ids and the hardware map in [brick-identity.md](brick-identity.md).

## Chips

| Chip | Grade and source |
|---|---|
| Node chip, two per C-brick: "Super-Bedrock ASIC" (user guide) or SHub (driver guide) | role established by both guides; the one-part identity inferred. Generation: SHub 1 (see [SHub generation](#shub-generation)); the exact stepping is unknown |
| PIC on the IX- and PX-brick | established: IX-brick is a PX-brick plus the base I/O card (IOC4, Ethernet chipset, SCSI), three host bridge adapters, six PCI-X buses (007-4520-006 pp.18 to 19). The driver guide's Figure 2-3 (007-4520-006 p.19) labels the adapters "PCI-X Host Bridge Adapter"; the name PIC comes from the IX-brick and PX-brick addenda, which label them "PIC ASIC" (007-4604-001 p.4, 007-4605-001 p.3) |
| Router (8-port) | established as a part in the R-brick (p.81, p.87). The guide does not name its family, so neither the NUMAlink 3 nor the NUMAlink 4 register map is established for this brick |

## IX-brick wiring

Read 2026-11-21 from the IX-brick chapter of 007-4579-001 (printed pp.112 to 121), the IX addendum 007-4604-001 (pp.2, 4,
10) and the driver guide (007-4520-006 pp.18, 19, 38, 52, 54, 55). Figures 6-3 (p.115), 6-6 (p.120), and driver Figures
2-3 (p.19) and 5-1 (p.52) were rendered from local copies of the manuals. Figure 6-2 (p.113) was checked on an existing
2026-10-26 render in the evidence store. Figure 3-1 (p.38) and the hwgraph listing (p.54) were read from the text layer
only. The same PIC drawing appears in the PX addendum (007-4605-001 p.3). These are Altix 3000 IX-bricks; the Origin 3000
IX chapter is not used.

- **Three PICs (established).** "Three PIC (PCI interface chip) ASICs are key components of the IX-brick architecture"
  (007-4579-001 p.113; 007-4604-001 p.2). Each PIC drives two PCI-X buses.
- **The middle PIC faces the C-brick (established as drawn).** It is widget 15 and drives buses 3 and 4. Its Port A and
  Port B go to the two "Crosstown2 XIO port" boxes (007-4579-001 Figure 6-2, p.113; 007-4604-001 Figure 2, p.4). Driver
  Figure 5-1 (p.52) puts "Widget 15" in the middle of the rear panel.
- **The other two PICs hang off the middle one (established as drawn).** Middle Port D joins top PIC Port D (widget 13,
  buses 5 and 6). Middle Port C joins bottom PIC Port D (widget 12, buses 1 and 2). Both links are double-headed.
- **Port F (drawing established; meaning inferred).** Each PIC has one Port F, and the drawing gives it one line to each of
  its two buses, each bus feeding its two slots. Port F is therefore the PCI-X side that carries both of a PIC's buses
  (inferred from the drawing and driver p.55, which says each host bridge adapter has two PCI-X buses). The letter F is
  not defined in any held text; the widget-number bullet below reads it as the PIC's own bridge port.
- **XIO 10 is Node 0, Port A (established as drawn for the PX-brick; inferred for the IX-brick).** Driver Figure 5-1 (p.52)
  links the C-brick's "NODE 0 XIO (II)" to "XIO link to Port 'A'", with "XIO 10" over "XIO 'A'". Node 0 is slab 0 (driver
  p.54 and p.55 example). Figure 5-1 is drawn on the PX-brick back panel. The IX and PX addenda show the same PIC ports
  (IX Figure 2, p.4; PX Figure 2, p.3), so the IX reading carries it across. Figure 6-6 (p.120) puts the XIO 10 connector
  between bus 2 and bus 3 on the IX-brick rear.
- **XIO 11 is Node 1, Port B (established as drawn for the PX-brick; inferred for the IX-brick).** Same figure: "NODE 1 XIO
  (II)" to "XIO link to Port 'B'", with "XIO 11" over "XIO 'B'". The same caveat applies. Figure 6-6 puts the XIO 11
  connector between bus 4 and bus 5.
- **Which crosstown box is XIO 10 (inferred).** The drawing puts the upper box on Port A and the lower on Port B. The
  label match then makes the upper box XIO 10. No held text names the boxes.
- **Rear position is not wiring.** Connector placement shows where the cable enters, not which PIC it reaches. The
  drawings above are the only held source for the PIC each connector reaches.
- **Widget numbers (established as drawn).** The three PICs are host bridge adapters 12, 13 and 15, "stamped at the back"
  of the brick (007-4520-006 p.54). Figure 3-1 (p.38) and Figure 5-1 (p.52) place widget 12 on buses 1 and 2, widget 15 on
  buses 3 and 4, and widget 13 on buses 5 and 6; the hwgraph listing (p.54) gives the same pairs for 12 and 15. The IO9
  base I/O card is behind widget 12, not 15.

| PIC (widget) | Bus | Slots | Speed | Contents |
|---|---|---|---|---|
| Bottom (12) | 1 | Slot 1: IO9 base I/O card (devices 1, 3 and 4). Slot 2: serial daughtercard slot (bus 1 slot 2 with no bus resources, 007-4604-001 p.2; device 2 by the slot-is-device rule, driver p.54), no bus connection | 66 MHz PCI (the IO9 is a 66 MHz PCI card, 007-4520-006 p.38; the 3300 capture prints `PCI:66MHz:64-bit`) | IO9: IOC4 (1), SCSI (3), Ethernet (4), DVD-ROM |
| Bottom (12) | 2 | Slots 1 and 2 | 133 MHz with one card; 100 MHz with two | Cards |
| Middle (15) | 3 | Slots 1 and 2 | 133 MHz with one card; 100 MHz with two | Cards |
| Middle (15) | 4 | Slots 1 and 2 | 133 MHz with one card; 100 MHz with two | Cards |
| Top (13) | 5 | Slots 1 and 2 | 133 MHz with one card; 100 MHz with two | Cards |
| Top (13) | 6 | Slots 1 and 2 | 133 MHz with one card; 100 MHz with two | Slot 2: four-port USB card (preinstalled on Onyx 3000; optional on Origin 3000, 007-4604-001 p.2) |

The 133 MHz figures are each bus's ceiling, reached only with one card on the bus (driver Note 2, p.38). Two 133 MHz
PCI-X cards on one bus run at 100 MHz, and a bus runs at the speed of its slowest card (007-4579-001 p.121), so the table
gives a ceiling, not a measured speed.

- **Base I/O on bus 1, slot 1 (established as drawn, driver Figure 2-3 p.19).** The card is a set of three PCI functions:
  IOC4, an Ethernet chipset (Broadcom BCM5701 in 007-4579-001 Figure 6-3, p.115) and a SCSI controller (QLogic in Figure 6-3).
  Figure 2-3 labels them "Bus 1 Slot 1", "Bus 1 Slot 3" (Ethernet) and "Bus 1 Slot 4" (SCSI); the driver guide says the device
  number is the slot number (p.54).
- **Device numbers: IOC4 1, SCSI 3, Ethernet 4 (established by capture; settles the earlier conflict).** An Altix 3300 with
  one IX-brick posted its console output to comp.sys.sgi.admin on 15 July 2005 (message-id
  `1121468096.910061.279690@g49g2000cwa.googlegroups.com`, SAL 3.01 rel030813). The SAL prints the Ethernet adapter as
  `tg0 (widget 12, slot 4)` and both SCSI adapters as `pci id 3`. Linux 2.4.20 then reports the `tg3` NIC at `01:04.0`, the
  QLogic at `01:03.0` (`pci01.03.0-1` and `-2`, the two channels of one part) and the IOC4 at `01:01.0` with its DVD-ROM.
  A second post (message-id `c2b1ja$ssi$1@news.ucar.edu`, an Altix with an IO9, brick type not stated) shows the same three
  devices at 1, 3 and 4 in an EFI listing. Figure 2-3 therefore has the Ethernet and SCSI labels swapped; it is a drawing,
  and the console names the live devices. Linux numbers its bridge devices one lower (`Device(2)` for the SCSI at 3,
  `Device(0)` for the IOC4 at 1). The same card family, part `030-1771`, is on the Altix 3300 NIC (`030-1771-000`) and in
  Origin 350 captures (`-005`, `-006`); that an Origin 3000 or Onyx 3000 IX-brick uses the same numbers is inferred.
  Device 2 is bus 1 slot 2, the serial daughtercard position, which is inferred to carry no PCI function (neither capture says the daughtercard was fitted). The read is in
  sysco `software/firmware/ix-px-brick-topology.md`.
  The IOC4 carries the RS-232 ports, PS/2 keyboard
  and mouse, the real-time jacks, NVRAM and the real-time clock, and an ATA bus to the DVD-ROM (driver p.18; Figure 6-3
  p.115). Figure 6-3 labels the IOC4 block "IOC4 FPGA ASIC"; the FPGA's role is not stated.
- **Widget numbers are crossbar port numbers (inferred).** Linux names crossbar ports `0x8` to `0xf` (`XBOW_PORT_C` is
  `0xc`, `XBOW_PORT_F` `0xf`), so Port A is widget 10 and Port B widget 11, which is why the connectors are XIO 10 and
  XIO 11. The middle PIC's own PCI side is Port F, widget 15; Ports C and D reach the lower and upper PICs, widgets 12 and
  13. That fits every drawing here and gives the `Port F` label a meaning; no held text states it. The table at
  `0xffc2b2d8` in `shub1snprom.bin` (snprom 10.54 package, SAL 5.04) gives widgets 12, 13 and 15 the first buses 1, 5 and 3 for both type bytes `0x3d` (IX) and `0x23` (PX)
  (established as a binary reading).
- **Not settled.** Whether the XIO 10 cable reaches Port A by the upper box as drawn (a capture from an IX-brick with one
  C-brick cabled to XIO 11 alone would settle the hardware graph side); the FPGA's role; the SCSI channel behind the external
  connector (both drives answered on the first channel in the 3300 capture, nothing was cabled to the external one); and the
  chip part numbers inside the IO9 (see [the IX-brick page](../bricks/ixbrick.md)). The 3300 capture prints
  `Found I/O brick attached to module/001c04/slab/0/node` with two C-bricks, so that IX-brick hangs from the first C-brick's
  slab 0 (Node 0).

## Multi-C-brick cabling

Sources: 007-4579-001 printed pp.77 to 101 (text layer and rendered figures), with pp.105, 106 and 108 for the
connectors and the C-brick restrictions; 007-4520-006 printed pp.13, 17, 38, 52 and 54. The figures were rendered and
read as images. **Established** means printed in the text or drawn in a figure; **unknown** means not printed or drawn
in the pages read.

**Counts (established).**

- The 3300 has up to 12 processors, one IX-brick, "no routers" and up to three C-bricks in a 17U rack (p.77; Figure 3-5,
  p.88, "1 to 3 per system").
- The 3700 needs a minimum of one IX-brick per 64 processors and four 8-port routers per 32 processors (p.79).
- Figure 3-3 (p.80, a 32-processor 3700) is a front view. Its labels show eight C-bricks, four R-bricks and one IX-brick,
  and it draws no cables.

**Joining C-bricks.**

- Each C-brick has one LINK (NI) connector per node: "Node 0 LINK (NI)" and "Node 1 LINK (NI)" (Figure 5-4, p.106).
  The figure draws the rear panel left to right as Node 0 LINK, Node 0 XIO, Node 1 LINK, Node 1 XIO, with no cable.
  They "connect the C-brick to an R-brick or to another C-brick" by NUMAlink cable at 1.6 GB/s each direction (p.105).
- A 3300 has no routers (p.77), so two or three C-bricks in one are joined only through these connectors. (inferred
  from p.77 and p.105)
- C-bricks in one system may run at different processor speeds (p.108). Processors inside one C-brick must match.
- Two C-bricks: which node joins which, and how many cables: **unknown** (not printed; Figure 5-4 draws a single
  C-brick rear panel with no cable).
- Three C-bricks: **unknown** (not printed). Figure 3-2 (p.78) is a front view of one 3300 example with three C-bricks
  and an IX-brick. It draws no cables.
- Four or six C-bricks: **unknown** (not printed). Neither the 3300 limit nor the 3700 example gives either count.

**Attaching the IX-brick.**

- A C-brick's Node 0 and Node 1 XIO (II) connectors "connect a C-brick to an I/O-brick (IX-brick or PX-brick)" by NUMAlink
  cable at 1.2 GB/s each direction (p.105).
- The IX-brick has two I/O ports, labelled XIO 10 and XIO 11 (Figure 3-5, p.88). The PX-brick has the same two labels
  (Figure 3-6, p.89). Its other connections are PCI slots. Neither figure draws a cable.
- The driver guide's one drawing (007-4520-006 p.52, Figure 5-1) shows one C-brick, module 001c27 (p.54), with Node 0 XIO
  to "XIO link to Port 'A'" and Node 1 XIO to "XIO link to Port 'B'". It gives no count for two or three C-bricks.
- Which C-brick the XIO 10 and XIO 11 cables reach when there is more than one C-brick: **unknown** (not printed). The
  node-to-port wiring for one C-brick is in [the IX-brick wiring section](#ix-brick-wiring).

**Driver guide.**

- The SC-brick has two nodes, each with one NUMAlink and one Xtown2 link (Figure 2-2, p.17). The rates there are 6.4 GB/s
  and 2.4 GB/s; the user guide gives 1.6 GB/s and 1.2 GB/s for the same connectors (p.105). That conflict is the open
  item above.
- The driver guide says the system scales to 512 processors "in a cache-coherent domain" (p.13). The user guide gives 64
  processors per coherent domain (p.81). Not settled.
- A PX-brick's two 1200 MB/s Xtown2 ports "connect SC-bricks" (p.38). The count of SC-bricks per port is not printed.

**Not printed.** Two-, three-, four- and six-C-brick layouts; the node pairs and cable counts for each; the C-brick that
each XIO cable reaches in a multi-C-brick system; and the NUMAlink generation of the LINK cables (p.105 says only
"NUMAlink cable"; p.81 names NUMAlink 4 for the internal channel only). None of the figures first read here (3-2, 3-3, 3-5,
3-6, 5-4) draws an inter-brick cable. Two more do, in block form: Figure 3-4 (p.82) and Figure 2-1 (p.28), read below. A
cabling guide for the 3300 is the place to look.

**Routed layouts (read 2026-11-22; figures rendered from the guide's PDF at printed page + 24 and read as images).**

- **Established.** The smallest configuration the guide prints with routers is Figure 3-4 (p.82, "Functional Block Diagram of
Basic System"): four C-bricks, each with two Super-Bedrock nodes, and two R-bricks. Each node has one line to an R-brick, and
the two nodes of a C-brick go to different R-bricks: R-brick 1 takes one node of each of the four C-bricks and R-brick 2 the
other node of each, so each R-brick has four C-brick links. Each R-brick also draws four arrows labelled "To network fabric".
Figure 2-1 (p.28, the control network) agrees: two R-bricks, four C-bricks, and a NUMAlink cable (USB signals used) from
each R-brick to each of the four C-bricks.
- **Established.** The text gives the minimum as four 8-port routers per 32 processors (p.79), which is two per 16 and agrees
  with Figure 3-4. The 32-processor example (Figure 3-3, p.80) has eight C-bricks and four R-bricks and no cabling.
- **Inferred** (arithmetic from the drawings and the R-brick ports): a 32-processor system has 16 C-brick node links and four
  R-bricks of four C-brick ports each (ports 2 to 5); the four "To network fabric" arrows per R-brick match the four R-to-R
  ports (1, 6, 7 and 8).
- **Unknown without the cabling guide or a capture of a configured system.** Which C-brick connector (Node 0 LINK or Node 1
  LINK) goes to which R-brick: Figure 3-4 does not label the nodes. Which R-brick port (2 to 5) each C-brick uses: not drawn.
  How the R-bricks join each other, including the four R-bricks of the 32-processor example: the arrows end at no brick.
  Figure 3-4 is a functional block diagram, not a cabling figure, so the topology above is as drawn and the connector
  pairing is not printed anywhere in the guide.

## SHub generation

Verdict: the 3300 and 3700 C-brick use **SHub 1**, not SHub 2. The 3300 is an extension of the Altix 350 (SHub 1)
work, not of the SHub 2 stream. Checked 2026-11-21 against the snprom packages held in the chips root. Grades: that
SGI assigns these machines to the `shub1snprom.bin` image is established; that the image name means the chip generation
is inferred, since the README names images, not chips.

- **Established** (shipped package text): `README.snprom` in snprom 10.54 build 70399 says `shub1snprom.bin` supports
  the Altix 330, 350, 3300, 3700, 3700 Bx2 and both Prism models, and `shub2snprom.bin` supports the Altix 4700 and 450
  only. The 3300 and the 3700 are named for the SHub 1 image. This is the vendor's statement of which image to flash
  on an Altix 3000 series system ("flash -a shub1snprom.bin"), not a boot capture.
- **Established** (string in the SHub 2 image): `shub2snprom.bin` (10.54, SAL 1.54 for board `IP65`) carries
  "SHUB2 does not support XIO I/O." The C-brick reaches its IX- and PX-bricks over two NODE XIO (II) connectors
  (007-4579-001 pp.105 to 106: they "connect a C-brick to an I/O-brick (IX-brick or PX-brick)"), so a SHub 2 C-brick would have no I/O path. This is the second,
  independent reason; it is inferred as a rule about the hardware, because the string is a PROM refusal and not a
  register fact.
- **Established**: the three first-generation Altix 3000 PROM builds held, `snprom.bin` 3.32 (build 30085, "SAL 3.32
  rel040406 IP41", 6 April 2004), 4.20 (build 40503, "rel050614 IP41") and 4.43 (build 44607, "rel051202 IP41"), name no
  SHub 2 board and no `IP65`; 4.20 and 4.43 also carry "SHUB 1.1 present" interrupt-targeting workarounds.
  **Inferred**: that they predate the SHub 2 line, from dates alone (the Altix 3700 Bx2 guide is dated November 2004
  and the Linux SHub 2 patch series 1 December 2004, see the README). Not a clean test: the 3.32 and 4.43 embedded
  build command lines already define `HWREGS_SHUB_II`, `CONFIG_TIO` and `CONFIG_NL4R`, and the 4.43 and 10.54 SHub 1
  images carry `TIO_` strings, so SHub 2 and TIO register headers were in the source tree for the SHub 1 image
  line. The 2.4.21 ProPack 3 kernel map held has no SHub 2 symbol, and the 2.6.5 SN2 kernel
  map names `shub1_bte_error_handler` and no SHub 2 one (symbol lists, not source).
- **Inferred**: the SHub 1 images are named `snprom.bin` before 10.20 and `shub1snprom.bin` after (the README
  says the file "has been renamed"), so the first-generation Altix 3000 and every later SHub 1 machine share one image
  line. Reasoning: the README rename sentence and the identical `IP41` banner across 3.32 to 5.04.
- **Established**: the L1 firmware (`l1-1.62.1.bin`) has a brick-type name table with `C (IP35)`, `C (IP37)`,
  `C (IP41)`, `C (IP45)`, `C (Twister)`, `C (Vortix)`, `Opus`, `Gemini`, `Dorado`, `Opus TIO`, `Opus IP65` and `NL4R`
  (strings at file offsets `0x5908b` to `0x59173`). `Opus IP65` is the only name carrying the board of the SHub 2
  PROM. IP41 code in the L1 prints "SH%d NI0 always NL4 on IP41 brick" and handles several SHubs per brick.
  **Established** (L1 1.62.1 `2MB image`, read in sysco `software/firmware/l1/sn2-l1-1.62.1-packages.md`; the identity
  routine at image `0xffe7b404`, the name tables at `0xffe7ff50` and `0xffe80220`): an `IP41` product name in record `0xfe`
  gives type `5` (0x35): established for the L1 and PROM logic, inferred that a real Altix 3000 C-brick's record holds `IP41`
  (support: the PROM's built-in default string, the banner, and `5` being the only candidate in the supported-brick string).
  The 3000 C-brick is therefore `C (IP41)`. The L1 takes it from the product name of its board record `0xfe` (prefix
  `IP41`), with a stored setting only as a fallback and no strap or pin read. `C (IP45)` is the Origin 300 board and
  `C (IP37)` has no identity route in any package; only `5` is in a supported-brick string of the 1.62.1 container
  (`O5#=?` in both 2 MB packages), and the SHub 1 PROM names its compute board `IP41` (banner, klconfig board name,
  build flag). The `IP41` module in those two packages probes four processors and discovers NUMAlink 4 neighbours
  ("SH%d NI0 always NL4 on IP41 brick"). Established for the L1 and PROM sides; no captured `config` line from a real
  brick exists. The type table itself gives no SHub generation.
- **Established** (SAL 5.04 `shub1snprom.bin`, `0xffa7d510`, Ghidra and `ia64-linux-gnu-objdump`): the L1's
  `0x0003` reply for this brick is status 0, `rack << 6 | bay`, then `0x35`. The PROM does not keep `5`: it folds
  `5`, `o`, `m` and `@` to `c` (99) before packing the module word, so the word the kernel is later given carries `c` (the SAL call that returns it was not
  traced; inferred). A reply of `C` would
  lower-case to the same `c`. See [the L1 request page](../../software/firmware/snprom/l1-requests.md#3-0x0003-rack-bay-type).
- **Unknown**: no register read from a 3300 or 3700 exists. The SHub 1 identity part word at `0x1_0000_0000` would
  settle the stepping (1.1 or 1.2), and the generation flag `SN_SAL_GET_SN_INFO` returns would confirm it. The Bx2
  is SHub 1.2: its guide's CR-brick figure says so and the same README lists it for the SHub 1 image (established,
  see [the Bx2 page](altix-3700-bx2.md); the earlier reading as SHub 2 rested on dates and is withdrawn).

SHub 2 board values, checked in `shub2snprom.bin` 10.54 (function at `0xff4824e0`, read in Ghidra): the board value is
stored at `0x5003_1240` of the node window, then compared; `0x7b` and `0x200` take the stacked-DIMM adjacency check
(fatal "4GB or larger stacked DIMMs cannot be installed in adjacent slots" error, node-dependent), `0xa00` and `0xe00`
return with no check, and anything else prints "UNABLE TO VERIFY DIMM CONFIGURATION: unknown board type". All four
are established as accepted values; the images name no product for them, so the mapping to a blade is unknown. The
board value is fetched by a call earlier in the routine (`0xffff` if that call reports failure) and is the one stored.

## Cabling guide (2026-11-23)

No Altix 3000 cabling or installation guide is held. Scoped `techpubs` searches found none; 007-3800-002 is the
InfiniteStorage Cluster Manager guide and 007-3938-002 the L1 and L2 software guide. The IX and PX addenda
(007-4604-001, 007-4605-001) are held; the cabling searches did not return them. No held Usenet post shows an NL3 router register read or a router part
from a 3700. The Usenet hits on Altix routers concern the Altix 350, which has no R-brick.

From the text layer of 007-4579-001:

- **Established.** Table 8-2 (p.142) lists eight R-brick link ports at 1.6 GB/s each direction and one L1 port at
  12 Mbit/s. It names no NUMAlink generation.
- **Established** for the labels: Figure 8-4 (p.141) is the R-brick rear view with ports 1 to 8 and letters A to H. The
  row pairing (7 with 8, 6 with 1, 5 with 2, 4 with 3) is read from the text positions and is inferred until the
  figure is rendered. The figure draws no cable.
- **Established.** p.140 says ports 2 to 5 (B to E) "normally connect the R-brick to C-bricks; however, in larger
  systems they are also used to connect R-bricks to R-bricks". Ports 1, 6, 7 and 8 (A, F, G, H) are R-brick to R-brick
  only. This adds the larger-system wording to the p.137 port roles.

Still unknown from these pages: which C-brick LINK connector reaches which R-brick port, the R-brick to R-brick
pairings, and the cable layout for two to eight C-bricks. A cabling guide or a configured system would settle them.

Reviewed 2026-11-23 against 007-4579-001.

## Open

- Inferred: the Super-Bedrock ASIC and the SHub are one part, from the same role in both guides. Neither guide gives a
  chip generation; the firmware packages do ([above](#shub-generation)).
- Inferred: the driver guide's SC-brick is this brick (3U, two nodes, 16 DIMM slots per node).
- Inferred: 3.2 GB/s each way is the 6.4 GB/s total of p.81, so the two rates agree and only the channel count differs.
- The NUMAlink generation of the external cables. The guide prints their rate (p.101) and no name. Settling test: a
  page of the guide or its cabling guide that names the cable.
- Node chip clock: unknown. The pages read give none. The driver guide's "900 MHz" (007-4520-006 p.13) is the Itanium 2
  processor, not the chip.
- DDR or DDR2: the guides say DDR SDRAM (driver p.17) and a 184-pin JEDEC card (p.107). The 184-pin count is the DDR
  DIMM form factor; that reading is inferred from the pin count, not stated by either guide.
- Plan conflict, not settled here: a plan elsewhere treats the Altix 3000 external fabric as NUMAlink 3 ("same
  R-brick") and cites 007-4579-001 p.80, which this page did not read. The guide does not contradict that for the
  external fabric, because it names no generation for the external cable (p.101). It does name NUMAlink 4 for the
  internal channel (p.81). The plan's NUMAlink 3 claim needs its own source.
- The C-brick L1 type character: not settled (sysco `sn2-brick-packages.md`).

## Review

Independent review, 2026-11-14, by a reviewer who did not write these pages. Reviewed chips revision 15a5a4e (pages as of 54d699c, db2c26d, 939a0d4; manual index 60a97bd).

Checks against 007-4579-001: p.79 (3700: up to 512 processors, one IX-brick per 64, four 8-port routers per 32, 40U rack, L2 per rack with C-bricks, touch display on rack 001), p.81 (third-generation NUMAflex "NUMA 3", Super-Bedrock, 6.4-GB/s "NUMAlink 4" internal channel, 8-port router ASIC, up to 2 TB, 64 processors per coherent domain), p.99 (3U C-brick, two nodes, 16 DIMM slots each), p.108 (same frequency, DIMMs in groups of eight, 48 VDC about 1125 W): all confirmed. 007-4520-006 pp.16 to 19: SC-brick with two SHubs, sixteen DIMM slots per SHub, two 6.4-GB/s NUMAlink and two 2.4-GB/s Xtown2 channels, one L1, DB9 console; IX-brick IOC4 contents and the three-adapter figure: confirmed.

Findings:
1. The chips table says "three PIC host bridge adapters ... established". The driver guide's figure (p.19) says "PCI-X Host Bridge Adapter" and never PIC. The PIC identification is from the chips repository's IX-brick page; on this page it is `inferred` (not edited).
2. "Crosstown" is the page's gloss of "Xtown2"; the guide does not spell it. Labelled by the page as inferred in the SC-brick paragraph; acceptable.
3. The "17U or 40U racks" in the introduction was not found in the pages read (p.79 gives 40U only for the 3700); the 17U figure is unverified.

Cleared scope: the C-brick, R-brick, model-limit and SC-brick facts as cited. Not cleared: the PIC grade (finding 1) and the 17U rack figure.

Findings addressed in 9995be1; renewed review needed for the changed claims.

### Renewed review

Renewed review of the changed claims only, 2026-11-14, by a reviewer who wrote none of them. Reviewed chips commit f5ab671 (contains 1d4f24f and 9995be1). Grading rule: sgi-retools `tools/README-analysis.md` "Evidence order" at c50bfeb. Checked against the printed pages in our holdings (SGI printed manuals); PDF page = printed page plus the offset noted per document. 

**Checked.** 007-4579-001 printed p.79: the 3700 "requires a minimum of one 40U tall rack"; no 17U figure appears on the page, and the intro now says only "the 3700 in 40U racks (p.79)". The 3300's rack is not claimed. PIC row: 007-4604-001 p.4 and 007-4605-001 p.3 label "PIC ASIC"; the row now says the Altix guide's figure uses "PCI-X Host Bridge Adapter" and the name PIC comes from the addenda. Right.

**Findings.** None.

**Cleared:** the 17U removal and the PIC row. The first review's other cleared scope stands.

### Changes of 2026-11-20

Not reviewed. The 17U rack is restored: it is on p.77 and p.87, which the 2026-11-14 check did not read. Changed
claims: the 3300 bullet and its 17U figure, the node-chip naming and identity, the internal and external channel
rates and counts, the SC-brick rates against p.101, and the Router row. Renewed independent review is needed before
these are cleared.

### Review of the changes of 2026-11-20

Independent review, 2026-11-21, by a reviewer who wrote none of these pages. Reviewed chips revision fee9859. Read
007-4579-001 printed pp.77, 79, 81, 87, 99 and 101 from the held PDF (PDF index is printed page plus 24).

Confirmed: p.77 (3300: up to 12 processors, one IX-brick, "no routers", one power bay, 17U rack, optional L2 and no
touch display, up to three C-bricks in the model list); p.79 (3700 figures, L2 touch display on rack 001); p.81
(Super-Bedrock ASIC, "single 6.4-GB/s NUMAlink 4 channel", 8-port router ASIC, "highly specialized cables", 2 TB); p.87
(17U rack for the 3300, 2U 8-port R-brick, "two Super-Bedrock ASICs"); p.99 (two nodes, 16 DIMM slots each, one custom
ASIC); p.101 (two internal 3.2-GB/s channels, two external 1.6-GB/s channels, two 1.2-GB/s Xtown2 channels; the page does
not name NUMAlink 4). The one-versus-two channel conflict is real and recorded as open. The 3300 index row, the
snprom image paragraph and the references index row agree with the guide. Grades are right: the node-chip identity is
inferred, the NUMAlink 4 label is the guide's statement for the internal channel only.

Findings: none. Cleared: the 3300 bullet, node-chip naming, channel counts and rates, and the Router row.

### Changes of 2026-11-21

Not reviewed. Changed claims: the sources line, the memory and NUMAlink 3 cable bullets, the Figure 5-2 reading and the
channel, clock and DDR open items. Renewed independent review is needed before these are cleared.

### Review of the SHub generation section (2026-11-21)

Independent review, 2026-11-21, by a reviewer who wrote none of it. Reviewed chips revision c7b162e. Checked in the held
snprom 10.54, 4.43, 4.20 and 3.32 packages and `l1-1.62.1.bin`, and in Ghidra (`shub2snprom.bin`, function `0xff4824e0`).

Confirmed: `README.snprom` lists the 3300, 3700 and 3700 Bx2 (and 330, 350, Prism) for `shub1snprom.bin` and only the
4700 and 450 for `shub2snprom.bin`; `shub2snprom.bin` carries "SHUB2 does not support XIO I/O." and "SAL 1.54 ... IP65",
the SHub 1 images do not; the 3.32, 4.20 and 4.43 banners and the "SHUB 1.1 present" strings; the `l1-1.62.1.bin` brick
type names (table at `0x5908b`, `Opus IP65` the only name with the SHub 2 board); the C-brick XIO text (007-4579-001 PDF 129, printed
p.105). The board-value routine takes `0x7b`, `0x200`, `0xa00`, `0xe00` as the commit says: the value is stored to
`0x5003_1240` (a store helper, not a read), `0x7b` and `0x200` run the stacked-DIMM check, `0xa00` and `0xe00` return,
others print "unknown board type".

Corrected: the "predate the SHub 2 line" bullet was labelled established but rests on dates, and the build command lines
of 3.32 and 4.43 already carry `HWREGS_SHUB_II`, `CONFIG_TIO` and `CONFIG_NL4R`; it is now inferred with that caveat. The
verdict now states that the image-to-chip step is inferred. Fixed a "quoted above" reference with no quote, a "next
section" that is the previous one, and the claim that `0xa00` was newly found (the SHub 2 pages already list it).

Not settled: the 3000 C-brick's L1 type; the SHub 1 stepping. The Bx2 is SHub 1.2 (see the generation section above).

### IX-brick wiring (2026-11-21)

Not reviewed. Changed claims: the IX-brick wiring section, the sources line and the open items in the IX-brick page's
unknowns table that this section now answers. Renewed independent review is needed before these are cleared.

### IX-brick device numbers (2026-11-22)

Not reviewed. Changed claims: the IO9 device numbers (IOC4 1, SCSI 3, Ethernet 4, from the Altix 3300 capture), the
widget-number reading and the bus 1 table row. Renewed independent review is needed before these are cleared.

### Review (2026-11-23)

Independent review, 2026-11-23, by a reviewer who wrote none of these pages. Examined chips revision f2d9873e. Scope: the
changes dated 2026-11-21 and 2026-11-22 (IX-brick wiring, device numbers and widget reading, channel counts, the 17U rack,
routed layout, router port roles, the SHub generation grades and the Bx2 SHub 1.2 statement). Read in the held PDFs:
007-4579-001 pp.28, 33, 77, 80, 81, 82, 87, 88, 99, 101, 102, 105, 106, 113, 115, 120, 121, 137; 007-4520-006 pp.17 to 19,
37, 38, 52, 54, 55; 007-4604-001 pp.2, 4, 10; 007-4605-001 p.3; 007-4377-002 Figure 3-3; the two Usenet posts; `README.snprom`;
and the `0xffc2b2d8` table in `shub1snprom.bin` (sha256 `51ccf9ad...`).

Confirmed: the figure readings (middle PIC faces the C-brick, Ports C and D to the other PICs, Port A upper box, XIO 10 and
11 positions on the IX rear, Figures 3-4 and 2-1 routing, router ports 1, 6, 7, 8), widget 12, 13, 15 pairs, the IO9 device
numbers 1, 3, 4 in both posts, the widget table rows `0x3d` and `0x23`, the 17U rack on pp.77 and 87, the counts, and the
Bx2 "SHUB 1.2" label. Grades fit. Corrected: the p.101 Xtown2 line read "two per node" where the guide gives two in total,
one per node; the device-2 and `0xffc2b2d8` source wording. Not verified: the `030-1771` card part in Origin 350 captures. The `XBOW_PORT_C` and `XBOW_PORT_F` values are in
`arch/ia64/sn/include/xtalk/xbow.h` of Linux v5.3 (ports 8 to F). Figure 5-2 also labels each node's network and I/O
arrows "3.2 GB/s" and "2.4 GB/s full duplex", which is p.101's 1.6 and 1.2 GB/s each way. The "Not reviewed" notes above are
cleared by this review.
