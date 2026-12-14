# Origin 3000 and Onyx 3000 N-brick

The N-brick is the 2U connector brick of an Onyx 3000 InfiniteReality system. It sits between up to four C-bricks and
the graphics pipes of one or more G-bricks, in place of an I-brick or X-brick, when a system needs the graphics path but
not the I/O. It holds four XBridge chips on four small "null" boards, a power board with the L1 controller, and fans. It
has no PCI or XIO slot. This page records what the manuals establish about the enclosure, the connectors, the L1, the
chips inside and the board identity that the IRIX 6.5.30 kernel and PROM 6.210 expect. It holds no register facts. The
XBridge registers are in [bridge-family.md](../../devices/bridge/family.md) and the Crosstown2 port is in
[crosstown-ktown.md](../../devices/crosstown-ktown/README.md). The G-brick side of the connection (the Ktown2 board,
the pipes, the capture) is in [gbrick.md](gbrick.md) and [graphics-topology.md](graphics-topology.md). No physical
N-brick is identified, and no retained inventory, console capture, photograph or L1 transcript of an N-brick exists.

Grades: **established** (stated in a cited published source, or drawn in one), **inferred** (reasoned from established
facts, or from a driver or a sibling platform), **unknown** (not settled, with the evidence that would settle it).
**Software expectation** marks what a shipped binary or public driver does or assumes; it says what software expects,
not what the hardware does.

## Sources

- SGI, *Onyx 3000 Series Graphics System Hardware Owner's Guide*, `007-4264-002`, revision 002 (November 2001). Chapter 2,
  "N-brick Components", is printed pp. 58 to 60. Further descriptions are on pp. 4, 9, 10, 15, 26, 30, 39, 62, 64 and 68.
  Cited as `007-4264-002 p. N`. Revision `-001` of this guide was not read for this page.
- SGI, *Onyx 3000 N-Brick Addendum*, `007-4424-001`, four pages, printed p. 1 for every statement used. It says the `-001`
  revision of the Onyx 3000 owner's guide had no N-brick information.
- SGI, *N-brick Overview*, revision 10/24/01, eight pages, marked SGI Confidential. Cited as `N-brick Overview p. N`.
  Internal reference; read under the project owner's ruling that it may be read and cited.
- SGI, *Origin 3000 Series Owner's Guide*, `007-4240-002`, revision 002 (December 2001). The preface and printed pp. 3 to 4
  and 11 mention the N-brick; pp. 121 to 122 describe C-brick L1 links; p. 135 (Table 5-1) gives the I-brick Crosstown2
  rating; pp. 150 to 152 and 140 show how the guide names the ASIC in the X-brick and P-brick; p. 152 is the X-brick block
  diagram (Figure 7-2) labelling Crosstown2 "800/1200 MB/sec"; pp. 196 and 248 to 260 cover R-brick LEDs and the L1
  `ioport` and `port` commands; p. 235 (Table B-4) lists the valid brick types.
- SGI, *Origin 3000 System Architecture*, `108-0240-002`, printed pp. 2-10, 2-26, 2-38, 2-40, 2-47, 4-4 and 4-5. The
  manual never uses the word N-brick and does not describe the Onyx 3000 N-brick path beyond the Crosstown2 link and Ktown2
  board facts below. Its cover carries an internal-recipients legend; it is read under the project owner's ruling.
- OpenBSD SGI at `2df91d80c104`: `sys/arch/sgi/include/mnode.h` line 222 defines `IP27_BRD_NBRICK`; `sys/arch/sgi/xbow/xbow.c`
  lines 417 to 440 choose a probe order for I-, IX-, P-, PX- and X-bricks and skip every other brick type ("other brick").
  Public Linux `klconfig.h` defines `KLTYPE_NBRICK` as the I/O brick class `0x70` or `0x4`, so `0x74`. Software
  expectations, one port's or one kernel's.
- IRIX 6.5.30 IP35 kernel objects and the stock PROM 6.210 payload, read by disassembly and symbol tables (software
  expectation only).

## Enclosure and internal components

**Established** (`007-4264-002 pp. 9, 58 to 60`; `N-brick Overview pp. 1 to 6`).

- The N-brick is 2U high. Its specification table prints height 3.3 in (the table prints "83.82 cm", an evident
  millimetre figure), width 17.38 in, depth 27.5 in and weight 20 lb (9 kg) (`N-brick Overview p. 2`, overview only). That
  height matches the 3.3 in second value in the R-brick specification rather than the nominal 2U pitch of 3.5 in.
- Components: four XBridge null boards, a power board (voltage regulator modules and a power inlet board), the L1
  controller (its logic is on the power board) and fans (`N-brick Overview p. 3`, overview only). The owner's guide lists
  only "a printed circuit board with port connectors" and "a power board" (`007-4264-002 p. 58`); it names no chip.
- The power board converts 48 V DC input to 2.5 V, 3.3 V and 12 V rails (overview only).
- Front panel: the L1 controller with a 2-line by 12-character liquid crystal display, an On/Off switch with a green LED
  (lit when the internal components are powered), a service-required LED (orange: something is broken or not operating
  properly, for example a fan is off, but the brick still operates) and a failure LED (red: a system failure, the
  N-brick is down).
- Rear panel: a PWR connector to the power bay (a 21-pin power cord connection in the overview's wording), a power
  switch, 48 V DC and 12 V DC LEDs, and eight link connectors labelled `C-brick 0` to `C-brick 3` and `Graphics pipe 0` to
  `Graphics pipe 3` (see Link connectors). The power switch powers the L1 controller and the 12 V LED lights when the
  L1 is operating; the front On/Off switch then powers the rest of the brick and the 48 V LED lights when it has.
- Fans: the text says two hot-swappable fans, N+1 redundant, replaceable only by SGI service staff (`007-4264-002 p. 58`).
  Figure 2-17 (p. 59) draws three fan openings across the bezel. The overview settles the difference: the fan molding is
  made to look like three fans because every other brick has three, the middle and right fans are functional and the
  left one is not (`N-brick Overview p. 6`, overview only). So the brick has two working fans.
- The system must be powered down for N-brick maintenance except fan replacement. The spares list is the enclosure
  assembly `013-3186-002`, the null board PCA `030-1665-003`, the power PCA `030-1737-001`, the long and short ID
  cable assemblies `018-0943-001` and `018-0944-001`, and the internal DC harness `015-0366-001` (overview p. 8, overview only).

**Unknown.** The L1 controller part and firmware revision, the fan controller, the board part numbers other than those
spares and the revisions, whether the null board holds buffers, retimers or clock logic, and the power board's rail
sequencing. A teardown photograph or parts list would settle them.

## The four XBridge chips

**Established** (`N-brick Overview pp. 1, 3, 4`). The N-brick holds four XBridge ASICs, one on each of four null boards,
numbered by `SLOT_ID` 00, 01, 10 and 11 from bottom to top; boards 0 and 2 sit upright and boards 1 and 3 upside down.
Each chip supplies two differential XIO ports, A and B, which are the brick's eight connectors, four to C-bricks and four
to InfiniteReality pipes. Ports 8, 9, C, D, E and F are "logically disconnected", and the brick has no other I/O. The
first paragraph describes the eight ports as 400 MHz and 16 bits wide ("eight 400-MHz 16-bit differential XIO ports");
the null board paragraph and block diagram give them 800 MB/s. 400 MHz by 16 bits is 800 MB/s, which agrees with the
rate printed everywhere else (the 16-bit by 400 MHz arithmetic is inferred, since neither figure states it).

**Inferred** (from the overview): each C-brick connector reaches one pipe connector through one chip, the C-brick on one
Crosstown2 port and the pipe on the other, and there is no switch between pairs. The overview does not print which of A
or B faces the C-brick, or which board serves which connector pair. The drawing shows connectors C-brick 0 to 3 on the
right and Graphics pipe 0 to 3 on the left, with XIO cables attaching to the C-brick's II DNET connector on the right
side and IR graphics cables on the left side (`N-brick Overview p. 6`).

The earlier reading of this brick as a passive cable concentrator is withdrawn: the owner's guide names no ASIC in it, the
addendum says it "functions purely to connect IR graphics pipes with C-bricks" with "no additional PCI or XIO
capabilities", and the L1 `ioport` description covers only the C-, I-, P- and X-brick (`007-4240-002 p. 248`), but the
overview prints the four chips. The guest-visible consequences are in the IRIX section below.

**Software expectation** (public Linux and OpenBSD): the N-brick has its own board type, `0x74` (the I/O brick class
`0x70` or `0x4`). OpenBSD defines the constant and never probes behind the brick.

## Link connectors

**Established** (`007-4264-002 pp. 9, 58 to 60`). The N-brick has four pairs of connectors rated 800 MB/s in each
direction. A pair is a C-brick connector and a graphics pipe connector. The rear panel labels them `C-brick 0` to
`C-brick 3` and `Graphics pipe 0` to `Graphics pipe 3`.

| Connector group | Count | Far end | Source |
|---|---|---|---|
| `C-brick 0` to `C-brick 3` | 4 | The `XIO (II)` connector of a C-brick | `007-4264-002 p. 60` |
| `Graphics pipe 0` to `Graphics pipe 3` | 4 | A connector on a G-brick Ktown2 board | `007-4264-002 p. 60` |

Each connector has two LEDs. The green hardware LED lights when a cable is connected properly to another brick. The yellow
software LED lights when packets cross the link successfully (`007-4264-002 p. 60`). The same wording describes the
R-brick link LEDs (`007-4240-002 p. 196`). The maximum XIO cable length is 4 m (`N-brick Overview p. 6`, overview only).

**Established**, G-brick side: a Ktown2 board carries two connectors. The top connector serves the rightmost pipe as one
faces the G-brick rear panel, the bottom one the leftmost. Each connects to an I/O brick that in turn reaches a C-brick
(`007-4264-002 pp. 10, 39, 62`). The Ktown2 board has two Crosstown2 connections, one per pipe (`108-0240-002 p. 2-38`).

**Established**, link class: the C-brick `XIO (II)` connector is a Crosstown2 connection to an I/O brick
(`108-0240-002 p. 2-10`). The architecture manual gives a 600 MHz signalling rate (`108-0240-002 p. 4-5`). The L1
`ioport` description says the I/O port runs at 400 or 600 MHz, 400 MHz the default (`007-4240-002 p. 248`). The X-brick
block diagram labels its Crosstown2 ports "800/1200 MB/sec" (`007-4240-002 p. 152`). The series guide rates the I-brick
Crosstown2 ports at 1.2 GB/s each direction and says they "support two speeds, 800 MB/sec and 1200 MB/sec, which can be
selected with software" (`007-4240-002 p. 135`). The P-brick is rated 1.2 GB/s (`007-4240-002 p. 140`). The Onyx guide
rates the I-brick at 800 MB/s per port, its two ports connecting to a C-brick, G-brick or V-brick (`007-4264-002 p. 8`).
The N-brick connectors have the same 800 MB/s rating as the I-brick ports in the Onyx guide, which conflicts with the
series guide's 1.2 GB/s I-brick rating (see Source inconsistencies).

**Inferred**: a micropacket is 160 bits, 128 of them data, sent as eight 20-bit transfers (`108-0240-002 p. 4-4`). That
gives 800 MB/s at 400 MHz and 1200 MB/s at 600 MHz; no source states it. The 800 MB/s of the N-brick and I-brick in the
Onyx guide then matches 400 MHz, and the P-brick's 1.2 GB/s matches 600 MHz. The series guide's two selectable speeds for
the I-brick support that mapping. The Onyx guide also labels V-brick ports 800 MB/s (`007-4264-002 p. 54`), so its 800
MB/s figures may describe the speed in a graphics configuration and not a port maximum. The overview's own wording
("400-MHz 16-bit differential XIO ports", "800-MB/s ... ports") fits the 400 MHz mode (inferred). It does not say
whether the chip can also run at 600 MHz.

**Unknown**: the N-brick link speed negotiation (400 or 600 MHz). An L1 `ioport` or `port` capture from an N-brick, or a
rating statement for its connectors that names the signalling rate, would settle it.

**Inferred**: both connector groups are Crosstown2-class links, because the two bricks they join each present a Crosstown2
connection and the rating matches the I-brick port rating. No source gives the N-brick connector pinout, cable type or
cable length beyond the 4 m maximum.

**Inferred**: connector `C-brick n` pairs with connector `Graphics pipe n`. The guide says "four pairs" and numbers both
groups 0 to 3. In the rear-view drawings (`007-4264-002 p. 59`, Figure 2-18; `N-brick Overview p. 3`, Figure 3) the two
connectors of a pair sit in the same row, 3 at the top and 0 at the bottom, each with two LEDs. That is physical
alignment, not wiring. Figure 3-5 (`007-4264-002 p. 68`, the same drawing as Figure 1 of `007-4424-001`) shows one N-brick,
one I-brick and three single-pipe G-bricks. The traced cables, from the drawing at 300 dpi (thin lines at print
resolution): the I-brick drives pipe 0 from the bottom C-brick, N-brick `C-brick 0` and `Graphics pipe 0` reach the
middle C-brick and pipe 1, and `C-brick 1` and `Graphics pipe 1` reach the top C-brick and pipe 2. That fits pairing
connector n with C-brick n and pipe n, but the figure does not draw the wiring inside the brick and shows three
single-pipe G-bricks rather than two two-pipe ones, so the pairing stays inferred.

**Unknown**:

- Whether the pairs are independent straight paths, or a shared switch carries any C-brick to any pipe (the overview's
  one chip per pair argues for independent pairs, without stating it).
- Whether `Graphics pipe n` corresponds to pipe n of a particular G-brick, and how the four connectors map onto the pipes
  of two G-bricks. The guide says four pipes "two in each of two G-bricks" (`007-4264-002 p. 58`). Figure 3-5 shows an
  N-brick driving two pipes in different G-bricks with an I-brick driving the third, each through the top Ktown2
  connector. That shows N-brick pipe connectors reaching separate G-bricks and an N-brick working beside an I-brick; it
  does not settle which connector maps to which pipe.
- The signal-level behaviour of the green LED (a sense wire across the cable, or logic on the N-brick) and the source of
  the yellow LED, which needs link-level knowledge.

## L1 and management

**Established** (`007-4264-002 pp. 58 to 59`; `N-brick Overview p. 5`). The N-brick has an L1 controller and display that
report status and errors. The overview adds that the L1 monitors operating temperature, voltage margins and the system
LEDs, reads component information from serial ID EEPROMs, provides a console connection and drives the 2-line by
12-character display. It communicates with an L2 controller over the RS-422 connection carried in the DNET cable.
Although there can be four C-brick connections, no one C-brick is designated master: the L1 interprets signals from any of
the four C-bricks (overview only). The Onyx guide says the V-brick and N-brick L1s reach the L2 through their connection
to the C-brick, which connects to the R-brick and on to the L2 (`007-4264-002 p. 131`, quoted from [gbrick.md](gbrick.md)).
So the N-brick L1 attaches to each C-brick over the same RS-422 path as an I/O brick; this was inferred and is now
established by the overview.

**Established.** The brick-type letter `n` is a valid brick type in the L1 command set (`007-4240-002 p. 235`, Table B-4).
The C-brick L1 reaches an I/O brick's L1 over the RS-422 port carried by the Crosstown2 cable (`108-0240-002 p. 2-47`;
`007-4240-002 p. 121`).

**Unknown.** `007-4240-002 p. 121` names X-, I- and P-bricks as the I/O bricks reached this way and omits the N-brick,
and the architecture manual's list of bricks with an L1 (C, R, I, P, X and G) omits it as well (`108-0240-002 p. 2-40`).
The omission is not explained by the guide predating the N-brick: it is dated December 2001 and describes the N-brick
elsewhere. The addendum's remark concerns the `-001` revision of the Onyx 3000 owner's guide, not this guide. The omission
is either wording carried over from the July 2000 `-001` revision of the series guide or a real difference in management
path; the overview's RS-422 statement favours the former, without settling it.

**Established** (requirements). The N-brick needs IRIX 6.5.13 or later and L1 firmware 1.6.0 or later on every brick in an
upgraded system, not only the N-brick (`007-4424-001 p. 1`; `N-brick Overview pp. 3 and 5`). The N-brick is intended for
Onyx 3400 and Onyx 3800 systems (overview p. 1), only with InfiniteReality graphics (addendum p. 1).

**Unknown.** The controller revision and firmware, the brick identity record and serial EEPROM contents, request and reply
encodings, how the L1 reaches four C-bricks over four cables (one RS-422 port per cable, or a shared path), what the `port`
command prints for eight ports, power sequencing relative to the G-brick, and the L2 presence rules. The
[L1 controller page](../../devices/l1/README.md) covers the Origin 300 chassis and does not transfer. An N-brick L1 transcript
or a published L1 specification that names it would settle these. No L1 reply may be invented.

## Placement and role

**Established** (`N-brick Overview pp. 1, 6, 7`, overview only; `007-4264-002 pp. 9, 10, 26, 30, 58, 62, 64`; `007-4424-001 p. 1`).

- The N-brick provides up to four direct Crosstalk connections between C-bricks and G-bricks in a multipipe Onyx 3000 and is
  used in place of as many as four X- or I-bricks, as a cost and rack-space saver when the extra I/O is not needed. It
  does not change the required one-to-one ratio between C-bricks and InfiniteReality pipes.
- In I/O racks the bricks are placed in the order all I-bricks, all N-bricks, all P-bricks, all X-bricks, starting at U18
  in the middle of the rack and filling alternately below and above, so that no cable exceeds 4 m. An N-brick cannot be
  placed in a rack with two G-bricks, but can be placed in an I/O rack with one G-brick. The overview's Figure 9 shows an
  Onyx 3400 with seven C-bricks and seven G-bricks and two N-bricks in the middle of a rack (reading of a drawing; not
  re-traced).
- The Ktown2 board of a G-brick connects to an I-, X- or N-brick, never to a C-brick directly (the rule is on
  [gbrick.md](gbrick.md)).

## IRIX 6.5.30 and PROM 6.210 handling

**Software expectation**, read from the compiled IRIX 6.5.30 IP35 kernel objects and the stock PROM 6.210 payload by
disassembly, symbol and relocation tables.

- **Type letter.** The kernel and the PROM convert the raw L1 letter with one table in which `&` becomes `N`, and then treat
  `N` alike everywhere: module class letter `n` (so `001nNN`), hardware-graph brick name `Nbrick`, PROM board type `0x74`,
  PROM expected I/O-port speed 400 MHz, and no `Unknown bricktype` warning from the XBridge attach (which leaves its
  per-letter buffer-allocation range at the default 0 to 7). A lowercase `n` is in none of these tables: it gives the name
  `Unknown`, a generic board type `0x70`, the PROM's `Unexpected I/O brick type` line and the attach warning. So the
  `0x0003` reply that each C-brick behind an N-brick gets must carry `N` or `&`. Which of the two the real firmware sends is
  unknown; an N-brick L1 transcript settles it. The hardware-graph path is
  `module/<C-brick module>/Nbrick/xtalk/<widget>`, named from the L1 letter.
- **Rack and bay.** Every node whose KLCONFIG holds a crossbar record asks its L1 for the attached I/O brick's module
  identifier during hardware-graph construction and adds it to a 128-entry list. The add compares rack and bay only; a match
  prints `duplicate rack/bay exist for %M` and returns without adding, and the caller ignores the result. The list's only
  reader is the L1 event listener's check of an event from an unknown module, which looks up rack and bay, so the line is
  harmless. Inferred: a real N-brick has one L1 and the reply has no port field, so a real system with k C-bricks on one
  N-brick prints k minus 1 such lines; no real console in the Library shows it. The N-brick's identity should therefore be
  its own rack and bay, the same to every C-brick.
- **Widgets 14 and 15.** For each live, I/O-enabled crossbar widget this hub masters, the kernel's crossbar-widget
  initialisation looks for any class `0x70` board record on the node, then on its crossbar peer, and asserts one exists
  (`board != NULL`). The search returns the first class `0x70` record it meets, and the kernel later uses that record for an
  I/O-board inventory entry (inventory class `0xb`) on each widget vertex, with the record's board type, slot and module;
  every widget on the node gets the same first record's values. The PROM writes class `0x70` records only for live Bridge,
  XBridge or PIC widgets; a graphics pipe gets a class `0x50` record. Behind an N-brick chip, then, a pipe alone leaves the
  node with no class `0x70` record and the kernel asserts; with no pipe nothing is live and nothing is checked. For IRIX
  6.5.30 to boot with a pipe behind a chip, at least one of that chip's PCI heads must answer as a live XBridge widget
  (established for the PROM discovery paths searched; inferred that nothing else writes such a record).
- **The `0x74` board record.** The PROM writes type `0x74` for an XBridge head whose brick reports `N` or `&`, and skips its
  PCI slot probe for `0x74` records only, a branch that exists for N-brick heads. Inferred from that branch: real N-brick
  heads are visible to the crossbar, and the overview's "logically disconnected" for ports E and F means no PCI bus behind
  them rather than no widget. That would also make the record on real systems `0x74`. A widget scan, a KLCONFIG dump or an
  `hinv -mv` from a real N-brick system settles both.
- **The attached-bricks request.** The PROM's crossbar arbitration reads the attached brick's letter with address hint 0
  (the attached-I/O address on an Origin 3000 C-brick). For `N` it prints `%s Nbrick. master is 0x%x`, makes the hub port
  master and returns without sending `0x000c`; `0x000c` is sent only for other letters (see [gbrick.md](gbrick.md)).
- **Other.** The kernel's widget-to-bus table has no row for `N` or `&`, so PCI hot-plug text commands for an N-brick widget
  would name bus 0; no boot path sends them. The N-brick's pipe widget number is not stated by any shipped binary; widget 11
  is observed for an I- or X-brick pipe, and 11 for an N-brick is inferred at best (see
  [graphics-widget-attach.md](../ip35/graphics-widget-attach.md)).

## Source inconsistencies

- Page 58 of `007-4264-002` says four pipes "two in each of two G-bricks". Page 64 says "as many as four C-bricks with as many
  as four G-bricks". A G-brick holds one or two pipes (`p. 10`), so four pipes need two to four G-bricks. Figure 3-5 (p. 68)
  shows single-pipe G-bricks behind an N-brick. The connector count (four pipe connectors) is the firm figure.
- The Onyx guide rates the I-brick at 800 MB/s per port (`007-4264-002 p. 8`). The series guide rates the I-brick Crosstown2
  ports at 1.2 GB/s each direction with two software-selectable speeds, 800 and 1200 MB/s (`007-4240-002 p. 135`). The sources
  do not say whether the Onyx figure is a graphics-configuration speed or a port maximum. The N-brick link speed stays unknown.
- The text on p. 58 says two fans and Figure 2-17 draws three openings. The overview resolves it (two working fans in a
  three-opening bezel; see Enclosure).
- The series owner's guide preface says the N-brick replaces up to four I- or X-bricks. The series guide's list of I/O bricks
  that talk to a C-brick L1 does not include it (see L1 and management).
- The architecture manual's G-brick section says each pipe needs two processors (`108-0240-002 p. 2-38`). The Onyx guide says
  each V-brick pipe needs a dedicated C-brick (`007-4264-002 p. 62`). For pipes behind an N-brick, the addendum states the
  one-to-one ratio between C-bricks and IR graphics pipes is unchanged (`007-4424-001 p. 1`). That is established for the
  N-brick, and the processor count per pipe stays as the other two sources give it.
- The N-brick overview's specification table prints the height as 3.3 in, against the nominal 3.5 in of a 2U brick. The
  same 3.3 in appears among the R-brick's printed values (see [the R-brick page](rbrick.md)); no manual prints another N-brick height.

## Unknowns and what would settle them

| Unknown | What would settle it |
|---|---|
| Which of A or B on each chip faces the C-brick, and which board serves which connector pair | An N-brick teardown or board drawing, or a widget scan through each C-brick |
| Whether `C-brick n` and `Graphics pipe n` are wired through one chip | A cable inventory or N-brick photograph; connect C-brick 2 only and check that pipe 2, and no other, answers |
| Link speed negotiation (400 or 600 MHz) | An L1 `ioport` or `port` capture from an N-brick |
| Whether PCI ports E and F answer as widgets 14 and 15 on a real N-brick | A widget scan, KLCONFIG dump or `hinv -mv` from a real Onyx 3000 with an N-brick |
| The widget number of a pipe behind an N-brick | An `hinv -vm` of an Onyx 3000 with an N-brick |
| Which letter (`N` or `&`) the real L1 sends, and the L1 request and reply encodings, identity record and serial | An N-brick L1 console transcript |
| Whether the N-brick answers `port`, and how it prints eight ports | An L1 `port` capture |
| Why the `007-4240-002` p. 121 and `108-0240-002` p. 2-40 L1 lists omit the N-brick | The `-001` revision of the series guide, or an L1 specification that names it |
