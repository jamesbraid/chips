# OPTi FireLink 82C861 OHCI USB host controller (some Fuel system boards)

Also written Opti 82C861, OPTi 82C861 FireLink, "the OPTi USB chip" or PCI `1045:c861`; on the Fuel it is the alternative to the Lucent USS-312 (`11c1:5802`). PCI vendor `0x1045`, device `0xc861`. An OpenHCI USB host controller that OpenBSD reports at PCI device 5 of the Fuel's second XBridge head, in place of the [Lucent part](../lucent_ohci/README.md) that other Fuel boards carry. Mode: **no-spec**. No OPTi data sheet is held, so every register fact is the generic OpenHCI 1.0a interface and nothing below is a reset value of this part. The OpenHCI specification is held and used on the Lucent page.

## Short answer

| Question | Answer | Grade |
|---|---|---|
| Identity and revision | vendor `0x1045`, device `0xc861`, PCI revision `0x10` | established (two 2009 OpenBSD boot logs, apparently of the same Fuel on two dates, print "Opti 82C861" rev `0x10`; a 2011 log is a third capture, whose revision print was not recorded here; the same ids appear in the public OpenBSD `pcidevs` and the Linux OHCI quirk table) |
| Placement | widget 15 (XBridge head F), bus 0, device 5, function 0, the same place as the Lucent part on the Origin 300 | established (OpenBSD logs: `ohci0 at pci1 dev 5 function 0`, `pci1` is the head at widget 15) |
| Which Fuel boards | at least a 600 MHz R14000 Fuel with 4 MB secondary cache and an Odyssey graphics board; and a package marked "OPTi FireLink 82C861" on the IP34 board `030-1707-005` revision B in a published photograph. The IP34 `030-1707-003` revision G of another Fuel has the Lucent part. | established for the three observations; the board revision of the OpenBSD Fuels is **unknown** |
| OHCI revision | OHCI 1.0 with the legacy-support bit set. OpenBSD prints "version 1.0, legacy support" from one read of `HcRevision`: the version from the low byte (`0x10`) and "legacy support" when bit 8 reads 1, which OpenHCI Appendix B (printed p. 142) defines as the legacy-support registers being present, at `0x100` to `0x10c`. So the part reads `HcRevision` `0x110` | established (the OpenBSD print) with the decode established from the OpenBSD `ohci.c` and the specification; whether those legacy registers work on the Fuel is **unknown** |
| Interrupt | bridge input 5; the driver prints "irq 5" in the 2009 logs and in a 2011 OpenBSD 4.9-current Fuel log. The interrupt-pin register was not printed. OpenBSD's XBridge rule gives device 5 input 5 only for pin A or C (B and D give input 1), so the pin is A or C; INTA is the single-function value | input 5 is the number OpenBSD derives from the pin and device number (established); delivery is shown by a USB keyboard and a mass-storage stick working on a Fuel with this part; pin A or C inferred from that rule, A from the single-function convention |
| Root-hub ports | the Fuel has two USB-A rear connectors. The OpenBSD logs print only "uhub0 at usb0 \"Opti OHCI root hub\"" with no port count, in 2009 and in the 2011 log; the mass-storage stick attached at "uhub0 port 2", so the part has at least 2 ports | connectors established ([placement page](../../platforms/ip35/usb-ohci.md)); `NDP` at least 2 (established), exact value **unknown** |
| IRIX special case | IRIX and the IP35 PROM both force configuration byte `0x52` of this part to `6` | established (see below); effect **unknown** |

## What IRIX and the PROM do for this part

- **Attach.** IRIX 6.5.30's `usb_attach` attaches by class code `0x0c0310`, so this part needs no table entry to be driven. Its one id-specific step is for `1045:c861`: read configuration byte `0x52` and write `6` when it is not `6` ([the driver page](../../software/kernel/ip35/usb-ohci-driver.md), attach table, step 3; `usb_irix.o` 0x1d4 to 0x254, read in full).
- **PROM.** The IP35 PROM 6.210 CPU segment (address = `0x1fc00000` plus the offset) compares the identification dword `0xc8611045` at `0x1fc48508`. On a match it reads the 32-bit configuration dword at offset `0x50` of the device, and when byte `0x52` (bits 23:16) is not `6` writes the dword back with that byte replaced by `6` (`0x1fc4854c` to `0x1fc485d8`). It gets there after the USB component record is built (the compare at `0x1fc48310` sends this id to that builder first). Established for the block; the PROM's other uses of the id were not followed. The two writes agree. The I/O PROM's stand-alone USB driver lists this id with the Lucent ids under one attach callback ([Lucent page](../lucent_ohci/README.md)); whether it repeats the `0x52` write is unknown (not read, [the driver page](../../software/kernel/ip35/usb-ohci-driver.md), last section), and would be settled by reading that callback.
- **Component record.** The same PROM routine that handles the Lucent id builds the USB component record for this id (type 34, the builder at `0x1fc46470`); see [the placement page](../../platforms/ip35/usb-ohci.md). The OPTi id reaches that builder: the compare at `0x1fc48318` leaves the `0xc8611045` path when the id differs, and for the OPTi id the unconditional branch at `0x1fc48320` goes to `0x1fc484bc`, which calls the builder at `0x1fc484fc` and then tests the same id again at `0x1fc48508` (established, disassembly of the 6.210 CPU segment).
- **No bridge change.** `xbridge_attach` raises the bridge's PCI retry hold interval and a Hub timeout field only for the two Lucent ids; this part gets neither ([the driver page](../../software/kernel/ip35/usb-ohci-driver.md), last section). Whether the OPTi part needs them is **unknown**; OpenBSD does not apply them to it either and a USB keyboard and a mass-storage device worked on a Fuel with this part (OpenBSD developer story, part 5, entries of 2009-05-03).

What configuration register `0x50` to `0x53` holds is not in any held source. Linux has an entry for `1045:c861` in its OHCI quirk table, but its handler only logs that "OPTi workarounds unavailable", and the comment above it, about Apple's driver working around control and bulk list confusion on this chip, is not about a register (Linux `drivers/usb/host/ohci-pci.c` at `db2ddb87143519e20a95aa36c60b36107b736a58`, lines 55 to 66 and 203 to 205). That is a hint that the part has a list-handling erratum; whether the byte `0x52` setting is the fix is **unknown**.

## Not known

| What | What would settle it |
|---|---|
| What configuration byte `0x52` does, and the default the part resets to | an OPTi 82C861 data sheet; a configuration-space dump before and after the PROM's write |
| `HcRhDescriptorA` reset value and exact `NDP` of this part (at least 2) | the data sheet; an IRIX or later OpenBSD log from a Fuel with this part that prints the hub's port count (current OpenBSD prints "N ports with M removable"; the 2009 and 2011 kernels did not); or a read of `HcRhDescriptorA` low byte |
| Which Fuel board revisions carry which part | more Fuel inventories that print vendor and device ids (an IRIX `hinv` lists `PCI Adapter ID (vendor ..., device ...)`), or board photographs with part numbers |
| PCI command and status reset words, BAR size, subsystem ids | a raw configuration read, or the data sheet |
| Whether the OPTi part needs the Lucent retry hold change | the data sheet's PCI retry behaviour; an IRIX log from a Fuel with this part showing the notice absent or present (the code says absent) |

Sources: OpenBSD on SGI story, part 5 ("Hardware galore"), the 2009-04-20 and 2009-05-03 Fuel logs; Miod Vallat's Fuel page, the OpenBSD 4.9-current dmesg of 2011-04-23; OpenBSD `sys/dev/usb/ohci.c` and `sys/arch/sgi/xbow/xbridge.c` (both at `2df91d80c104636deeef8124252ddd5951b55fbf`); OpenHCI 1.0a Appendix B; OpenBSD `sys/dev/pci/pcidevs` at `2df91d80c104636deeef8124252ddd5951b55fbf` (lines 88 and 8856); a published photograph of the IP34 `030-1707-005` revision B board (graphica.com.au, 2021-11, `fuel-system-board-030-1707-005-rev-b-01.jpg`), the package near the rear connectors read as "OPTi FireLink 82C861"; IRIX 6.5.30 `usb_irix.o`; IP35 PROM 6.210.

## Register map

- The operational registers are the OpenHCI 1.0a set, `HcRevision` at offset `0x00` to the last `HcRhPortStatus` (port number NDP; port 1 is at `0x54`, so port n is at `0x54 + 4 * (n - 1)`) (OpenHCI specification, Table 7-1, printed pp. 108 to 109, held in the Library; established for the interface, not for this part). Offsets and fields are the same as on the [Lucent page](../lucent_ohci/registers.md); no OPTi-specific register map is held.
- PCI configuration: vendor `0x1045`, device `0xc861`, revision `0x10`, class code `0x0c0310` (IRIX attaches by that class; established). Configuration byte `0x52` is written by IRIX and the PROM (above). IRIX maps only `0x94` bytes of the memory window, so it never touches the legacy-support registers at `0x100` to `0x10c` that the `HcRevision` legacy bit announces (established).
- Unknown: the rest of the configuration space, and whether this part's legacy-support registers (`HceControl` `0x100`, `HceInput` `0x104`, `HceOutput` `0x108`, `HceStatus` `0x10c`, OpenHCI Appendix B, printed p. 142) follow that layout; would be settled by an OPTi 82C861 data sheet or a configuration-space dump of a Fuel that carries it.

## Reset values

- The specification's reset values apply to a conforming part: for example `HcRevision` resets to `0x10` (Figure 7-1, p. 109) and the controller reset completes within 10 microseconds (7.1.3, p. 112). Which of them this part meets is not shown by any held source.
- Established: IRIX resets the controller and writes `HcControl` to zero before any other write, so it relies on no reset value except the fields it overwrites (see the [driver page](../../software/kernel/ip35/usb-ohci-driver.md#controller-bring-up-in-order-usb_ohci_bus_attach-0x218-to-0x74c-read-in-full)).
- Unknown: the `HcRhDescriptorA` reset value and the exact `NDP` (at least 2: a device attached at root-hub port 2), the PCI command and status words, BAR size and subsystem ids at reset; would be settled by the OPTi data sheet or a raw configuration and register read just after reset on a Fuel with this part.
- Unknown: the reset state of the legacy bit (`HcRevision` bit 8). The `0x110` in the [Short answer](#short-answer) is a read OpenBSD took at attach, after the PROM had run, not a reset value; would be settled by a register read just after reset, or the data sheet.

## Bring-up sequence

- Established, in order: the PROM, when it builds the USB component record, forces configuration byte `0x52` to 6; IRIX attaches by class code, forces the same byte if the PROM did not, then runs the ordinary OHCI bring-up (controller reset, `HcControl` zero, communication area, frame interval fix-up, operational state, interrupt enable, root hub power) on this part exactly as on the Lucent one ([the driver page](../../software/kernel/ip35/usb-ohci-driver.md), same code; the OpenHCI initialization order is in section 5.1.1, printed pp. 38 to 42).
- Nothing OPTi-specific is held beyond the byte `0x52` write. Unknown: whether the part needs any other setup (a power or clock enable, for example); would be settled by the OPTi data sheet, or a configuration-space dump before and after the PROM's setup. A USB keyboard and a mass-storage device worked under OpenBSD on a Fuel with this part, after the PROM's write.

## Interrupts

- Generic OHCI behaviour: a status bit in `HcInterruptStatus`, its enable in `HcInterruptEnable` and the master enable in `HcControl` must all be set for the part to request an interrupt (section 6.5, printed p. 105). IRIX enables writeback done head, scheduling overrun, resume detect, ownership change, unrecoverable error and, later, root hub status change.
- Board: the part is single function, bridge input 5, as the [Short answer](#short-answer) says (established for the number). OpenBSD's rule reaches input 5 from device 5 only with pin A or C, so the pin is A or C; INTA by the single-function convention (inferred).
- Unknown: whether the part's optional system management interrupt (the OHCI legacy interrupt routing) is wired or active on the Fuel; would be settled by the data sheet or a board schematic. IRIX never checks or hands over the OHCI interrupt-routing ownership bit (driver page, bring-up table row 3).

## DMA and descriptor formats

- The part is a PCI bus master that walks the OpenHCI communication area, endpoint descriptors and transfer descriptors (sections 4.2 to 4.4, printed pp. 16 to 35), with 32-bit addresses. Formats are the specification's and not repeated here.
- IRIX allocates them with the same mapping flags for every OHCI part ([the driver page](../../software/kernel/ip35/usb-ohci-driver.md#dma-which-memory-is-swapped)).
- Unknown: whether the 82C861 deviates from the specification's list processing (the Linux Apple note below is a hint of a list-handling difference); would be settled by the OPTi data sheet or a discriminating transfer test on this part.

## Byte order

- The registers are 32-bit and IRIX reads and writes them only as 32-bit words with the bridge's word-values setting; descriptors are written as host words with no endian flag on the communication area, with byte-stream mapping for control and interrupt data ([platform page](../../platforms/ip35/usb-ohci.md), answer row 4b). The flags are established; the byte order they produce at the bridge is inferred. OpenBSD instead sets both swap bits for every device but three. The result is a bridge configuration, not a property of this part, and is the same as for the Lucent part.
- Unknown: whether the 82C861 itself has any byte-order option; would be settled by the OPTi data sheet.

## Error behaviour

- Generic OHCI: transfer, sequence and system errors write a condition code into the transfer descriptor (4.3.1.3.6, printed pp. 23 to 25, and 4.3.3, p. 32); an unrecoverable error raises its interrupt (6.5, p. 105 ff.). IRIX enables that interrupt and retries a failed register access up to 16 times (driver page; the count is read, the retry rule itself was not traced, so inferred).
- Unknown: how the part reports a PCI target or master abort during DMA; would be settled by the OPTi data sheet.

## Timing and ordering

- Generic OHCI: the controller reset is complete within 10 microseconds (p. 112); IRIX waits 10 microseconds after it and 10 ms in the USB reset state before going operational (established, driver page). The first start-of-frame comes within 1 ms of entering operational (section 5.1.2.2, p. 43).
- Part-specific timing is not held (unknown; would be settled by the OPTi data sheet).

## Revision differences

- The two 2009 OpenBSD logs print PCI revision `0x10` (established for what they show; the 2011 log's revision was not recorded). The ids appear in the public OpenBSD and Linux tables without a revision list.
- Unknown: other PCI revisions of the 82C861 and what they change; would be settled by more Fuel inventories that print a revision, or the OPTi data sheet.

## Software expectations

IRIX, the PROM and OpenBSD are covered in [What IRIX and the PROM do for this part](#what-irix-and-the-prom-do-for-this-part) and the [driver page](../../software/kernel/ip35/usb-ohci-driver.md).

## Errata and driver workarounds

- Established: the configuration byte `0x52` write (IRIX and PROM); Linux carries a quirk entry for `1045:c861` that only logs "OPTi workarounds unavailable", its comment describing an Apple driver working around control and bulk list confusion (above); IRIX applies the Lucent retry hold change to the Lucent ids only.
- Unknown: whether the byte `0x52` setting is the fix for that list problem and what it does; would be settled by the OPTi data sheet or a configuration dump before and after the PROM's write. No OPTi errata sheet is held.

## Board wiring

- Placement and interrupt are in the [Short answer](#short-answer): widget 15, bus 0, device 5, function 0, bridge input 5.
- The Fuel guide describes two USB-A ports on a USS-312 (the Lucent part), so the guide does not describe a board carrying this chip; the photographed IP34 `030-1707-005` revision B board shows this package (placement page, [Fuel section](../../platforms/ip35/usb-ohci.md#fuel-ip34)).
- Unknown: how the part's two root-hub ports reach the connectors, power switching and over-current lines on that board; would be settled by a board schematic or the data sheet's port count together with a board photograph with traces.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA and descriptor formats](#dma-and-descriptor-formats) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Not applicable (algorithms, pixel formats and arithmetic): a USB host controller applies no pixel format, and the only computations it performs (USB CRCs and the frame timing counters) are internal and not software-visible beyond the error codes above.

Checklist: complete

Not yet independently reviewed.

## Cold read

Last read at 31e299e75343 on 2026-12-24: 4 gaps fixed, 3 hardware-only, 6 model approximations listed below. Partial: whether the Fuel with an Odyssey graphics board in the Short answer is the OpenBSD story's machine (no inline source, and the Library search was degraded and did not reach that story); and the Linux quirk text for `1045:c861` in `ohci-pci.c` at `db2ddb87143519e20a95aa36c60b36107b736a58`, lines 55 to 66 and 203 to 205 (not re-read: no local Linux tree, and the Library search had no hit).

- No OPTi model: `baseio_build_fuel` puts `lucent-ohci` (11c1:5802) on the rev G board only, so the OPTi id, its PROM `0x52` write and its component record are not modelled.
- Port count: `lucent-ohci` sets `num-ports` to 2; the page leaves the exact `NDP` unknown (at least 2).
- Root-hub reset: the power-on word leaves NoPowerSwitching clear, so ports are power-switched; the page leaves the `HcRhDescriptorA` reset and the board's power switching unknown.
- Legacy registers: the model's `HcRevision` carries the legacy bit but the registers at `0x100` to `0x10c` are not modelled; the page leaves whether this part's follow the OpenHCI layout unknown.
- Interrupt pin: the Fuel build wires device 5 INTA to bridge input 5; the page has pin A or C (inferred).
- PCI status: an unrecoverable error sets Detected Parity in the model; the page leaves the part's PCI error reporting unknown.
