# Origin 3000 D-brick

The D-brick is the Fibre Channel disk enclosure of the Origin 3000 and Onyx 3000 families. It is
storage on a Fibre Channel arbitrated loop, reached through a host bus adapter in an I-brick or
P-brick. This page records what the published SGI documents say about it: its disk bays, its
loop attachment, its lack of a system controller, and its enclosure services. It is a product
and topology reference, not a register contract. No retained capture of a D-brick's loop (a port
database or an INQUIRY transcript) exists in the sources this repository holds, so every loop
address, enclosure name and bay-to-loop detail below is either printed in a manual or marked
unknown. No register facts were added, so the register maps were not changed.

Each fact carries one of three labels, as in the rest of this repository. **Established** means
a published manual or a public hardware capture states it, with the citation. **Inferred** means
reasoned from established facts. **Unknown** means not settled, with the route that would settle
it.

## Sources

- **Origin 3000 Series Owner's Guide**, `007-4240-002`, chapter 8 (printed pp. 155 to 190) and
  the parts of the same guide cited below for numbering, L1 and L2. Cited as `007-4240-002 p. N`.
- **Onyx 3000 Series Graphics System Owner's Guide**, `007-4264-002`, printed pp. 4, 9, 62, 95,
  128, 134 and 144. Cited as `007-4264-002 p. N`. Its p. 128 is the only published statement
  that the D-brick has an enclosure controller and no L1.
- **Origin 3000 Series Technical Configuration Owner's Guide**, `007-4311-002`, printed pp. 4,
  26 to 27, 42, 48, 51 and 72 to 73. Cited as `007-4311-002 p. N`.
- **Fibre Channel PCI Option Board and XIO Option Board Owner's Guide**, `007-3633-004`, printed
  pp. 2 and 17. Cited as `007-3633-004 p. N`.
- **Origin 3000 Server Series System Architecture**, `108-0240-002`, pp. 2-34 and 2-49. Cited as
  `108-0240-002 p. N`.
- Public `hinv` captures of a QL2200A, described by their disk counts only (see below).

The guides do not name the loop resiliency circuit (LRC) or enclosure-services silicon, so no
public chip datasheet can be matched to them.

Printed page numbers are used throughout. The owner's guides also carry PDF pages that differ by a
fixed offset, so check the printed number against the page header before comparing with a PDF.

Printed-to-PDF offsets for the retained manuals: `007-4240-002` printed page = PDF page minus 32; `007-4264-002` minus 18; `007-4311-002`
minus 12; `007-3633-004` minus 16.

Bounded negatives from text searches of extracted PDFs (a match inside a figure would be missed): the public *IRIX Admin: Peripheral
Devices* `007-2861-005` has no match for "enclosure", "ESI", "SES" or "D-brick"; the Fibre Channel PCI and XIO option board guide
`007-3633-004` uses "enclosure" only for storage units generally; the Fibre Channel RAID owner's guide `007-3428-004` has no match for
"enclosure services", "SES" or "ESI".

## Role and population

**Established** (`007-4240-002 p. 155`; `007-4311-002 pp. 4, 27`; `007-4264-002 p. 9`). The
D-brick adds JBOD (unmanaged disks) storage to Origin 3000 and Onyx 3000 systems. It is optional,
4 U high, rack-mounted and fixed in place.

**Established** (`007-4240-002 pp. 156, 172 to 173`). Twelve bays hold 3.5-inch Fibre Channel disk
modules in a grid four columns wide and three rows high. A fitted brick holds two to twelve disks.
Unused bays take filler modules.

**Established** (`007-4240-002 pp. 155 to 156`). The disks are hot-pluggable and dual-ported.

**Established** (`007-4240-002 pp. 158 to 159`). Each disk module has a green and an amber LED and
an anti-tamper lock that blocks the handle latch. The disk label carries its capacity, serial
number and worldwide name (p. 158). The guide's figures show one 9.17 GB disk. That is a picture
example, not a required model.

**Established** (`007-4240-002 pp. 156, 159, 166, 172 to 173`). Bays are numbered by column and
row: columns 1 to 4 left to right, rows 1 to 3 top to bottom. The disks in bays 1/3 and 4/3, both
bottom corners, must always be present. The guide says they serve "as conduits for information
from the D-brick to the ESI/ops panel module", so the operator-panel firmware needs them.

**Established** (`007-4240-002 pp. 156, 161 to 163`; `007-4264-002 pp. 95, 144`). The rear holds
two 550 W power and cooling modules, one operator-panel module and two FC loop resiliency circuit
(LRC) I/O modules. The brick takes power from a distribution strip over a Y cable and bypasses the
rack power bay.

**Established** (`007-4311-002 pp. 72 to 73`; `007-4240-002 p. 155`). Rack D-bricks are shipped as
factory-configured JBOD. The guides point RAID customers to separate storage products. One
configuration-guide passage (`007-4311-002 p. 26`) mentions RAID inside a rack's D-brick. The two
readings are not reconciled, and no source describes RAID in a D-brick.

**Established, with differences between guides** (physical size, no guest-visible effect). The brick is 6.95 H by 17.50 W by 23.00 D inches
in `007-4311-002` p. 27, 6.64 by 19.0 by 27.74 in its appendix on p. 109, and 7.00 inches high in `007-4264-002` p. 143; all give 94 lb.
The single disk shown in the guide's figures is a 9.17 GB part, an example in a picture and not a required model. SGI's I-brick
Fibre Channel bulkhead card has a daisy-chain connector for adding disks to the same loop as the I-brick's internal boot disks
(`007-4240-002` p. 134).

## Fibre Channel attachment

**Established** (`007-4240-002 pp. 167 to 168`). Each LRC module has a gigabit interface converter
(GBIC) input, a DB-9 output that can feed the GBIC input of a second D-brick (a daisy chain), a
status LED for each port and an ID range selector with settings 1 to 7. One module is labelled
loop A and the other loop B.

**Established** (`007-4240-002 p. 168`). The selector sets the system ID, and the guide says "Disk
drive IDs are based on this ID". How a setting becomes a loop address is not stated (see Unknown).

**Established** (`007-4240-002 p. 156`). Each LRC "provides input and output connectors to all 12
disk drives".

**Established** (`007-4240-002 p. 168`; `007-4264-002 p. 62`). The GBIC input cables to a host bus
adapter card in an I-brick or P-brick.

**Established** (`007-4311-002 p. 48`; `007-4240-002 p. 156`; `007-4264-002 p. 9`). The twelve
dual-ported disks connect to two loops.

**Established** (`108-0240-002 p. 2-34`). The architecture guide says a D-brick supports two Fibre
Channel loops and is bought from an OEM vendor as a tested unit.

**Established, truncated** (`007-4240-002 p. 168`). The startup description says "each I/O module
controls a separate loop of six drives". The printed sentence ends there with no full stop, and
the next page opens a new heading, so the printed text is cut off at that point. Read with
`007-4240-002 p. 156`, the sentence says an LRC reaches all twelve disks but takes six of them
as its own loop at startup. The guides do not say which six, or whether the split holds after
startup.

**Established** (`007-4311-002 p. 51`; `007-4240-002 p. 32`). The supported Fibre Channel PCI cards
are single-port.

**Inferred.** One single-port adapter reaches one LRC input, so one adapter sees one loop of a
D-brick at a time. A second path to the same disks needs a second adapter on the other LRC. The
first configuration needs one path only.

**Conflict, unknown.** `108-0240-002 p. 2-34` draws one Fibre Channel disk controller card with
both loops leaving it, and each loop passing all twelve drives. `007-4311-002 p. 51` supports only
single-port cards. No source says whether the drawing shows one dual-port card, two cards drawn as
one, or a simplification. Whether the two loops of one brick join one adapter or two is unknown.

**Established** (`007-3633-004 p. 17`). An arbitrated loop allows 126 loop ports plus the fabric
port.

**Established** (`007-3633-004 pp. 2, 17`). One SGI PCI adapter loop controls up to 110 disks, and
SGI supports at most 110 disks in a single rack.

**Established** (`007-4311-002 p. 73`). The configuration guide gives 84 disks per JBOD loop. This
differs from the 110-disk figure above. The two guides do not reconcile the numbers.

**Established, from public captures.** Two public `hinv` captures of a QL2200A (the QLogic PCI
Fibre Channel part, not the XIO board in [xio-fibre-channel.md](../../devices/xio_fc/README.md)) show four
disks in one machine and eleven in another. Neither reports an enclosure device or says which disks
sit in a D-brick. Neither establishes a D-brick.

**Unknown**, and what would settle each:

- how a selector setting from 1 to 7 becomes the loop address of each bay;
- whether each of the twelve bays has a fixed loop address;
- the enclosure's own worldwide names;
- which bays one attached LRC presents on its loop: all twelve, as `007-4240-002 p. 156` reads,
  or the six of the startup split on p. 168;
- which LRC owns which bays at power-on.

A port database or INQUIRY capture from a real D-brick on a QL2200A, or a published specification
for the LRC part, would settle these.

**Established** (`108-0240-002` p. 2-34, Figure 2-26). The figure draws twelve drives on each loop; read with `007-4240-002` p. 156 this
supports each LRC reaching all twelve disks. No guide describes a brick used with one LRC unfitted.

**Established, from public captures** (detail). The Origin 3200 `hinv -mv` capture posted 2010-06-18, lines 58-62, shows a QL2200A with four
disks at units 1, 114, 117 and 124. The larger 20-processor Origin 3400 `hinv -vm` capture posted 2009-04-06, lines 133-144, shows a QL2200A with
eleven disks at units 1 to 10 and 13. Neither says which disks are in an I-brick or a D-brick, or whether a unit number equals a loop
address.

## No system controller

**Established** (`007-4240-002 pp. 69, 72`). The D-brick has no L1 controller. Page 72 says all
bricks except D-bricks have L1 controllers. `007-4264-002 p. 4` repeats the exception.

**Established** (`007-4264-002 p. 128`). The D-brick has an enclosure system interface and operator
panel (ESI/ops) module, with a microcontroller that monitors and controls every element.

**Established** (`007-4240-002 pp. 163, 180`). The ESI/ops microcontroller monitors power, cooling,
temperature and device status over an I2C bus. Each power-supply module carries its own power,
cooling and thermal sensors, and each is monitored independently.

**Established** (`007-4240-002 p. 70`; `007-4264-002 p. 134`). No L2 monitors the D-brick.

**Established** (`007-4240-002 p. 235`). The brick-type table of the L1 command set lists C, I, P,
R, X, N and G, and no D.

**Established** (`007-4240-002 p. 83`). The system-control network figure draws the D-brick's Fibre
Channel link with the legend "no system control signals".

**Inferred.** A D-brick has no module number. Page 13 of `007-4240-002` gives D-bricks a place in
the rack numbering. That is a rack number, and no source gives a D-brick a module number.

**Conflict, unknown.** The L2 rear panel is drawn with an RS-485 port labelled "RS-485 Port to D
Brick" (`007-4311-002 p. 42`), and that guide's text lists one RS-485 port capable of 19.2 Kbaud.
The architecture guide's L2 port table lists one RS-485 port, for ICMB, marked "Not used"
(`108-0240-002 p. 2-49`). The owner's guide labels the same connector "ICMB connector (RS-485)"
(`007-4240-002 p. 76`) and leaves it out of its port table (pp. 80 to 81). No source describes
traffic to a D-brick. Whether the port carries D-brick control is unknown. A photograph of the L2
rear panel or a captured exchange would settle it.

## Operator panel

**Established** (`007-4240-002` pp. 165-171, 183, 187-190). Controls and indicators; the guides document none of them as host-visible.

| Control or indicator | What the guide says | Host-visible? |
|---|---|---|
| Run/Service key switch | Run powers the brick whenever AC is present and disables the standby button; Service puts it in a service mode for support engineers. | not documented; inferred: standby removes disk power, so the disks drop off the loop |
| Standby button | Toggles standby (all drives off) and run, in service mode, held about two seconds. | same |
| Panel LEDs: system, drive, power/cooling, standby | Green steady good, alternating green and amber noncritical, amber steady fault. | not documented |
| Audible alarm and mute button | Alarm on drive fault, slow fan, voltage out of range, over temperature, thermal overrun or storage system fault; muting only lowers the alarm and a new fault disables the mute. | not documented |
| Test mode | With no fault present, pressing the alarm mute button until a double beep runs a lamp and alarm test; it ends when the button is pressed again or a real fault occurs (p. 190). | not documented |
| Thermal shutdown | Powers the brick off ten seconds after the temperature passes a threshold above the thermal alarm's, all fans fail, or one working fan with 40 degrees C inside (p. 189). | inferred: disks drop off the loop |

**Inferred.** Standby and thermal shutdown remove disk power, so the disks drop off the loop. No source states it.

## Enclosure services

**Established** (`007-4240-002 pp. 166, 180, 187`). The ESI/ops firmware includes SCSI enclosure
services (SES). It monitors the modules and drives the panel LEDs. The guide ties disk fault and
disk identify LED states to the "SES function".

**Inferred.** A host's SES requests might reach the microcontroller through the two conduit disks,
as an extra logical unit or a pass-through on them. An enclosure device at its own loop address
would also fit the guides. Neither is stated.

**Unknown.** The INQUIRY data, device type, address and logical unit of any enclosure service, the
diagnostic pages it implements, whether it accepts control pages, and any vendor-specific format.
A capture of an INQUIRY from a real D-brick, or a public specification for the actual ESI part,
would settle these.

**Established, negative.** The owner's guides present the panel as a local device that the operator
reads. The public `hinv` captures above show disks and no enclosure device. No published IRIX
document found says IRIX queries the D-brick's enclosure services or reads its element status.
That is a statement about what the sources include, not a proof that no guest asks.

**Unknown, not checked here.** Whether an IRIX userland enclosure client ships, and if so which
commands and pages it sends. The shipped IRIX binaries in a local install would settle it by
reading the objects. This page has not done that read.

**Established** (`007-4240-002` pp. 166, 180, 187). The page citing the SES statement is p. 166 in the retained copy (an earlier gap map cited
p. 165).

**Software expectation, generic enclosure-services clients** (public driver source, not IRIX and not this enclosure): Linux
`drivers/scsi/ses.c` at `db2ddb87143519e20a95aa36c60b36107b736a58` (tag `v7.2-rc7`) recognises an enclosure by SCSI device type `0x0d`, then
issues RECEIVE DIAGNOSTIC RESULTS with the page-code-valid bit set for the configuration page (`0x01`), enclosure status page (`0x02`),
element descriptor page (`0x07`) and page `0x0a`, and sends control data with SEND DIAGNOSTIC (lines 45-60, 76-100, 133-145, 566-577,
723-792). OpenBSD `sys/scsi/ses.c` and `ses.h` at `50f3b2c16c5b` match device type enclosure at SCSI revision 2 or later and also attach to a
processor-type device for one vendor's enclosures; the cited lines read pages `0x01` and `0x02`, and `ses.h` defines page `0x07` but the cited
code never requests it (`ses.c` lines 126-137, 285-301, 383-390; `ses.h` lines 36-41). NetBSD `sys/dev/scsipi/ses.c` at `07004b2a9dac` is
the third public client. This shows what a guest with such a client would ask; it does not show that IRIX asks or that the D-brick
answers in that form.

**Software expectation, IRIX 6.5.30 userland** (established from `strings` only; not independently re-read for this proposal): the
release ships `usr/sbin/fcagent`, whose messages report a primary and a secondary "ESI disk drive" per enclosure, fall back to the
secondary when the primary fails, turn drive bypass and LEDs on and off, and warn of power-supply temperature and non-redundant JBOD
configurations; `fccli` prints an enclosure table of drives, power, fans and peer link-control card. Inferred: this is a guest client for the
D-brick's enclosure services, reaching the ESI/ops module through the two conduit disks. Unknown: whether it runs by default, which
subsystem installs it, and which commands and pages it sends; a disassembly of `fcagent` or an IRIX run trace would settle them. This
is a candidate for evidence that a guest issues enclosure-services requests.

**No documented guest use.** No retained public IRIX document found says IRIX queries the D-brick's enclosure services; the owner guides
present the panel as a local device; the published inventories show disks only.

**No brick path in the OS binaries** (established, disassembly of IRIX 6.5.30 IP35 kernel and PROM 6.210): no L1 letter converts to the
D-brick's module-class letter `d`, which exists only in the sixteen-letter class table; the kernel and PROM have no D-brick name, board type or
I/O-port case. This agrees with the D-brick having no L1.

## Product limits

**Established** (`007-4311-002 pp. 72 to 73`). The configuration guide and the owner's guide both
describe the rack D-brick as a JBOD enclosure. Other storage enclosures, such as the TP9100, are
different products and are not described here.

## What would settle the open items

| Open item | Evidence that would settle it |
| --- | --- |
| Bay population and loop addresses | A port database or INQUIRY capture from a real D-brick on a QL2200A, or a published LRC specification |
| One loop or two per adapter, and which bays each LRC presents | The same capture, read from each LRC in turn, or the LRC specification |
| Enclosure services | An IRIX read of the shipped client, or a published enclosure-services specification for the actual ESI part |
| L2 RS-485 port | A photograph of the L2 rear panel or a captured exchange on that port |
