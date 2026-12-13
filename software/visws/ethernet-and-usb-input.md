# Visual Workstation 320 and 540: the Ethernet interrupt test, the NT 4.0 USB input driver and the Server service error

Three questions about devices under Windows NT 4.0 and Windows 2000 on the board, answered from shipped drivers and setup files. Grades follow
[the directory README](README.md). Addresses are virtual addresses in the named image (image base `0x10000`); function names are not in these
images (stripped), so routines are named by what they do. Nothing is copied from the binaries.

## Held and not held

| Source | Held | Use |
|---|---|---|
| `sgincen5.sys` (SGI Ethernet 4.01.75, build time 3 May 2000, NDIS 5.0) | yes | the interrupt test and interrupt routine, below |
| Intel PRO/100 `E100BNT5.SYS`, `E100BNT.SYS` and `E100B.SYS` on SGI's Zx10 driver CD (build time 4 November 1998) | yes | the same interrupt test in all three and the same interrupt routine read in `E100BNT5.SYS` |
| Windows 2000's in-box `e100bnt5.sys` | **no** (only the two Intel builds above and SGI's) | not read; the claim below that it behaves the same rests on the three held builds agreeing |
| Intel 8255x Open Source Software Developer's Manual, revision 1.3 | yes (Intel's public PDF; see [the 8255x page](../../devices/i8255x/README.md)) | the software-interrupt bit and level-interrupt contract, below |
| Public Linux `drivers/net/ethernet/intel/e100.c` | yes | register use |
| `sgiusb00.sys` (1999-04-27, the same file on Recovery CD-1 and on the 320 NT 4.0 install CD) | yes | USB, below |
| the 320 NT 4.0 install CD's setup files (`txtsetup.sif`, `msmouse.inf`, `keyboard.inf`, `oemnadzz.inf`, `syssetup.inf`, `dosnet.inf`, `layout.inf`, `setup.txt`, `unattend.txt`) and the Intel `oemsetup.inf` files for the NT 4.0 PRO/100 drivers | yes | Server service, below |
| Microsoft Knowledge Base articles on IRPStackSize or error 1130 | **no** | a Usenet post and a vendor note point at article numbers, below |

## 1. The 8255x system control block: byte 3 and interrupt delivery

The system control block (SCB) is the first dword of the chip's register window: byte 0 status, byte 1 interrupt status/acknowledge, byte 2
command, byte 3 interrupt control (bit 0 mask all, bit 1 generate a software interrupt). The names are Linux's (`scb_cmd_hi`: `irq_mask_none = 0`,
`irq_mask_all = 1`, `irq_sw_gen = 2`; `stat_ack_sw_gen = 0x04`).

| Fact | Grade |
|---|---|
| **Linux sets the software-interrupt bit only in the watchdog and reads byte 3 only in the ethtool register dump.** `e100_watchdog` reads byte 3, ORs in `irq_sw_gen` and writes it back to force an interrupt (its comment says the mask and software-interrupt bits share a register); `e100_get_regs` is the only read of byte 3 otherwise. Everywhere else the driver writes 0 to enable and 1 to mask (`e100_enable_irq`, `e100_disable_irq`), and `e100_hw_reset` masks the line "because it is unmasked after reset". | established (public source) |
| **The interrupt acknowledge is write-one-to-clear on byte 1.** `e100_intr` reads byte 1, returns "not mine" for 0 and for `0xff` (card gone), writes the value back, then masks (byte 3 = 1) and schedules the poll; the poll unmasks when done. Masking while status is pending, rather than relying on the acknowledge alone, is what stops a level line from re-firing. | established (public source) |
| **The interrupt test in all four held driver builds** (function entries `sgincen5.sys` `0x187ba`, `E100BNT5.SYS` `0x169f6`, `E100BNT.SYS` `0x15354`, `E100B.SYS` `0x14009`; the byte-3 write of `0x02` is at `0x18809`, `0x16a46`, `0x153a4` and `0x14059`): sets a software flag, reads SCB byte 3 and keeps it, writes `0x02` to byte 3, waits up to 250,000 iterations of a 2 microsecond stall (0.5 s) for the flag to clear, writes the kept byte back. If the flag is still set after the wait the driver sets an error flag in the adapter state (`sgincen5.sys` sets two) and the routine returns failure. | established |
| **The interrupt routine** (`sgincen5.sys` at `0x14f98`, `E100BNT5.SYS` at `0x1424c`) first returns "not mine" if a driver state word is non-zero (read before the chip is touched; `+0x38` in `sgincen5.sys`, `+0x34` in the Intel build; its meaning is not decoded), then reads the whole SCB as one dword and **returns "not mine" if byte 3 is non-zero**; then if byte 1 is `0xff` or 0, "not mine"; otherwise it keeps byte 1, writes byte 3 = 1 (mask) first and byte 1 back (acknowledge) second (the Intel build writes both as one dword with the command byte 0), and reports the interrupt recognised. It queues the deferred routine unless the test flag is set: for the test's interrupt the flag is cleared, the saved status is zeroed and no deferred routine runs, and the mask stays set until the test writes the kept byte back. The test therefore succeeds only if byte 3 read 0 at the instant of the routine. The deferred routine makes up to two passes and re-reads byte 1 at most once between them (acknowledging if non-zero), and its last act is to write byte 3 = 0 (`sgincen5.sys` at `0x1271c` is the unmask, `0x12746` the mask). | established |
| So **a chip that returned the written `0x02` on a read of byte 3 would make every one of these drivers (the four builds above) fail its interrupt test**, and the drivers shipped working on real cards (the Windows 2000 in-box build was not read). Hence the hardware's bit 1 does not read back as written. Intel's manual confirms it: the software-interrupt bit (bit 25 of the command word) "always returns a zero" on read (manual rev 1.3, p. 37). | established (manual); the drivers agree |
| Bit 0 (mask) is read back as written by the drivers' own use: the interrupt routine treats byte 3 = 1 as "this interrupt is masked, not mine", which is meaningful only if the mask bit reads back. | software expectation (driver), inferred for the hardware |
| The interrupt is **level-sensitive until acknowledged or masked**: the drivers acknowledge by writing the status back, loop on byte 1 reading until it is 0, and mask while working; the pin is a PCI INTA# line, which the PCI specification defines as level. Intel's manual says the chip latches interrupts, that they are PCI level-triggered, and that the line stays asserted until every pending status bit is acknowledged (rev 1.3, pp. 34 to 35 and section 8.4, p. 137). The delay from the last acknowledge to the line falling is not given. | established (level and latch); the exact deassert timing is **unknown**, to be settled by a logic-analyser capture of INTA# |
| The 82557 on the 320 is on Lithium bridge A at device 3, interrupt line 3 ([interrupts.md](../../platforms/visws/interrupts.md)): a level source into an edge-latched Cobalt entry would deliver once per rising edge, which the drivers' mask-then-acknowledge sequence tolerates only if the pin falls before the unmask. | inferred |

Intel's developer manual settles the hardware half except the deassert delay; the register contract is on [the 8255x page](../../devices/i8255x/README.md).

Model needs, from the table: byte 3 bit 1 reads 0; bit 0 reads back as written; a write of 1 to byte 3 and the acknowledge to byte 1 may arrive as one
32-bit write (command byte 0); the interrupt stays asserted while any acknowledged-pending status bit is set and the mask is clear.

## 2. `sgiusb00.sys` and the pointer

`sgiusb00.sys` is the only USB software on the NT 4.0 install CD (the CD's `dosnet.inf` calls it "for NT 4.0 only"; there is no companion HID or
mouse class driver from SGI, and it imports no `READ_PORT_UCHAR` or `WRITE_PORT_UCHAR`: it never touches the i8042). It is built from the
sample keyboard-and-mouse port driver's structure (its debug strings and registry value names are that driver's: `PointerDeviceBaseName`,
`EnableWheelDetection`, `MouseResolution` and so on) with a UHCI host controller driver in place of the i8042 access, and it hands keyboard and
mouse data to NT's stock class drivers the same way the sample port driver does. One service, `SgiUsb00`, in load group "Keyboard Port" with start
type 1, serves both; text-mode setup offers it twice, as the keyboard "USB Keyboard" and as the pointing device "USB PS2 Mouse" (`txtsetup.sif`
`[Keyboard]` and `[Mouse]`, `keyboard.inf`, `msmouse.inf`), and **both entries must be chosen** for NT's mouse class driver to be installed. All established.

### Loading

The entry routine (`0x11440`) queries the hardware tree first and **fails the whole driver with a no-such-device status (`0xc000000e`) unless
both a keyboard controller with keyboard peripheral (`0x135a0`, types 22 and 32) and a pointer controller with pointer peripheral (`0x16d50`, types
21 and 31, up to 15 controller numbers each) exist, each with a non-empty identifier**. A pointer peripheral is therefore required for the
keyboard to work too: a guest in which the keyboard works has such a tree entry (inferred from "the driver loaded"; the tree itself was not read).
Established for the code.

### Enumeration (all established)

- Ports: the two root ports of the controller (port status at `+0x10` and `+0x12`); for each with the connect bit set the driver resets and
  enables the port, waits 15 ms, then reads the device descriptor in two steps (8 bytes, then `bLength`), sets an address taken from a running counter
  and reads the configuration. **There is no hub support**; devices must be on the root ports.
- Configuration: for each of `bNumConfigurations`, it reads 8 bytes then `0x7f` bytes of the configuration descriptor and walks it. **The total
  length is taken from the low byte of `wTotalLength` as a signed byte** (`0x14934`), so a configuration whose `wTotalLength` low byte is `0x80` to `0xff` (or 0) walks nothing and
  the device is rejected ("-1": no match).
- Interface match (`0x14920`): descriptor type 4 with `bInterfaceClass` 3 only. **`bInterfaceSubClass` is not tested.** `bInterfaceProtocol` 1
  is a keyboard; protocol 2 **or 0** is a pointer (a pointer interface is skipped if a pointer was already found and no keyboard has been). Of
  the descriptors after the interface it keeps the first two: a HID descriptor (type `0x21`, 10 bytes copied) and an endpoint (type 5, 8 bytes
  copied), **in either order and both directly after the interface**; the endpoint's address, `wMaxPacketSize` and `bInterval` are used
  (`wMaxPacketSize` is the transfer descriptor's length; the address and the endpoint number go into the token).
- The configuration is selected with SET_CONFIGURATION using `bConfigurationValue`; failure prints "Could Not SET_CONFIGURATION".
- Per interface (`0x14f30`, up to 10 tries): **SET_IDLE with duration 0, SET_PROTOCOL with value 1 (the report protocol, not the boot protocol)**,
  then GET_DESCRIPTOR for the HID report descriptor (`0x22`, fixed length `0x72` bytes, short device answers accepted). A failed SET_PROTOCOL
  prints "do_io() Can't set PROTOCOL"; SET_IDLE's result is not checked.
- **Report-descriptor "parsing" is a byte scan, two bytes at a time from the start, looking for the pair `09 xx`** (a one-byte Usage item) at
  **even offsets only**: `09 02` (Usage: Mouse) marks a pointer (`0x14e70`); then `09 38` (Wheel) marks a wheel mouse and `09 32` (Z) a Z-axis
  mouse with the opposite sign (`0x14e10`); `09 06` (Usage: Keyboard) marks a keyboard (`0x14ea0`). Any three-byte item before the usage pair
  puts it on an odd offset and it is missed. The scan covers all `0x72` bytes, including whatever the transfer left beyond the real descriptor.
- A wheel mouse sets the reported mouse identifier to `0x20` (wheel mouse on the i8042) and the report length to 4; a plain one `0x02` and 3.
  A pointer found only through the interface (no `09 02`) is not enabled.

### The pointer report (established for the code at `0x14a60`, `0x1631c`, `0x16357`)

The pointer's interrupt-in transfer descriptor length is the endpoint's `wMaxPacketSize`. Each completed transfer copies **3 bytes (4 with the
wheel) from offset 0** of the data (offset 1, skipping one byte, only when a keyboard and a wheel mouse share one device address): byte 0 the
buttons (bits 0 to 2: left, right, middle), byte 1 X and byte 2 Y as signed bytes, byte 3 the wheel as a signed byte (inverted when the Z
usage was the one found). **No report identifier is understood.** With a wheel, a packet whose wheel byte has bits outside `-8..7` (`& 0xf8` neither 0
nor `0xf8`) is dropped silently, and a packet with both buttons and wheel non-zero has the wheel cleared and is dropped. The X and Y sign bits
are taken from bit 7 of bytes 1 and 2 and put into bits 4 and 5 of byte 0 for the i8042-style packet that is passed on (so byte 0 bits 4 and 5
are overwritten: a descriptor that uses buttons 4 and 5 is mis-reported).

### What a pointing device has to present for this driver

A relative pointing device on a root port that presents: one configuration under 128 bytes; interface class 3, protocol 2 (or 0), any subclass;
a HID descriptor and one interrupt-in endpoint directly after the interface; a report descriptor whose first usage items are two-byte items at
even offsets, containing `09 02` and, for a wheel, `09 38`; reports of buttons, X, Y (and wheel), `wMaxPacketSize` 3 or 4, no report identifier.
A device that matches these needs nothing else from the driver's side. An absolute tablet does not fit: its report descriptor has three-byte
items (`26 ff 7f`) before the wheel usage, and its reports are 16-bit absolute, which the driver would read as relative bytes.

### Why a relative mouse did nothing under NT 4.0 on the model: **unknown**

Every condition above is met by the emulated HID mouse's descriptors as listed: configuration of 34 bytes; interface class 3, subclass 1, protocol 2;
HID descriptor then endpoint 1 in, 4 bytes, interval 10; a 52-byte report descriptor made only of two-byte items with `09 02` at offset 2 and
`09 38` at offset 38; 4-byte reports with a 3-bit pad in byte 0 and 5 buttons. The descriptor check, protocol, report length, scan
alignment and keyboard-works-so-the-driver-loaded all pass **on paper (inferred)**, so a descriptor mismatch is not the explanation. What
remains, in the order they are cheapest to test: (1) the input was not delivered to the USB mouse (the emulator's usb-mouse takes the host pointer when it first sees SET_IDLE or an interrupt-in
token on endpoint 1, and this driver sends SET_IDLE during setup, so a mouse that was enumerated is already routed; if the
driver never got as far as SET_IDLE the mouse is not routed, and this folds into (2)); (2) the driver did not
enumerate the mouse: look for the SET_PROTOCOL and report-descriptor GET_DESCRIPTOR requests to the mouse's address and for interrupt-in
transfers on endpoint 1 in a host controller trace; (3) the mouse class driver is not connected to the port (the setup choice above, or the
class driver's load order). A trace of the first two settles it; nothing in the driver binary decides it without one.

## 3. NT 4.0 Server service, system error 1130

System error 1130 is `ERROR_NOT_ENOUGH_SERVER_MEMORY`, "Not enough server storage is available to process this command" (public Windows header;
the text is the one shown by `net helpmsg 1130`). The Server service reads its configuration from the registry in `srvsvc.dll` and starts the
file-server driver; the held NT 4.0 Service Pack 4 `srvsvc.dll` carries the value `irpstacksize` in its table of tunables with a default of 11 and
limits 1 to 20 (**inferred**: the table's layout is read from neighbouring entries whose defaults match Microsoft's documented ones, `autodisconnect`
15 and `announce` 240; the numbers for this entry are not cross-checked).

| Question | Answer | Grade |
|---|---|---|
| Does SGI's NT 4.0 setup set `IRPStackSize`, `Size` or any Server service value? | **No.** No file listed above contains `IRPStackSize`, `LanmanServer` parameters or a `Size` registry write; the Intel `oemsetup.inf` files for the PRO/100 drivers and SGI's `sgienet.inf` write only adapter parameters. `txtsetup.sif` carries `srv.sys` as an ordinary file. | established (for the files read) |
| Does a network adapter's driver set the Server service's IRP stack depth? | **No, structurally.** `IRPStackSize` sizes the I/O request packets the file server allocates for requests that it passes down to local file systems and devices; an NDIS miniport (all three drivers here) is not a layer in that stack, because NDIS passes packets and not I/O request packets. A NIC driver cannot raise the requirement and cannot lower it. | inferred (from NDIS's design; no Microsoft text on the point is held) |
| Is "1130 when the Server service starts" a known `IRPStackSize` symptom? | Unknown. The Microsoft article numbers that turn up (177078 for `IRPStackSize` and a virus scanner, 238316 for event 2506 after a CD-writing package) are held only as citations: one Usenet post (Message-ID `nicoya-A1BDE8.18242725112004@shawnews.wp.shawcable.net`) and one vendor note (a Compaq SoftPaq text for a CD-writing package). Neither says the symptom is at service start-up. The articles themselves are not in the Library. | unknown |
| Hardware or configuration? | The observed state is a fresh NT 4.0 installation whose first network setup added the PRO/100 driver and restarted: the adapter works (DHCP lease, ping answered), the Workstation and NetBIOS helper start, the Server service alone fails. Nothing held ties that to the adapter or to the 8255x's registers; the only adapter-dependent action up to the failure completed. It looks like a service configuration or resource problem in the guest. | inferred |

What would settle it, in order of cost: the **System event log** entry from the failed start (the event's source and number name the failing step: a pool
or work-item allocation, a missing transport binding, or an IRP stack size message); the same disk with a different emulated adapter (an adapter
with an NT 4.0 in-box driver, such as the AMD PCnet or the NE2000 clones, would show whether the adapter matters); and `IRPStackSize` set explicitly in
`HKLM\SYSTEM\CurrentControlSet\Services\LanmanServer\Parameters` to a value above the default 11 (in the table's range), then retrying `net start server`.
The first two need no further reading; the third changes the guest.

**Which srv.sys failure site, and any dependence on the HAL: unknown.** The held NT 4.0 Service Pack 4 `srv.sys` sets the status `0xc0000205` (insufficient server resources) at 102 places and no held evidence says which one a fresh one-processor install reaches (candidates named by the asker: the transaction-server connect routine and the work-item queue set-up). Whether it depends on a machine fact from the HAL (`MmIsThisAnNtAsSystem`, `KeNumberProcessors` and `KeSetIdealProcessorThread` are kernel exports, not HAL exports; the HAL only supplies the processor table that sets the count) is **unknown**. Whether the NT 4.0 HAL ([HAL builds](hal-builds.md)) returns anything the Windows 2000 HAL does not for those is unknown: the driver's own import list was not read. Settled by: the System event log entry from the failed start (the event number names the step), or a debugger break on the failing status in a guest run.
