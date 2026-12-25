# SHub 2 PROM: how I/O behind a TIO is found, and what a model must show it

Question. An Altix 4700 node reaches the EFI shell under the stock SHub 2 PROM with an empty "Altix IO Topology Information"
table and no devices. What must a model add for the PROM to find a base I/O blade, attach its bridges and publish a disk?
The image is `shub2snprom.bin` of snprom 10.54 (SAL 1.54, sha256
`3ea833181fda8968a5297043f2260d2fc255983ecca1d418292ee008b5e2c793`, flat at `0xff400000`). This page collects the answers and
links the page that carries each derivation. Addresses on linked pages that say they were not re-derived keep that status.

Labels: **established** (read in the listing or a named page), **inferred** (reason given), **unknown** (route given). No
value here is a hardware reset value.

## The blade is found over NUMAlink, not through the SHub's XIO port

- **A TIO is a NUMAlink node (established).** The crawl follows each network port that passes the PROM's port test, reads
  the far chip's identification word through the SHub's vector engine and counts part `0x4422` as an "iochipset"
  ([one directly cabled TIO](../../../devices/shub/shub2-numalink-neighbour.md)). With nothing cabled the port test fails, the
  console prints `shub2_port_status: ... failed` for NI0 and NI1 and `Found 1 objects (1 chipsets, 0 routers, 0 iochipsets)`,
  and no bridge or bus record is ever built. That the empty topology table follows from this is inferred: the table prints the
  PROM's bus records.
- **No XIO scan of the SHub (inferred).** The SHub 2 image holds no immediate and no aligned 8-byte table entry for the I/O
  interface registers at offsets `0x40_0100` to `0x40_04ff`. The SHub 1 image of the same build holds both (99 words in that range,
  the first at `0xffc07600`, and immediates such as `0x40_0198`). Its SHub 2 interrupt allocator also refuses to
  serve a bridge: the provider method at `0xff569960` prints "Unexpected Shub2 provider call" and halts
  ([bridge interrupts](../../../devices/tio/bridge-interrupts-prom.md#the-call-established)). An offset computed at run time
  would escape the search.

So there is no SHub 2 "TIO attach register". The registers that decide whether a TIO exists are the SHub's network-interface
link block and its vector engine.

### What the SHub is asked, in order (established)

Offsets are in the node's own window; the
[neighbour page](../../../devices/shub/shub2-numalink-neighbour.md#the-contract-for-a-directly-cabled-tio) has the address
forms and the full table.

| # | Access | Value for a cabled TIO on NI0 |
|---|---|---|
| 1 | port test per port n: `0x5000_0048 + 0x2000 n`, `0x5000_0000 + 0x2000 n`, `0x5000_1040/1050/1060/1070 + 0x2000 n` | bit 35 clear; low nibble `0xe`; bits 22:16 non-zero. Any other nibble means the port is down |
| 2 | vector request: `0x1007_4100` (status), `0x1006_7080` (command), `0x1006_7000` (write data), `0x1006_7100` (route), `0x1007_4000` (read data) | command idle (bit 63 clear), then a reply with status bit 63 set, the request's id and address echoed |
| 3 | first vector read: offset 0 of the far chip, route `1` | part `0x4422` in bits 27:12, revision 31:28, bit 56 = the TIO port the cable is on |
| 4 | vector reads of `0xd000_0048 + 0x2000 n`, `0x901d_0080`, `0x901d_0188`, `0x901d_0100`, then the TIO's port test (`0xd000_0000` low nibble **9**) | as the neighbour page's rows 11 and 12 |
| 5 | four controller requests about the TIO's module through `0x9003_8000` to `0x9003_8180` | see below |
| 6 | a second crawl step, route `0x11`, out of the TIO and back to the SHub | must be answered |
| 7 | numbering and table distribution by vector write, then `0x9006_0e80` gets the node number (1 by default, inferred) | storage |

### First direct accesses once the TIO is numbered (established)

Taking the node-number split V (read from `0x2_2011_0000`) as 0, and TIO node 1:

| Address | What | Model value |
|---|---|---|
| `0x8000_0140_8000_0000` | chip identification, chiplet 1 | `0x4422` in bits 27:12 |
| `0x8000_0140_9006_0700`, `..._901c_0000` | first early-init stores | storage; the counter must advance |
| `0x8000_0100_0000_0000 + n * 0x1000_0000` | corelet n's identification word, n = 0 to 2, 4-byte load | see below |
| `0x8000_0140_b000_be18` | FPGA-port test for corelet 3 | not `0xf` |

The order of the early and late init stores is on [the TIO PROM page](../../../devices/tio/prom-access.md#order-of-events-established-unless-marked).

### Empty corelets (established for the PROM, unknown for hardware)

- Corelets 0 to 2: any word whose part (bits 27:12) is not `0xe000`, `0xe010` or `0xe020` is skipped by the bring-up
  (`0xff4cc146`), and the widget scan (`0xff56cc50`) finds no registry entry for it. Return 0; `0xffff_ffff` also matches
  nothing.
- Corelet 3: the word at `0xb000_be18` must have a low nibble other than `0xf`
  ([the scan](../../../platforms/sn2/altix-4700-io-chain.md#the-lookup-and-who-runs-it-established)). Return 0, not all ones.

### The controller behind the TIO

The PROM asks the TIO's system controller over the word mailbox at `0x9003_8000 + 0x80 i`
([registers](../../../devices/shub/shub2-router-discovery.md#9-tio-mailbox-registers), established). A mailbox that never
answers halts the calling processor during discovery (established for the code).

| Request | Reply needed | Label |
|---|---|---|
| `0x0013` | status 0, two integers: the blade's slot, and the board type `0x0300` for a base I/O blade | request and reply form established ([board type](../../../platforms/sn2/altix-4700-io-chain.md#e1-what-the-ia-blade-reports-to-the-prom)); `0x0300` for this blade inferred |
| `0x0003`, `0x000e`, `0x0009` | the module's rack and bay, slab, partition | established that they are sent |

The partition byte the PROM stores in the TIO's pushed data (bits 15:8 of `0x901d_0100`) must equal byte 5 of the local
node's record, or the TIO's later set-up at `0xff42c980` does not run (established on the neighbour page). Where the local
byte comes from is unknown; answering `0x0009` with the same number on the node's link and the TIO's is the obvious model
(inferred).

## Bridges, configuration space and bus numbers

- **Which bridge (inferred: TIOCP).** Board type `0x0300` is on the TIOCP accept list and not on the TIOCE path
  ([I/O chain](../../../platforms/sn2/altix-4700-io-chain.md#the-accepted-values-decoded-established-as-constants-the-product-readings-are-inferred)),
  and a certified 4700 lists "2 64-bit/133MHz PCI-X" ([SUSE bulletin 92466](https://suse.com/yes/92466.htm)). A corelet is
  attached as a TIOCP when its identification word has part `0xe000` or `0xe010` and manufacturer `0x24` (established).
- **PCI-X register writes at attach (established):** [the attach page](../../../devices/tiocp/prom-attach.md). No read is
  compared with a reset value.
- **Configuration windows (established),** offsets from the corelet window: type 0 at
  `0x21000 + 0x1000 * d + 0x100 * f + reg` for bridge device d = 0 to 3; type 1 by storing `bus << 16 | device << 11` to
  `+0xc8` and accessing `0x28000 + 0x100 * f + reg`. The OS sees bridge device d as PCI device d + 1
  ([the storage contract](../../../devices/tiocp/storage-contract.md#order-of-accesses-to-the-bridge-and-to-a-disk-controller-behind-it)).
- **Memory windows (established):** PCI memory BARs are placed in `0x70_0000` to `0x3ffe_ffff` and reached at corelet
  window + `0x4000_0000` + PCI address, which lies beyond the 256 MiB small window and so needs a TIO big-window (ITTE)
  entry.
- **Bus and segment numbers (established):** the PROM gives each new module-and-slab key a block of 16 and adds a per-board,
  per-corelet base ([the table](../../../devices/tiocp/prom-attach.md#the-bus-base-per-board-type-and-corelet-established)).
  For board type `0x0300` the base is 1, 2 and 3 for corelets 0, 1 and 2, so the first blade's corelet 0 is number 1. With
  PCI domains that number is the segment and the bus is 0.
- **PCIe (TIOCE).** The widget scan attaches it, and the PROM presents a host bridge with one virtual bridge per port
  ([G1](../../../platforms/sn2/altix-4700-io-chain.md#g1-how-a-tioce-is-found-and-attached)). Its configuration addresses
  were not read (unknown; route: the accessors from `0xff589d50`). A base I/O boot does not need it.

## What the base I/O blade (IA2) carries

SGI's guide gives the blade's connectors: one or two disks, a DVD drive, two half-height PCI/PCI-X slots, two Ethernet
ports, one SAS/SATA port and four USB ports (007-4823-003 printed pages 17 and 60). The chips come from two other sources: a
SUSE certification of one 4700 ([bulletin 92466](https://suse.com/yes/92466.htm), SLES 10 SP1, PROM 1.38), which does not
say which blade each device sits on, and the guide's `lsiutil` sample from an IA2 blade (007-4823-003 printed pages 18 and 19).

| Part | PCI id | Label |
|---|---|---|
| SAS controller: LSI SAS1068, revision B0 | `1000:0054` | established for the part (guide, bulletin); id from `pci.ids` 2026.10.01 |
| Ethernet: two Broadcom BCM5704S ports (driver `tg3`), one dual-function part | `14e4:16a8` | established that a certified 4700 has them (bulletin); inferred that they are the blade's two ports and one chip |
| DVD: Silicon Image SiI 0680 IDE | `1095:0680` | established for the part (bulletin); inferred that it is the blade's DVD bridge |
| Optional 2D graphics card: ATI FireMV 2200 PCI in a slot | not looked up | inferred (bulletin lists the card; guide page 16 draws a 2D card in the blade) |
| USB host | unknown | the guide prints four ports only; NEC uPD720101 is what the Altix 330 carries |
| IOC4 | none expected | inferred: the bulletin lists no `sgiioc4` or IOC4, and the console runs through the system controller |

The subsystem ids of these parts on SGI's blade are unknown. The PROM's own EFI drivers bind them as follows (established
from the driver images in FIT entry 14): `drv_lsisas.efi` accepts `1000:0054`
([its PCI tests](efi-lsisas.md)); `drv_b57undi64.efi` has device table entries for `14e4:16a8` with subsystem
`14e4:16a8` and for `14e4:1648` with any subsystem. The archive holds no IDE or USB driver.

**Where they sit (inferred).** The sample names the controller `01/00/01/0`, which reads as segment 1, bus 0, device 1,
function 0. That is corelet 0's base number for board type `0x0300` with PCI domains on, and bridge device 0. For this board
type the PROM marks devices 0 to 2 valid on corelet 0 and devices 0 and 1 on any other corelet
([slots from the board type](../../../devices/tiocp/prom-attach.md#tiocp_attach-0xff569f40-established), mask meaning
inferred). Which positions the Ethernet, IDE and USB parts and the two slots take is unknown; a 4700 `lspci` or the EFI
`pci` command on real hardware would settle it.

**Smallest model for a Linux login on a SAS disk (inferred):** one TIO on NI0, its controller answering board type `0x0300`,
a TIOCP on corelet 0, and an LSI SAS1068 at bridge device 0. The other parts can be absent: an empty configuration window
returns `0xffff_ffff`.

## Interrupt routing from the TIO to the SHub

The derivation is on [the bridge interrupt page](../../../devices/tio/bridge-interrupts-prom.md). A bridge behind a TIO
never writes a SHub register: it writes a slot register of its own TIO, and the TIO turns that into an interrupt for a
processor (the address and layout are established for the PROM; the delivery is inferred).

| Item | Value | Label |
|---|---|---|
| Who allocates | the PROM's `SN_SAL_IOIF_INTERRUPT` (`0x0200004a`), through the TIO provider (`0xff59b0d0`) | established |
| Slot n = 0 to 7, target | TIO `0x9000_1080 + 0x100 n`: NASID in bits 63:50, processor id in bits 19:4 | established |
| Slot enable | TIO `0x9000_1800 + 0x80 n`, must read 0 while the slot is free | established |
| Address the bridge writes | `tio_nasid << 40 \| 1 << 38 \| 0x9000_1000 + 0x100 n` | established |
| TIOCP storage | `cp_int_addr[line]` (`+0x130 + 8 line`): vector in bits 63:56, the address in bits 53:0; the line's device in `cp_int_device`, its enable in `cp_int_enable` | established |
| Line for bridge device d | INTA on line d, INTB on line (d + 4) & 7 | established in the listing; that the argument is the PCI pin is inferred |
| Vectors | bridge errors `0x33`, TIO errors `0x36`, device interrupts `0x3c` to `0xe6` | established |
| What the TIO is also given | `0x9000_0300`, `0x9000_0480`, `0x9000_0500`, `0x9000_0980` (its own error interrupt and vector `0xe9`) | established (writes), inferred (meaning) |

**Model behaviour (inferred).** A bridge store to slot n's address, with the slot enabled, raises the vector from the
bridge's address register on the processor named in the slot, as the same interrupt message a SHub sends. What the store's
data carries on hardware is unknown.

## Where a runtime trace should look

Addresses are in the SHub 2 image at its load address. None of these has been run; the expected values are what the
reading above predicts.

| Address | What it is | Settles |
|---|---|---|
| `0xff4690b0` | port test on the SHub | returns 1 for NI0 when the TIO's cable is modelled, -1 otherwise |
| `0xff44e170`, `0xff44f540` | one crawl step and its chip-word check | that the step toward the TIO reads part `0x4422` |
| `0xff46e2c0` | TIO advertisement and identity | which controller requests run and whether the pushed data reads back with low byte `0x6c` |
| `0xff42c980` | per-TIO node set-up | that its partition byte compare passes and the TIO's early init (`0xff4e0150`) runs |
| `0xff4cc2d0` | TIO bring-up | "No TIO lboard" must not print; the load at `0xff4cc146` should return `0x24 << 1 \| 0xe000 << 12` plus a revision on corelet 0 |
| `0xff4cc5c0` | board type query, return value | `0x0300`; `0xffff` means the controller did not answer |
| `0xff569f40` | TIOCP attach | it runs once per TIOCP corelet and its argument's widget number is 0 |
| `0xff58f3e0` | bus base, return value | 1 for board type `0x0300`, corelet 0 |
| `0xff54e770` | bus and segment numbering | segment 1 and bus 0 (PCI domains are on at boot, [the PCI buses](efi-shub2.md#the-pci-buses-who-builds-them-how-segments-are-numbered-what-0x02000056-needs)) |
| `0xff55a730` | per-device probe | the vendor word read at `0x21000 + 0x1000 d`; `0x0054_1000` at d = 0 |
| `0xff59b0d0`, `0xff59a3c0` | interrupt allocation | the slot, processor id and irq given to the SAS controller |
