# P-brick: Origin 3000 and Onyx 3000 PCI enclosure

The P-brick is an Origin 3000 and Onyx 3000 PCI enclosure with twelve PCI slots on six buses,
three XBridge chips and two Crosstown2 host ports. This page covers what the enclosure carries:
bus and slot layout, chip wiring as drawn, the guest's widget and bus numbering, host routing,
power, the L1 identity and what is unknown. It holds no register facts, so there is no generated
contract for it. The XBridge registers are in [bridge-family.md](../../devices/bridge/family.md) and
`devices/bridge/registers.xbridge.toml`. The Crosstown2 port and its speeds are in
[crosstown-ktown.md](../../devices/crosstown-ktown/README.md), and the host interface card's presence is recorded there
too.

The P-brick is not the Origin 300 PCI expansion module. The module has a Bedrock interface card and a
NUMAlink connector. The two share a PCI motherboard layout and a six-widget guest view, and nothing
here carries over to the module without saying so. See
[origin300-pci-expansion-module.md](origin300-pci-expansion-module.md). The IX-brick enclosure
([ixbrick.md](ixbrick.md)) is a different PIC-based brick with a similar slot count.

Grades: **established** (stated in a cited published source, or drawn in one), **inferred**
(reasoned from established facts, or from a driver or a sibling platform), **unknown** (not settled,
with the evidence that would settle it).

## Sources

- SGI, *Origin 3000 System Architecture*, `108-0240-002`, printed pp. 2-30 and 2-31, section 2.3.1.2
  and Figure 2-24. Cited as `108-0240-002 p. N`.
- SGI, *Origin 3000 Series Technical Configuration Owner's Guide*, `007-4311-002`, printed pp. 31 to 33,
  41, 42, 49 and 62. Cited as `007-4311-002 p. N`.
- SGI, *Origin 3000 Series Owner's Guide*, `007-4240-002`, printed pp. 121, 123, 125, 137, 140 to 142
  and 216. Cited as `007-4240-002 p. N`.
- SGI, *Onyx 3000 Series Owner's Guide*, `007-4264-002`, printed p. 145. Cited as `007-4264-002 p. N`.
- SGI, *L1 and L2 Controller Software User's Guide*, `007-3938-001`, printed pp. 42 and 67 to 69, and
  `007-3938-006`, printed pp. 60 and 82 to 84.
- Product literature: *Origin 3000 Series Family Reference Guide*, printed p. 9; the Origin 3000
  datasheet `2000-2774`, p. 4; and the product guide `2775`, p. 8.
- Linux, `arch/ia64/sn/io/sn1/pcibr.c` at tag `v2.5.40` (commit `7570df54ef8c`), lines 262 to 272, the
  widget-to-bus table. Checked against that commit for this page.
- OpenBSD, `sys/arch/sgi/xbow/xbow.c` (probe orders, lines 251 to 253), `sys/arch/sgi/xbow/xbridge.c`
  (lines 51 to 58 and 146 for the translation-entry comment, and the interrupt mapping block near
  lines 1242 to 1290), and `sys/arch/sgi/include/mnode.h` (lines 220 and 223). Line numbers checked
  against revision `7011342f6a72`, the revision in this checkout. The source record names
  `2df91d80c104`, and the lines match at this revision.
- SGI, *Online Diagnostics*, `108-0286-007` printed pp. 2-20, and `108-0286-005`, the same sample
  on printed p. 2-20. One `bridgeloc` listing.
- Usenet posts, cited by message id. Message `alg531$9tb$1@knossos.btinternet.com` (2002-09-08,
  "Re: P-brick slot #s to /hw addresses?") answers a question quoting device paths from a loaded
  P-brick, message `LgMe9.3719$HO4.336343@newsfeed.slurp.net`. A 2002 reply
  (`mjevg5fu06s.fsf@toby.pdc.kth.se`) and a 2003 SGI engineer's posts
  (`3E3875FB.6000800@brussels.sgi.com`, `3E390BBB.4010606@brussels.sgi.com`,
  `3E392983.7060905@brussels.sgi.com`) are one person's remarks. They support but do not establish.
- SGI, *Origin 3000 Series Technical Configuration* (internal edition), `108-0266-001`, section 3.11,
  printed pp. 36 and 37, Figures 3-15 and 3-16; printed p. 59 (section 4.4); printed p. 117
  (section 8.5). Cited as `108-0266-001 p. N`. An alternate revision of the content that
  `007-4311-002` carries.
- SGI, *System Cabling, SGI 3000 Series*, `108-xxxx-PR2` (marked preliminary and proprietary; the
  revision is not printed), printed pp. 1-11 and 1-12, section 1.4.4, Figure 1-7 and Table 1-6, with
  the I-brick table on p. 1-11 for contrast. Cited as `108-xxxx-PR2 p. N`. One preliminary document.
- `007-4311-002` is also cited at printed pp. 11, 52, 62 and 74, Figures 3-14 and 3-15 and Tables 3-3,
  4-4 and 4-8. `007-4240-002` is also cited at printed pp. 137 to 142, 214 and 227, and Figure 4-2
  and Table 4-2 on pp. 123 and 125. `007-4264-002` is also cited at printed pp. 9 and 62.
- SGI, *Online Diagnostics*: `108-0286-005` printed pp. 1-8, 1-9 and 2-20, and `108-0286-007`
  printed pp. 1-9, 1-10 and 2-19 to 2-21. The sample `bridgeloc` output on p. 2-20 is identical in the
  two revisions.
- Linux history, branch `origin/linux-2.4` of the `linux-mips` root (`8ef7d46c94d5`),
  `arch/ia64/sn/io/sn2/ml_iograph.c`, the `io_brick_tab` entry that begins at line 978 (that branch has
  no `sn1/ml_iograph.c`); Linux `v2.5.40` `pcibr.c` also at line 3438.
- OpenBSD `xbow.c` lines 357 to 460 (the per-board-class probe logic) and `xbridge.c` lines 28 to 160,
  1296 to 1400 and 2150 to 2200, beyond the lines already cited above. Revision `2df91d80c104`.
- The Usenet posts also include `akfho0$k4tde$1@fido.engr.sgi.com` (2002, an SGI engineer, one
  person's remark). The question message `LgMe9.3719$HO4.336343@newsfeed.slurp.net` has a module name
  that looks edited, so its path text is not used as module evidence.
- Retrieval state: no inventory of a running Origin 3000 P-brick is retained. Every guest-visible
  statement on this page is inferred from a published figure, public driver tables, one 2002 Usenet
  answer and the Origin 300 module capture, and each grade says which.

The manuals and the Usenet posts are not held in this repository. A verification pass re-read these against the published manuals: the P-brick slot, bus and chip assignment (`108-0240-002` pp. 2-30 and 2-31), the PCI bandwidth table (`007-4311-002` p. 49), the 3.3-volt or universal wording (`007-4240-002` p. 137) and the L1 brick-type letter (`007-3938-001`). They matched. The Usenet posts, the datasheet and product-guide lines, the remaining page numbers and the figure-drawn wiring were not re-checked. The Linux and
OpenBSD line numbers above were checked against the public trees.

## Physical layout

Established (`108-0240-002 p. 2-30` to `p. 2-31`; `007-4311-002 p. 31` to `p. 33`;
`007-4240-002 p. 140` to `p. 142`):

- Twelve hot-pluggable PCI slots on six buses, two slots per bus. The slots are labelled bus 1 to 6
  and slot 1 and 2.
- Each slot takes a 33 or 66 MHz card with 32-bit or 64-bit addressing. If one card on a bus runs at
  33 MHz, both slots of that bus run at 33 MHz.
- A serial ID EEPROM on the PCI board holds component information. Power and the L1 controller are on
  a separate power board.

Established (`007-4311-002 p. 49`): peak PCI bandwidth per bus at 66 MHz is 256 MB/s in 32-bit mode
and 512 MB/s in 64-bit mode.

Established (`108-0266-001 pp. 36 and 37`, single source for the mass and power figures): the brick is
4 U high, weighs 70 lb fully loaded, takes +48 V dc at about 225 W, mounts rigidly in a 19-inch rack
and has hot-swappable fans. Printed p. 37 calls the host interface cards "HICs" and says the port is
configurable as 800 MB/s or 1.2 GB/s. Printed p. 36 says the standard configuration is 1.2 GB/s.

Established (Family Reference Guide p. 9; `108-0266-001` Figure 3-15): every P-brick has three XBridge
chips, each supporting two separate PCI buses. One SGI engineer's 2003 Usenet post (`3E3875FB`) says
"two Xbridges on the same PCB". The manuals and the product guide outrank that offhand remark, and the
count stays at three.

Established (`007-4311-002 p. 52`, Table 4-8): per-brick maxima for one card type run from six to twelve
depending on the card. Factory population spreads cards across all six buses for bandwidth
(`007-4240-002 p. 142`), and the configuration guide advises one controller on every bus before a second
on any (`007-4311-002 p. 74`). A D-brick connects to a card's connector in a P-brick (`007-4264-002 p. 62`).
Six buses at 512 MB/s is 3,072 MB/s, which rounds to the 3.1 GB/s total peak the product text quotes
(arithmetic, inferred as the origin of the quoted figure).

Slot signalling voltage. The sources do not say the same thing:

- `108-0240-002` (pp. 2-29 to 2-32) says only 3.3 V slot power and does not use the word "universal".
- `007-4240-002` says "3.3-volt or universal" (p. 137, "12 3.3-volt or universal hot-pluggable PCI
  cards") and "twelve 3.3/Universal volt PCI cards" (p. 227). The Family Reference Guide (p. 9) says
  "Supports 3.3V or Universal PCI cards". The datasheet `2000-2774` and product guide `2775` say
  "64-bit/66 MHz PCI, 3.3 V, and Universal".
- `108-0266-001` says the brick "supports twelve 3.3-volt PCI cards" (p. 37) and that its slots take
  "all of the various types of 3.3-volt PCI cards" (p. 117).
- A 2002 Usenet post by an SGI engineer calls the native Origin 300 and Origin 3000 slots 3.3 V only.
  One person's remark.

These do not conflict if a universal card signals at 3.3 V in a 3.3 V slot, but no source says that.

Inferred: the slots signal at 3.3 V and accept 3.3 V and universal cards, not 5 V-only cards. No
source says how a universal card signals in these slots. The Origin 300 expansion module's later
guide, `007-4499-002` (see [the expansion module page](origin300-pci-expansion-module.md)), adds 5.0 V support. That is the module, and nothing here says the P-brick gained it.

Unknown: whether the slots wire 64-bit data to every position. The guides speak of addressing. The
product text says "64-bit/66 MHz PCI" for the brick, which is a hint and not a pin map. The route to
an answer is a board wiring document or a transaction capture from a 64-bit card on each bus.

## Chips and wiring as drawn

Three XBridge chips, U0, U1 and U2. Established:

- U0 serves buses 3 and 4 and is also the Crosstown2 interface for U1 and U2.
- U1 serves buses 1 and 2.
- U2 serves buses 5 and 6.
- The two Crosstown2 ports are A (labelled 10) and B (labelled 11), at 1.2 GB/s each way
  (`007-4311-002 p. 31`; the bandwidth table on p. 49 says each port is software selectable at 800 or 1200 MB/s, as [crosstown-ktown.md](../../devices/crosstown-ktown/README.md) records). Each ends
  at a host interface card between the chip and the cable. The rear connectors are labelled XIO 10
  and XIO 11. Either can go to a C-brick, and the second can optionally go to another C-brick.

The figure draws these links. Lettered ports are hexadecimal. Established as drawn (`108-0240-002`
Figure 2-24):

| Endpoint | Connects to |
|---|---|
| Host interface card 1 | U0 port A (`0xa`) |
| Host interface card 2 | U0 port B (`0xb`) |
| U0 port D (`0xd`) | U2 port D (`0xd`) |
| U0 port C (`0xc`) | U2 port 8 (`0x8`) |
| U0 port 9 (`0x9`) | U1 port 8 (`0x8`) |
| U0 port 8 (`0x8`) | U1 port D (`0xd`) |
| U0 heads E and F | PCI buses 4 and 3 |
| U1 heads E and F | PCI buses 2 and 1 |
| U2 heads E and F | PCI buses 6 and 5 |

Inferred: U0's crossbar is widget `0x0`, ports `0xa` and `0xb` face the hosts, and widgets 1 to 7 have
nothing behind them. The crossbar at widget 0 follows the I-brick and V-brick, which carry an Xbridge
at widget 0 ([xbow-family.md](../../devices/xbow/family.md)). The figure shows no links on widgets 1 to 7.

Cross-check against the cabling guide (`108-xxxx-PR2 p. 1-12`, Table 1-6, a preliminary document). Its
connector table names the XBridge ports on each side of every bus:

| Bus | Cabling guide, internal connection | Against the figure |
|---|---|---|
| 1 | U1 F, out U1 port 8, to U0 port 9 | agrees |
| 2 | written as "U1 E, out port 8 (U1), to port 9" | repeats the bus 1 row; disagrees with the figure |
| 3 | U0 F | agrees |
| 4 | U0 E | agrees |
| 5 | U2 F, out U2 port 8, to U0 port C | agrees |
| 6 | U2 E, out U2 port D, to U0 port D | agrees |

Established: rows 1, 3, 4, 5 and 6 agree with the figure. The bus 2 row cannot be right as printed: it
would send both U1 heads out of U1 port 8 into U0 port 9, which is also bus 1's link, and the figure
draws U0 port 8 to U1 port D. The guide is marked preliminary, carries unfinished notes elsewhere
("needs verification???" beside its LED table) and prints no revision. The figure in `108-0240-002`
outranks it, so the bus 2 row is read as a transcription error in a preliminary document, not a second
topology.

Established (`108-xxxx-PR2 p. 1-12`): the guide labels the two rear connectors XIO 10 for U0 port A and
XIO 11 for U0 port B (it writes "(U0)" only on the XIO 11 row) and gives their type as NUMAlink. Its
I-brick table (p. 1-11) uses the same XIO 10 and XIO 11 labels for that brick's XBridge ports A and B,
with the connector type "100 Pin DNET". The difference in connector type is unexplained.

Established as transcribed: the wiring matches Figure 3-6 of the Origin 300 expansion guide as
[origin300-pci-expansion-module.md](origin300-pci-expansion-module.md#physical-topology) records it,
apart from the host side. There one BIC connection reaches U0 port A and U0 port B is undrawn. Here both
ports carry a host interface card.

The figure does not say which head of U1 or U2 rides which of its two links. The widget table below
implies: U1 port 8 carries head F and U1 port D carries head E. U2 port 8 carries head F and U2 port D
carries head E. That pairing is inferred, and it stands or falls with the widget table.

Three XBridge chips is the count the manuals give (`007-4240-002 p. 140`, Figure 2-24). OpenBSD's
`xbridge.c` mentions six XBridge chips on one Crossbow for a P-brick. That conflict is recorded in
[interconnect-naming.md](../../references/interconnect-naming.md) and is still open.

Unknown: what a host interface card contains, and whether it only adapts the NUMAlink 3 cable
(`007-4240-002 p. 214` gives the cable and its 1.2 GB/s rate) to the chip's link or does something a
guest can see. The guides do not say. One SGI engineer's 2003 Usenet posts (his own view) say that Xtown2
ports are not all electrically alike (`3E390BBB.4010606@brussels.sgi.com`, verbatim "Not all Xtown2 ports
are electrically the same"), that not all carry signalling suited to a long NUMAlink cable
(`3E3875FB.6000800@brussels.sgi.com`, with `3E392983.7060905@brussels.sgi.com` adding the notation in
which a double dash marks a cable), and that the links between the XBridges in a P-brick are not the same
as a Bedrock-to-XBridge link (`3E3875FB`). That fits a card that adapts the cable to the chip's link and
is consistent with the figure's separate host and downstream ports, but it says nothing about what the
card contains. A card drawing or a matching capture of the link would settle it.

Unknown: the silicon revision of each XBridge, whether all three match, each chip's mode strap, and
reset values and reset propagation between chips. A P-brick part-number inventory or a register read
of the three chips would settle these.

### Link modes and chip modes

Established product statement: the host ports run in two software-selectable modes, 800 or 1200 MB/s
(`007-4311-002 p. 49`, Table 4-4). No register or sequence is named. `108-0266-001 p. 36` agrees on the
two rates and adds that the standard configuration is 1.2 GB/s. That is a product configuration, not a
reset value, and does not say which mode a port powers up in. The selector register is unknown
(see the unknowns table).

Inferred, not read from a chip specification: the guest sees one crossbar and six bridge widgets, so U0
runs with its crossbar exposed and the two downstream chips present each of their two PCI heads as a
separate leaf on its own link. The Origin 300 expansion page draws the same conclusion for its identical
wiring and calls the downstream mode Super Bridge mode (see
[origin300-pci-expansion-module.md](origin300-pci-expansion-module.md)); the chip-mode vocabulary and
register consequences are in [bridge-family.md](../../devices/bridge/family.md). This page takes only
the observable consequence, six independent bridge widgets with no nested crossbar window. The chip-level
mode names, straps and renumbering behaviour for this board are unknown.

Supporting observations, all weak for this point:

- The hardware graph in the Usenet answer shows PCI trees directly under six widget numbers with no
  nested crossbar level.
- OpenBSD's probe order for this brick, `9 8 f e c d a b` (`xbow.c` lines 251 to 253), also includes
  `a` and `b`, which this page places facing the hosts. Lines 426 to 428 reuse it for the PX-brick board
  class, so it is a probe order, not a P-brick or chip-mode statement. Its first six entries put the
  widgets in bus order 1 to 6, which agrees with the Linux table and the Usenet answer and supports the
  widget-to-bus inference. It is the weakest of the three.
- Informal: the same SGI engineer wrote "Xbridge, too (depending on the mode)" (`3E3875FB`, said of the
  Xbow2 crossbar chip and not of the Origin 300's chip), and that the two XBridge-to-XBridge connections in
  a P-brick sit on one board and are not electrically the same as a Bedrock-to-XBridge link. That
  supports "one chip family run in different modes, with downstream links that differ from host links".
  It names no mode or register and carries one detail the manuals contradict (two XBridges instead of
  three). It changes no grade.

None of these is a measurement of chip mode, and a second explanation (downstream crossbars present but
hidden by how the graph is built) is not excluded. A register capture of widget `0x8`'s identity and
status, taken on a real P-brick, would settle it.

Unknown: whether the guest can renumber U1 and U2 heads. Revision-specific behaviour recorded for the Origin 300
module does not transfer to this board.

## Widget numbering and bus map

The guest does not see U1 and U2 as chips. It sees U0's crossbar and six bridge widgets. Each widget
number is the U0 port that its chip hangs off.

Widget to bus map, inferred:

| Widget | PCI bus | Head | Path |
|---|---|---|---|
| `0x8` | 2 | U1 E | U0 port 8 to U1 port D, head E |
| `0x9` | 1 | U1 F | U0 port 9 to U1 port 8, head F |
| `0xc` | 5 | U2 F | U0 port C to U2 port 8, head F |
| `0xd` | 6 | U2 E | U0 port D to U2 port D, head E |
| `0xe` | 4 | U0 E | U0 head E, internal |
| `0xf` | 3 | U0 F | U0 head F, internal |

Widget `0` is U0's crossbar, ports `0xa` and `0xb` face the hosts and widgets 1 to 7 have nothing behind them.

Basis for the widget-to-bus step (inferred; several sources, some related):

- Linux `v2.5.40` `pcibr.c` lines 262 to 272 maps widgets 8, 9, c, d, e, f to buses 2, 1, 5, 6, 4, 3.
  Its comment reads "kbrick widgetnum-to-bus layout", a brick label the guides do not use.
- A second public table, in the Linux `origin/linux-2.4` branch (`ml_iograph.c` from line 978), is headed
  "Pbrick widget number to PCI bus number map" and gives the same values. Both Linux tables come from the
  same SGI ia64 SN code base, so they are not independent of each other. The 2.4 table names this
  enclosure, so the label caveat on the `v2.5.40` table no longer limits the Linux evidence.
- The Usenet answer lists buses 1 to 6 as widgets 9, 8, f, e, c, d. The question it answers shows
  hardware-graph paths on exactly widgets 8, 9, 12, 13, 14 and 15, in that order and not in bus order.
- The Origin 300 expansion capture reports the same six widgets.
- The `bridgeloc` sample in the online diagnostics guide (`108-0286-005` and `-007`, printed p. 2-20)
  lists P-brick bridge vertices at widgets 8, 9, 12, 13, 14 and 15 under two module identifiers. It gives
  no bus numbers.
- The IRIX 6.5.30 IP35 kernel carries the same table (see
  [IRIX 6.5.30 and PROM 6.210 handling](#irix-6530-and-prom-6210-handling)), which makes the table a
  software expectation of the guest itself, not only of the Linux ia64 tree. Still not a hardware
  measurement.

Separately, the cabling guide ties each bus to a U0 port: bus 1 to port 9, bus 5 to C, bus 6 to D, bus 3
to F and bus 4 to E (bus 2 by elimination, since the figure leaves U0 port 8). Those U0 port numbers equal
the widget numbers in all five rows. So the bus-to-port step is documented, and the remaining inference is
that the guest's widget number is the U0 port number, which only the driver tables, the Usenet paths and
the diagnostics sample support.

The Linux and Usenet listings are not independent of each other. The bus numbers themselves are not
from a board.

Head-to-link pairing. The figure does not say which of a chip's two PCI heads rides which of its two
links. The widget table assumes the link on port 8 serves head F and the link on port D serves head E,
for both U1 and U2. Grade: established from one preliminary source for three of the four heads, inferred
for the fourth. The cabling guide (`108-xxxx-PR2` Table 1-6) states U1 F out of U1 port 8 (bus 1), U2 F
out of U2 port 8 (bus 5) and U2 E out of U2 port D (bus 6). It is independent of the Linux and Usenet
tables and agrees with the widget table, but it is a single preliminary source with a garbled bus 2 row,
so the caveat is the source, not the grade. The fourth, U1 E on the link at U1 port D (bus 2), is
inferred: the guide's bus 2 row is garbled, and the inference rests on U1 F using port 8 and on U2 showing
one head per link. The pairing carries the widget-to-bus inference and nothing else.

Also inferred: widgets `0x8`, `0x9`, `0xc` and `0xd` each expose one PCI bus and no nested crossbar
window. The Usenet hardware graph puts PCI trees directly under six widget numbers, with no crossbar
level between them. That is one answer's graph, not a register read.

The hardware graph names a bus as `xtalk/<widget>/pci/<slot>`. The Usenet paths show `pci/1` under each
widget for a card in the first slot of a bus. Whether slot 2 appears as `pci/2` is not shown. The Usenet
question's `/dev/xxx0` to `/dev/xxx5` run through widgets 8, 9, 12, 13, 14, 15 in that order, not bus
order. A 2002 reply (`mjevg5fu06s.fsf@toby.pdc.kth.se`, one person's answer) says the guest's `ioconfig`
assigns those unit numbers and that they need not follow slot order. That reading fits the listing and
means device unit numbers are not slot evidence.

Unknown: the bus number that a physical slot answers to, and the PCI device number of each slot, on
each bus.  A bus scan with a card moved
across slots would settle it.

Board and brick identity. The guest classes this enclosure and the Origin 300 module separately.
OpenBSD's header names distinct board classes for the P-brick and for a PCI expansion brick (`mnode.h`
lines 220 to 224), and the Origin 300 capture reports the second kind. Applied to the P-brick this is
inferred, since no P-brick inventory is retained. The `bridgeloc` sample lists I-brick and P-brick
bridges separately. The board part number, its revision and the string the stock PROM prints are unknown.

## Guest placement and host routing

Established: a C-brick reaches the P-brick through its XIO (II) connector and a NUMAlink 3 cable
(`007-4240-002 p. 214`), and Bedrock's I/O interface is the host side (`007-4311-002 p. 11`). A C-brick
has one XIO (II) connector (`007-4240-002 p. 125`, Table 4-2, and Figure 4-2 on p. 123), so the two
P-brick ports go to two different C-bricks. The owner's guide describes the second connector as going to
another C-brick (`007-4240-002 pp. 142 and 216`). No source cables both ports to one C-brick. The Family
Reference Guide (p. 9) says the two rear connectors allow the unit "to be dual-hosted to two separate
C-bricks". `108-0266-001 p. 36` says each port "can connect to an Xtown2 port on a C-brick". The
partition guide requires both C-bricks of a dual-attached I/O brick to be in one partition
(`007-4311-002 p. 62`).

Inferred: the P-brick's widgets appear in the guest under the C-brick it is cabled to, as the I-brick's do.

The `bridgeloc` sample (`108-0286-005` and `-007`, printed p. 2-20; dated 10 July 2000, from a host that
reports `IP35`) lists P-brick vertices under `/hw/module/007c13/Pbrick/xtalk/N/pci` and
`/hw/module/007c16/Pbrick/xtalk/N/pci`, with no brick count, beside an I-brick under
`/hw/module/007c10/Ibrick`. P-brick vertices therefore sit under two module identifiers whose type letter
is `c`, each with its own rack and bay number. That agrees with the Usenet and Linux forms and is a vendor
sample, so the doubt about an edited module name does not apply to it. Module `007c13` has widgets 8, 13
and 14 and `007c16` has widgets 9, 12 and 15, which puts one PCI head of each chip on each side (U1 8/9,
U2 12/13, U0 14/15). Two readings fit: two trimmed P-bricks, or one P-brick dual-hosted to two C-bricks
with its buses split between them. The sample does not choose. It shows only that the guest's graph can
place a P-brick under a C-brick-style module; it does not show every cabling or tie the module identifier
to a particular C-brick's L1 identity. The general rule stays inferred. The Usenet question quotes links
of the form `/hw/module/Cbrick1/Pbrick/xtalk/8/pci/1/xxx` and Linux `v2.5.40` `pcibr.c` line 3438 builds
`/hw/module/001c02/Pbrick`.

Inferred: a processor access to a PCI card goes from the C-brick's Bedrock I/O interface, through the
host interface card to U0 port A or B, through U0's crossbar to the destination widget and, for widgets
8, 9, c and d, over a link to the downstream chip. DMA and interrupts take the reverse path to the
host widget that the guest programs into each bridge. The chip behaviour at each hop is in the
[bridge-family.md](../../devices/bridge/family.md) XBridge section.

Unknown: which host port carries a widget when both ports are cabled, whether the choice is per widget
or per transaction, and how a guest sees or selects it. A dual-ported P-brick capture or a published
routing rule would settle it.

Unknown: the destination widget a guest programs into each downstream chip's interrupt and DMA
registers, and whether U1 and U2 take it from the same source as U0. Direct and page-mapped DMA windows,
byte placement and error reporting for these chips are covered by the XBridge contract. Behaviour recorded for the Origin 300
module's revision does not transfer to an unidentified chip revision on this board.

## Interrupts

Software expectation, inferred: OpenBSD's default pin rule maps pins A and C of device `n` to interrupt
bit `n`, and pins B and D to bit `n` XOR 4 (`xbridge.c`, the interrupt mapping block near lines 1242 to
1290). The IOC3 special case does not apply to a P-brick. This is a driver convention and says nothing
about the board's wiring.

Software expectation: each bridge widget maps its PCI interrupt pins to eight bridge interrupt bits and
delivers a masked, enabled bit as a write to a destination the driver programs (`xbridge.c` lines 1186 to
1290). These are driver rules, not board
wiring. The same unknown (slot-to-bit wiring and whether pins share a bit) applies.

Unknown: which slot pin feeds which bit on this board, whether the default rule holds, and whether two
slots' pins share a bit. Interrupt routing from a slot to a pin is a board property, not a chip
property. A board drawing, or an interrupt trace with one card in each slot, would settle it.

## Translation resources

Inferred from one driver comment: OpenBSD's `xbridge.c` (lines 51 to 58) says a Crossbow has seven
I/O translation table entries, of which the seventh works around a hardware bug, leaving six usable
across all its widgets. Line 146 says allocation can fail, for example "on a P-Brick with 6 XBridge
chips on the same Crossbow". The chip-level translation entry count is a separate thing, covered in
[bridge-family.md](../../devices/bridge/family.md).

Unknown: whether the six entries are shared across all six P-brick widgets, and what a guest sees
when they run out. Chip documentation for the crossbar, or a guest test with six populated widgets,
would settle it.

The OpenBSD comment calls the six widgets six chips where the guides count three ASICs, which is the same
open chip-count conflict. If the entries are shared, windows opened on one widget reduce what the others
can get.

## Power and management

Established (`108-0240-002 p. 2-30`; `007-4264-002 p. 145`):

- The L1 powers the PCI slots from the lowest-numbered slot, up to the power budget.
- The supply averages 17.5 W per slot. A card may draw up to 25 W.
- Two presence pins per slot let the L1 total the consumption.
- The L1 prints a console message when the budget is short.

Established (`007-4240-002 p. 121`): the C-brick's L1 talks to an I/O brick's L1 through the C-brick's
XIO (II) connector. An L2 is optional in an Origin 3200 and standard in larger systems
(`007-4311-002 p. 42`). The L1 logic is on the power board and its display is on the front
(`007-4240-002 p. 140`).

Established (`007-4311-002 p. 41`): the L1 controller is designed into every brick except the D-brick.

Established: the L1 manual's identity form is rack, type letter and bay, such as `003c01`
(`007-3938-001 p. 42`; `007-3938-006 p. 60`). The Origin 300 module's `001p04` is that module's ID. Any
further L1 identity difference between the two `p` enclosures is unknown; board class is the only public
distinguishing identity (`mnode.h` lines 220 to 223).

Established as documented (`007-3938-001 pp. 67 to 69`; `007-3938-006 pp. 82 to 84`): both revisions
document the `pci` command for an I/O brick and a PCI expansion module. Its P-brick output is inferred
from that.

Unknown: no Origin 3000 P-brick L1 capture is retained. The L1 firmware revision, its board-area record
and serial ID EEPROM layout, request and reply encodings, management address, the C-to-P management path
and what the guest reads all remain unknown. No identity or reply may be invented to make discovery
succeed.

Established (`007-3938-001 p. 42`; `007-3938-006 p. 60`): the L1 manual lists `p` as the P-brick's type
letter. The identity prints as rack, type letter and bay.

Established (public capture, posted 2006-09-25): the Origin 300 PCI expansion module reports the same
type letter `p`, with its widgets under the same `Pbrick` hardware-graph label. Inferred: the type
letter and graph label do not tell the two enclosures apart. Board class does. OpenBSD's `mnode.h`
names the P-brick board class as brick type 2 (line 220), and the PE-brick class as brick type 5
(line 223). The Origin 300 module reports a PE-brick board. Applying the header to the P-brick is
inferred, since no P-brick inventory is held here.

Established as documented (`007-3938-001 pp. 67 to 69`; `007-3938-006 pp. 82 to 84`): the L1 `pci`
command reports status for each bus and slot of an I/O brick and an expansion module, powers slots,
buses or all slots up and down, and resets them. The sample output in both guides is an I-brick's.
Inferred: the P-brick output has the same form.

Unknown: the P-brick L1 firmware revision, its board-area record, the serial ID EEPROM layout, request
and reply encodings, the management address and the C-to-P management path. No P-brick L1 capture is
held here. A P-brick identity needs its own cited source before it reports anything.

## Differences from the Origin 300 PCI expansion module

| Item | Origin 3000 P-brick | Origin 300 expansion module |
|---|---|---|
| Host attachment | two Crosstown2 ports through host interface cards to U0 A and B | one NUMAlink connector to a Bedrock interface card, whose I/O interface reaches U0 A |
| Host node identity | a C-brick's Bedrock; the P-brick has no node | the card is its own node with no processors or memory |
| Guest module | under the attached C-brick's module (inferred; vendor `bridgeloc` sample, Usenet device links and Linux `pcibr.c` line 3438) | its own module with a node vertex |
| Board class | distinct from the module's (inferred from public header) | `PEBRICK` boards behind a `BIC` board (capture) |
| Evidence | published figure, cabling guide table, driver tables, one Usenet answer, a vendor diagnostics sample | published figure, owner capture |

## Unknowns and what would settle them

| Unknown | Grade | What would settle it |
|---|---|---|
| Widget to bus map on this board | inferred | A P-brick hardware graph or PROM listing with bus and slot labels |
| Head to link pairing on U1 and U2 | established from one preliminary source for 3 of 4 heads (bus 2 row garbled); U1 E inferred | A P-brick scan of widget identities with physical slot tests, a board drawing, or a corrected final cabling guide |
| Chip revisions, mode straps and reset values | unknown | Revision-matched board documentation, or register reads of each widget's identity |
| What the host interface card contains | unknown | A card drawing or a link capture |
| Routing when both ports are cabled | unknown | A dual-ported P-brick capture or a published rule |
| PCI device number and bus number of each slot | unknown | A bus scan with a card moved across slots |
| Slot-to-pin interrupt wiring | unknown | A board drawing, or an interrupt trace with one card per slot |
| Translation entries shared across six widgets | inferred | Crossbar documentation, or a guest test with six populated widgets |
| 64-bit data wiring per slot | unknown | A board wiring document or a transaction capture from each bus |
| P-brick board identity and EEPROM | unknown | A hardware inventory of a P-brick |
| P-brick L1 identity and replies | unknown | An L1 console transcript or a controller specification |
| Link mode selector | unknown | A register description or a guest trace (the 800 and 1200 MB/s modes are in [crosstown-ktown.md](../../devices/crosstown-ktown/README.md)) |
| Chip mode and mode straps | unknown | Revision-matched documentation of the P-brick board, or register captures of each widget's identity |
| XBridge silicon revisions | unknown | A part-number inventory or a register read of the three chips |
| Host interface card function | unknown | A card drawing or link capture (an SGI engineer's 2003 Usenet remark fits an adapter but names no function) |
| Slot reset and power-good wiring to the L1 beyond the L1 commands | unknown | A board drawing or an L1 transcript |
| What the stock firmware reports for each card in a P-brick | unknown | A PROM hardware inventory of a populated P-brick (none retained) |

No P-brick is held here, and no physical test is proposed for this enclosure.

## IRIX 6.5.30 and PROM 6.210 handling

Software expectation throughout: read from the compiled IRIX 6.5.30 IP35 kernel objects and the stock
PROM 6.210 payload by disassembly, symbol and relocation tables. It says what the software expects, not
what the hardware does. Not independently reviewed. Only the strings `duplicate rack/bay exist for %M`,
`Unknown bricktype` and `Pbrick`/`PEbrick` were re-checked in the 6.5.30 IP35 kernel; the other items
below come from an earlier disassembly and were not re-derived.

- **Letters.** `P` for the P-brick and `%` for the Origin 300 PE-brick. Both give module class `p`
  (`001pNN`) and the hardware-graph name `Pbrick`. The PROM records `P` heads as board type `0x72` and `%`
  heads as `0x75`, and expects 600 MHz on the I/O port for both. The Origin 300 capture shows `PEBRICK
  Board` records at `/hw/module/001p04/Pbrick/xtalk/8` to `/15`, as this predicts: the path takes its
  name from the letter, not from the board type.
- **Widget to bus.** Widgets `0x8`, `0x9`, `0xc`, `0xd`, `0xe`, `0xf` are buses 2, 1, 5, 6, 4, 3 in the
  kernel's own table, equal to the flattened widget table above.
- **Buffer allocation and reset.** The XBridge attach sets an initial buffer-allocation range of devices
  1 to 2 and a reset limit of 2 on each `P` or `%` bus. The per-letter pair feeds only the initial
  read-response buffer allocation; the attach's slot scans run over a fixed 0 to 7 on the XBridge (0 to 3
  on the PIC).
- **Shared crossbars.** When two hubs share the crossbar, the kernel splits the widgets between them by
  the low bit of the bus number. The PROM's crossbar arbitration asks `0x000c` (attached bricks, see
  [gbrick.md](gbrick.md)) for a brick whose letter is not `N` and decodes four module pairs to choose the
  crossbar's master ports. A second C-brick on the same P-brick registers the same rack and bay and the
  kernel prints the harmless `duplicate rack/bay exist for %M` warning (inferred for real hardware).
- **PE-brick host node.** A node whose board word reads `0xc` (the PE-brick's memoryless node) is handled
  through a PE-brick check in both the kernel and the PROM instead of the attached-I/O address.
- **Unknown brick type.** A widget bridge whose enclosure letter is not recognised is recorded as a
  generic `0x70` board and the XBridge attach prints `Unknown bricktype`, so a guest-visible P-brick
  without an L1 letter would be named `Unknown` in the graph (software expectation).

## Related pages

- [crosstown-ktown.md](../../devices/crosstown-ktown/README.md): the Crosstown2 port, its speeds and the host interface card.
- [bridge-family.md](../../devices/bridge/family.md): the XBridge chip, its registers and its interrupt delivery.
- [xbow-family.md](../../devices/xbow/family.md): the Crossbow family, including the per-brick probe orders.
- [cbrick.md](cbrick.md) and [ixbrick.md](ixbrick.md): the C-brick that hosts it and the IX-brick
  enclosure that has a similar slot count.
- [origin300-pci-expansion-module.md](origin300-pci-expansion-module.md): the Origin 300 module with
  the same six-widget view.
- [interconnect-naming.md](../../references/interconnect-naming.md): the open chip-count conflict.
