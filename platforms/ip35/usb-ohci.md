# IP35: the USB OHCI controller on the Origin 300, Onyx 300, Fuel, Origin 350 and Tezro

Question. Which OHCI USB host controller does each IP35 machine carry, where does it sit behind the bridge, how does its interrupt reach the Hub, how many ports and connectors does it drive, what do IRIX and the PROM do to it that the OpenHCI specification does not say (power switching, over-current, byte order through the bridge, workarounds), and where do the Fuel and the Tezro or Origin 350 differ?

Method. IRIX 6.5.30 IP35 kernel objects (`usb.a` members `usb_irix.o`, `usb_ohci.o`, `usb_hub.o`, `usb.o`; `xbridge.o`, `pciio.o`) read as in [the driver page](../../software/kernel/ip35/usb-ohci-driver.md); the public 6.5.7 source for the PCI layer's flag meanings and the Bridge interrupt rule; the IP35 PROM 6.210 (CPU segment, address = `0x1fc00000` plus the offset, payload SHA-256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`); the shipped online user's guides (Origin 300 007-4365-002, Onyx 300 007-4509-002, Fuel 007-4480-001) and the PDF guides for the Origin 350 (007-4566-001), Onyx 350 (007-4632-001) and Tezro (007-4643-003); published `hinv` listings and OpenBSD boot logs; public OpenBSD `sys/arch/sgi/xbow/xbridge.c`. Nothing was run and no hardware was read. The IRIX 6.5.7 source tree holds no USB driver, so the setup rows are from the shipped objects. Grades: **established**, **inferred**, **unknown**; a reading of shipped code is a software expectation of the hardware, not a measurement.

## Answer

| # | Question | Answer | Grade |
|---|---|---|---|
| 1a | Origin 300 and Onyx 300 (IO-8 board) part | AT&T/Lucent two-port OHCI, vendor `0x11c1`, device `0x5802`, PCI revision `0x10`; widget 15 (XBridge head F), bus 0, device 5, function 0 | established (two OpenBSD logs, 2009 and 2014; IRIX `hinv` adapter lines `vendor 0x11c1, device 0x5802, PCI slot 5` in several Origin 300 listings). Onyx 300 uses the same board: inferred (same compute module and I/O board, no Onyx 300 listing prints the ids) |
| 1b | Fuel (IP34) part | two variants seen: Lucent `11c1:5802` (an IRIX `hinv` of an IP34 `030-1707-003` revision G; the Fuel guide names a USS-312, which is the Lucent part) and OPTi FireLink 82C861 `1045:c861` rev `0x10` (OpenBSD, and a package marked so on an IP34 `030-1707-005` revision B). Both at widget 15, bus 0, device 5, function 0 | established per observation; which boards carry which: **unknown** beyond the two named revisions |
| 1c | Origin 350 and Onyx 350 IO9, behind a PIC | two OHCI functions (0 and 1) printed at "pci id 2" of widget 15, bus 0 in one IRIX listing; vendor, device and revision not printed. Under the PIC's offset by one, logical device 1. The two-function shape is the NEC µPD720101's two OHCI cores | listing established; logical device 1 inferred; NEC identity **inferred**; revision unknown |
| 1d | Tezro | no onboard OHCI seen on the IO9 head: "pci id 2" there is a PCI-to-PCI bridge on five postings. USB is an optional PCI card (guide); one capture shows a NEC OHCI function on head 1 slot 3 | established for the postings and the guide; whether the IO9 carries a USB function behind that bridge: **unknown** |
| 2 | Interrupt pin and routing (IO-8, Fuel) | single-function part, INTA; XBridge input = the device number, so input 5 (B and D would go to 1). The IRIX driver allocates for the pin it reads from configuration byte `0x3d`. OpenBSD prints "irq 5" on all three captures; the Hub-side vector is a run-time assignment (59 in the 2014 log) | input 5: software expectation, the number OpenBSD derives from the pin it reads and the device number (an odd pin gives the device number), printed on all three captures; IRIX uses the same rule; delivery through input 5 is shown only on the OPTi Fuel (a USB keyboard attached and detached, a mass-storage stick used). Pin A inferred (nothing printed it, A and C both give input 5) |
| 2b | Interrupt, IO9 | function 0 INTA and function 1 INTB, by the same rule with logical device 1: inputs 1 and 5 | inferred (software rule plus the NEC pin order); not observed |
| 3 | Ports and connectors | Lucent part: two root-hub ports (data sheet reset word `0x10000902`). Origin 300 rear panel: "USB ports 1 and 2", two 4-pin type A, for a keyboard or mouse; a third type B "USB L1 port" belongs to the L1 controller, not this controller. Onyx 300: keyboard and mouse plug into the compute module's USB connectors (shipped USB keyboard and mouse). Fuel: two USB-A ports on the USS-312 (32-bit, 33 MHz PCI) and a USB-B port "used only for system maintenance"; the Fuel's keyboard and mouse are PS/2. Origin 350: none (two PS/2 ports on the daughtercard). Tezro: none onboard (PS/2 on the daughtercard); USB-A only on an optional card | connectors established (guides); two ports on Lucent established (data sheet); NDP of the OPTi and IO9 parts unknown |
| 4a | Power switching, over-current | IRIX writes `HcRhDescriptorA` `0x900` (per-port power switching and per-port over-current reporting, power-good time zero) and `HcRhDescriptorB` `0xffff0000` (all ports power-controlled, none non-removable); clears every port's power at start, then sets it per port, waiting up to 1 s for the power bit; handles root-hub and per-port over-current change interrupts by clearing and reporting them, not by touching port power | established for IRIX's accesses ([driver page](../../software/kernel/ip35/usb-ohci-driver.md)); PROM: unknown |
| 4b | Byte order | PIO: 32-bit accesses only, `PCIIO_WORD_VALUES`, base address register 0. DMA: HCCA, endpoint and transfer descriptors with no endian flag (command stream); control setup packets and data stages and interrupt data byte stream plus data stream; no mapping call was found for bulk or isochronous buffers. IRIX never swaps a descriptor word in software | flags established; end-state inferred (with no endian flag the Bridge provider keeps the Device swap bits as they were); direct versus translated path and the bulk and isochronous buffers **unknown** |
| 4c | Workarounds | (i) vendor `0x11c1`, device `0x5801` or `0x5802` on a bridge: IRIX sets the bridge's PCI retry hold field to 4 and a Hub `ixtt` field to `0x4e20`; OpenBSD does the retry hold part with a note that the USS-302 and USS-312 need it. (ii) OPTi `1045:c861`: IRIX and the PROM both force configuration byte `0x52` to 6. (iii) IRIX attaches by class code `0x0c0310`, takes no part from the legacy registers (maps only `0x94` bytes) and does not hand over the interrupt-routing ownership bit | established (code); causes unknown |
| 5 | Fuel versus Tezro and Origin 350 | see the section below | |

## Per machine

### Origin 300 (IP35, IO-8) and Onyx 300

- Two published OpenBSD boots of an Origin 300 (2009-11-23, 500 MHz R14000; 2014-02-12, OpenBSD 5.5-beta) print `ohci0 at pci0 dev 5 function 0 "AT&T/Lucent USB 2-port" rev 0x10: irq 5, version 1.0, legacy support`, then `usb0 at ohci0: USB revision 1.0` and a root hub `uhub0` "AT&T/Lucent OHCI root hub" rev 1.00. The same head carries the QLogic ISP12160 at device 1 (irq 1) and the IOC3 at device 4; the 2014 log prints a 33 MHz bus for widget 15 and 66 MHz for the head at widget 14 ([head E page](origin300-head-e-option-slots.md) for what sits there). The 2014 log attaches the root hub without error. The 2009 log ends in an unrelated root-mount panic. (OpenBSD sgi list, messages of those dates.)
- IRIX `hinv` lists `adapter USB (OHCI interface), (pci id 5)` and `USB controller: type OHCI`, and the PROM's `arcshinv`/`hinv` adapter lines print `PCI Adapter ID (vendor 0x11c1, device 0x5802) PCI slot 5` in a 24-processor Origin 300 listing and a mixed Origin 300, Origin 350 and Onyx4 listing; an 8-processor listing prints the USB adapter line without ids.
- Connectors: Origin 300 User's Guide 007-4365-002, chapter 1 "Rear Panel I/O Ports and Features" and appendix B: "USB ports 1 and 2", type A, "can connect to auxiliary equipment such as a keyboard or a mouse"; the separate "USB L1 port" (type B) "connects the server's L1 controller to an L2 controller". The guide's rear-panel list for the Origin 300 (chapter 1) has no PS/2 connector. Onyx 300 User's Guide 007-4509-002, chapter 2: "You can plug the keyboard and mouse directly into the USB connectors of an Onyx 300 compute module", with a shipped 101-key USB keyboard and a three-button USB mouse; its example hardware paths `/hw/module/001c13/Ibrick/xtalk/15/pci/5/usb/1/1/keyboard` and `.../usb/1/2/mouse` put the keyboard on root-hub port 1 and the mouse on port 2 of the controller at PCI slot 5. SGI's own USB keyboard and mouse used these ports (established as printed).
- The PROM's component graph for the board lists the controller as the type 34 component (OpenBSD prints a Fuel's widget 15 components as types 5, 37, 6, 34: bridge, SCSI controller, IOC3, USB; the IRIX 6.5.30 header `klconfig.h` names type 34 `KLSTRUCT_USB`).

### Fuel (IP34)

- Two variants are on record, both at widget 15, bus 0, device 5. A Fuel R14000 500 MHz (IP34 `030-1707-003` revision G, PROM 6.124 then 6.170 on its console) lists `PCI Adapter ID (vendor 0x11c1, device 0x5802) PCI slot 5` and shows the notice "pcibr_attach: /hw/module/001c01/Ibrick/xtalk/15/pci Bus holds a usb part - setting bridge PCI_RETRY_HLD to 4" followed by "Setting hub ixtt.rrsp_ps field to 0x4e20" on its IRIX 6.5.22 console (the two lines the Lucent branch of `xbridge_attach` prints). A 600 MHz R14000 Fuel with 4 MB of secondary cache (OpenBSD, 2009-04-20 and 2009-05-03) shows `ohci0 at pci1 dev 5 function 0 "Opti 82C861" rev 0x10: irq 5, version 1.0, legacy support`; a USB keyboard and a mass-storage stick worked there (OpenBSD developer story, part 5). A published photograph of an IP34 `030-1707-005` revision B board shows a package marked "OPTi FireLink 82C861" near the rear connectors. See [the OPTi page](../../devices/opti_82c861/README.md).
- Interrupt: input 5 in both variants' OpenBSD logs (the Lucent Fuel was not booted under OpenBSD in a retained log; its input follows from the rule: inferred).
- Connectors: Fuel Hardware User's Guide 007-4480-001, appendix A "USB Ports": "two USB-A ports ... connected to a USS-312 USB controller, which uses a 32-bit, 33-MHz PCI interface", low and full speed; a USB-B port exists "used only for system maintenance". The same appendix says the workstation "uses keyboards and mouse devices that are PS/2-compatible", so SGI's standard Fuel keyboard and mouse are PS/2 and the USB ports take other devices. The guide names a USS-312 and does not mention the OPTi part.

### Origin 350, Onyx 350 and Tezro (IO9 behind a PIC, widget 15)

- An IRIX `hinv` of a system whose interface board is an IO9 on a PIC (one Origin 350 family listing with CG-bricks; it prints "IXBRICK Bridge ... ASIC BRIDGE Rev 3, (widget 15)") shows IOC4 at pci id 1, `USB (OHCI interface)` at pci id 2 function 0 and again at function 1, the SCSI controller at 3 and the gigabit Ethernet at 4. The same board family on the Origin 350 captures places the logical devices one below the printed ids ([IO9 page](../../questions/ip35-io9-pci-wiring.md)): the USB functions are logical device 1.
- On a Tezro the printed pci id 2 of widget 15 head 0 is a TI PCI-to-PCI bridge (`104c:ac28`) in five postings, so no OHCI function is listed there ([Tezro bridge page](../../questions/tezro-ti-bridge.md)). The Tezro guide 007-4643-003 (PDF pages 110 and 154) lists USB only as an optional USB PCI card (and as required for the dual-user option), the keyboard and mouse on the IO9 daughtercard being PS/2. One Tezro capture shows a NEC OHCI function on head 1 slot 3.
- Origin 350 User's Guide 007-4566-001, Table 3-1 (PDF page 137): "USB type A ports: 2 ... to connect keyboard and mouse" for the Origin 300 column and "None" for the Origin 350 column, with "2 PS/2 ports" for the Origin 350 only; the compute module keeps a type B USB L1 port. The Onyx 350 guide 007-4632-001 (PDF pages 30 and 48) lists a four-connector USB keyboard and mouse PCI card as standard, and says the keyboard and mouse go to "the USB connectors of an Onyx 350 compute module".
- The IO9's two USB functions therefore have no connector on any guide's panel list. What they drive (the L1 controller's USB link is a separate USB-B device, not a PCI function) is **unknown**.

## What IRIX and the PROM do, in short

The full account, with addresses, is in [the driver page](../../software/kernel/ip35/usb-ohci-driver.md). For a driver author:

1. Reset the controller (`HcCommandStatus` = 1), wait 10 microseconds, write `HcControl` = 0, wait 10 ms, point `HcHCCA` at the communication area, write `HcControl` = `0x3c`, set `FSLargestDataPacket` from the frame interval by the specification's formula, set `HcPeriodicStart` to nine tenths of the frame interval, move to operational, wait for the frame number to run, clear all pending interrupts and enable `0xc000001b`.
2. Root hub: write descriptor A `0x900` and B `0xffff0000`, clear all port power, enable the status-change interrupt, then power ports one at a time (set port power, wait for it to read back).
3. Give the controller 32-bit register access through base address register 0, memory with no endian flag for the communication area and descriptors, and byte-stream memory for control and interrupt packet data.
4. Before any of it, on a bridge that carries a Lucent part, raise the bridge's PCI retry hold field to 4.

## Where the Fuel differs from the Tezro and Origin 350

| | Fuel | Origin 300 / Onyx 300 | Origin 350, Tezro (IO9) |
|---|---|---|---|
| Bridge | XBridge, widget 15, 33 MHz bus | same | PIC (printed revision 3), widget 15, bus 0 |
| Controller | Lucent `11c1:5802` or OPTi `1045:c861`, one OHCI function | Lucent `11c1:5802`, one function | two OHCI functions on Origin 350 (vendor not printed, NEC-shaped); none listed on a Tezro head 0 |
| Device number | 5 | 5 | logical 1 (printed 2) on the Origin 350; PIC counts devices from 1 |
| Interrupt | input 5 | input 5 | inputs 1 and 5 inferred (two functions) |
| Rear connectors | two USB-A (plus USB-B for maintenance) | two USB-A (plus USB-B for the L1) | none; PS/2 only. Tezro: optional USB card |
| Keyboard and mouse | PS/2 (standard) | USB (shipped Onyx 300 keyboard and mouse) | PS/2 on the daughtercard |
| IRIX bridge change | notice and Hub field only on the Lucent boards | yes | not for these ids (vendor not `0x11c1`) |
| PROM component | type 34 | type 34 | not seen |

## Unknown, and what would settle it

| Item | What would settle it |
|---|---|
| Which Fuel board revisions carry the Lucent and which the OPTi part | more Fuel `hinv` listings with ids and board part numbers |
| The PROM's own OHCI set-up (its USB driver is inside the I/O PROM image) | read that driver's attach and root hub routines, software only |
| What configuration byte `0x52` of the OPTi part does; the OPTi part's `NDP` and reset words | an OPTi data sheet |
| What the `ixtt` field and the retry hold change do for the Lucent part | a Hub II and bridge timeout specification, or a controlled capture |
| The vendor and device of the IO9's USB functions, their revision and the connector they feed | a listing that prints `PCI Adapter ID` for an Origin 350's pci id 2, or a board photograph |
| Whether IRIX's descriptor and data mappings use the direct window or translated maps | read `pcibr_dmatrans_addr` and `pcibr_dmamap_alloc` for the two flag values on an XBridge |
| How IRIX maps bulk and isochronous data buffers (no mapping call in the scheduling routines) | trace where the transfer's buffer address field is filled in; no bulk-class driver is in the USB archive |
| Interrupt pin value and routing of INTB to INTD on the Origin 300 and Fuel boards | a configuration read of byte `0x3d`, or a board net list |

Not yet independently reviewed.
