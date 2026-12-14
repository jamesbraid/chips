# Tezro tower and rack: composition, graphics and XIO placement, PCI population, option slots and interrupt routing

What the Tezro guides and public captures establish about a Tezro's node board, the two PIC hosts, where the VPro graphics board and the optional XIO board sit, which PCI functions the IO9 carries, how option slots are numbered, and which PIC input a PCI interrupt reaches. "Tower" is the Tezro guide's word for the enclosure, not a product name. Related pages: [Tezro fitment](tezro-fitment.md), [processor assemblies](processor-assemblies.md), [node-board identity](tezro-node-board-identity.md), [Tezro widgets](../ip35/tezro-widgets.md), [V12 placement](../ip35/tezro-v12-placement.md).


A two- or four-processor Tezro has one IP53 node and two PIC hosts at XIO widgets `0xb` and `0xf`, each with two PCI heads. The IO9 sits on the widget-`0xf` PIC, head 0; the `0xb` PIC carries no IO9 endpoints.

The evidence supports this, with a chassis qualification limit. A public four-CPU Tezro inventory reports an
`IP53_4CPU` node board, four 800 MHz R16000 revision 2.2 CPUs, two `WS_INT_53`
boards at widgets `0xb` and `0xf`, and an IO9 at widget `0xf`. The inventory
does not name the enclosure. The Tezro guide (Tower Configuration) permits four CPUs,
4 MiB external cache per CPU, and places IO9 at bus 1, slot 1. Applying the
inventory to the guide's enclosure is an inference from the Tezro product family.

A separate Tezro PROM transcript, from a capture described as deskside, reports PIC bridges at widgets
`0xb` and `0xf`, and scans IO9 configuration at the widget-`0xf` head-0
base. Public Linux and OpenBSD consumers establish the PIC's two-head
software interface, with head 1 at `+0x800000`. These sources support the
graph above. They do not prove that the PROM machine and inventory are
the same chassis, board revisions, PIC revisions, or physical interrupt
routes. The two-PIC Tezro layout must not be inferred from an Origin 350
configuration.

## Graphics fitment boundary

The Tezro guide `007-4564-001`, printed pp. 26, 29–30, 38, 43, 81 and 88, puts
the XIO slots on the **interface board**, not the node board; the node board
attaches to the interface board through two connectors on its underside. The
interface board of a two- or four-processor workstation has two XIO slots (one
for the VPro board, one for an optional XIO board such as the DMediaPro DM3
digital-media board) and eight PCI-X slots in four buses (printed p. 38; p. 29 says three buses for the same board, an inconsistency inside the guide that is not settled). The interface board
of a one-processor workstation has one XIO slot and four PCI-X slots in two
buses. The guide says optional XIO boards can be installed only in two- and
four-processor workstations, and that a one-processor workstation cannot be
upgraded with a two- or four-processor node board. This establishes a direct
XIO board fit on the interface board. The guide does not name a widget address
or the route from either PIC host. The widget placement is settled in
[V12 and optional XIO board placement](#v12-and-optional-xio-board-placement).

The rack guide `007-4643-003`, printed p. 32, places its VPro board against
the back of the PCI riser. That describes the physical connector, not a PCI
function. The Tezro rack capture posted 2008-09-25 (nekonomicon thread 16719032,
tagged a rack Tezro in its title, two modules joined to a Chimera server)
reports `Graphics board: V10`: an `ASTODYB` `030-1725-001` board with 32 MB,
BUZZ B.1. Its posted output has no widget locations, so it does not locate the
board in a standalone rack enclosure, and it is not one of the thirteen records
counted below. The Odyssey page records the same assembly number on a
working Fuel V10, and the owner writes "plus a V10! Still looking for a V12", so
this is probably also a stand-in board (inferred); the rack guide describes a
128 MB VPro. Neither V10 report establishes a shipped Tezro graphics
configuration, and the one with widget locations is an owner's stopgap
([Captures](#captures)).

## V12 and optional XIO board placement

Labels: **established** (read from a shipped binary or shown by a public
capture, with the count), **inferred** (a stated reading) and **unknown**.
Sources: the tower guide above; the public hinv and gfxinfo captures in the
the public capture archive (2,939 store entries searched); the stock IP35 PROM
6.210 read statically (SHA-256
`d74b4b7ef9c11c66692019db9af698104595be7a0573a86feae8a83441921318`, addresses
are the payload offset after the 4096-byte header plus `0x1fc00000`; source
statement in [the PIC contract](../ip35/tezro-widget-11.md)); and one public deskside Tezro verbose
PROM capture (forum post "Tezro IO9/Configuration Oddities", July 2022).

### Captures

Thirteen records (in twelve capture directories; one directory holds two
systems) list the Tezro interface board (`WS_INT_53`, assembly `030-1881-006`
or `-007`) with widget locations: eight four-processor `IP53_4CPU` nodes,
three two-processor `IP53_2CPU` nodes and two `IP59_4CPU` nodes. One further
record lists four interface boards but no widget locations and is excluded. All
thirteen list the interface board at widgets 11 and 15 and the graphics board at
widget 12: twelve V12, one V10 (an owner's stopgap, see below). Two (one
`IP53_4CPU`, one `IP59_4CPU`) also list
a digital-video board (`XT-DIGVID`, assembly `030-1927-003`) at widget 13. Six
of the thirteen records carry a `gfxinfo` capture; all six report an `ODYSSEY` board
with 128 MB, five with BUZZ version B.2 and one with B.1. **No capture in the
archive has a one-processor node board** (no `IP53_1CPU` or `IP59_1CPU` name in
any capture), so there is no one-processor Tezro with a V12 to count.

**The V10 record is a stopgap, not a shipped configuration** (observed: the
owner's statement and the hinv; the sources are the odsy repository, commit
`e2d9c1eb` (`devices/board/widget-placement.md`), and the chips repository at
`2dd91b8a`, whose `platforms/ip53/product-configurations.md` lists only V12 on
the Tezro tech-spec page). It is the `IP53_4CPU` hinv in nekonomicon thread
16724414, posted 2010-11-23, one module (`001c01`), with `ASTODYV10`
`030-1826-003` at widget 12. The owner says the Tezro's own V12 did not appear
(widget 15 present but not alive, no graphics board in the PROM hinv), so the owner
"inserted a spare Fuel V10", took the hinv "with the V10 test board still
installed" and later fitted a Fuel V12. A public parts list names
`030-1826-003` a Fuel V10 board. That post is not rack-tagged and its hinv never
names a rack. That this post is the one V10 among the thirteen is inferred from the
node board, widget 12 and `ASTODYV10` assembly; the capture store is not in this
checkout and its record was not re-read. The 2008-09-25 rack capture is
not in the thirteen: its posted output has no widget locations, it names
`IP59_2CPU` nodes (none of the thirteen) and its `gfxinfo` says 32 MB (the six
counted `gfxinfo` captures all say 128 MB).

### Answers

| Question | Answer | Label |
| --- | --- | --- |
| V12 widget on a two- or four-processor Tezro | Widget 12, on the interface board's VPro XIO slot. | Established: graphics board at widget 12 in 13 of 13 records (12 V12 and one Fuel V10 fitted as an owner's stopgap, so 12 shipped-configuration records; see Captures). |
| Optional XIO board widget | Widget 13 (digital-video board), on the second XIO slot. | Established for the two records that carry one; the slot-to-widget pairing is inferred from there being one optional slot and one widget. |
| V12 widget on a one-processor Tezro | The single XIO slot is the VPro slot (optional XIO boards are unsupported on this board). Widget 12 is the likely number. | The slot's role is inferred from the guide. The widget number is **unknown**: no capture exists, and nothing in the PROM ties a graphics board to a widget number (below). Whether a crossbar is present on this board at all is also open (see the direct-at-widget-0 path below). |
| Crossbar link | The V12 is crossbar port 12 and the optional board port 13, beside the PIC ports 11 (second PIC), 15 (IO9 PIC) and the hub's port 10. Port number equals widget number. | Established for the widget numbers; inferred that the port number equals the widget number (the PROM walk reads link `n` to reach widget `n`). |
| Direct from the node crossbar, or through the IO9 PIC | On the captured two- and four-processor boards, through the widget-0 crossbar link walk. The PROM can also attach a graphics board found directly at widget 0 with no crossbar (see below). The PIC at widget 15 is a PCI bridge widget; a graphics board is not a PCI function behind it. The PROM reaches the V12 by reading link 12's status and auxiliary bits on the widget-0 crossbar and then the board's identity at its own widget window (`12 << 24`). | Inferred from the PROM walk (below) for the captured boards; not shown by a capture. Whether the crossbar is the one inside the IO9 PIC or a separate part on the interface board: **unknown**. |
| What PROM discovery reads | Link 12 status bit 31 and auxiliary bit 5 (widget-0 offsets `0x214`, `0x23c`), then the identity word at the widget's window `+4` (vendor `0x0023`, part `0xc013`). Part `0xc013` takes the PROM's graphics path (`0x1fc4ab14`): board type `0x54`, a manufacturing-ID (NIC) read at widget offset `+0x10d8`, and a widget-control write at `+0x24`. Board creation (`0x1fc44d7c`) stores the widget number and tests none. The graphics attach (`0x1fc4ab14`) has three callers: the walk loop (`0x1fc4b224`), one at `0x1fc4afac`, and a dispatcher at `0x1fc60404` that switches on widget 0's own part and attaches a part-`0xc013` board found directly at widget 0 (parts `0xc002` and `0xd002` go to the bridge path, `0xd000` and `0xd100` to the walk). | Established for the PROM paths read (`0x1fc4b17c` loop, the three callers, `0x1fc4ab14`, `0x1fc44d7c`). The NIC read's role is inferred from its surrounding calls. |
| What the PROM prints for graphics (four-processor Tezro) | The base-I/O PROM monitor prints (a separate image, "BASEIO PROM Monitor" built 02:30:38 PM Aug 26 2004, whose code was not read; the IP35 PROM read for this page is the 02:33:51 PM build). After it loads: "Graphics diagnostics", "Odyssey board #0 found on nasid 0", "Running Odyssey xtalk sanity diag...", a register dump (request timeout `0x000fffff`, interrupt destination zero, `FLCTL_CONFIG = 0x0001c000`), "Board version 1 - Buzz revision 3B", SDRAM 128 Mb, CAS 3, four banks, "Running Odyssey Buzz registers diag... Device passed diagnostics"; later "Installing Graphics Console... graphics install: searching for pipe 0". | Established for one four-processor Tezro capture. The text for a one-processor board: **unknown**. |
| Does the PROM branch on processor count for graphics | No branch on a processor-count datum was found. The count-dependent data are a six-entry node-board-name table (`IP53`/`IP59` by 4, 2 and 1 CPU, with presence masks `0xf`, `0x5`, `0x1` at `0x1fc8a970` to `0x1fc8a9c0`; its users were not traced) and one conditional on an unidentified configuration register in the part-`0xc013` attach: at `0x1fc4acac` it tests field 15:12 of the value at `0x9000000014000000` and, unless that field is 4, calls `0x1fc68ba0`, which reads the same kind of register at `0x9000000034000000` plus the node base and compares field 15:12 with `0x8000`, `0x4000` and `0xc000`. | Established that the table and the conditional exist. **Unknown** what the register is and whether it depends on processor count. |
| Interface board for one processor | A different, smaller board: four PCI-X slots in two buses and one XIO slot, against eight slots in four buses and two XIO slots. Its assembly number is not in any capture. | Established (guide) that it differs; **unknown** part number. |
| PICs on a one-processor board | Two buses fit one PIC (two heads), four buses fit two. So the one-processor board probably has only the widget-15 PIC and no widget 11. | Inferred (bus count only). On the two- and four-processor board, widget 15 carries bus indexes 0 and 1 in the captures, which leaves buses 3 and 4 to widget 11, also inferred. The two-PIC layout therefore applies to the two- and four-processor board. |
| V12 identity by board | The graphics assembly does not follow the node board. `ODY128B1_2` `030-1884-002` (revision D) appears on one two-processor and three four-processor nodes; `030-1884-005` (revision B) on two two-processor, two four-processor and two `IP59` nodes. Older names appear on three four-processor captures: `ASTODY` `030-1726-004` and `-006`, and `ASTODYV10` `030-1826-003`, which is the Fuel V10 stopgap, not a V12. The interface board assembly (`-006` or `-007`) also appears on both two- and four-processor boards. | Established for two- and four-processor boards. Unknown for one processor. |
| NIC / manufacturing-ID data behind the Odyssey attach alert | The PROM reads the manufacturing-ID location at `+0x10d8` (above); the [graphics widget attach page](../ip35/graphics-widget-attach.md) covers the board attach. | Whether real NIC contents differ by board: **unknown**; a `gfxinfo -vv` or `hinv -mv` from a one-processor Tezro would show the assembly and NIC serial. |

### What settles the open items

- One-processor placement (widget, PIC count, PROM text, assembly): one capture
  from any one-processor Tezro with VPro. A `hinv -mv` gives the boards and
  widget numbers, a verbose PROM boot gives the "Found PIC" and Odyssey lines.
  Until then the placement is open.
- Whether a one-processor board has a widget-0 crossbar at all, or presents a
  graphics board directly at widget 0 (the PROM supports both), and what the
  unidentified configuration register in the graphics attach holds on it: the
  same capture, or a PROM-monitor read of widget 0's identity word.
- Physical crossbar location: a read of widget 0's identity word
  (`0x9200000000000004`) and of link 12's status and auxiliary words from the
  PROM monitor on any Tezro, under the repository's physical-test proposal rule.

## PCI population and endpoint binding

Preserve the literal PCI slot labels from the four-CPU inventory separately
from the `Device N` labels in the separate PROM transcript. An independent
review of one held PROM image establishes that its own `Device N` values are
scan indices, but does not bind that image to the Tezro transcript or map the
Tezro labels to physical PCI functions. The Tezro inventory and transcript
are separate captures. Do not convert `PCI slot N` or `Device N` directly to
a candidate devfn.

Public software consumers place IOC4 at PIC configuration
device 1 and ISP12160 at PIC configuration device 3. IOC4 is one PCI function,
function 0. These are software-visible mappings, not evidence that those
functions and revisions are installed on the selected Tezro IO9. The
ISP12160 function number is unresolved. The candidate IO9's exact PCI
population and per-function wiring remain open.

The captures leave these endpoint facts unresolved (revision, function number and interrupt route of each function on the selected IO9 are not bound to any capture):

- IOC4 `10a9:100a`: software mapping to PIC configuration device 1 and
  function 0 is read from them. Its revision and interrupt route on the candidate
  IO9 are not bound.
- ISP12160 `1077:1216`: software mapping to PIC configuration device 3 is
  read from them. Its function number, revision, and interrupt route on the
  candidate IO9 are not bound.
- TI bridge `104c:ac28`: the candidate inventory labels it `PCI slot 2` and
  the separate PROM transcript labels it `Device 2`. Its candidate devfn,
  fitted board or optional-card status, bridge variant, secondary bus, and
  interrupt route are unresolved.
- BCM5701 `14e4:1645`: the candidate inventory labels it `PCI slot 4` and
  the separate PROM transcript labels it `Device 4`. Its candidate devfn,
  revision, and interrupt route are not bound.
- `1412:1724` is the tower's onboard ICE1724 audio function, listed behind
  the `104c:ac28` bridge (inferred; see
  [the audio inventory](#option-card-slots-and-audio)).
- Other IDs beside the inventory's slot labels include `1000:0054`,
  `104c:8024`, two `1033:0035` entries, and `1033:00e0`.
  Whether each is an IO9 function, an optional card or a downstream device is
  unknown.

The `PCI slot N` labels of the inventory and the `Device N` labels of the PROM transcript are not interchangeable and must not be read as PCI device and function numbers.

## Option-card slots and audio

Which PCI-X slots a Tezro owner can fill, how SGI numbers them, and where its
guides put audio. Labels: *established* (a guide or a real capture), *inferred*,
*unknown*. Page numbers are printed pages of SGI, *Tezro Visual Workstation
Hardware User's Guide*, tower configuration 007-4564-001 and rackmount
configuration 007-4643-003.

| | Tower, two or four processors | Tower, one processor | Rackmount enclosure (first or second) |
|---|---|---|---|
| Slots | Eight, buses 1 to 4 (p. 38). Bus 1: one slot, always the IO9. Bus 2: three. Buses 3 and 4: two each. | Four, buses 1 and 2 (pp. 29, 38). Bus 1 is the IO9's alone, so bus 2 has three: inferred from the guide's note that buses 3 and 4 are absent. | Four, buses 1 and 2, two slots each: bus 1 slot 1 (IO9, first enclosure only), bus 1 slot 2, bus 2 slot 1, bus 2 slot 2 (pp. 24, 32). Labeled PCI 1 to PCI 4 from the bottom. A second enclosure repeats this with no IO9. |
| Free for cards | Seven (p. 88; slot figure p. 39). Bus 4 slot 2 shares a chassis opening with the second XIO slot: unusable if a second XIO board is fitted (p. 38). | Three (p. 29) | Three in one enclosure, seven in two (p. 21) |
| Electrical | 64-bit, 3.3 V PCI-X, up to 100 MHz per bus (p. 38). The IO9 is the full-length board in bus 1 slot 1 (p. 31). | Same | 64-bit, 3.3 V; 33 or 66 MHz PCI, 66, 100 or 133 MHz PCI-X. The IO9 runs bus 1 at 66 MHz, so a PCI-X card in bus 1 slot 2 is forced to 66 MHz (p. 32). |
| Guide's slot for audio | None. The guide's rules (p. 38) are: do not mix fast and slow cards on a bus, keep storage and network cards on different buses, spread cards across buses. | Same | **Bus 2, slot 1, "optional audio"** (Figure 3-3, p. 42; the block diagram on p. 27 labels the audio option; the media option list on p. 34 names "DMediaPro DM8 Audio I/O PCI option"). The setup figures on pp. 5 to 8 show a unit with "the optional USB and audio boards". |
| Onboard devices in slots | IO9 at bus 1 slot 1: IDE, internal and external SCSI, RTI in and out, 10/100 Ethernet, NVRAM and clock (p. 31). The I/O daughtercard (PS/2, four RCA audio jacks, a 2.5 mm powered-speaker jack, 3.5 mm stereo in and out, serial, L1 USB-B, console) extends the IO9 and is not a slot (p. 32). | Same | IO9 at bus 1 slot 1: IDE, SCSI, RTI, 10/100/1000 Ethernet, NVRAM and clock (p. 30); a serial daughtercard (PS/2, three serial ports) (pp. 27, 30). The rear-panel list (pp. 24-27) names no audio connector; the block diagram on p. 27 does show "Speakers" and "Optional audio" boxes, and what the first one is wired to is **unknown**. |
| Audio option listed | "8-channel Digital Audio I/O board" among sample PCI boards (p. 42); no part number. | Same | DM8, above. |

Those rows are *established* from the guides. The tower guide's overview says the
interface board has three buses (p. 29) and its detailed list four (p. 38); the
Tezro tower page follows the detailed list.

**How the hardware numbers them.** The guides give bus and slot labels, not
widget or device numbers.

| Fact | Label | Source |
|---|---|---|
| The four-processor Tezro's IO9 sits on the PIC at widget 15, head 0; the PROM lists, on that head, device 1 IOC4, device 2 a TI PCI-to-PCI bridge, device 3 QLogic 12160 and device 4 BCM5701. | Established (observed), one machine | Population report |
| Head 0 therefore has no unused device number on that IO9, which matches bus 1 having one slot on the tower. | Inferred | Same |
| IRIX's `PCI bus 1 slot 4` for the IO9's gigabit Ethernet equals PROM configuration device 4, so IRIX's slot number is the configuration device number. | Inferred, from two different machines | The inventory in the tower composition proposal and the PROM listing above. |
| The tower's second PIC is at widget 11 and carries buses 3 and 4; bus 2 is head 1 of the widget-15 PIC. | Inferred | The inventory lists interface boards at widgets 11 and 15. No capture ties a free slot to a widget and device. |
| Which free slot label is which configuration device. | Rack: **inferred**, from the Origin 350 mapping below. Tower: **unknown** for the bus-to-head assignment, inferred within bus 2. | The [Origin 350 option-slot table](../ip35/pic-option-connector-map.md) and the tables below; [PIC head interrupt routing](#pic-head-interrupt-routing) (last row of its table). The selected route is stated by configuration device, so no label is needed. |
| The rack's first enclosure has one PIC and its bus 2 is head 1; bus 1 slot 2 shares head 0 with the IO9, as it does on the Origin 350. | Inferred | The rack block diagram shows one PIC with two buses (p. 27). The Origin 350 uses the same IO9 part number (`030-1771-005` rev A) and no Origin 350 inventory lists a function at device 2 of that head, so the rack's bus 1 slot 2 is device 2 of head 0. The tower's TI bridge at that device is then not an IO9 function but belongs to the tower interface board (`WS_INT_53`, `030-1881-007`, against the Origin 350's `2U_INT_53`); this is inferred, since no capture separates them. |

**Slot tables.** IRIX's `PCI bus N slot M` is read as head N - 1, device M
(inferred, as in the Origin 350 table). The guides print the same words for
their slots (tower Figure 2-12, p. 39; rack p. 27). Interrupt inputs follow the
[selected route](#pic-head-interrupt-routing): INTA and INTC of device d reach
input d - 1, INTB and INTD reach (d - 1) ^ 4.

Rackmount, each enclosure (one PIC at widget 15 of its own node):

| Label | IRIX label | Head | Device | INTA / INTC input | INTB / INTD input | Grade |
|---|---|---|---|---|---|---|
| PCI 1, bus 1 slot 1 | `PCI bus 1 slot 1` | 0 | 1 (IO9 only in the first enclosure; also answers at 3 and 4) | 0 | 4 | IO9 observed; slot free in the second enclosure, inferred |
| PCI 2, bus 1 slot 2 | `PCI bus 1 slot 2` | 0 | 2 | 1 | 5 | Inferred |
| PCI 3, bus 2 slot 1 (the guide's optional audio slot) | `PCI bus 2 slot 1` | 1 | 1 | 0 | 4 | Inferred |
| PCI 4, bus 2 slot 2 | `PCI bus 2 slot 2` | 1 | 2 | 1 | 5 | Inferred |

Tower, two or four processors:

| Label | Widget and head | Device | INTA / INTC input | INTB / INTD input | Grade |
|---|---|---|---|---|---|
| Bus 1 slot 1 (IO9) | 15, head 0 | 1, 3, 4 | 0, 2, 3 | 4, 6, 7 | Observed. Device 2 of this head is a TI bridge; the onboard ICE1724 is listed behind it (inferred, above), and its secondary bus is otherwise **unknown**. |
| Bus 2 slots 1, 2, 3 | 15, head 1 | 1, 2, 3 | 0, 1, 2 | 4, 5, 6 | Inferred. A `PCI_SIO_UFC` board is observed at `pci-x/1/2` with its IOC3 at `PCI slot 2`, which fits bus 2 slot 2. |
| Buses 3 and 4, slots 1 and 2 | 11, heads 0 and 1 | 1, 2 | 0, 1 | 4, 5 | Inferred. Which of bus 3 and bus 4 is head 0 is **unknown**. |

The tower's alternative reading is that the TI bridge's secondary bus carries
bus 2's three slots, so they are not devices 1 to 3 of head 1. Nothing separates
the two yet. The PROM's `hinv -v` or an IRIX `hinv -mv` of a tower with a card in
bus 2 slot 3 would: it shows whether the card hangs at `pci-x/1/3` or under a
second bus below the TI bridge. The
one-processor tower has buses 1 and 2 on one PIC and no second interface board;
the same table applies with buses 3 and 4 absent.

**Audio hardware seen on a real four-CPU Tezro.** Its `hinv` (the "Quad CPU, V12
Tezro" section of the public inventory page retained at
`docs/library/cache/graphics/odyssey-kona-service-search-20260815/graphica-hinv.html`;
PROM 6.210, interface boards at widgets 11 and 15) lists two audio processors:
`Iris Audio Processor: version MAD revision 1, number 1` and `version RAD
revision 13.0, number 1`, with adapters `1412:1724` (an IC Ensemble ICE1724,
`mad_dd` in IRIX) at `PCI slot 2` and `10a9:0005` (the RAD PCI card) at `PCI slot 1`.
It also lists the TI PCI2050 bridge `104c:ac28` at `PCI slot 2`, directly after the
IO9's four devices (IOC4 at slot 1, ac28 at 2, ISP12160 at 3, BCM5701 at 4) and
ahead of the option-card buses.

What the published inventories settle:

| Fact | Grade | Evidence |
|---|---|---|
| All 11 single-module Tezro records that list adapter IDs and carry the IO9 part (10 captures; one capture contributes two records) show `104c:ac28` and `1412:1724`, each at `PCI slot 2`, and print `MAD revision 1, number 1`. One capture with two records and one record of another print the MAD line without adapter IDs. No Tezro record prints a second MAD. | Established (observed) | The published inventory corpus read record by record. The two two-module Tezro captures show neither the bridge nor a MAD line, which fits the rack guide's "optional audio"; both list an `Iris Audio Processor: version EMU revision A4` instead, which is not classified here. Six Origin 350 records carry the same IO9 part (`030-1771-005`); none shows `ac28` or a MAD line. No Origin 350 record of the 18 shows `ac28`. |
| The tower's analog jacks (two RCA in, two RCA out, a 3.5 mm in and out, a microphone; tower guide 007-4564-001 page 32, rear view page 7) are served by the ICE1724, not by a RAD. | Inferred | The ICE1724 appears on every capture with the jacks and `ac28`; the guide names no chip. The jacks sit on the I/O daughtercard, which the guide calls an extension of the IO9. |
| The ICE1724 sits behind the `104c:ac28` bridge. | Inferred | Listing order only; no capture gives a secondary-bus scan. Whether the bridge, the codec and the ICE1724 sit on the IO9 or on the daughtercard is **unknown**. |
| The IRIX 6.5.30 IP35 `mad_dd` object (SHA-256 `905a72a73b0351378bc32c265ddae66b4f9f696b31e0eb9d65993acba78c1518`) takes its AC'97 path, a two-channel analog output, unless the subsystem config is the Revolution 7.1 board's. The Tezro tower takes the AC'97 path. | The object's two paths: established (disassembly notes in the chips workspace, second-hand). The tower taking the AC'97 path: inferred, from two in and two out. | `hinv` prints vendor and device only, so the subsystem ID and the AC'97 codec part are **unknown**. |
| The RAD 13.0 line on a Tezro is always an optional PCI card, never onboard. It appears in 5 of 17 captures, always with MAD number 1, at `10a9:0005` in the option buses. | Established that it is a PCI card (board 13 is the PCI Digital Audio board, with ADAT, AES-3id and video-reference connectors only: guide 007-3502-003 pages 2, 8-9, 18-19); inferred that it sits on the second PIC's option bus (listing order) | The captures, the guide, and the IP35 `rad_dd` object (SHA-256 `e19248075cd2bb245f722f6b10792db5629f199eb71b7276eae87ecaec5438fc`): its only tested board numbers are 7, 12 and 13, and board 13 alone skips creating the analog input and output resources. |
| A PCI RAD (board 13) has no analog audio, so a RAD on a Tezro or Fuel is digital only. | Established (guide and object above) | Analog RAD exists only on the Octane (board 12, onboard) and the Onyx2 or Origin 2000 MediaIO daughtercard (board 7). Whether a board 12 PCI card exists, and so would create analog devices with no connectors, is **unknown**. |

The same inventory lists a `PCI_SIO_UFC` board (`030-1657-003`) at `pci-x/1/2` and an
IOC3 at `PCI slot 2`, an IOC3-based serial option board in a free slot on the second
bus (established for the board; the bus is inferred, from listing order).

**Audio option position.** Rack: bus 2 slot 1, the guide's audio slot. Tower:
no guide slot; bus 2 is the first bus with free slots. Either way the card
needs one of the free configuration devices on the widget-15 PIC's head 1, not
head 0. The DMA,
swap and interrupt behaviour a bus-master card gets there is on the
[Bridge routing page](../../devices/bridge/routing-and-diagnostics.md).

## PIC head interrupt routing

This section selects the PCI interrupt route for every PIC head on a Tezro:
the IO9 head, the IO9 PIC's other head, and both heads of the second PIC on
two- and four-processor boards. Labels are **established**, **inferred** or
**unknown**, as in the [V12 placement section](#v12-and-optional-xio-board-placement).

### Selected route

On any PIC head, INTA of the endpoint at PCI configuration device `d`, for
`d` from 1 to 4, drives that head's PIC interrupt input `d − 1`. The rule is
the same on both heads of both PICs. No input is selected for a device
number above 4.

For a multifunction or bridged card that raises INTB, INTC or INTD, IRIX
expects INTC on input `d − 1` and INTB or INTD on input `(d − 1) XOR 4`. The
ISP12160, RAD1 and DM8 raise INTA only. Dual-port Gigabit Ethernet
cards appear in Tezro captures on the free buses (below). If such a card's
second port raises INTB, the second route is the software's expectation, but
which line the board wires is not established here.

| Fact | Label | Basis |
| --- | --- | --- |
| IRIX 6.5.30 on IP35 computes a slot's PIC interrupt input as INTA or INTC → internal device, INTB or INTD → internal device XOR 4, for internal devices 0 to 3 only on the PIC attach, which sets the limit to 3 (a second bridge attach uses the same routine with limit 7; see provenance) | Established | The shipped IP35 PCI bridge provider object: its interrupt-bit routine, read in full, and its device-record routine, which sets a PIC device's external slot (its configuration device) to the internal device plus one. The 6.5.22 `unix.IP35` has identical mapper bytes. |
| The computation is per head and uniform across boards | Established | The PIC attach object attaches each head separately, allocates one bridge state per head and installs that same default routine in every head's state. The only override is a per-widget hint that the attach copies in when one exists. Across every object and archive member in the shipped IP35 kernel object directory, only the VME adapter driver sets that hint. No board, product or IO9 table selects a different input. |
| IRIX programs that input's destination entry and enable bit | Established as IRIX behaviour, observed on the model | On the model, IRIX on a Tezro wrote head 1's destination entry 0 (offset `0x130`) as `0x000c800001a00090` and set enable bit 0 (offset `0x108`) for a card at device 1. That is the input the [Origin 350 IO9 route](origin350-board.md#io9-and-pci) gives IOC4 at device 1. |
| The IP35 PROM 6.210 selects no PCI interrupt route | Established for that image | Its PIC register accesses clear the enable and pending registers before the kernel runs and store nothing to the device, mode or destination registers. On the model the PROM stage also writes offsets `0x24`, `0x84` and `0x12c`, none of which routes a PCI input. No other Tezro firmware image was examined. |
| INTA and INTC reach input `d − 1`; INTB and INTD reach `(d − 1) ^ 4`. These are the established software expectations: IRIX, OpenBSD and IA64 SN2 agree on all four pins | Established as software expectations. The Linux Origin 350 port dissents for INTB and INTD and is recorded as a dissent, not a tie-break | IRIX (the rows above; the 6.5.30 mapper at `0xc0000000000a4bf4` and the 6.5.22 kernel, read from the binaries only). Linux Origin 350 port (`refs/linux-ip35` `9f613a321ea0`, `arch/mips/pci/pci-sgipic.c` lines 383–416) takes the root device's slot minus one for every pin letter, so an INTB function shares input `d − 1` with INTA. IA64 SN2 (`refs/linux-mips` `8ef7d46c94d5`, `arch/ia64/sn/io/sn2/pcibr/pcibr_intr.c` lines 65–94) and OpenBSD (`refs/openbsd-sgi` `2df91d80c104`, `sys/arch/sgi/xbow/xbridge.c` lines 1219–1291, PIC slot offset at 1039 and 1121) both send INTB and INTD to `(d − 1) ^ 4`. Mainline `pci-xtalk-bridge.c` (`refs/linux` `db2ddb871435`, lines 435–465 and 703–704) uses the same XOR for a Bridge. |
| A Tezro board wires each free PCI-X slot's INTA to input `d − 1` | Inferred, and it stays so | The drivers agree on the software route, and the Origin 350 dmesg in [PIC page](../ip35/pic-option-connector-map.md) shows it on one real Origin 350's second bus. That is a software assignment, not a trace, and no Tezro capture shows an input raising an interrupt. The Bridge and XBridge specifications say the INT_N pin wiring is "system implementation dependent" (Bridge ASIC specification rev 4.0 section 8.5, and the matching text in the XBridge specification rev 0.5), so no chip document fixes it. |
| A Tezro board wires each free PCI-X slot's INTB and INTD to input `(d − 1) ^ 4` | Unknown. The software expectation for this route is established (the row above). | The Linux Origin 350 port disagrees (above). The Origin 350 dmesg attaches the second function of a dual-port card at input 4 or 5, which is a software assignment, not wiring. No capture shows a second function's interrupt arriving on a Tezro. Searched without finding the wiring: the Tezro hardware guide `007-4643-002`, the Origin 300 user's guide `007-4365-002`, and the IRIX Device Driver Programmer's Guide `007-0911-210`, which documents only the interrupt-line API for each pin letter and gives no pin-to-input map. No web capture with a dual-function card was found. |
| Which physical slot label is which configuration device on a free head | Unknown | The tower guide labels slots by bus and slot. The population report keeps slot labels and device numbers apart, and no source maps them. The selected route is stated by configuration device, so no slot label is needed. |

Captures, described generically: 23 capture directories in the
capture archive list the Tezro interface board. Ten of them also list option
Gigabit or 10 Gigabit Ethernet adapters on PCI buses 2 and 3, outside the
onboard IO9's bus, including dual-port cards that report port 0 and port 1.
Inventory lines print when a driver attaches, so they show enumeration on
the free heads, not interrupt delivery. No capture in the archive shows
traffic counters for such an adapter.

### Where the rule belongs

The PIC chip has eight interrupt inputs per head. Which PCI slot drives which
input is board wiring, so the physical fact belongs to each board's page.
The software convention is PIC-wide: IRIX, OpenBSD and IA64 SN2 apply one
rule to every PIC head they attach, with no per-board table. The Linux
Origin 350 port applies the INTA rule to every pin. This page
owns the Tezro selection. The [PIC page](../../devices/pic/README.md#interrupt-packets-edge-only-delivery-recovery-by-software)
cross-references the shared convention, and the
[Origin 350 IO9 selection](origin350-board.md#io9-and-pci)
already applies it to that board's IO9 head.

### What would settle the wiring

- For INTA and INTC: a capture on a Tezro or Origin 350 with a card in a free slot whose interrupt is delivered and counted per input, such as the PIC interrupt status (`0x100`) or the OS's per-device interrupt count under traffic. Any one free-slot card on a known configuration device settles one row.
- For INTB and INTD: the same capture for a dual-function card, with traffic on the second function only. If its count moves on input `(d − 1) ^ 4`, the XOR route is wired; if it moves on input `d − 1`, the Linux port is right and the OpenBSD and IA64 route is wrong for that board.
- A board schematic or backplane trace of a free slot's INTA to INTD pins to the PIC, which would settle both rows without a running machine.

The first two need a machine online, so they need explicit agreement before any physical test; the third needs a document. The Library holds no such capture (searched in the `origami-docs`, `techpubs`, `usenet-comp` and `linux-mips-list` roots; the hinv store and boot logs carry no PCI interrupt-pin field).

## Unresolved facts

What the evidence does not yet fix for a Tezro, and what would settle each:

| Missing fact | Current limit | Public evidence that can resolve it |
| --- | --- | --- |
| Enclosure-to-inventory binding | The four-CPU inventory names Tezro but not the enclosure. | An inventory naming the enclosure, its node, interface, and IO9 parts. |
| CPU reset identity | The inventory lacks raw PRId, reset Config0, and writable mask. | CPU-part documentation and a PROM capture with raw PRId and reset state, tied to this tuple. |
| Installed PROM and flash inputs | A separate transcript prints PROM 6.210. Its hash and reset inputs are unknown. | A public dump with hash, board revision, and reset fields. |
| PIC revision, reset, and Bedrock route | The transcript shows widget locations, not PIC revision, reset, or wiring. | Revision-matched documentation or public evidence for each `WS_INT_53` position and Bedrock path. |
| Exact IO9 endpoint map | The `hinv` slot and PROM `Device N` labels come from separate captures. | A public capture or configuration record tied to IO9 `030-1771-005-A`, with endpoint devfns and fitted bridge/card topology. |
| Endpoint PCI revisions | PROM revisions are not bound to the candidate IO9. | A revision-matched capture or public device specification tied to the selected IO9 assembly. |
| Endpoint interrupt routes | The [selected route](#pic-head-interrupt-routing) maps INTA of configuration device `d` to input `d − 1` on every head, from IRIX's route table. It is inferred for the physical board, and each IO9 endpoint still needs its bound device number. | A board schematic or a capture showing interrupts delivered from the selected slots, for the selected IO9 and PIC revisions. |
| TI bridge placement | `104c:ac28` board, variant, and secondary bus are unknown. | A public board list, schematic, or inventory with its board, devfn, variant, and downstream population. |
| Memory map | The inventory reports 8 GiB, eight banks, and a separate 4 GiB module line. | A matching module inventory or documented bank map that reconciles those values. |
| Serial connector path | UART A diagnostics do not identify the Tezro's external console connector. | A Tezro IO9 wiring document or public capture tracing the selected UART to the named connector. |
