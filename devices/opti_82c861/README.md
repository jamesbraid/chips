# OPTi FireLink 82C861 OHCI USB host controller (some Fuel system boards)

PCI vendor `0x1045`, device `0xc861`. An OpenHCI USB host controller that OpenBSD reports at PCI device 5 of the Fuel's second XBridge head, in place of the [Lucent part](../lucent_ohci/README.md) that other Fuel boards carry. Mode: **no-spec**. No OPTi data sheet is held, so every register fact is the generic OpenHCI 1.0a interface and nothing below is a reset value of this part. The OpenHCI specification is held and used on the Lucent page.

## Short answer

| Question | Answer | Grade |
|---|---|---|
| Identity and revision | vendor `0x1045`, device `0xc861`, PCI revision `0x10` | established (two OpenBSD boot logs, apparently of the same Fuel on two dates, print "Opti 82C861" rev `0x10`; the same ids appear in the public OpenBSD `pcidevs` and the Linux OHCI quirk table) |
| Placement | widget 15 (XBridge head F), bus 0, device 5, function 0, the same place as the Lucent part on the Origin 300 | established (OpenBSD logs: `ohci0 at pci1 dev 5 function 0`, `pci1` is the head at widget 15) |
| Which Fuel boards | at least a 600 MHz R14000 Fuel with 4 MB secondary cache and an Odyssey graphics board; and a package marked "OPTi FireLink 82C861" on the IP34 board `030-1707-005` revision B in a published photograph. The IP34 `030-1707-003` revision G of another Fuel has the Lucent part. | established for the three observations; the board revision of the OpenBSD Fuels is **unknown** |
| OHCI revision | OHCI 1.0 with the legacy-support bit set (OpenBSD prints "version 1.0, legacy support") | established as printed; that this means `HcRevision` `0x110` is inferred from the driver's decode |
| Interrupt | bridge input 5; the driver prints "irq 5". The interrupt pin was not printed; INTA is the single-function value and the one that gives input 5 under the rule in [the head E page](../../platforms/ip35/origin300-head-e-option-slots.md) | input 5 is the number OpenBSD derives from the pin and device number (software expectation); delivery is shown by a USB keyboard and a mass-storage stick working on a Fuel with this part; pin inferred |
| Root-hub ports | the Fuel has two USB-A rear connectors; the port count the part reports is not printed and no data sheet is held | connectors established ([placement page](../../platforms/ip35/usb-ohci.md)); `NDP` **unknown** |
| IRIX special case | IRIX and the IP35 PROM both force configuration byte `0x52` of this part to `6` | established (see below); effect **unknown** |

## What IRIX and the PROM do for this part

- **Attach.** IRIX 6.5.30's `usb_attach` attaches by class code `0x0c0310`, so this part needs no table entry to be driven. Its one id-specific step is for `1045:c861`: read configuration byte `0x52` and write `6` when it is not `6` ([the driver page](../../software/kernel/ip35/usb-ohci-driver.md), attach table, step 3; `usb_irix.o` 0x1d4 to 0x254, read in full).
- **PROM.** The IP35 PROM 6.210 CPU segment (address = `0x1fc00000` plus the offset) compares the identification dword `0xc8611045` at `0x1fc48508`. On a match it reads the 32-bit configuration dword at offset `0x50` of the device, and when byte `0x52` (bits 23:16) is not `6` writes the dword back with that byte replaced by `6` (`0x1fc4854c` to `0x1fc485d8`). It gets there after the USB component record is built (the compare at `0x1fc48310` sends this id to that builder first). Established for the block; the PROM's other uses of the id were not followed. The two writes agree.
- **Component record.** The same PROM routine that handles the Lucent id builds the USB component record for this id (type 34, the builder at `0x1fc46470`); see [the placement page](../../platforms/ip35/usb-ohci.md). Inferred that the OPTi id reaches that builder (the compare at `0x1fc48320` branches to the block that calls it).
- **No bridge change.** `xbridge_attach` raises the bridge's PCI retry hold interval and a Hub timeout field only for the two Lucent ids; this part gets neither ([the driver page](../../software/kernel/ip35/usb-ohci-driver.md), last section). Whether the OPTi part needs them is **unknown**; OpenBSD does not apply them to it either and a USB keyboard and a mass-storage device worked on a Fuel with this part (OpenBSD developer story, part 5, entries of 2009-05-03).

What configuration register `0x50` to `0x53` holds is not in any held source. Linux has an entry for `1045:c861` in its OHCI quirk table, but its handler only logs that "OPTi workarounds unavailable", and the comment above it, about Apple's driver working around control and bulk list confusion on this chip, is not about a register (Linux `drivers/usb/host/ohci-pci.c` at `db2ddb87143519e20a95aa36c60b36107b736a58`, lines 55 to 66 and 203 to 205). That is a hint that the part has a list-handling erratum; whether the byte `0x52` setting is the fix is **unknown**.

## Not known

| What | What would settle it |
|---|---|
| What configuration byte `0x52` does, and the default the part resets to | an OPTi 82C861 data sheet; a configuration-space dump before and after the PROM's write |
| `HcRhDescriptorA` reset value and `NDP` of this part | the data sheet, or an OpenBSD `uhub` attach line with its port count |
| Which Fuel board revisions carry which part | more Fuel inventories that print vendor and device ids (an IRIX `hinv` lists `PCI Adapter ID (vendor ..., device ...)`), or board photographs with part numbers |
| PCI command and status reset words, BAR size, subsystem ids | a raw configuration read, or the data sheet |
| Whether the OPTi part needs the Lucent retry hold change | the data sheet's PCI retry behaviour; an IRIX log from a Fuel with this part showing the notice absent or present (the code says absent) |

Sources: OpenBSD on SGI story, part 5 ("Hardware galore"), the 2009-04-20 and 2009-05-03 Fuel logs; OpenBSD `sys/dev/pci/pcidevs` at `2df91d80c104636deeef8124252ddd5951b55fbf` (lines 88 and 8856); a published photograph of the IP34 `030-1707-005` revision B board (graphica.com.au, 2021-11, `fuel-system-board-030-1707-005-rev-b-01.jpg`), the package near the rear connectors read as "OPTi FireLink 82C861"; IRIX 6.5.30 `usb_irix.o`; IP35 PROM 6.210.

Not yet independently reviewed.
