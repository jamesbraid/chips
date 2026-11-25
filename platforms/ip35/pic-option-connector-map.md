# IP53 machines: which PIC head and which PCI device number each option connector uses

Question. On the PIC-based Bedrock machines (Origin 350, Onyx 350, Tezro, all IP53 node boards), which PIC widget, head
and configuration device number does each option connector reach, on each board including the riser and the interface
board? This page extends [ip35-io9-pci-wiring.md](../../questions/ip35-io9-pci-wiring.md) and
[tezro-io-topology.md](../../questions/tezro-io-topology.md) and repeats what they settled.

Method: the owner's guides for the Origin 350 (007-4566-001, printed pp. 86 to 87, 111, 113, 119 to 120, 138), the Tezro tower (007-4564-001,
printed pp. 25 to 38) and the Tezro rackmount (007-4643-003, printed pp. 21, 27 and 32), plus the IX-brick guide
(007-4377-001, printed p. 67) for what a PIC contains; published PROM and IRIX inventory captures of Origin 350, Onyx 4
and Tezro systems (described generically below); the already-recorded PROM and kernel readings of the PIC's configuration
windows. Nothing was run and no hardware was read. A guide gives physical slot numbers, never configuration device
numbers, so every slot-to-device row below is a join of a guide with captures, and graded as such.

## Answer

1. **What "device number" means. Established.** A PIC head answers type 0 configuration at `+0x2_0000 + device * 0x1000`
   (head 1: `+0x82_0000`); device 0 is the PIC itself, so four devices, 1 to 4, can answer per head. The PROM's inventory
   and the IRIX hardware-graph slot are both this number: the PROM prints "PCI slot 4 pciid 164514e4" for the Ethernet part,
   and the IRIX path of the IOC4 is `xtalk/15/pci-x/0/1/ioc4`. Slot 1 is therefore the IOC4 and slot 4 the Ethernet part;
   OpenBSD's logical device is one lower. The kernel's own slot index is the same number minus one (it feeds the INTA and
   INTB pin rule). Sources: the PROM and kernel readings in the pages named above; the console strings of a public Tezro PROM
   capture; a public IRIX hardware-graph listing.
2. **The guides' bus numbers are PIC heads. Established for bus 1, inferred for the rest.** Every PIC has two PCI buses
   (the IX-brick guide draws each PIC as one chip with two buses on its internal port F, p. 67), and the guides number
   the buses from 1. In every capture the IO9's three chips sit under the first "widget 15" entry, so guide bus 1 is
   widget 15 head 0. Bus 2 as head 1 of the same PIC follows from the one-PIC, two-bus count of the Origin 350 and rack Tezro
   figures (inferred). On the two-PIC tower, which bus pair belongs to which PIC is in the Tezro table below.
3. **The IO9 is one slot and three devices. Established.** The IO9 is a full-length PCI card in bus 1 slot 1 on all three
   products (007-4566-001 pp. 113 and 119; 007-4564-001 pp. 31 and 38; 007-4643-003 p. 32). The Origin 350 and rackmount guides
   say it runs at 66 MHz (007-4566-001 pp. 87 and 111; 007-4643-003 p. 32); the tower guide gives no speed for it. Its IOC4, SCSI
   and Ethernet parts answer as devices 1, 3 and 4 of head 0 in every capture, so one connector drives three device-select
   lines. The guides say nothing about this; the captures are the source.

### Origin 350 and Onyx 350 compute module

The IP53 node board, the interface board and a **PCI riser card** are separate boards (007-4566-001 p. 120 and the block
diagram on p. 113). The riser carries the PIC, the four PCI/PCI-X slots (64-bit, 3.3 V) and the slot for the VPro V12 board,
on the back of the riser. The interface board carries the L1 controller, the NUMAlink connector, the XIO connector and the
connectors to the node board and the riser (007-4566-001 p. 120; Figure 3-2 on p. 113 draws the PIC on the riser). So the PIC is on
the riser and the Bedrock reaches it through the interface board. **Established** (guide text and figure). The riser also has a
nonstandard connector for the IO9 card.

| Connector (guide name) | PIC head | Device | Basis |
|---|---|---|---|
| bus 1 slot 1, the IO9 | widget 15, head 0 | 1 (IOC4), 3 (SCSI), 4 (Ethernet) | established: every capture |
| bus 1 slot 2 (PCI only, 66 MHz or slower because it shares the IO9's bus) | widget 15, head 0 | 2 | inferred: two public Origin 350 PROM captures list an option card at head 0 device 2 (a two-function USB OHCI card in one, a second SCSI controller, Rev 5 beside the IO9's Rev 6, in the other), and device 2 is the only select line the IO9 leaves unused; the posts do not say which physical slot held the card |
| bus 2 slot 1 and slot 2 (PCI-X, up to 100 MHz) | widget 15, head 1 | device 2 is in use; the other is **unknown** (1 by the same slot-equals-device rule) | inferred: a published two-module Origin 350 inventory lists an added Broadcom gigabit card as "PCI bus 2 slot 2" (adapter "PCI slot 2"); the same inventory numbers the IO9's three parts as slots 1, 3 and 4, so its slot number is the device number, and its bus number 2 is taken as head 1. The guides give no wiring |
| V12 slot on the riser | not PCI; XIO, widget 12 (inferred) | | the Onyx 350 and Tezro captures list the graphics board at widget 12; the guide numbers no widgets, so the V12 slot being that board is a join; see [tezro-widgets.md](tezro-widgets.md) |

The same two-module inventory puts an LSI SAS adapter at "PCI slot 1" in a compute module whose owner says it sits in the lowest slot, where
the IO9 normally goes. That is device 1 for bus 1 slot 1, as the slot-equals-device rule predicts (inferred).

The Onyx 350 inventories recorded in the existing pages list the same IO9 board and PIC, so the Onyx 350 is taken as the same
compute module; no Onyx 350 guide was read. The Onyx 4 compute-graphics module is a different board class: a public capture shows two ATI graphics parts
(a VGA function and a graphics-processor function) at **device 1** of each of two PIC heads, so its graphics cards take
device 1 of a head. That is **established** for that capture and not carried to the other boards.

The 2U memory and PCI expansion module is a peer node on the NUMAlink; it has four PCI/PCI-X slots on two buses and no IO9
(007-4566-001 pp. 86 to 87), and its riser carries a PIC the same way (p. 138). It is the same riser layout without the IO9. Its device numbers are **inferred** to be the
Origin 350 rows with bus 1 slot 1 free; no capture was found.

### Tezro rackmount

One enclosure is one node, one PIC and one riser: two buses of two slots, IO9 in bus 1 slot 1, slot 2 next to it, and an
optional audio card drawn in bus 2 slot 1 (007-4643-003 p. 32; Figure 2-4 on p. 27 draws one PIC and the NUMAlink to the second
enclosure). **Established** (guide). The second enclosure of a dual-enclosure system is a second node ("four buses and seven available
slots", the feature list on p. 21), so its buses are a second PIC's, not extra heads on one Bedrock. **Inferred**: the guide does not draw
the second enclosure's PIC. The device numbers are the Origin 350 table's (the same riser layout,
**inferred**); the public rackmount PROM captures print no TI bridge (see [tezro-ti-bridge.md](../../questions/tezro-ti-bridge.md)).

### Tezro tower (IP53, 1, 2 or 4 processors)

The interface board carries all the PCI-X slots, the two XIO slots (VPro graphics and the DM3 video board) and the L1 display
connector (007-4564-001 p. 29); the guide describes no riser. **Established** (guide). That the PIC or PICs are on this board is
**inferred**: the guide lists "PIC ASICs" only in the power-on diagnostic order (p. 116) and never places them.

| Processors | Slots and buses (guide) | PICs | Basis |
|---|---|---|---|
| 1 | four PCI-X slots, three available, one XIO slot (p. 29 note); two buses (p. 38; a public 2003 post that summarises the guide says "one bus", which p. 38 contradicts) | one, widget 15 | inferred: two buses fit one PIC's two heads; no capture of a one-processor board was found |
| 2 or 4 | eight slots in four buses: bus 1 one slot (always the IO9), bus 2 three slots, buses 3 and 4 two slots each; bus 4 slot 2 shares a chassis opening with the second XIO slot (p. 38) | two, widgets 15 and 11 | established that two PICs answer (PROM capture, thirteen inventory records); the bus-to-PIC split below is inferred |

The guide's own overview (p. 29) says "three buses" and its p. 38 text and Figure 2-12 say four; the figure lists buses 1 to 4
(1 + 3 + 2 + 2 = 8 slots), so four is taken.

| Guide bus | Slots | PIC head | Devices | Basis |
|---|---|---|---|---|
| bus 1 | 1 (IO9) | widget 15 head 0 | 1 IOC4, 3 SCSI, 4 Ethernet; **2 is the TI bridge, not a connector** | IO9: established. The tower is the only board whose bus 1 has no second slot, and it is the only board class on which the bridge prints: the bridge takes the select line the other boards give to slot 2 (inferred; it lines up with the I/O daughtercard, which the guide calls "an extension of the IO9", p. 32, and which carries the audio jacks) |
| bus 2 | 3 | widget 15 head 1 | 1, 2, 3 (device 4 unused) | inferred: a public Tezro IRIX list shows a card at `xtalk/15/pci-x/1/2` and a public PROM capture shows cards at head 1 ids 1 and 3, so all three of 1 to 3 are seen in use and four slots are not offered |
| bus 3 | 2 | widget 11, one head | 1, 2 | inferred: a public PROM capture with option cards lists two adapters at widget 11 ids 1 and 2 and does not say on which head |
| bus 4 | 2 | widget 11, the other head | 1, 2 | inferred, same capture; which of buses 3 and 4 is head 0 is **unknown** |

## What stays unknown

| Item | Route that would settle it |
|---|---|
| Device numbers of the two bus 2 slots on an Origin 350 or Onyx 350 | a published PROM or IRIX listing of a card in bus 2 of such a module |
| Which tower bus (3 or 4) is head 0 of widget 11, and the head of each of the two cards in the widget 11 capture | the same capture's hardware-graph paths (`xtalk/11/pci-x/<head>/<slot>`), or a board trace |
| One-processor tower PIC count and widget | a published one-processor inventory |
| INTB and INTD wiring of every option slot | a board trace; no software on these boards uses it |

Nothing here says what voltage or PCI mode a head runs; that is a separate open item.
