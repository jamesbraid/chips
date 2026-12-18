# Wacom PenPartner USB tablet: native report format

Source: the public Linux driver, `drivers/hid/wacom_wac.c` (`wacom_penpartner_irq`, `wacom_features_0x00`) and `drivers/hid/wacom_sys.c` (the pen-device mode select), and the USB HID 1.11 specification (Report ID global item, Get_Report, Get/Set_Protocol, boot mouse format, printed pp. 36, 51, 54 and 61). Everything below is a **software expectation**: the driver's reading of the packets. No physical report descriptor or packet capture of a PenPartner is held, so what the real device sends in other states is **unknown**. The tablet is a third-party USB device that SGI workstations used as an input option; it is not an SGI part.

## Native input report (report ID 2), seven bytes

| Byte | Field | Notes |
|---|---|---|
| 0 | report ID, 2 | the driver also parses ID 1, below |
| 1 to 2 | X, 16-bit little-endian | maximum 5040 per the driver's feature table |
| 3 to 4 | Y, 16-bit little-endian | maximum 3780 |
| 5 | flags | bit 6 (`0x40`) is the stylus button; bit 5 (`0x20`) suppresses the touch indication while the tool still counts as a pen (both are the driver's reading, software expectation; it names no physical switch for either, so which stylus or tablet button sets which bit is unknown). The QEMU model sets `0x40` from the right mouse button and `0x20` from the middle one and sends pressure 0 only for left or middle, so a middle press reads as no touch: a model choice, not a hardware fact (approximation) |
| 6 | pressure, signed byte | the driver reports pressure as the value plus 127 (a 0 to 254 range, with 255 levels declared) and reports touch when the signed value is above -80 and flags bit 5 is clear |

The driver treats an ID 2 report as the pen always in proximity, and ignores a report with any other ID (read in `wacom_penpartner_irq`). Its feature table gives a resolution of 40 for both axes (the driver's constant; the unit is not stated).

## Native input report (report ID 1), a different layout

The driver's ID 1 parser reads the same X (bytes 1 to 2), Y (3 to 4) and pressure (6) positions, but takes proximity from flags bit 7 (`0x80`): clear means the pen has left. Bit 5 (`0x20`) with proximity set selects the eraser, bit 6 the stylus button, and touch is reported when the signed pressure is above -127. This is the tablet's native ID 1 form. It is not the relative three-button mouse form that a boot-protocol HID mouse sends under the same report ID; the two must not be confused.

## Mode select

The driver selects the native mode by writing a two-byte feature report: report ID 2, then the value 2 (for pen devices of the PenPartner family and earlier types in its table). What the real device does for a value of 1 (the relative mode other software assumes) is **unknown**; the driver never writes it. That the driver has to write the mode suggests the tablet does not power up in the native mode (inferred); the model starts in value 1 with the report protocol selected, and answers a Get_Report of feature report 2 with the current mode and stalls any other Set_Report value (all approximation: no source says how the real device answers). The same applies to the boot protocol (Set_Protocol 0): no source held says what a PenPartner sends under it. The QEMU model sends a relative three-button mouse report (ID 1 when the protocol is set, no ID in boot protocol); that is the HID boot mouse format of the USB HID 1.11 specification (p. 61), applied to this device by assumption (approximation). A packet capture of a real PenPartner after Set_Mode value 1 and after Set_Protocol 0 would settle it.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | Not applicable: a USB HID device with no host-visible registers; the report layouts are [above](#native-input-report-report-id-2-seven-bytes) |
| reset values | Unknown: the tablet's state after a USB reset or a Set_Protocol; would be settled by a packet capture from a real PenPartner |
| bring-up sequence | [Mode select](#mode-select) |
| interrupts | Not applicable: the tablet is an interrupt-IN USB endpoint; the host controller owns the interrupt |
| DMA and descriptor formats | [Native input report (report ID 2)](#native-input-report-report-id-2-seven-bytes) and [report ID 1](#native-input-report-report-id-1-a-different-layout); the report descriptor itself is unknown, settled by a descriptor capture; the QEMU model carries a descriptor with report IDs 1, 2, 99 and 3, a boot-interface mouse class (subclass 1, protocol 2), USB id `056a:0000` and a 10 ms interval, none from a capture (not shown to be taken from a PenPartner, so treat it as a reconstruction; whether the real device matches is unknown). The `0000` matches Linux's table name `wacom_features_0x00` for the PenPartner (inferred from the name; the driver's USB id table line was not read) |
| byte order | X and Y are 16-bit little-endian ([report ID 2](#native-input-report-report-id-2-seven-bytes)) |
| error behaviour | Unknown: what a real tablet returns when an interrupt read is shorter than a complete report (the USB HID 1.11 specification leaves it to the device); would be settled by a packet capture of a real PenPartner polled with a short buffer |
| timing and ordering | Unknown: how a real tablet answers Set_Idle with a non-zero duration (HID 1.11 makes idle requests optional for boot mice and similar devices); would be settled by a packet capture of a real PenPartner receiving Set_Idle with a non-zero duration |
| revision differences | Not applicable: one product is covered, and the driver's table gives no revision split |
| software expectations | [The whole page](#wacom-penpartner-usb-tablet-native-report-format): the Linux driver's reading of the packets |
| pixel formats and arithmetic | Not applicable: the tablet reports positions and pressure, no pixels |
| algorithms | Not applicable: the pressure offset and touch thresholds are in [report ID 2](#native-input-report-report-id-2-seven-bytes) and are the only arithmetic |
| errata and driver workarounds | Unknown: no tablet errata sheet is held; the purpose of report ID 99 and feature report ID 3 is not public and would be settled by a descriptor capture |
| board wiring | Not applicable: the tablet attaches over USB cable; the host port is on the host machine's page |

Checklist: complete
