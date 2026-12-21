# Onyx 350: what the guide fixes about the base module, and what published captures add

The Onyx 350 guide (007-4632-001) fixes the base module's role, board, CPU and memory ranges, IO9 slot and graphics connector, while the published captures give one observed board tuple and two different graphics attachments, none of them a stock single-module system.

This page extends [product-configurations.md](product-configurations.md), which already holds the Onyx 350 USB card, factory disk and serial daughtercard facts and the PCI interrupt readings, and [the option connector map](../ip35/pic-option-connector-map.md), which holds the PIC head and device-number joins. It repeats neither. Grades follow [AGENTS.md](../../AGENTS.md): **established** (a printed guide page, or what a published capture literally shows for that machine), **inferred**, **unknown**. Page numbers are the guide's printed pages.

## What the guide fixes (007-4632-001)

| Item | Statement | Grade |
|---|---|---|
| Module roles | Every system has one 2U base compute module, the primary module where the OS resides. An expansion module adds processors, memory and four PCI/PCI-X slots; its IO9 is optional (pp. 47-48, 51) | established |
| Node board | IP53: up to four processors, cache, local DIMMs and a Bedrock (p. 54). No board part number or revision is printed | established |
| Processors | Two or four, 64-bit MIPS. A two-processor module uses one of the Bedrock's two processor interfaces (pp. 48, 57). Base module L2: 4 MB (p. 55) | established |
| Memory | 1 to 8 GiB in two to eight DIMMs. The minimum is two 512 MiB DIMMs, and DIMM slots 0 and 1 are the first bank pair (pp. 48, 55-56) | established |
| PCI | Four PCI/PCI-X slots on two buses. The factory IO9 sits in bus 1, slot 1, the lowest slot (pp. 49, 52, 57) | established |
| IO9 | Carries an IOC4, four serial ports, two PS/2 ports, an internal IDE channel for an optional read-only CD or DVD drive, NVRAM and a time-of-day clock (pp. 57-58). The same pages put three serial ports and both PS/2 ports on the daughtercard, so one serial port is on the IO9 itself (the reading is inferred; the guide does not say which) | established; split inferred |
| PCI ASIC | Figure 3-2 labels a "PIC" ASIC and a PCI riser (p. 53); the text calls it the PCI ASIC and places it on the riser (p. 58). The guide gives no PIC count, revision, widget, head or wiring | established that it is drawn; the rest unknown |
| Console connectors | A DB-9 "L1 console" port connects a system console to the module's L1 controller. "Serial port 0" is a separate DB-9 for serial devices on the compute module. A USB-B "L1" port goes to an optional L2 controller (pp. 49-51, 58, 62) | established; which UART carries the OS console is unknown |
| Rear connectors | Figure 3-6 labels separate XIO and NUMAlink connectors. NUMAlink 3 joins a base module to an expansion module or router at 1.6 GB/s in each direction (p. 62) | established |
| USB card slot | The rear-panel figure puts the four-port USB card in "PCI 4", which is bus 2, slot 2 (pp. 62-63). No PCI ID is printed | established (the label); see [product-configurations.md](product-configurations.md) for the card |
| Graphics-related slot | A separate special slot on the back of the PCI riser takes an InfinitePerformance or digital-media board. It is not the InfiniteReality connection (p. 59) | established |

Whether the Onyx 350 base module is the same assembly as the Origin 350 base module is not stated. Both guides describe an IP53 node board, a Bedrock and an IO9 in bus 1, slot 1 (007-4566-001 pp. 69, 114, 119); the match is **inferred**, and an owner article describing the Onyx 350 as an Origin 350 with added graphics is an owner statement, not a specification.

## One observed board tuple

One published `hinv -mvv` of a six-module Onyx 350 prints, for module `001c01`:

| Part | Printed |
|---|---|
| Node board | IP53_4CPU, assembly `030-2013-001`, revision D |
| Processors | four, 800 MHz R16000 revision 3.0, each with an 8 MiB secondary cache at 400 MHz |
| Memory | 8192 MiB enabled in eight 1024 MiB banks ("Premium"; no DIMM part number) |
| Bedrock | revision 2, 200 MHz |
| Interface board | `2U_INT_53`, assembly `030-1809-006`, revision D, at `/hw/module/001c01/IXbrick/xtalk/15` |
| IO9 | assembly `030-1771-006`, revision A, at `.../xtalk/15/pci-x/0/1/ioc4` |
| Network | `tg0` printed at PCI bus 1, slot 4 |

**Observed** for that machine. A second published capture of the same system (an IR4 configuration, below) prints the same module `001c01` barcodes, so the two are, by inference, one owner's machine at two times and not independent samples. Neither capture says the module is the product's base module: both are six-module systems with a router and expansion I/O. The 8 MiB cache differs from the guide's 4 MB (p. 55); both stay on record, because they describe different things (a supported configuration against one owner's machine).

That capture reports PROM 6.211. It does not show module `001c01` booting alone. The guide describes a 4 MiB cache for its stated base-module configuration, so the captured module's 8 MiB reading has a different scope. The capture lists `tg0` in module `001c01` and public PCI IDs for IOC4, QL12160 and BCM5701 across the complete system, but does not bind every device and function, or any PIC interrupt route, to this module. The user's guide (007-4632-001, printed pages 47, 50 and 53) describes a base module with a factory SCSI disk, a four-port USB PCI card, the IO9 and a serial daughtercard; the capture does not establish which of these belong to `001c01`, and the USB card's PCI identity and wiring, the disk attachment and the daughtercard route are unresolved (unknown). The guide identifies an L1 console DB-9 separate from the IOC4 serial-device ports; no capture shows the electrical route between them (unknown).

Keep three kinds of label apart. The guide's "bus 1, slot 1" is a physical slot. The hinv "PCI slot N" and the PROM "pci id N" are inventory device numbers. `tg0`'s "bus 1, slot 4" is an inventory label too and is not the guide's slot 4. No capture here ties one namespace to another beyond the joins already made in the connector map.

## Graphics: the InfiniteReality connection and two captured attachments

The guide says one base module connects directly to an InfiniteReality pipe through a "Crosstown2" XIO port (pp. 48-49, 53). It gives no widget number, link or credit setting, interrupt destination or pipe-side path. The InfiniteReality4 addendum, 007-4525-001, lists Onyx2, Onyx 3000 and Onyx 300, not the Onyx 350, so its diagrams do not describe this product's wiring (established as the addendum's stated scope).

| Capture | Graphics printed | Grade |
|---|---|---|
| IR4 system, 2021 (`hinv -mv`, `gfxinfo -v`) | `KTOWN2` assembly `030-1593-001` rev H and `GE16-4` assembly `030-1398-002` rev B at `/hw/module/001c01/IXbrick/xtalk/10`, so widget 10 (0xa); `gfxinfo` shows two RM11 boards, DG5-2/TVO and a 1920x1200 channel at 59.94 Hz. The owner says the system was connected to a G-brick with InfiniteReality4 | observed for that system |
| V12 system, 2021 (`hinv -mvv`, `gfxinfo`) | Odyssey `ODY128B1_2`, assembly `030-1909-008` rev B, at `.../IXbrick/xtalk/12` (widget 12), "Graphics board: V12" | observed for that system; the part number conflicts with a sticker reading in an owner's photograph of a Tezro rack enclosure, where `030-1909-008 Rev B` is read as a 2U interface board. One of the two readings is wrong or the number is shared; unresolved |

The two captures show different graphics on the same module barcodes, so they are alternatives; no capture shows both boards at once. That a base module's Crosstown2 port is widget 10 in a stock single-module system is **inferred only** from the IR4 capture and from the Origin 3000 pattern in [graphics-topology.md](../bricks/graphics-topology.md) (a pipe listed under the I/O brick's `xtalk/<n>`, with the cable adding no widget). The V12 at widget 12 matches the Tezro placement in [tezro-widgets.md](../ip35/tezro-widgets.md).

## An Onyx 350 graphics module in a public POD session

A public notes page (retained in the Library; page SHA-256 `a839d88fdd9703e8d5ed03c290282d144c9339302cddbfc7d1912a0e04e77f44`) includes a POD session on the author's Onyx 350 graphics module `001c01`, which the page labels "O350 with V12". Its L1 `env` listing has an ODY fan zone and an ODYSSEY temperature sensor. IP35 PROM 6.210 prints `SN12 Graphics Blade.`, which the PROM's class mapping gives only for L1 type `0x38` (class 2; [the class table](../../software/firmware/ip35/ip35-prom-l1-brick-class.md)). After a reset the same module prints `NVRAM checksum is incorrect: reinitializing.`, finds Odyssey board 0 and prints `Installing Graphics Console...`, the `console=g` path of the PROM's environment reset ([prom-environment.md](../../software/firmware/ip35/prom-environment.md)). Observed for that capture; that the L1 answers `0x38` is **inferred** from the banner (the reply byte is not in the capture), and a revision-identified capture of the request-3 reply or of the L1 `brick` command would settle the byte and its label.

## Unknown, and what would settle it

| Item | Route |
|---|---|
| Fitted CPU speed, cache, DIMM population and board revision of a stock base module | a published `hinv -mvv` of an unmodified single-module system |
| PIC revision, head use, widget and PCI device numbers on the riser | the same listing plus a verbose PROM capture; the guide does not number them |
| Widget, credits and interrupt destination of the Crosstown2 port | read from the PROM and kernel in [graphics-widget-attach.md](../ip35/graphics-widget-attach.md) section 5 (link 10, credit 4, interrupt target the Bedrock's widget id, pinned to one CPU); what stays open is the Bedrock's widget id of a stock module, which needs a verbose PROM capture |
| Which module is the base module in the six-module captures | a capture that labels it, or the owner's own description |
| Which serial port carries the OS console | a PROM console capture of a stock base module |

## Sources

- SGI, *Onyx 350 Visualization System User's Guide*, 007-4632-001, printed pp. 47-59 and 62-63.
- SGI, *Origin 350 Server System User's Guide*, 007-4566-001, printed pp. 69, 114, 119.
- SGI, *InfiniteReality4 Addendum*, 007-4525-001, scope statement.
- Published IRIX `hinv` captures of Onyx 350 systems on two public forums (2021): one six-module system with an IR4 pipe, one with a V12; and an owner article on stacking Onyx 350 modules (2021).
- Related pages: [product-configurations.md](product-configurations.md), [tezro-fitment.md](tezro-fitment.md), [onyx4-fitment.md](onyx4-fitment.md).
