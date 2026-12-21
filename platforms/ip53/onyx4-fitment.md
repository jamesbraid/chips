# Onyx4: host, G2 and G2N bricks, and what three published captures show

Onyx4 is a host compute module with IO9 plus graphics bricks, G2 over XIO or G2N over NUMAlink, and the guide fixes those roles while three published captures show particular systems but never say which module is host and which is a graphics brick.

The graphics card itself (identity, driver, PCI resources) is on [onyx4-ati-graphics.md](onyx4-ati-graphics.md). Where the PROM places the graphics-brick bridge is on [prom-host-xio-port.md](../../software/firmware/ip35/prom-host-xio-port.md); the L1 brick-type letters for G2 and G2N are in [sgi-codenames.md](../../references/sgi-codenames.md). Grades follow [AGENTS.md](../../AGENTS.md); page numbers are the guide's printed pages.

## Which IP53 board part an Onyx4 host uses

- Observed on a published two-node Onyx4 listing: IP53_4CPU `030-1868-001` rev C and `030-1868-002` rev A (700 MHz;
  the 030-1868-001 part is also the 700 MHz Tezro board), each with a CG brick bridge at widget 10 ([PROM host XIO port](../../software/firmware/ip35/prom-host-xio-port.md)).
- IP59_4CPU `030-1989-003` rev C and D appears only on an owner-converted prototype (G2N); the eight-node Onyx4 prints
  "IP35 node boards" with no part number.
- Which part Silicon Graphics shipped in a stock Onyx4 host: unknown, would be settled by an unmodified host inventory
  with part numbers. The IP59 part is therefore not shown to be an Onyx4 part.

## What the guide fixes (007-4634-002)

| Item | Statement | Grade |
|---|---|---|
| G2 | Graphics-only I/O brick, attached to the host by XIO. It adds no CPU, memory or boot I/O (pp. 1-2, 20) | established |
| G2N | A G2 plus a node board with two or four CPUs and up to eight DIMMs. It joins the compute fabric over NUMAlink, directly or through a router (the guide's wording is a NUMAlink module), at 1.6 GB/s in each direction at its connector. The one-host, one-G2N assembly figure (Figure 2-3, p. 15) shows the direct option, without connector labels or module-specific endpoints. It has no boot I/O and cannot stand alone (pp. 1-2, 6, 15, 20) | established |
| Host brick ports | One NUMAlink port and one XIO port (p. 20) | established |
| Boot I/O | The BaseI/O card (IO9) is in the host boot module, bus 1 slot 1. It is absent from G2 and G2N, and may be absent from other compute modules (pp. 22-23) | established |
| Option cards | The IO9, ImageSync, USB and sound PCI cards go in host slots, not in a G2 or G2N (pp. 22-23) | established |
| Look-alike bricks | G2 and G2N have no distinguishing external feature (p. 1) | established |
| Console | A serial terminal attaches to the L1 controller's DB-9 on the host system's master CPU brick when the system has no L2 controller; the OS console is selected from that controller. A rack with an L2 controller has a separate console option. The guide does not map any IOC4 serial port to that connector (pp. 30-32) | established |
| Keyboard and mouse | USB ports on the host: odd-numbered ports 1 and 3 or even-numbered 2 and 4 form a pair. A four-port USB PCI card is drawn, preferably at PCI bus 2, slot 2 (PCI 4); no PCI ID (p. 70) | established |
| Pipes | Two graphics pipes per G2 or G2N brick (graphics porting guide 007-4297-001, pp. 7-9) | established |

The guide never names the host as an Origin 350 or Onyx 350 base module, and never names an ASIC or node-board part for G2N (exact searches for "Bedrock" and "IP35" in the guide find nothing). That an Onyx4 host is an IP53 base module is **inferred** from its IO9 placement and from the captures below, not stated.

## Captures

| Capture | What it prints | Grade |
|---|---|---|
| Eight-node Onyx4 (PROM 6.210 boot and `hinv -v`, 2014) | Eight IP35 node boards, each Bedrock revision 2 at 200 MHz, four 800 MHz R16000 revision 2.2 with 8 MB secondary cache per CPU, 4 GB memory in four 1 GB banks. 32 CPUs, 32 GB total. The PROM finds eight hubs and one router, waits for peers and initializes CPU-less nodes. Module and NASID, in order: `002c12` 6, `002c22` 7, `002c26` 0, `002c18` 1, `002c16` 2, `002c10` 3, `002c20` 4, `002c28` 5 | established |
| Same capture, module `002c12` | `CGBRICK` Bridge revision 3 at widget 10 listing two VGA controllers at PCI id 1, functions 0 and 1; `IXBRICK` Bridge revision 3 at widget 15 with IOC4 and IOC4-ATA revision 0x4f at PCI id 1, SCSI revision 6 at id 3, gigabit Ethernet revision 15 at id 4, and a `1412:1724` entry at id 1. The boot output shows the on-board IO9 Ethernet as `tg0` | established |
| Same capture, other modules | Each lists an `IXBRICK` Bridge revision 3 at widget 15 and a crossbar revision 3 on a C-brick. Printed adapters: gigabit Ethernet at id 2 on `002c22` and `002c16`; gigabit Ethernet at ids 2 and 4 plus IOC4 and SCSI on `002c26`; `1077:2300` at id 2 on `002c18`; `10b5:9030` at ids 1 and 2 on `002c20`; `10ee:0300` at id 1 on `002c28`; none on `002c10` | established |
| Same system, later owner remark | The owner reports a G2 brick connected to the system on module `002c26` and the graphics console then working. No inventory was taken after the change, and the earlier boot prints a failed graphics lookup at `/hw/module/002c26/IXbrick/xtalk/10/0/pci/1a` | owner report; not combined with the inventory |
| Two-node Onyx4 (`hinv`, public forum) | IO9 `030-1771-005` rev A on module `001c12`, widget 15; eight 700 MHz R16000 (four revision 2.1, four 2.2), 4 MiB L2 each, 16 GiB split equally | established |
| Prototype rebuilt as Onyx4 with a G2N (PROM `hinv` 2020, `hinv -vvvm` 2021, public forum) | Module `001c01`: IP59_4CPU `030-1989-003` rev C (serial `NWN315`), four 1 GHz R16000 revision 3.0 as CPUs 0 to 3 with 16 MiB secondary cache each, eight 1 GiB DIMMs (8 GiB), `2U_INT_53` `030-1809-003` rev B at widget 15, IO9 `030-1771-006` rev A (serial `MTW011`) at `/IXbrick/xtalk/15/pci-x/0/1/ioc4`. Module `001c02`: IP59_4CPU `030-1989-003` rev D (serial `RPV539`; the owner calls it the node board installed in the G2N), `CGbrick` interface `030-1809-003` rev B at `/hw/module/001c02/CGbrick/xtalk/15`, four 1 GHz R16000 revision 3.0 as CPUs 4 to 7, eight 512 MiB DIMMs (4 GiB). Both modules print Hub revision 2 at 200 MHz and IP35 PROM 6.210. The listing shows IOC3/IOC4 serial ports `tty3` to `tty6` and does not say which carries the console or whether any reaches the L1 connector. The 2020 PROM inventory prints Bedrock revision 2 at 200 MHz on `001c01`, Bridge revision 3 at widget 15 on both modules and crossbar revision 3 on both C-bricks; the 2021 listing prints two "SG2" graphics boards | established; the G2N role is the owner's statement |

PIC revision and widget order on an IP59 IO9: the prototype capture above prints Bridge revision 3 at widget 15 on both IP59 modules, with the IO9 (`030-1771-006` rev A) on widget 15 and no second PIC at widget 11 (established; the listing prints the PIC under its older name, Bridge, and does not print a part number or head). The IP59 PROM reads its own chip's identification word like the IP53's, so no widget-order difference between IP53 and IP59 boards follows from the captures; whether an IP59 board has any PIC other than the IO9's is not shown (unknown; a verbose PROM capture of the crossbar scan on an IP59 board would show the links).

The CGBRICK Bridge is at widget 10 in the eight-node capture and at widget 15 in the prototype capture. The two layouts come from different systems; neither transfers to the other. The PROM's `pci id` labels differ per module and name no PIC head.

Neither the eight-node nor the two-node capture says which modules are the host and which a G2N, and the CGBRICK label alone does not say G2 or G2N. The cable endpoints, port numbers and any router are not in any capture.

## Unknown, and what would settle it

| Item | Route |
|---|---|
| Which captured module is host, G2 or G2N | an inventory with L1 and module identity for a known G2-only and a known G2N configuration, with the cabling recorded |
| Host node-board and IO9 assembly in a stock Onyx4 | an unmodified host inventory with part numbers |
| Whether widget 10 or 15 is the stock graphics-brick bridge widget | the same G2 and G2N inventories |
| How PROM 6.210 tells a G2 (XIO, no CPU) from a G2N (NUMAlink, CPUs) | a read of the discovery path; the entry vectors were looked at in the PROM but no discovery routine was identified (not re-read here) |

## Sources

- SGI, *Onyx4 UltimateVision User's Guide*, 007-4634-002, printed pp. 1-2, 6, 14-23, 70.
- SGI, *UltimateVision Graphics Porting Guide*, 007-4297-001, printed pp. 7-9.
- Published captures: an eight-node Onyx4 boot and inventory on a public forum (thread 16728909, 2014); a two-node Onyx4 inventory (public forum thread 16725354); a prototype-to-Onyx4 conversion thread with 2020 and 2021 inventories (public forum thread 2263).
- Related pages: [onyx350-fitment.md](onyx350-fitment.md), [onyx4-ati-graphics.md](onyx4-ati-graphics.md).
