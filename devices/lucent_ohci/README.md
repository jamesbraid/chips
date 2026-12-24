# AT&T/Lucent 11C1:5802 two-port OHCI USB host controller

The part is a two-port USB host controller with an OpenHCI register interface, PCI vendor `0x11c1`, device `0x5802`.
The public IRIX hardware inventory of an Origin 300 IO-8 lists it at PCI device 5 and names its interface as OHCI.
Its register and identity constants are in [devices/lucent_ohci/registers.md](registers.md), generated from
[devices/lucent_ohci/registers.toml](registers.toml). Each item there carries its grade and its source.

Also searched as: Lucent USS-312, USS-302, AT&T/Lucent USB 2-port, `11c1:5802`, `11c1:5801`, OpenHCI, OHCI USB 1.1 host
controller, Origin 300 USB, Fuel USB.

## What the contract rests on

Three kinds of source are held. The OpenHCI 1.0a specification gives the driver-visible behaviour and the reset values the
specification states. The Lucent USS-312 datasheet gives the PCI configuration values and the low-speed threshold reset.
The IO-8 board test in the stock PROM diagnostics gives what the board's own check requires of the registers. The board
test is established. It shows what the diagnostic demands, not what the part does, so every fact taken only
from it is inferred.

The register offsets used here are confirmed by the USS-312 data sheet's register tables (Tables 31, 40, 42, 45 and 46 give offsets 10h, 34h, 3Ch, 48h and 4Ch) and match the word indexes the board test names in its messages, multiplied by four.

## Where it sits and what software does to it

The public IRIX `hinv` capture that gives the identity lists the vendor and device as decimal 4545 and 22530 (`0x11c1:0x5802`) at PCI
device 5 and names the interface OHCI (established). Online Diagnostics `108-0286-007`, printed pages 2-30 to 2-32, defines the `olusb`
host-controller and optional inventory tests for IP45. The published manuals give the section selection and pass or fail accounting of
the IO-8 board test but not its USB register sequence or expected values, so those stay software expectations from its disassembly.

- **Placement** (established). Widget 15 (XBridge head F), bus 0, PCI device 5, function 0, on the Origin 300 and, in one Fuel inventory, on the Fuel. Two OpenBSD boots of an Origin 300 print `"AT&T/Lucent USB 2-port" rev 0x10: irq 5, version 1.0, legacy support`, so the PCI revision is `0x10` (revision C in the USS-312 data sheet's Revision ID table), the OHCI revision is 1.0 and the legacy-support bit is set. Both boots print `irq 5` (established); the number is the bridge interrupt input OpenBSD derives from the device number, so that input is established (see Interrupts). Details, the connectors and the other machines: [platforms/ip35/usb-ohci.md](../../platforms/ip35/usb-ohci.md). The Fuel Hardware User's Guide (007-4480-001, appendix A) names the part a USS-312 behind a 32-bit, 33 MHz PCI interface.
- **IRIX register set-up** (established, [the driver page](../../software/kernel/ip35/usb-ohci-driver.md)). `HcRhDescriptorA` is written `0x900` (per-port power switching, per-port over-current reporting, power-on-to-power-good time zero; the USS-312 reset word above is `0x10000902`, so the mode bits are written as they reset and the time is cleared) and `HcRhDescriptorB` `0xffff0000`. Every port's power is cleared, then set one port at a time. `FSLargestDataPacket` is set from the frame interval by the specification's formula (OpenHCI 1.0a section 5.4), which this part's reset value of zero (Table 40) needs.
- **Bridge workaround** (established, from the code). IRIX raises the bridge's PCI retry hold field (bits 20:16 of the bus timeout register) to 4 and replaces the 23-bit read-response prescale field of the Hub's crosstalk timeout register (bits 54:32 of `II_IXTT`, [bedrock_ii](../bedrock_ii/registers.md), reset all ones) with `0x4e20` when it finds `11c1:5801` or `11c1:5802` on a bus. OpenBSD does only the retry hold part, with the comment that the USS-302 and USS-312 need a larger retry hold. Both fields are bridge-side and Hub-side timers, not part registers, and IRIX prints the new values on its console. Why the part needs them is **unknown**: no held document gives the cause, and the public IRIX 6.5.7 tree holds no XBridge driver. A bus trace of programmed reads to the part with the Bridge default retry hold (1) would settle it.
- **Byte order** (established for the flags, inferred effect). Registers are accessed as 32-bit words through base address register 0 with the bridge's word-values setting. The communication area, endpoint descriptors and transfer descriptors are mapped with no endian flag; control and interrupt packet data is byte-stream memory; no mapping call was found for bulk or isochronous buffers. If the bridge leaves its swap bits clear, a part driven this way sees a big-endian host's descriptor words as their numeric values (inferred).

## Identity and PCI configuration

The vendor and device IDs come from the public hinv capture and the USS-312 datasheet (Table 3, established). The datasheet
resets the subsystem vendor ID to `0x11c1` and the subsystem ID to `0x5802`, Min_Gnt to `0x03`, Max_Lat to `0x56`, the interrupt pin
to `0x01` (INTA) and BAR 0 to a 4 KB memory window (its lower 12 bits read-only, Table 14); BARs 1 to 5 read zero (all established
for the chip). The datasheet makes the subsystem fields read-only unless system firmware opens them through configuration register
`0x4C`. Whether the IO-8 firmware does so is unknown (the route and what was read are under Not known), so the fitted part's subsystem identity is the datasheet reset pair unless
firmware rewrote it (inferred); an emulator that shows other values, such as `0xffff:0xffff`, is using placeholders.

The reset word of the PCI Command and Status registers is held for the chip: Command `0x0000` and Status `0x0200` (medium DEVSEL
timing, nothing else set) when the part's PMIENABLE strap is low, `0x0210` (capability list present, pointer `0x50`) when high
(USS-312 Table 3, established). Which way the IO-8 board ties PMIENABLE is unknown; a raw configuration read of the function after
PCI reset would settle it. A model that reads `0x02000000` after reset, becoming `0x02000006` once memory space and bus mastering are
enabled, follows the low-strap case (inferred).

## Operational registers

- **Interrupt enable.** The USS-312 data sheet (Table 31) gives every field, the master enable included, a reset of zero (established), and the OpenHCI 1.0a reset table (section 7.1.5) agrees. One sentence in the HcInterruptDisable text (section 7.1.6) says the master enable "is set after a hardware or software reset"; the two reset tables and the board test, which reads zero after a host-controller reset issued through the command register (established), outweigh that sentence, so the register resets to zero. The test's mask table narrows the masks of four fields, and which bits the part keeps there is unknown.
- **Frame interval.** The specification gives the frame interval field and the toggle the reset values `0x2edf` and zero.
  It marks the largest data packet size field TBD, leaving it to the part. The USS-312 data sheet (Table 40, "FS Largest Data Packet" reset `0h`, read and write by the driver) gives that field
  a reset of zero (established), so the word resets to `0x00002edf`. The board test also requires zero. The specification leaves the value to the driver (section 7.3.1). Linux instead programs `0x2778`, which is the specification's formula
  (6 x (interval - 210) / 7, rounded down; section 5.4, printed p. 85) applied to the interval `0x2edf` = 11999: 6 x 11789 / 7 = 10104 = `0x2778` (established, public driver).
- **Frame number.** The specification makes this register read-only to the driver, written only by the controller, with
  reset zero, and a HostControllerReset clears it again (OpenHCI 1.0a section 7.1.3, established). The board test writes `0xffff` to it while the controller is not operational and again during a USB reset,
  and requires the read-back under mask `0x0000ffff`. The board test's register table gives the full 16-bit field that
  mask. Neither the specification nor the test says what a driver write does. Whether the part keeps a driver write
  while not operational is therefore an inference from the test, and what the part does with a write while operational
  is unknown. Writing `0xffff` while operational on a real part and reading it back would settle it.
- **Interrupt enable sequence the board test uses** (established, from the IO-8 board test's disassembly). It parks HcControl,
  writes HcInterruptEnable `0xc000007f` (every source, the ownership-change source and the master enable), writes HcCommandStatus `0x1`
  to assert HostControllerReset, writes `0x0`, then reads HcInterruptEnable and requires `0x00000000`. A mismatch is reported as a
  reset error on the USB, naming the register word index (4) and the received and expected words.
- **Narrow masks** (established). The IO-8 board test's register table gives HcFmNumber the full `0xffff` mask, and a second,
  narrower mask for four other fields: HcInterruptEnable's UnrecoverableError enable, HcFmInterval's FrameIntervalToggle, HcFmRemaining
  and the top of PowerOnToPowerGoodTime. The IO-7 board test for the same PCI function checks the same HcFmNumber field. Both tables
  therefore suggest the part keeps a driver's HcFmNumber write while not operational (inferred from the diagnostics alone).
- **Descriptor B across USBRESET** (established). The reset check writes `0x3ffff` to HcRhDescriptorB, commands USBRESET through
  HcControl, resets the controller and requires `0x00020006`: the two DeviceRemovable port bits (1 and 2) and PortPowerControlMask bit 17 (port 1). The write sets bits 0 to 17, so reserved bit 16 drops out and port 2's bit 18 was never set; the readback is the written value under the two-port mask, not the reset word. The specification's reset column calls the descriptor registers "Power-On Reset" (sections 7.4.1, 7.4.2),
  which permits this; its prose on USBRESET (section 5.1.2.1) and HcControl (section 7.1.2) says the root hub is reset. The USS-312 data sheet has one reset column per register and none for USBRESET, so it does not settle the point (Table 46).
- **Port power reset check** (established). After USBRESET, a controller reset and USBOPERATIONAL the test requires both
  HcRhPortStatus registers to read zero, so port power must be off after that reset. The diagnostic's own mask for descriptor A is `0x03001b00`: bits 25 and 24 of PowerOnToPowerGoodTime, plus
  PowerSwitchingMode (bit 8), NoPowerSwitching (bit 9), OverCurrentProtectionMode (bit 11) and NoOverCurrentProtection
  (bit 12). Bits 31 to 26 of the time are writable on the specification's authority alone
  (section 7.4.1, printed pp. 124 and 125).
- **Root hub descriptor A.** The specification makes the power-switching and over-current fields, and the
  power-on-to-power-good time, driver-written. The board test writes zero and reads them back under mask `0x03001b00`.
  The USS-312 datasheet (Table 45) gives the reset value: two downstream ports, power switching mode set, over-current protection mode set, power-on to power-good time `0x10`, which makes the word `0x10000902`.
- **Root hub descriptor B.** The USS-312 data sheet (Table 46) gives DeviceRemovable `0000h` and PortPowerControlMask `0006h` at reset
  (established for the value) and prints the mask's bit range as 17:16, which cannot hold `0006h`. OpenHCI 1.0a section 7.4.2 puts the mask at
  bits 31:16, port n at bit 16 + n, so the reset word is `0x00060000`, masking both ports (the placement is inferred). The
  device-removable and port-power-control fields are driver-written, one bit per port
  starting at bit 1 of each half. A hardware reset does reset the root hub (HcControl, section 7.1.2: the hardware reset enters USBRESET and resets the root hub); a HostControllerReset does not (section 7.1.3). The board
  test's USBRESET check requires the port bits to survive a USBRESET followed by a controller reset. The specification's
  prose points the other way for USBRESET, though its reset column permits keeping the fields. Survival through USBRESET
  is therefore inferred from the test alone.

## Root-hub port power

After a USBRESET, a controller reset and a move to USBOPERATIONAL, the board test waits 20 ms and requires both port
status registers to read zero. It then writes `0x00060000` to root hub descriptor B, which masks both ports for per-port
power control, and `0x00000100` to root hub descriptor A, which selects per-port power switching. It switches each port
off and on with clear and set port power commands 400 ms apart and checks each one powered and the other not. It ends
with a USBRESET and a controller reset and requires both ports unpowered. This sequence is read from the disassembly
of the board test, not traced. Each step is established as what the test does; what it means for the part is inferred.

The specification's switching rules (OpenHCI 1.0a sections 7.4.1 to 7.4.4, established) decide which power command reaches a port.
With NoPowerSwitching set, ports are always powered and PortPowerStatus always reads one. With it clear and PowerSwitchingMode
clear, only ClearGlobalPower and SetGlobalPower (HcRhStatus) switch the ports, all together. With PowerSwitchingMode set, a port whose
PortPowerControlMask bit is set answers only ClearPortPower and SetPortPower in its own HcRhPortStatus, and a port whose bit is clear
answers only the global commands. The specification does not say what a command does while NoPowerSwitching is set, nor what a port
holds when switching is selected again; both are unknown on the part. A read of both port status registers after a power command with NoPowerSwitching set, and again after clearing it, on a part would settle them.

## Published diagnostics

The Online Diagnostics manual, document 108-0286-007, describes the `olusb` host-controller test for IP45. Its default
check runs register read and write tests and prints `RSLT olusb PASS` or `FAIL`. The optional inventory probe enumerates
attached devices and reports nonresponsive devices and hub ports that supply no power. The manual does not name every
register it tests, so the register set is not confirmed by it.

The IO-8 board test (`io8bt`) section of *sMDK-based Field Diagnostics for SGI Origin 300 System and SGI 3000 Family*, document
108-0264-004, printed pages 2-10 to 2-14, selects sections for the PCI
configuration and reset checks, the USB section and a concurrent run of all IO-8 activity: section 0 covers PCI configuration-space
access, PCI reset, device-reset propagation and device-to-device reads and writes, section 2 USB and section 4 all activity at once (established, the published manual). Its device mask selects USB as
device 5. A skipped section, a timeout or a missing attachment is not a pass. The USB section's expected values are not in
any published document. The test's checks are established as what its disassembly does; what they require of the part is the inferred expectations above.

## Register map

The operational registers follow the OpenHCI 1.0a layout (Table 7-1, printed p. 108; established): `00h` HcRevision,
`04h` HcControl, `08h` HcCommandStatus, `0Ch` HcInterruptStatus, `10h` HcInterruptEnable, `14h` HcInterruptDisable,
`18h` HcHCCA, `1Ch` HcPeriodCurrentED, `20h` HcControlHeadED, `24h` HcControlCurrentED, `28h` HcBulkHeadED, `2Ch`
HcBulkCurrentED, `30h` HcDoneHead, `34h` HcFmInterval, `38h` HcFmRemaining, `3Ch` HcFmNumber, `40h` HcPeriodicStart,
`44h` HcLSThreshold, `48h` HcRhDescriptorA, `4Ch` HcRhDescriptorB, `50h` HcRhStatus and `54h` onward one HcRhPortStatus per
port (two here). The USS-312 data sheet's tables confirm the offsets named above (see What the contract rests on). The
machine-readable file holds only the registers this repository has evidence for; see [registers.md](registers.md).

## Interrupts

The controller raises one PCI interrupt. HcInterruptStatus has the scheduling-overrun, writeback-done-head,
start-of-frame, resume-detected, unrecoverable-error, frame-number-overflow and root-hub-status-change events in bits
0 to 6, an ownership-change event in bit 30 and a master enable in HcInterruptEnable bit 31; writing one to a status
bit clears it, and HcInterruptEnable and HcInterruptDisable set and clear enables (established, OpenHCI 1.0a
sections 6.5 and 7.1.4 to 7.1.6). The function's interrupt pin register reads `0x01`, INTA (USS-312 Table 3, established). On the Origin 300 it is at PCI device 5 of the
head F XBridge and reaches bridge interrupt input 5: the number OpenBSD derives from the pin and device number and prints as "irq 5" on
every capture, and IRIX uses the same rule ([the placement page](../../platforms/ip35/usb-ohci.md), established; delivery
through input 5 is shown only on the OPTi Fuel). The OpenHCI reset table (section 7.1.4, printed p. 114) gives every HcInterruptStatus field a reset of `0b`, RootHubStatusChange included (established; the USS-312 data sheet's Table 30 agrees), and a HostControllerReset resets most operational registers (section 7.1.3), so a controller reset leaves the register at zero (inferred). The specification sets that event only on a change to a root-hub status or port status bit
(section 6.5.7), and a reset takes the registers to their reset values rather than changing them, so no event is raised by reset
(inferred).

## Host memory structures

All of these are in host memory and shared with the controller (established, OpenHCI 1.0a):

- The HCCA is 256 bytes on a 256-byte boundary: 32 interrupt-endpoint list pointers at offset 0, the 16-bit frame
  number at `0x80`, a pad, and the done-queue head at `0x84` (section 4.4, printed pp. 34 to 35).
- An endpoint descriptor is four doublewords: function address, endpoint number, direction, speed, skip, format and
  maximum packet size; the TD queue tail pointer; the head pointer with halt and toggle-carry bits; and the next
  endpoint descriptor (section 4.2.1, printed p. 16).
- A general transfer descriptor is a 16-byte structure on a 16-byte boundary: buffer rounding, direction, delay
  interrupt, data toggle, error count and condition code in doubleword 0, then the current buffer pointer, the next TD
  and the buffer end (section 4.3.1, printed p. 19).
- The condition codes run from no error through CRC, bit stuffing, data toggle mismatch, stall, device not
  responding, PID check failure, unexpected PID, data overrun and underrun, to buffer overrun and underrun (section 4.3.3,
  printed p. 32). Isochronous descriptors carry up to eight packet offsets and status words (section 4.3.2).

## Reset and bring-up

The specification's initialisation order is: locate the controller, check the revision field of HcRevision, take
control of it from any firmware driver, set up the registers and the HCCA, then start sending start-of-frame tokens
(OpenHCI 1.0a section 5.1.1, printed pp. 38 to 40; established). The reset values this repository holds are on the
[register page](registers.md), and the IRIX driver's register set-up for this part is under "Where it sits and what
software does to it" and on [the driver page](../../software/kernel/ip35/usb-ohci-driver.md).

## Byte order

Registers and every descriptor field are 32-bit words. Neither the OpenHCI 1.0a specification nor the USS-312 data
sheet states a byte order, so none is established here. The Origin 300 handling (word-value register access and
unswapped descriptors) is the "Byte order" bullet under "Where it sits and what software does to it" and is graded
there.

## Error behaviour

A transfer's result is its condition code (see Host memory structures); an unrecoverable error stops the list and
raises the unrecoverable-error event; an over-current or no-device-responding port shows in the port status
registers (established, OpenHCI 1.0a sections 6.5.5 and 7.4.4). The specification defines the event as a system error not related
to USB or one that cannot be reported otherwise. Which PCI Status bits (detected parity error, received master or target abort) the
part sets when it stops the list, and whether it asserts SERR#, is **unknown**: the data sheet lists the writable status bits (Table 7)
but not what sets them. Forcing a failed DMA on a real part and reading PCI Status would settle it. The Origin 300 board test's own
checks are under Operational registers and Root-hub port power.

## Timing and ordering

Frame timing is a 1 ms frame whose interval comes from HcFmInterval (reset `0x2edf` in the interval field, see
Operational registers), and the done-queue head is written back at the end of a frame when the writeback event is
enabled (OpenHCI 1.0a sections 6.3 and 6.5.2; established). The board test waits 20 ms after a move to USBOPERATIONAL
before reading the port status registers, and 400 ms between the port power commands (established). The Origin 300 BaseIO PROM also writes HcControl to USBOPERATIONAL, waits about 1 ms and reads HcFmNumber expecting it to have advanced (inferred from software). In a run of the QEMU model where the read returned zero, the PROM took a TLB refill at EPC `0xc000000013073098`, BadVAddr `0x18`, and the boot stopped (QEMU `sgi-origami` commit `8169ef3c383a`; seen on the model, not on hardware). The counter therefore has to track the controller's own clock, not a lagging timer callback (inferred).

## Revision differences

The PCI revision reads `0x10` in two OpenBSD boots of an Origin 300 (established); `11c1:5801` is the one-port sibling that
IRIX and OpenBSD treat the same way for the retry hold (established). No other revision of the two-port part is
documented in a held source; unknown, would be settled by an inventory of another board that carries it.

## Errata and driver workarounds

The one workaround is the bridge retry-hold setting both operating systems apply for this part; IRIX also changes the Hub's
read-response prescale (see "Where it sits and what software does to it"). The USS-312 data sheet in the Library carries no errata list.

## Board wiring

The part is at widget 15 (XBridge head F), bus 0, PCI device 5, on the Origin 300 IO-8 and in one Fuel inventory;
the board-level slot map is on [the Origin 300 head E and IO-8 option slots page](../../platforms/ip35/origin300-head-e-option-slots.md).
Its interrupt pin register is INTA (datasheet Table 3, established) and the bridge input is the number OpenBSD derives from the pin and device number (established as that derivation; delivery through input 5 is shown only on the OPTi Fuel, see Interrupts); the two ports' connector wiring is not in a held source, unknown, and would be settled by the IO-8 board schematic. A read
of the Bridge interrupt-pin routing for device 5 would turn the input from established into a measurement.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) and [registers.md](registers.md) |
| reset values | [Operational registers](#operational-registers) and [registers.md](registers.md) |
| bring-up sequence | [Reset and bring-up](#reset-and-bring-up) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [Host memory structures](#host-memory-structures) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Where it sits and what software does to it](#where-it-sits-and-what-software-does-to-it) |
| pixel formats and arithmetic | Not applicable: a USB host controller carries no pixel data |
| algorithms | Not applicable: the list-walk is fixed by the specification's service order and the part adds no computation |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Not known

- Whether the board ties the part's PMIENABLE strap high (Status reset `0x0210` rather than `0x0200`).
- Whether the IO-8 firmware writes the subsystem identity fields, and the subsystem values a fitted part reports. Route: the stand-alone USB driver is in the BaseIO monitor ELF, a gzip stream at offset `0x8cbb0` of `ip35prom.img` (load address `0xc000000013000000`, strings such as `Attaching bus with ohci registers at` at image offset `0xfefc8`); the routines that touch configuration register `0x4C` and the root hub registers have not been located in it yet. What was read (established, instructions read): the monitor's PCI driver table lists `11c1:5801`, `11c1:5802` and the OPTi `1045:c861` with one shared attach callback, and that callback itself (read in full) allocates a descriptor, copies a template into it and calls a registration routine, with no configuration write of its own; the callees were not read. The only other load of the constant `0x4C` as a configuration offset in the image is in a generic PCI configuration-register pattern test, not tied to this part. So no `0x4C` write was found on the firmware's USB attach path, but absence in the unread callees is not shown; reading those callees would settle it.
- Which PCI Status bits and signals the part raises when it stops the list on an unrecoverable error.
- What a driver write to the frame number register does while the controller is operational.
- Which bits of the four fields the board test's narrower masks cover the part keeps.
- Whether USBRESET keeps the root hub descriptor B port bits, which the specification's prose argues against (the data sheet has no USBRESET reset column; a real read after USBRESET would settle it).
- What a power command does while NoPowerSwitching is set, and what the ports hold when switching is selected again (settled by port status reads around a power command on a part, see Root-hub port power).
- Which Fuel boards carry this part: an IRIX inventory of an IP34 `030-1707-003` revision G lists it, and the Fuel guide names a USS-312, but a Fuel running OpenBSD reports an [OPTi 82C861](../opti_82c861/README.md) at the same device. The revision split is not known beyond two boards.
- Why the part needs the larger retry hold and the smaller Hub read-response prescale IRIX sets (the fields themselves are identified above).
- Whether the IO-8 firmware's own USB driver repeats the IRIX set-up (the stand-alone driver inside the I/O PROM was not read; see the route in the subsystem item above).
- Whether the two-port count holds on every board that carries the part.

## Cold read

Last read at 31e299e75343 on 2026-12-24: 8 gaps fixed, 7 hardware-only, 9 model approximations listed below.

- Subsystem IDs read `0xffff:0xffff`; the page infers the datasheet pair `0x11c1:0x5802` unless firmware rewrote them.
- PCI Status reads `0x0200`, the PMIENABLE-low case; the IO-8 strap is unknown.
- An unrecoverable error sets Detected Parity in PCI Status; the part's status bits on that error are unknown.
- HcFmNumber keeps a driver write while not operational (inferred); a write while operational is dropped, which the page calls unknown.
- USBRESET returns HcRhDescriptorA to `0x10000902`; the QEMU manual page calls that unknown on the part.
- With NoPowerSwitching set, no power command reaches a port; the specification does not say.
- Over-current reporting is not modelled, though the error section says over-current shows in port status.
- HcFmNumber advances on register reads as well as by the timer; the page says the counter tracks the controller's clock (inferred).
- The model's comment says the IO-8 test dropped four masks the part does not keep; the page calls which bits it keeps unknown, and the model keeps the core's bits.
