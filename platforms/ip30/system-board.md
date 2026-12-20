# Octane (IP30) system board: bus topology, onboard PCI map, interrupt routes, console path and processor address map

Ratings follow [AGENTS.md](../../AGENTS.md): **established**, **observed**, **software expectation**, **inferred**, **approximation**, **unknown**; "software expectation" marks what a program relies on. This page collects what the other IP30 pages split across the HEART, Bridge, IOC3 and XIO-slot pages. The XIO slot assignment is on [xio-slots](xio-slots.md); the flash on [flash.md](flash.md).

## Topology

The R10000 SysAD bus and the SDRAM connect to HEART. HEART reaches the Crossbow at widget 8; the Crossbow's widget 15 reaches the onboard Bridge. The OCTANE Technical Report (printed p. 2-19) also describes a second Bridge for PCI expansion slots: the optional PCI module carries it on Crossbow port 13 with three slots. **established**. Any dependence of the stock PROM's start-up on the expansion Bridge is **unknown**.

The onboard PCI bus carries QLogic ISP1020 (QL1040B) SCSI controllers at devices 0 and 1, IOC3 at device 2 and the RAD1 audio device at device 3, each at function 0. The public Octane capture reports their PCI revisions as 5, 5, 1 and `0xc0`, and Crossbow, HEART and Bridge as numeric revisions 4, 4 and 3 (OpenBSD 4.3-beta console capture, one measured product population). Whether the retained PROM is compatible with those exact revisions is **unknown**. The owner's Octane2 reports QL1040B revision 2 and RAD inventory revision 12.0 in `hinv`; those are inventory labels, not PCI revision bytes, so the Octane capture's RAD `0xc0` cannot be assigned to the Octane2. The Octane2's IRIX hardware graph puts the first SCSI controller at `/hw/node/xtalk/15/pci/0/scsi_ctlr/0` with its disk at target 1, LUN 0, and a second controller under PCI device 1; that fixes the software-visible paths, not the channel wiring or which bay holds the disk. **observed**. Public Linux `pci-xtalk-bridge.c` (lines 488 to 492 of the pinned tree) assigns the IP30 system-board IOC3 to device 2. **software expectation**.

The captured device 3 has PCI identity `10a9:0005` (OpenBSD calls it "SGI Rad1"). That label does not show it shares the MediaIO RAD board's `0x70` revision or register behaviour. IP30 source facts independently identify the slot, the ID and 32-bit register access through memory BAR 0; the accessed range needs at least `0x2000` bytes of decode, but nothing measures the BAR sizing response. RAD reset values, DMA timing, board GPIO and audio output are **unknown** for this Octane population.

**Widget 15 link reset.** The Bridge is soldered to the system board, so the board presumably wires the Crossbow widget-15 link-reset output to the Bridge's link-reset input. The Bridge specification (section 7.5) says its core reset is driven from the received link reset, with no revision qualifier; it describes revision D, and this machine's Bridge is revision 3 (revision C). **inferred**.

## Interrupt routes

The IP30 source assigns the IOC3 SuperIO interrupt to Bridge interrupt input 4 and HEART vector 16, and IOC3 Ethernet to input 2; it says RAD at device 3 uses no input 3. OpenBSD `xheartreg.h` (lines 91 to 94) and Linux `heart.h` (lines 273 to 287) place vector 16 in HEART level 1, and Linux assigns level 1 to CPU line IP3. **software expectation**. These are source-defined board routes, separate from PCI function numbering. What RAD does with interrupts after guest boot is **unknown**.

## Console path and onboard devices

IOC3's first serial port is the console; the OpenBSD capture shows `com0` at IOC3 offset `0x20178`, and a DS1687 clock behind IOC3 (byte-bus selects 1 and 2). IOC3's PCI subsystem identity on the Octane system board is `0xc304`. The Octane Workstation Owner's Guide (007-3435-004, printed pp. 202 and 203) connects a serial terminal to the first DB9 port; the Octane2 guide (printed p. 148, Table 6-5) assigns a console terminal to serial port 1, one of two PC-compatible DB9 ports. **established**. The captured board also has separate HEART and IOC3 one-wire responders; their records and the PROM's dependency on them are **unknown**. OpenBSD's `ip30_machdep.c` (pinned commit `2df91d80c104`, lines 163 to 182) uses Bridge widget 15, an IOC3 PCI memory offset of `0x500000` behind it, and IOC3 UART A for early serial output. **software expectation**: it shows a public route, not that this board's stock PROM selects serial output with widget 11 empty.

The IP30 IOC3 includes its parallel function: the Octane Workstation Owner's Guide (printed p. 301) specifies an IEEE 1284-C connector; OpenBSD attaches the parallel port on the `030-0891-` frontplane family; the owner's Octane2 with that frontplane reports `plp1` in `hinv`. **established** for the guide, **observed** for the inventory. Arbitrary-pattern readback and an attached printer are specified by neither. Retained public photographs show `TL16PIR552PH` on a revision D board of the `030-1467-` family and on a `030-0887-003` revision F board; the part on the owner's revision B board is unmeasured. **observed** (photographs), **unknown** for the fitted part.

## Processor physical address map

| Range or base | Device | Source |
|---|---|---|
| `0x0ff00000` | HEART processor-interface registers | OpenBSD `xheartreg.h` |
| `0x10000000 + (widget << 24)` | 16 MiB Crosstalk small window per widget | OpenBSD `ip30_machdep.c`; Linux `ip30-xtalk.c` agrees |
| `widget << 36` | 64 GiB Crosstalk large window per widget | OpenBSD `ip30_machdep.c` |
| `0x1fc00000` | the board PROM aperture, in widget 15's small window | derived from OpenBSD `ip30.h` and `ip30_machdep.c` (**inferred**) |
| `0x20000000` | first SDRAM address; below it only a 16 KiB alias of the first RAM ([HEART page](../../devices/heart/README.md#where-ram-sits-and-what-a-32-bit-address-space-reaches)) | OpenBSD `ip30.h` |

All **software expectation**. The physical mapping of the operator-supplied `IP30prom.bin` into the two flash apertures and the erased-byte value beyond its contents are **unknown**.

## Presence of widgets with no graphics board

With no graphics board the live widgets are HEART (8) and the onboard Bridge (15), so a presence word over widgets is `0x8100` (bits 8 and 15). With an SI at widget 11 it is `0x8900`. The `0x8100` and `0x8900` values are arithmetic over the widget numbers, not a register reset value.

## What Octane2 means, and the owner's measured Octane2

The names Octane and Octane2 do not fix the IP30 board, the Crossbow revision or the graphics option; fitted parts and revisions decide behaviour, not the label.

- In 2000 an SGI systems engineer (Library Mail `all:39B750E0.CA1E23C4@brussels.sgi.com` and `all:397C20CE.B79391B7@brussels.sgi.com`) described processor upgrade bundles for both names, said more than 2 GB of memory needs HEART revision F, identified IP30 board `030-1467-001` as accepting 2 GB modules, and separately identified changes on the R12000A SysAD side while saying the HEART-to-SDRAM side stayed the same. These are published technical comments with a personal-view disclaimer, not a board specification. **software expectation** (as the engineer's statement).
- A 2002 SGI engineer's published opinion (Library Mail `all:a1c9qo$1q7u1$1@bongo.munich.sgi.com`) named the newer IP30 board, Crossbow revision 1.4 and VPro graphics as his preferred Octane2 fitment, while saying it was not an official definition. In the same thread an owner reported IRIX System Manager calling an upgraded machine Octane2 even with the older board `030-0887-004` and Crossbow revision 1.3 (Library Mail `all:54c9bda3.0201071658.6f8ee713@posting.google.com`). One reported software label, not proof of a classification rule. **observed** (reported).

**The owner's Octane2** (owner-supplied `hinv -mvv`, 2026-09-26; a read-only network-shell `uname -R` the same day returned `6.5 6.5.30m`, and a fresh `hinv -mvv` matched; the console transport was not tested):

| Component | Reported value |
|---|---|
| Processor | One 360 MHz IP30 R12000, chip revision 3.5, 2 MiB secondary cache |
| Processor module | `PM10360MHZ`, part `030-1590-002`, revision B |
| HEART | Revision F |
| IP30 board | Part `030-1467-001`, board revision B |
| Frontplane | `FP1`, part `030-0891-003`, revision H |
| Power supply | `PWR.SPPLY.ER`, part `060-0035-002`, revision A, listed under `/hw/node/xtalk/15/pci/2` |
| Memory | 256 MiB total; a later PROM read shows one configured 256 MiB bank (bank descriptor 0 `0x81470000`) |
| Crossbow | ASIC revision 1.4; widget-ID word `0x50000001` (revision code 5) read at PROM time |
| SCSI | Two integral QL1040B controllers, revision 2; disk reported as unit 1 on controller 0 |
| Onboard I/O | IOC3 serial ports `tty1` and `tty2`, parallel `plp1`, Ethernet `ef0`, RAD audio revision 12.0 |
| Graphics | A V12 board at widget 11 |

**observed** for that machine. The graphics board was fitted, so the inventory shows nothing about booting without graphics. The inventory does not identify the Bridge's silicon revision or register state, and the Octane capture's Bridge revision 3 must not be borrowed for this machine.

The running IRIX 6.5.30m hardware graph on the same machine lists `CPU type=2 state=0x00000e35` and `FPU type=3 state=0x00000900` through the inventory API (one run, 2026-09-26; user space only). These are the running kernel's inventory words for the fitted R12000 module and FPU, not raw CP0 or CP1 reads. The full PRId and FPU identification words, the sampled reset-mode word, the secondary-cache block size and the silicon variant are **unknown**. The PRId and FPU identification the kernel words imply are **inferred**. The Octane2 Workstation Owner's Guide (007-4207-002, printed p. 148, Table 6-5) assigns the console terminal to serial port 1, one of two PC-compatible DB9 ports. **established**.

**Parallel controller.** The IOC3 parallel function on this board family is the TL16PIR552 profile with a 16-byte FIFO. Two retained public photographs show a `TL16PIR552PH` package beside the clock: one on a revision D board of the `030-1467-` part family, and one (Library `photos/commons/ip30-030-0887-003-rev-f.jpg`) on a board whose silkscreen reads `IP30 030-0887-003 REV F`. The part fitted on the owner's revision B board is unmeasured. **observed** (photographs), **unknown** (fitted part on the owner's board and on other revisions). Wiring, threshold interrupts and test-mode DMA are not established.
