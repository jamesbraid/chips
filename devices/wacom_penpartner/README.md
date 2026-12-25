# Wacom PenPartner USB tablet: native report format

Source: the public Linux driver at commit `db2ddb871435`, `drivers/hid/wacom_wac.c` (`wacom_penpartner_irq`, `wacom_features_0x00`, the USB id table) and `drivers/hid/wacom_sys.c` (the pen-device mode select), and the USB HID 1.11 specification (Report ID global item, Get_Report, Get/Set_Protocol, boot mouse format, printed pp. 36, 51, 54 and 61). The packet layouts below are **established** as the driver's reading of them; other claims carry their own label. No physical report descriptor or packet capture of a `056a:0000` PenPartner is held, so what the real device sends in other states is **unknown**. The tablet is a third-party USB device, not an SGI part. Whether SGI workstations shipped with it is **unknown**: no held source says so.

## USB identity of a real tablet

A `/proc/bus/usb/devices` listing of a PenPartner on a PC host, posted to linux-usb ([Sakurai, "Report on 2.3.36", 2000-01-06](https://marc.info/?l=linux-usb&m=96207406517099&w=2)), gives this (**established**, one unit):

| Field | Value |
|---|---|
| speed | low speed, 1.5 Mb/s |
| bcdUSB, endpoint 0 packet | 1.00, 8 bytes |
| idVendor, idProduct, bcdDevice | `056a`, `0000`, 1.01 |
| strings | manufacturer `Tablet`, product `CT-0405-U`; none listed for a serial number |
| configuration | one, one interface, attributes `0x80`, 100 mA |
| interface | HID class 3, boot subclass 1, protocol 2 (mouse) |
| endpoint | `0x81`, interrupt IN, 8 bytes, 10 ms |

The udev record attached to [Ubuntu bug 573295](https://bugs.launchpad.net/bugs/573295) (`UdevDb.txt`, 2010) agrees on the IDs, bcdDevice, strings and interface triple. That guest's `CurrentDmesg.txt` says full speed, but the tablet reached it through a VMware virtual USB controller, so the native listing is taken for the speed (inferred).

## Power-up behaviour

A Linux 2000 patch ([Pavlik, "Support for Wacom PenPartner"](https://marc.info/?l=linux-usb&m=95346489200249&w=2)) added the tablet to the generic HID driver by handling the digitizer Invert usage and a pressure usage with no tip switch, with no mode write, and a 1999 post says the USB PenPartner follows the HID specification and needs only an X driver ([Augustsson](https://marc.info/?l=linux-usb&m=96207383416486&w=2), NetBSD). So the power-up report is probably a HID digitizer report with pressure and an eraser (inferred). The 2000 listing's author saw the cursor hop around when the boot mouse driver `usb_mouse` bound it, which fits a power-up report that is not the boot mouse layout (inferred). The report's bytes are **unknown**: a search on 2026-12-24 of the PenPartner mail on marc.info found no dump of its report descriptor, so a descriptor or packet capture from a tablet would settle them.

## A sibling's report descriptor

Wacom also sold a tablet as PenPartner under product id `056a:0061` (model FT-0203V-EN, bcdDevice 1.42). Its 110-byte report descriptor is public ([linuxwacom/wacom-hid-descriptors, `Wacom PenPartner`](https://github.com/linuxwacom/wacom-hid-descriptors/tree/master/Wacom%20PenPartner), 2016; **established** for that product only). It declares a three-button relative mouse with wheel as report ID 1, vendor input reports ID 2 and ID 99 of seven data bytes each, and one-byte feature reports 2 and 3. The QEMU model's descriptor has the same items except that report ID 2 has six data bytes, so the model's descriptor was probably taken from a relative of this one (inferred). The recording in that directory also shows ID 99 reports of seven zero bytes between pen reports. Whether `056a:0000` declares or sends any of this is **unknown**.

## Native input report (report ID 2), seven bytes

| Byte | Field | Notes |
|---|---|---|
| 0 | report ID, 2 | the driver also parses ID 1, below |
| 1 to 2 | X, 16-bit little-endian | maximum 5040 per the driver's feature table |
| 3 to 4 | Y, 16-bit little-endian | maximum 3780 |
| 5 | flags | bit 6 (`0x40`) is the stylus button; bit 5 (`0x20`) suppresses the touch indication while the tool still counts as a pen (both are the driver's reading, established; it names no physical switch for either, so which stylus or tablet button sets which bit is unknown). The QEMU model sets `0x40` from the right mouse button and `0x20` from the middle one and sends pressure 0 only for left or middle, so a middle press reads as no touch: a model choice, not a hardware fact (inferred) |
| 6 | pressure, signed byte | the driver reports pressure as the signed value plus 127, which gives -1 to 254 over the byte's range against a declared maximum of 255 (the feature table), and reports touch when the signed value is above -80 and flags bit 5 is clear |

The driver treats an ID 2 report as the pen always in proximity, and ignores a report with any other ID (read in `wacom_penpartner_irq`). Its feature table gives a resolution of 40 for both axes (the driver's constant; the unit is not stated). The driver passes X and Y unchanged to Linux absolute axes, where Y grows downward, so the origin is taken to be the top left corner (inferred). **Unknown**: whether the pen reaches the maxima, and the pressure and flags a real tablet sends with no button held; a capture of the pen moving over the surface, with and without a button, would settle them.

## Native input report (report ID 1), a different layout

The driver's ID 1 parser reads the same X (bytes 1 to 2), Y (3 to 4) and pressure (6) positions, but takes proximity from flags bit 7 (`0x80`): clear means the pen has left. Bit 5 (`0x20`) with proximity set selects the eraser, bit 6 the stylus button, and touch is reported when the signed pressure is above -127. This is the tablet's native ID 1 form. It is not the relative three-button mouse form that a boot-protocol HID mouse sends under the same report ID; the two must not be confused.

## Mode select

The driver selects the native mode by writing feature report 2 with the value 2, for every pen device type at or below `BAMBOO_PT` in its type enum (the PenPartner is type 0, `PENPARTNER` in `wacom_wac.h`). It does this at probe for a wired tablet and again on resume. The write length is the length the device's own descriptor gives feature report 2, which counts the ID byte, so the write is two bytes only if the real descriptor declares a one-byte payload; that length is **unknown**. After the write the driver reads feature report 2 back and retries, up to five times, while byte 1 is not 2 (the code compares it with the report ID, which is also 2). What the real device does for a value of 1 (the relative mode other software assumes) is **unknown**; the driver never writes it. That the driver has to write the mode suggests the tablet does not power up in the native mode (inferred); the model starts in value 1 with the report protocol selected, and answers a Get_Report of feature report 2 with the current mode and stalls any other Set_Report value; how the real device answers is **unknown**. The same applies to the boot protocol (Set_Protocol 0): no source held says what a PenPartner sends under it. The QEMU model sends a relative three-button mouse report (ID 1 when the protocol is set, no ID in boot protocol); that is the HID boot mouse format of the USB HID 1.11 specification (p. 61), applied to this device by assumption (inferred). A packet capture of a real PenPartner after Set_Mode value 1 and after Set_Protocol 0 would settle it.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | Not applicable: a USB HID device with no host-visible registers; the report layouts are [above](#native-input-report-report-id-2-seven-bytes) |
| reset values | Unknown: the report bytes after a USB reset or a Set_Protocol ([what is inferred](#power-up-behaviour)); would be settled by a packet capture from a real PenPartner |
| bring-up sequence | [Mode select](#mode-select) and [power-up behaviour](#power-up-behaviour) |
| interrupts | Not applicable: the tablet is an interrupt-IN USB endpoint; the host controller owns the interrupt |
| DMA and descriptor formats | [Native input report (report ID 2)](#native-input-report-report-id-2-seven-bytes) and [report ID 1](#native-input-report-report-id-1-a-different-layout); the report descriptor itself is unknown, settled by a descriptor capture; the QEMU model carries a descriptor with report IDs 1, 2, 99 and 3, none shown to come from a `056a:0000` tablet, so treat it as a reconstruction ([a sibling's descriptor](#a-siblings-report-descriptor) is close to it). Its interface triple, USB id, endpoint size and 10 ms interval match the [real tablet's identity](#usb-identity-of-a-real-tablet); its speed, bcdUSB, bcdDevice, power draw and strings do not |
| byte order | X and Y are 16-bit little-endian ([report ID 2](#native-input-report-report-id-2-seven-bytes)) |
| error behaviour | Unknown: what a real tablet returns when an interrupt read is shorter than a complete report (the USB HID 1.11 specification leaves it to the device); would be settled by a packet capture of a real PenPartner polled with a short buffer |
| timing and ordering | Unknown: how a real tablet answers Set_Idle with a non-zero duration (HID 1.11 makes idle requests optional for boot mice and similar devices); would be settled by a packet capture of a real PenPartner receiving Set_Idle with a non-zero duration |
| revision differences | Not applicable: one product is covered, the driver's table gives no revision split, and both [identity records](#usb-identity-of-a-real-tablet) show bcdDevice 1.01 |
| software expectations | [The whole page](#wacom-penpartner-usb-tablet-native-report-format): the Linux driver's reading of the packets |
| pixel formats and arithmetic | Not applicable: the tablet reports positions and pressure, no pixels |
| algorithms | Not applicable: the pressure offset and touch thresholds are in [report ID 2](#native-input-report-report-id-2-seven-bytes) and are the only arithmetic |
| errata and driver workarounds | Unknown: no tablet errata sheet is held; the purpose of report ID 99 and feature report ID 3, which [a sibling product declares](#a-siblings-report-descriptor), is not public; whether `056a:0000` declares them would be settled by a descriptor capture |
| board wiring | Not applicable: the tablet attaches over USB cable; the host port is on the host machine's page |

Checklist: complete

## Cold read

Last read at 2968f71f4f19 on 2026-12-24: 7 gaps fixed, 9 hardware-only, 14 model approximations listed below.

- Reset: after a USB reset the model sets mode 1 (relative) and protocol 1 (report), and zeroes axes and buttons.
- Feature report 2 accepts mode value 1 as relative; any other Set_Report stalls.
- Feature report 3 and every other feature request stall; ID 99 is declared but never sent.
- Set_Protocol accepts 0 and 1; boot protocol sends a three-byte mouse report with no ID.
- Relative report: 8 bytes, ID 1, button bits 0 to 2, X, Y and wheel clamped to ±127 with the rest carried to later reports, then three zero bytes.
- Interrupt reports go out only when one is pending (after an input change, a reset, a protocol or mode switch, or with relative movement left over); nonzero Set_Idle stalls, so no periodic report is sent.
- A short interrupt read returns the truncated report and keeps it pending for a later full read.
- Get_Idle returns 0 for the accepted IDs; Set_Idle stalls on any nonzero duration.
- Native buttons: right sets `0x40`, middle sets `0x20` and pressure 0 for left or middle.
- Native coordinates: the host's absolute range scales linearly onto 0 to 5040 and 0 to 3780.
- Native no-touch: with no left or middle button held, pressure is -127, which reads as no touch.
- Identity: the model reports bcdUSB 1.10, bcdDevice `0x4210`, bMaxPower 40 (80 mA), strings QEMU and Wacom PenPartner and a serial number; the real tablet reports 1.00, 1.01, 100 mA, Tablet and CT-0405-U, with no serial listed.
- Speed: the model is a full-speed device; the real tablet is low speed.
- Power-up: the model starts as a relative mouse; the real tablet appears to start as an absolute HID digitizer.
