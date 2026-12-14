# IX-brick: Origin 3000 and Onyx 3000 I/O enclosure

The IX-brick is a 4U I/O enclosure that holds three PIC chips, two Xtown2 XIO
ports, six PCI/PCI-X buses and a base I/O card (IO9). The PIC chip, its registers
and the Xtown2 port speeds are covered in [bridge-family.md](../../devices/bridge/family.md),
[crosstalk-link.md](../../devices/crosstalk/README.md) and `devices/pic/registers.toml`. This page covers what
the enclosure itself carries: slots, the IO9 card, power and management, the USB
card, physical size and the PIC wiring as drawn. It holds no register facts, so
there is no generated contract for it.

Grades: **established** (stated in a cited source, or drawn in one), **inferred**
(from established facts or from a sibling platform), **unknown** (with what would
settle it). The IX-brick is not the Origin 350 compute module, whose hardware graph
also prints `IXbrick`. See [interconnect-naming.md](../../references/interconnect-naming.md).

## Short answers

Also covers the PX-brick and the IO9 base I/O card; wiring detail is in [the Altix 3000 IX-brick wiring section](../sn2/altix-3000.md#ix-brick-wiring).

- **Slots.** The IX-brick has 12 PCI or PCI-X positions on six two-slot buses, and the PX-brick the same 12 on six buses
  ([PX-brick](pxbrick.md)). Buses 1 and 2 hang off the PIC at widget 12, buses 3 and 4 off widget 15, buses 5 and 6 off
  widget 13. Established as drawn.
- **XIO links.** The middle PIC (widget 15) faces the compute brick through its Port A (XIO 10, widget 10) and Port B
  (XIO 11, widget 11); the other two PICs hang from its Ports C and D. Established as drawn for the PX-brick, inferred for the
  IX-brick. Which of XIO 10 or XIO 11 an IP35 or IP53 compute brick cables to: unknown, settled by a capture from an IX-brick
  with one C-brick cabled to XIO 11 alone. The upper Crosstown2 box is XIO 10 (inferred).
- **"Port F".** Inferred to be each PIC's own PCI-X side (the middle PIC's is widget 15), carrying both of its buses.
  No held text defines the letter. The drawing gives Port F one line per bus; routes tried: the 3000 guide's IX chapter (figures 6-2, 6-5, 6-6), the IX addendum (figure 2), the PX addendum's PIC drawing (page 3) and the driver guide's figures 2-3 and 5-1. A hardware graph or `hinv` capture from an IX-brick with one C-brick on XIO 11 alone, or a published PIC specification, would settle both this and which box is XIO 10.
- **IO9 functions.** Bus 1 slot 1 behind widget 12: IOC4 (serial, PS/2, DVD) at device 1, the ISP12160 SCSI controller at
  device 3 (both channels print as "pci id 3"), BCM5701 Ethernet at device 4; established by an Altix 3300 IX-brick capture,
  transferred to Origin and Onyx 3000 IX-bricks by inference. Device 2 (bus 1 slot 2) is the serial daughtercard slot with no PCI
  function (inferred). The IO9 has no USB: the four-port USB card sits in bus 6 slot 2.

## Sources

- **IX:** SGI, *IX-Brick Addendum*, `007-4604-001`, printed page numbers.
- **PX:** SGI, *PX-Brick Addendum*, `007-4605-001`, page 3 (the same PIC drawing as IX Figure 2).
- **U3900:** SGI, *Origin 3900 Server User's Guide*, `007-4653-001`, printed pages 67 to 69 (IX chapter) and 80 (PX chapter).
- **ALTIX:** SGI, *Altix 3000 User's Guide*, `007-4579-001`, printed pages 105, 113 to 115, 118, 120 and 126. The IX-brick in this guide sits in an Altix 3000, so every use below carries a transfer caveat for Origin 3000 and Onyx 3000.
- **DRV:** SGI, *Linux Device Driver Programmer's Guide, Porting to SGI Altix Systems*, `007-4520-006`, printed pages 19, 38, 52 and 54 (figures 2-3, 3-1 and 5-1, and the widget numbers). Its figures are drawn for the PX-brick and the IX-brick with BaseIO card; see [the Altix 3000 wiring section](../sn2/altix-3000.md#ix-brick-wiring).
- **ARCH:** SGI, *Origin 3000 System Architecture*, `108-0240-002`, printed pages 2-27 and 2-31, used only for port naming.
- **NG-HINV:** a 2004 public newsgroup post with an Altix `hinv -v` and EFI listing. One user's report, not a capture of a specified machine.
- **CAP-3300:** a 2005 public newsgroup post of the SAL and Linux console output of an Altix 3300 with two C-bricks and one IX-brick (message-id `1121468096.910061.279690@g49g2000cwa.googlegroups.com`). A real capture of a three-PIC IX-brick.

- **ITC:** SGI, *Origin 3000 Series Internal Technical Configuration*, `108-0266-001`, printed p.32 (I-brick), used only to see how the sibling I-brick
  states its port speed; it never mentions the IX-brick. Other manuals searched without result: `108-0286-005` (online diagnostics) and `108-0301-001`
  (service procedures) name no IX-brick, IO9 or PIC in their text layers.
- **NG posts:** comp.sys.sgi mail archive, message `c2b1ja$ssi$1@news.ucar.edu` (2004, Altix `hinv -v` and EFI listing, `NG-HINV`), message
  `66ce502.0304142232.61945b94@posting.google.com` (2003, `NG-DVD`) and the 2005 Altix 3300 post above (`CAP-3300`). One user's reports; the Altix
  IX-brick is a sibling platform, so every use carries a transfer caveat for Origin 3000 and Onyx 3000. The public Linux 2.4 source cited as `LNX24`
  is `arch/ia64/sn/io/sn2/ml_iograph.c` (IX-brick entry lines 1020 to 1033, PX-brick entry lines 992 to 1004), a software expectation and not a
  measurement.

## Enclosure and topology

| Fact | Grade | Source |
| --- | --- | --- |
| 4U enclosure with 12 PCI/PCI-X slot positions, arranged as six two-slot buses. The leftmost position holds a preinstalled IO9, leaving 11 positions for cards. | established | IX pp.1, 2, 10 |
| It serves both Origin 3000 servers and Onyx 3000 graphics systems. | established | IX pp.1-2 |
| It improves on the I-brick by adding PCI-X support, an optional second pair of serial ports and, on Onyx 3000, a preinstalled four-port USB card. | established | IX p.2 |
| Rear connectors are `XIO 10` and `XIO 11`. Each can connect to one compute brick. The second can optionally connect a different compute brick, so the enclosure can be dual-ported. | established | IX p.10 |
| The three PICs sit in the enclosure as drawn: the top PIC beside buses 6 and 5, the middle beside 4 and 3, the bottom beside 2 and 1. | established as drawn | IX p.4 (Figure 2) |
| The middle PIC is the host-facing chip. Its upper Crosstown2 XIO port connects to its port A and its lower one to its port B. | established as drawn | IX p.4; the same drawing in PX p.3, U3900 p.67, ALTIX p.113 |
| Each PIC drives its two buses through two separate lines from its `Port F`. A double-headed link joins the middle PIC's port D to the top PIC's port D, and another joins the middle PIC's port C to the bottom PIC's port D. Each downstream PIC has one link from the middle PIC. | established as drawn | IX p.4 |
| Port A is `XIO 10` and port B is `XIO 11`. | established as drawn for the PX-brick; inferred for the IX-brick | DRV Figure 5-1 (p.52): `XIO link to Port 'A'` over `XIO 10`, and `Port 'B'` over `XIO 11`, on a PX-brick back panel. The IX-brick reading carries that across from the shared PIC drawing (inferred). ARCH pp.2-27 and 2-31 label the ports the same way (not re-read for this change). Which Crosstown2 box is which connector is inferred; see [the Altix 3000 wiring section](../sn2/altix-3000.md#ix-brick-wiring). |

Unknown: what the single `Port F` label means when each PIC drives two bus lines.
The meaning is inferred (see the wiring section above) and no held text defines it.
A cabling test on a real enclosure would settle which Crosstown2 box is `XIO 10`.

Contrast with the P-brick (`108-0240-002` Figure 2-24, p.2-31): XBridge U0 has two links to each downstream XBridge (U0's ports D and C both go to U2, its
ports 9 and 8 both go to U1). The IX-brick figure has one link per downstream chip, so the P-brick topology is a different arrangement and is not
evidence for this one. The p.2-30 text calls U0 the Crosstown2 port interface for U1 and U2 and does not fix the link count. The port labels
`Port A (10)` and `Port B (11)` are those of the XBridge figures (`ARCH` pp.2-27 and 2-31), which is the basis for A being XIO 10 and B being XIO 11 on
the PIC drawing (inferred across a different ASIC); the XBridge has two PCI ports, E and F (`ARCH` p.2-26), and the P-brick figure shows both, where the IX
figure shows only F. The public PIC contract describes one ASIC with two bridge heads at widget offsets `0` and `0x800000`, which would give six heads
across three PICs; that fits six buses but does not say which head serves which bus.

**Software expectation, widget to bus** (`LNX24`, the table that maps a brick's widget number to a PCI bus number). The Linux 2.4 Altix kernel expects an
IX-brick's PIC widgets at `0xc`, `0xd` and `0xf`: bus 1 for widget `0xc`, bus 5 for `0xd`, bus 3 for `0xf`, and 0 for any other widget; three PICs with two
buses each fit this if each value is the PIC's lower bus number. The PX-brick entry is identical to the IX-brick entry; of the I-, P- and PX-brick
entries only the I-brick (`0xe` to 2, `0xf` to 1) and the P-brick (`0x8`, `0x9` and `0xc` to `0xf`) differ. Linux's bus numbers are a software numbering for
that platform; the table does not say which widget is the host-facing PIC, which PIC is in which figure position, or which XIO connector is which.
Reading widget `0xc` as the bottom PIC (buses 1 and 2, which hold the IO9) and `0xf` as the middle PIC is a guess from the numbering. Inferred; the
hardware widget numbers stay as the Altix wiring section records them. Unknown for this product: the fitted PIC revision, whether the downstream PICs appear to
a host as separate widgets behind the first or through another mechanism, and how routing differs when only XIO 10, or both XIO 10 and XIO 11, are
cabled; a widget scan and `hinv -v` of a real IX-brick, with a PIC routing contract, would settle them.

**Port speed, in detail.** The addendum prints "1200- or 800-MB/sec" on p.2 and 1.2 GB/s each direction in its port table (p.27); the same sentence is in
the IX chapters of the Origin 3900 and Altix guides (`U3900` pp.67, 80; `ALTIX` pp.113, 126). The PX-brick chapters of both guides say the MB/s setting is
selected with the L1 controller command `XIO`; the IX-brick chapters do not repeat it. The I-brick's own manual says its two Xtown2 ports are configurable as 800
or 1.2 GB/s each direction with 800 MB/s the standard configuration (`ITC` p.32); no default is stated for the IX-brick. Sibling data point only: the Altix
guide says the Altix C-brick XIO links run at 1.2 GB/s each direction (`ALTIX` p.105). Selection by L1 command is established for the PX-brick (shared PIC
and Crosstown2 ports) and inferred for the IX-brick. The L1 and L2 Controller Software User's Guide (`007-3938-001` to `-006`) was searched in its text layers
and documents no XIO speed command; the guides were not read in full.

## PCI and PCI-X buses

Established (IX pp.11-14):

- Each bus runs at its own frequency, so 133, 100, 66 and 33 MHz cards can share one enclosure.
- A bus carries 32-bit and 64-bit cards together.
- A PCI card and a PCI-X card on one bus both run in PCI mode. Cards of different speeds run at the lower speed.
- Recommended populations per bus: one 133 MHz PCI-X card (runs at 133 MHz), two 133 MHz PCI-X cards (run at 100 MHz), two 66 MHz PCI-X cards, two 66 MHz PCI cards, or two 33 MHz PCI cards.
- Changing a bus's mode or speed requires powering the enclosure off, fitting the card and powering on again.
- Hot-plug of a single slot works only under IRIX, with certified drivers, through a per-slot power command. It is not available under Linux.
- Bus 1 slot 2, beside the IO9, is reserved for the optional serial daughtercard. A card fitted there instead must run at 66 MHz or faster, so it does not slow the IO9's bus.
- Factory builds spread cards across all six buses.

Inferred: bus mode and speed are decided at power-on from the cards present. The
pages say what happens and when, not how the PIC learns it.

Unknown: PCI configuration device numbers of the slots other than the IO9's (the IO9's are in
the short answers), the mapping from bus and
slot to PIC head beyond the widget pairs above, INTx wiring from each slot to a PIC interrupt input, and the
host-visible bus numbering. A PCI tree capture from an IX-brick, or a board schematic,
would settle them.

Observed on a sibling platform (not established for this product): the Altix `hinv -v` and EFI listing (`NG-HINV`) place the IO9's IOC4, SCSI and
Ethernet functions at devices 1, 3 and 4 on bus 1. The Origin 350's own IO9 numbering (configuration devices 1, 3 and 4 on its bus) is an Origin 350
software route and is not evidence for this board.

## IO9 base I/O card

Established (IX pp.3, 5, 10, 27):

- One IO9 occupies bus 1 slot 1.
- Connectors: one external 68-pin VHDCI SCSI port, one internal SCSI port for the two front drive bays, one RJ-45 Gigabit Ethernet port, one RTO (output) and one RTI (input) real-time interrupt stereo jack.
- Through a standard daughtercard, two RS-232 DB-9 serial ports on the far right of the rear panel.
- An optional second daughtercard, fitted by a service engineer in bus 1 slot 2, adds two more RS-232 ports and uses no PCI bus resources of that slot.

Established as drawn (IX p.5, Figure 3): the IO9 has three chips. The QLogic block
has two lines, one to the external SCSI connector (labelled 160 MB/s) and one to the
internal port. The BCM5701 is tied to 10/100/1000 Ethernet. The IOC4 block has lines
to both RT jacks, and the four RS-232 lines run from the IOC4 through the two
daughtercards.

The IO9 has no USB function (established as drawn: its three chips are the QLogic SCSI part, the BCM5701 and the IOC4, and neither Figure 3 nor the connector list shows a USB port or controller on it). The IX-brick's USB comes from the separate four-port card in bus 6 slot 2 (see [Drives, USB and bays](#drives-usb-and-bays)). Slot 2 beside the IO9 on bus 1 is the serial daughtercard position and has no PCI function of its own (established for the guide's statement that the daughtercard uses no PCI bus resources of that slot), so device 2 of bus 1 carries no function in the Altix 3300 capture below (inferred).

Established as drawn (U3900 p.69, Figure 4-3; ALTIX p.115, Figure 6-3): a DVD-ROM
joins the IOC4 block by a line labelled "IDE interface". The addendum's own Figure 3
has no DVD-ROM and no IDE label, so only the two guides show the drive. The Altix guide
calls the drive a CD-ROM in one figure and a DVD-ROM elsewhere. The register-level
behavior of that IDE channel is not shown.

Inferred, from a sibling platform: the QLogic part is an ISP12160 (PCI `1077:1216`).
NG-HINV names "QLogic 12160 Dual Channel Ultra3 SCSI" on an Altix IO9 at `pci01.03.0`,
with the IOC4 at `pci01.01.0` and the BCM5701 at `pci01.04.0`. Its EFI listing shows
the same vendor and device IDs. The 160 MB/s figure and the two-line drawing fit a
dual-channel Ultra160 part. The Altix report is weaker than a capture of this product:
the product revision of the IO9 is unknown, and the Altix report's revision is not
to be copied to this product.

Settled by capture: an Altix 3300 with one IX-brick (SAL 3.01, message-id
`1121468096.910061.279690@g49g2000cwa.googlegroups.com`) prints the Ethernet adapter as
`tg0 (widget 12, slot 4)` and both SCSI adapters as `pci id 3`, and Linux shows the IOC4,
QLogic and BCM5701 at `01:01.0`, `01:03.0` and `01:04.0`. So the IOC4 is device 1, the
SCSI device 3 and the Ethernet device 4, all on bus 1 behind widget 12. The DRV Figure 2-3
(p.19) labels the Ethernet `Bus 1 Slot 3` and the SCSI `Bus 1 Slot 4`; that figure has the
two labels swapped. This is established for the Altix IX-brick and inferred for an Origin
3000 or Onyx 3000 IX-brick, which has no capture held. Details are in
[the Altix 3000 wiring section](../sn2/altix-3000.md#ix-brick-wiring).

Board type: the `bridge_discover` compare chain in snprom 10.54 (SAL 5.04) maps L1 type byte `0x3d` (`=`) to klconfig board type `0x77` (`IXbrick`) (`cmp4.eq 0x3d` sets `0x77` near `0xffabfc40` in `shub1snprom.bin`, sha256 `51ccf9ad...`), **established**
([klconfig page](../sn2/klconfig.md); the PX-brick's pair is `0x23` to `0x76`). The L1 character and the board type are
two fields. The `hinv -v` line an IX-brick prints is **unknown**.

Unknown: the QLogic revision and part for this product; the IOC4, BCM5701 and QLogic
subsystem IDs; which IOC4 pins or functions drive RTI and RTO; whether the DVD-ROM's
IDE link is the IOC4's ATA function. A PCI identification read from an Origin 3000 or
Onyx 3000 IX-brick, its `hinv` or a PROM device listing, or a parts list for the IO9
would settle these.

**The QLogic part, in detail.** The addendum names only "QLogic ASIC". Inferred, corroborated on a sibling platform: it is an ISP12160 (PCI `1077:1216`).
`NG-HINV` (2004, an Altix user) prints "QLogic 12160 Dual Channel Ultra3 SCSI (Rev 6)" at `pci01.03.0`, an IOC4 (`rev 79`, which is `0x4f`) at `pci01.01.0`
and a BCM5701 (`rev 21`, which is `0x15`) at `pci01.04.0`, on an IO9 the listing names. The EFI `pci` listing in the same post shows `0x1077:0x1216` for the
SCSI function, `0x10A9:0x100A` for the IOC4 and `0x14E4:0x1645` for the Ethernet function, at bus 00 devices 1, 3 and 4 (confirming the `hinv` device
numbers; the bus number and EFI device paths are not reconciled with the `hinv` numbering), and `Pci(2|1)/Ata` for the DVD-ROM fits the drawn IDE link. The
Altix 3000 base I/O brick is an IX-brick (`ALTIX` Chapter 6; `CAP-3300` names one), so this is the same IO9 card family on a sibling platform, reported by a user
whose machine is not stated to be an IX-brick of Origin 3000 or Onyx 3000. The revisions are Altix-specific and must not be copied to this product:
the IOC4 revision `0x4f` differs from the `0x53` the Origin 350 contract uses, the two recorded by platform, not merged.
Evidence for: the figure's 160 MB/s rate matches an Ultra160 part and the two lines fit a two-channel part; the ISP12160 is a dual-channel Ultra160 controller,
which fits one internal and one external SCSI port; the Origin 350's IO9 carries an ISP12160 on the same board family; and the public Linux IOC4 driver
recognises an IO9 by an ISP12160 on the same PCI bus. Open: the Origin 350 evidence is a different product and revision; the figure shows one QLogic block
with two lines, consistent with a two-channel part only if the block is the whole chip; no capture of an Origin 3000 or Onyx 3000 IX-brick exists. A PCI
identification read (`1077:xxxx`, revision), `hinv` or PROM device listing from one, or a parts list for the IO9 revision, would settle it.

**Comparison with the Origin 350 IO9 (hardware differences).** Chips: the Origin 350 IO9 has IOC4, ISP12160, BCM5701 on a PIC bus; the IX-brick IO9 has IOC4, a
QLogic ASIC, BCM5701, 10/100/1000 Ethernet (the figure's label is "10 MB/100 MB/1 G"). Serial: the Origin 350 base module has four `ns16550a` ports with a PS/2
keyboard and mouse on its daughtercard; the IX-brick has two RS-232 on a standard daughtercard and two more on an optional one, drawn from the IOC4, and lists no
PS/2 connector in the connector lists (`IX` pp.3, 10, 27-28; inferred absence: the IOC4 silicon still has the keyboard and mouse controller). Keyboard and
mouse come from the USB card. Storage: SCSI internal and external through the QLogic part, optical drive on the IOC4's IDE link as drawn (`U3900` Figure 4-3); the
Altix `hinv` lists the drive on the IOC4's `pci01.01.0` (sibling observation); whether the IX-brick's IDE channel uses the same IOC4 ATA function is not
shown. RT interrupts: RTI and RTO jacks attached to the IOC4 as drawn (`IX` p.5); which IOC4 pins or functions drive them is unknown (a software expectation of
a general-purpose pin for external interrupt output is not evidence for this board). Interrupt route: through a PIC to a compute brick over Crosstown2,
route unknown. Station address source, PHY and subsystem ID for the BCM5701 on this board are unknown.

## Drives, USB and bays

Established:

- Front drive bays: one DVD-ROM drive, and two sled-mounted SCSI disk bays. One disk must go in the rightmost bay (IX pp.6-7, 23-25).
- USB card: a four-port USB card sits in bus 6 slot 2 (IX pp.2-3, 11). It is factory-fitted on Onyx 3000 and optional on Origin 3000. Without it there is no keyboard or mouse path.

## Management and power

Established:

- The L1 controller and its front display live on the IX-brick. The display shows status and error messages (IX p.6).
- The rear power switch powers the L1 controller first, and the 12 V LED lights. The front On/Off switch, an L2 or the system console then powers the rest of the internal components, and the 48 V LED lights (IX pp.7, 9).
- Three hot-swap fans (IX pp.6-7).
- The rear panel has a 48 VDC and a 12 VDC LED.

Unknown: L1 firmware, identity and board-area records, request and reply encodings,
the management address, and the management path to a compute brick through the XIO
cable. Settling them needs an L1 console capture from an IX-brick.

## Physical

Established (IX p.27): 6.64 in high, 17.5 in wide and 27.5 in deep (168.7, 444.5
and 698.5 mm). Weight 65 lb (29.5 kg). Power input +48 VDC on a 21-pin connector.

## The guest `IXbrick` label

The IX-brick is not the Origin 350 compute module, but a guest prints the same `IXbrick` module-type name for both. Retained owner inventories from real
IP53-family machines (the Tezro `hinv -vm` capture posted 2018-12-29, the Tezro `hinv -mv` capture posted 2021-07-29, the Origin 350 `hinv -mv` capture
posted 2010-10-22) show `/hw/module/001c01/IXbrick/...`, and the label also appears on later compute modules (`001c02` to `001c05`, `001c07`, and `002c26`
in other inventories), not only the base module. The label describes a Bedrock node with a PIC on its own riser; the standalone IX-brick has no processor, three
PICs and no Bedrock. No retained inventory shows a standalone IX-brick. Two readings fit: the guest assigns the name to any enclosure with a PIC and an IO9, or the
name is specific to the standalone IX-brick and the Origin 350 reuses it; neither is established. The kernel reading below explains the label by the attached L1's
type letter, which is neither of those two readings. A guest hardware-graph capture from a standalone IX-brick would settle the module-type name.

## IRIX 6.5.30 and PROM 6.210 handling

Read by disassembly of the IRIX 6.5.30 IP35 kernel objects and the stock PROM 6.210 payload, with symbol and relocation tables. Software expectation, not hardware.

- **Letters** (established): `=` is the IX-brick letter. The Origin 350 and related compute-module letters `7`, `8`, `9` and `Q` convert to it, and so does `#`
  (PX-brick) when the node's board records carry the local-master I/O flag (the base-I/O test). The generic letter gives module class `i` (`001iNN`), hardware-graph
  name `IXbrick`, PROM board type `0x77` (the PROM also rewrites a PX record as `0x77` on one path, inferred to be the base-I/O case) and a PROM expected I/O-port
  speed of 600 MHz.
- **The guest `IXbrick` label** (established): the kernel takes the name from the attached L1's type letter; the Origin 350 letters and the standalone IX-brick's
  `=` map to the same name, which explains the label on Origin 350 compute modules.
- **Widget to bus** (established software expectation, the IRIX kernel's table): for `=`, widgets `0xc`, `0xd`, `0xf` are buses 1, 5, 3, each PIC's second bus one
  higher; this is the Linux 2.4 entry above. For `7`, `8`, `Q`, widget `0xf` alone is bus 1.
- **Buffer allocation and reset** (established): the PIC attach sets an initial buffer-allocation range of devices 0 to 1 and reset limit 1 on every `=` bus,
  except brick bus 1, which gets 0 to 3. For `9`, brick bus 2 gets 0 to 2, and the bus helper swaps bus numbers 3 and 4. The PIC's slot scans run over a fixed 0 to 3
  regardless, so these values are not a discovery range.
- **Where the IO9 sits** (unknown, with a weak hint): spreading the initial buffers over four devices on `=` brick bus 1 (widget `0xc`'s first bus) fits a
  multi-function card there, and matching public Linux code comments that bus 1 holds the IO9. A hint, not evidence, and it does not settle the guess that widget `0xc`
  is the bottom PIC. A real IX-brick inventory would settle it.

## Unknowns summary

| Unknown | What would settle it |
| --- | --- |
| Meaning of the single `Port F` label per PIC (inferred: the PIC's own bridge port, widget 15 on the middle PIC); which Crosstown2 box is `XIO 10` (inferred, the upper one) | A published PIC specification, or a cabling test |
| Widget numbers 12, 13 and 15 are established as drawn for the Altix IX-brick; their revisions and reset values are not | A capture from a real IX-brick |
| Whether an Origin 3000 or Onyx 3000 IX-brick uses devices 1, 3 and 4 (settled for the Altix IX-brick by CAP-3300) | A PCI listing or `hinv -vm` from one |
| Interrupt target widget of the three PICs (the SAL 5.04 PROM gives all three the host SHub's own widget id; the value is unknown, inferred `0xa` or `0xb`, see [the PIC page](../../devices/pic/README.md#which-widget-a-pic-sends-its-interrupts-to-0x38-bits-5148-sal-504-shub1snprombin)) | A PIC `+0x38` read, or a host widget control read, from a running Altix IX-brick |
| Head-to-bus-to-slot mapping and INTx wiring | PCI tree capture or board schematic |
| QLogic revision and part for this product; IOC4 and BCM5701 revisions and subsystem IDs | PCI identification read, `hinv`, or an IO9 parts list |
| IOC4 pins or functions that drive RTI and RTO; whether the DVD-ROM's IDE link is the IOC4 ATA function | Board schematic or PCI function listing |
| Default port speed. The overview says 1200 or 800 MB/s (IX p.2) and the port table lists 1.2 GB/s each direction (IX p.27). The L1 `XIO` setting for the IX-brick | A configuration guide for the IX-brick, or an L1 capture |
| L1 identity and protocol | L1 console capture |
| Interrupt target widget of the three PICs on an Origin 3000 or Onyx 3000 IX-brick; PIC revisions and reset values | A real IX-brick capture or an eligible PIC specification |
| Guest module-type name for a standalone IX-brick (the kernel assigns it from the L1 letter `=`; no capture) | Hardware-graph capture |
