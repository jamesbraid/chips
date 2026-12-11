# IP35 PROM 6.210: every store to a bridge's interrupt registers, its Device registers and PCI configuration offset 0x3c

Question. Does the stock IP35 PROM assign interrupt inputs to PCI devices (the bridge's INT_DEVICE, INT_MODE and INT_ADDR registers, or the PCI interrupt line at
configuration offset `0x3c`), or write the bridge's interrupt-enable and reset registers anywhere? A model developer needs this to decide whether the PROM can route an
interrupt for a device on an XBridge head, such as an ISP1040 on a Fuel's head E, or whether routing is wholly the kernel's.

Method. Two images, both from `ip35prom.img` 6.210: the CPU PROM payload (unpacked sha256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`, address = `0x1fc00000`
plus offset) and the BaseIO monitor (gzip ELF at image offset `0x8cbb0`, inflated sha256 `f903b3ce33b86c286f168ba43395f36a0073c24b1d4e703adce240f683b8c2d7`, loaded at
`0xc000000013000000`). `objdump -D` of each, then a scan of every store instruction (`sb sh sw sd` and the partial forms) with a displacement from `0x100` to `0x16f` (INT_STATUS to
INT_ADDR[7], both halves of each 64-bit register), `0x180` to `0x1ff` (the PIC's force registers), `0x40` to `0x7c` and `0x200` to `0x23c` (Device registers), and `0x3c` to `0x3f`
(configuration offsets); the scan keeps every base register except the stack and return-address registers. Each remaining site was classified by tracing its base
register to its origin. Offsets built with `ori`, `daddiu` or `li` (computed addresses) were searched separately for the same values, and every caller of the configuration-window
address builder `0x1fc47b04` (14 call sites in 11 functions) was followed to its loads and stores. Positive controls: the scan finds the known stores at `0x1fc41f7c` to `0x1fc41fb4`,
the widget-register pattern test stores at `0x1fc4cc2c`, and the Device offset stores at `0x1fc46724`. Nothing was run. Register names and offsets follow the public bridge header: INT_STATUS `0x100`,
INT_ENABLE `0x108`, INT_RST_STAT `0x110`, INT_MODE `0x118`, INT_DEVICE `0x120`, INT_HOST_ERR `0x128`, INT_ADDR[n] `0x130 + 8n`; a 32-bit store to the low word of each register shows as the offset plus 4.

## The CPU PROM: two routines write the interrupt block, neither assigns an input

| Routine | Stores | What for | Reached from |
|---|---|---|---|
| `0x1fc41f38`, the head reset (the entry of the routine whose stores are at `0x1fc41f7c` to `0x1fc41fb4`) | PIC (part `0xd102` or `0xd112`, manufacturer `0x24`): `sd 0` to `+0x108` INT_ENABLE, `sd -1` to `+0x110` INT_RST_STAT. Any other bridge part: `sw 0` to `+0x10c` (INT_ENABLE), `sw 0xffff` to `+0x114` (INT_RST_STAT), `sw 0` to `+0x12c` (INT_HOST_ERR). | masks every interrupt source and clears every pending bit of the head | `0x1fc4c830` (call at `0x1fc4c8d8`), the widget reset that also pulses the Control reset field and zeroes the widget error command word at `+0x44`; its callers are `0x1fc434d4`, `0x1fc43514`, `0x1fc4c5d4`, `0x1fc66ce4` |
| `0x1fc4ca98`, a bridge diagnostic (it takes a mode word and the bridge base, checks the part number and the reset values of Control and Device(0..3), then runs the interrupt test; the PROM's `dgbrdg` command is "Bridge Diagnostic", the link to this routine is inferred) | `+0x34` and `+0x3c` widget interrupt-destination registers: patterns `0x5a5a5a5a` and `0xa5a5a5a5` to test them, then the destination of the node's interrupt-pending-modify register (`0x9200000001800090` plus the node) with the widget number; `+0x10c` INT_ENABLE low word `0x01000000`; `+0x12c` INT_HOST_ERR low word = a vector number from 0 to 19 (1 to 6 are skipped); `+0x114` INT_RST_STAT low word `8` after each vector (inferred to clear the host-error bit); at the end `+0x10c`, `+0x34` and `+0x3c` back to zero | forces the head's error interrupt once per vector and waits up to 1000 times 100 microseconds for the matching bit to set in the node's INT_PEND0 (`0x1800098`); the pending bit is then cleared with a store of the vector number to the pending-modify register of interface 0 (`0x1800090`) or, chosen by bit 1 of the result of `0x1fc6b530` (inferred to be the running processor's interface), of interface 1 (`0x1a00090`, that is `0x1800090 + 0x200000`) | `0x1fc43194` (call `0x1fc431f8`) and `0x1fc66b08` (call `0x1fc66c9c`; its callers are `0x1fc4f2f0`, `0x1fc580f0` and `0x1fc69ff8`); whether a default boot runs them or only the diagnostic command was not traced |

Both are about the head's own error interrupt and its enable and status registers. **No store in the CPU PROM writes INT_MODE (`+0x118`, `+0x11c`), INT_DEVICE (`+0x120`, `+0x124`),
any INT_ADDR (`+0x130` to `+0x16c`) or a PIC force register (`+0x180` to `+0x1ff`)**, so the PROM assigns no interrupt input to any device and gives none a destination
address. The other non-stack hits in the scan were classified as follows (each base traced to its origin): structure fields of the 1464-byte widget record and the 544-byte
bridge record (displacements `0x13c` to `0x1b8` and others; `0x1fc0d3b4`, `0x1fc0f308`, `0x1fc2b0d4`, `0x1fc2b9fc`, `0x1fc46fa0`, ...), the exception-context save area (`0x1fc057e8` to
`0x1fc05818`), the crossbar's per-link registers at 64-byte spacing (`0x1fc4bab4`, a read-modify-write at `+0x10c` of the link block), and the Bedrock's own I/O-interface, processor-interface and II
register blocks, which are addressed through `0x9200000001c00000` and `0x9200000001800000` plus the node (`0x1fc4eea0`, `0x1fc4ecf8`, `0x1fc4e6cc`, `0x1fc4d5d4`, `0x1fc4d65c`,
`0x1fc4dcd8`, `0x1fc57700`, `0x1fc60580`, `0x1fc65670`, `0x1fc677d8`, `0x1fc68784` and the group at `0x1fc6924c`). Stores with displacement `0x3c` (`sw ... 60(base)`) fall in two groups: the widget interrupt-destination low word in the widget routines `0x1fc4be6c`, `0x1fc4c5e4` and
`0x1fc4ca98` (traced), and record fields elsewhere (`0x1fc1dc28` writes into the flash-record structure; the others were not each traced and are inferred to be record fields). None uses a PCI configuration window.

## PCI configuration offset 0x3c and 0x3d

None. All configuration-window access in the CPU PROM goes through the address builder `0x1fc47b04` (14 call sites in 11 functions). The functions around it are readers at fixed
offsets: `0x1fc47be8` reads `+0x0c`, `0x1fc47c9c` reads `+0x08`, `0x1fc47d44` reads `+0x00` under a fault guard. The writers are the base-address programmers
`0x1fc45d10`, `0x1fc45f7c` and `0x1fc4662c` (BARs at `+0x10` to `+0x24` and `+0x30`, the command word at `+0x04`; `0x1fc45f7c` also writes `0xff00` at `+0x0c`), the configuration diagnostic `0x1fc4247c`
(BAR 0 at `+0x10`) and one read-modify-write of the dword at `+0x50` inside `0x1fc47fe8` (`0x1fc485ac` to `0x1fc485d8`: byte `+0x52` set to 6, the OPTi USB part's workaround on [the USB page](usb-ohci.md)). No call passes the constant `0x3c` or `0x3d` to an accessor. So the PROM writes neither the PCI interrupt line nor
the interrupt pin.

## What the PROM does for a QLogic ISP10x0 (a correction)

The earlier statement that the PROM image holds no PCI identification for `1077:1020` is wrong: the id dword `0x10201077` is built from immediates (`lui 0x1020` and `ori 0x1077`) at `0x1fc4693c` to
`0x1fc46940`, and the ISP12160's `0x12161077` at `0x1fc46730` and `0x1fc467f0` (the `1077:2200` family at `0x1fc46808`). They are in the base-address programmer `0x1fc4662c`
(called from `0x1fc46dcc` and `0x1fc47fe8`, nine sites). For the id `0x10201077` the routine writes the command word `+0x04` with bits 1 and 2 set (memory and bus-master enable), writes BAR 0 and BAR 1 with the same assigned
address (`0x1fc4679c` and `0x1fc467a0`), and writes the head's Device(n) low word to point the window at it: bits 12:0 replaced by `0x1000 | (BAR >> 20)` (mask `0xffffe000`), store `0x1fc46724`. It writes no interrupt
line. So on a head the PROM scans, an ISP1040 is given memory and bus-master enable and a window, and its interrupt routing is left to the kernel's rule
([the head E page](origin300-head-e-option-slots.md)). Whether the Fuel's PROM reaches this routine for head E (widget 14) is inferred: the scan loop `0x1fc4247c` has no widget-number test.

## The BaseIO monitor

Surveyed by the same method over the code region `0x13000000` to `0x130e5000` (the rest of the image is data). The monitor's bridge code is PIC-only: its part-number
compares are `0xd102` and `0xd112` (`0x1306b938`, `0x130b8410`, `0x130bb3b8`, `0x130ce3f4`, `0x130d4fa4`); none compares `0xd002` or `0xc002`. It never runs for an XBridge head
(Origin 300, Fuel) by that evidence (inferred: the monitor was not traced from its entry for those boards). Positive controls: the direct-map store `sw t1,132(a2)` at `0x13097a04` and the outer
segment's `0x1fc41f7c` to `0x1fc41fb4` are both found by the scans.

| Address | Register and value | Context | Grade |
|---|---|---|---|
| `0x130bd988` | reads INT_ENABLE low word (`+0x10c`) and keeps it in the global at `0x1396eb68` (`0x130bd9b0`) | the IOC3 DMA loopback diagnostic `0x130bccf4` | established |
| `0x130bd994` | `sw 0x7f` to INT_RST_STAT (`+0x114`) | same | established |
| `0x130bd9a4` | `sw 0xffc1ff00` to INT_ENABLE (`+0x10c`) | same; skipped when the mode is 2 | established |
| `0x13067404` | `sw` of the saved word back to INT_ENABLE (`+0x10c`) | `0x13067214`, the cleanup reached from 17 exits of `0x130bccf4` | established |
| `0x130bb3ac` and `0x130bb418` | Device(dev) low word at `+0x204 + 8 x dev`: AND `0xfffff000`, then OR in `window >> 20` and `widget << 4` | `0x130bb204`, called from the IOC3 Ethernet diagnostics (`0x130bccf4`, `0x130bfa14`, `0x130bfc80`, `0x130c0530`, `0x130c07e4`); taken only when the IOC3's BAR 0 differs from Device << 20 or its command bits are not 6 | established |
| `0x13023268` to `0x13027490` (about a dozen sites) | Device(dev): set or clear bits 13 and 12, set the window offset, restore saved values | the monitor's VGA and x86-emulator module (`0x130231f4` frame-buffer set-up, shadow ROM, memory and I/O access helpers) for a PCI graphics card; the code never tests the device id | inferred |

The monitor's interrupt-block stores are therefore a diagnostic's temporary enable (INT_ENABLE set to `0xffc1ff00`, INT_RST_STAT to `0x7f`, restored on exit) around the IOC3 loopback test. It
never writes INT_MODE, INT_DEVICE, INT_HOST_ERR, any INT_ADDR, a PIC force register or a Bridge-layout Device register at `0x40 + 8n`. It reads INT_STATUS (`+0x104`) in the same diagnostic. The
bridge and device are runtime arguments: the `.diag_enet` command (table entry `0x1311aa20`) and the IOC3 Ethernet install path (`0x130683f4`, `0x13067f74`, `0x13067ce4`, `0x130c12d4`) pass
the widget base built as `0x92 << 56 + nasid << 33 + widget << 24` (`0x130c236c`, `0x13067da0`) with no head-1 offset; nothing pins them to widget 14 or 15 or to device 4.

Configuration offsets `0x3c` and `0x3d`: no static store. All 46 non-stack stores with displacement 60 to 63 are structure fields. The configuration writes the monitor does make are the IOC3's
command word, `+0x0c` and BAR 0 (`0x130bb420` to `0x130bb434`), the offsets `0x0c`, `0x0d` and `0x04` of one adapter (`0x13093080`), and the VGA module's `+0x04`, `+0x14`, `+0x30` and BAR sizing writes
(`0x13023a64`). **Not decidable statically:** the VGA module emulates an x86 BIOS, whose configuration-port handler (`0x13000a08`, writing offset `CF8 & 0xff` through `0x13020e68`) and
`int 0x1a` handler pass guest-controlled offsets to configuration writes, so a graphics option ROM could write `0x3c`. That path serves a PCI graphics card, not an ISP1040.

IOC3 Device(n) after the monitor's own fix-up on a PIC at device 4, widget 15, computed by hand from `0x130bb4e8` to `0x130bb56c`: window offset `0xf7` on head 0, `0xff` on head 1 (the non-PIC
formula would give `0xf8`); inferred. If no fix-up is needed, Device(4) is left as found. Bits 13, 19 and 20 are never touched on this path.

Not classified: `0x1307fc68` (`sw 1,516(...)` through a record pointer, probably another chip) and about 100 other functions with stores at displacements `0x100` to `0x1ff`, ruled out by an indirect test (none calls
the bridge helpers `0x130de430`, `0x130ce390`, `0x13093134` or `0x130ded28`, compares a part number, or builds the widget-base idiom; their strings place them in the FireWire, Ethernet-driver,
filesystem, USB and fibre-channel code) rather than read one by one. The meaning of the bits in `0xffc1ff00` was not decoded.
