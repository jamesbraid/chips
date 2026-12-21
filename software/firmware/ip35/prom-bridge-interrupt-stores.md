# IP35 PROM 6.210: every store to a bridge's interrupt registers, its Device registers and PCI configuration offset 0x3c

Question. Does the stock IP35 PROM assign interrupt inputs to PCI devices (the bridge's INT_DEVICE, INT_MODE and INT_ADDR registers, or the PCI interrupt line at
configuration offset `0x3c`), or write the bridge's interrupt-enable and reset registers anywhere? A model developer needs this to decide whether the PROM can route an
interrupt for a device on an XBridge head, such as an ISP1040 on a Fuel's head E, or whether routing is wholly the kernel's.

Method. Two images, both from `ip35prom.img` 6.210: the CPU PROM payload (unpacked sha256 `554924380189a03a512156af2faa38344902f251b49fd5c80c253c23ecaff27b`, address = `0x1fc00000`
plus offset) and the BaseIO monitor (gzip ELF at image offset `0x8cbb0`, inflated sha256 `f903b3ce33b86c286f168ba43395f36a0073c24b1d4e703adce240f683b8c2d7`, loaded at
`0xc000000013000000`). A disassembly of each (the CPU payload's code ends near `0x1fc6c000`; the rest is data), then a scan of every store instruction (`sb sh sw sd` and the partial forms) with a displacement from `0x100` to `0x16f` (INT_STATUS to
INT_ADDR[7], both halves of each 64-bit register), `0x180` to `0x1ff` (the PIC's force registers), `0x40` to `0x7c` and `0x200` to `0x23c` (Device registers), and `0x3c` to `0x3f`
(configuration offsets); the scan keeps every base register except the stack and return-address registers. Each remaining site was classified by tracing its base
register to its origin. Offsets built with `ori`, `daddiu` or `li` (computed addresses) were searched separately for the same values, and every caller of the configuration-window
address builder `0x1fc47b04` (14 call sites in 11 functions) was followed to its loads and stores. Positive controls: the scan finds the known stores at `0x1fc41f7c` to `0x1fc41fb4`,
the widget-register pattern test stores at `0x1fc4cc2c`, and the Device offset stores at `0x1fc46724`. Nothing was run. Register names and offsets follow the public bridge header: INT_STATUS `0x100`,
INT_ENABLE `0x108`, INT_RST_STAT `0x110`, INT_MODE `0x118`, INT_DEVICE `0x120`, INT_HOST_ERR `0x128`, INT_ADDR[n] `0x130 + 8n`; a 32-bit store to the low word of each register shows as the offset plus 4.

## The CPU PROM: three routines write a bridge's interrupt block, none assigns an input

| Routine | Stores | What for | Reached from |
|---|---|---|---|
| `0x1fc41f38`, the head reset (the entry of the routine whose stores are at `0x1fc41f7c` to `0x1fc41fb4`) | PIC (part `0xd102` or `0xd112`, manufacturer `0x24`): `sd 0` to `+0x108` INT_ENABLE, `sd -1` to `+0x110` INT_RST_STAT. Any other bridge part: `sw 0` to `+0x10c` (INT_ENABLE), `sw 0xffff` to `+0x114` (INT_RST_STAT), `sw 0` to `+0x12c` (INT_HOST_ERR). | masks every interrupt source and clears every pending bit of the head | `0x1fc4c830` (call at `0x1fc4c8d8`), the widget reset that also pulses the Control reset field and zeroes the widget error command word at `+0x44`; its callers are `0x1fc434d4`, `0x1fc43514`, `0x1fc4c5d4`, `0x1fc66ce4` |
| `0x1fc4ca98`, a bridge diagnostic (it takes a mode word and the bridge base, checks the part number and the reset values of Control and Device(0..3), then runs the interrupt test; the PROM's `dgbrdg` command is "Bridge Diagnostic", the link to this routine is inferred) | `+0x34` and `+0x3c` widget interrupt-destination registers: patterns `0x5a5a5a5a` and `0xa5a5a5a5` to test them, then the destination of the node's interrupt-pending-modify register (`0x9200000001800090` plus the node) with the widget number; `+0x10c` INT_ENABLE low word `0x01000000`; `+0x12c` INT_HOST_ERR low word = a vector number from 0 to 19 (1 to 6 are skipped); `+0x114` INT_RST_STAT low word `8` after each vector (inferred to clear the host-error bit); at the end `+0x10c`, `+0x34` and `+0x3c` back to zero | forces the head's error interrupt once per vector and waits up to 1000 times 100 microseconds for the matching bit to set in the node's INT_PEND0 (`0x1800098`); the pending bit is then cleared with a store of the vector number to the pending-modify register of interface 0 (`0x1800090`) or, chosen by bit 1 of the result of `0x1fc6b530` (inferred to be the running processor's interface), of interface 1 (`0x1a00090`, that is `0x1800090 + 0x200000`) | `0x1fc43194` (call `0x1fc431f8`) and `0x1fc66b08` (call `0x1fc66c9c`; its callers are `0x1fc4f2f0`, `0x1fc580f0` and `0x1fc69ff8`); whether a default boot runs them or only the diagnostic command was not traced |
| `0x1fc2c340`, the helper that clears a head's pending interrupt status (it brackets the store with the interrupt-state save and restore pair `0x1fc6b934` and `0x1fc6b99c`) | `sw 0x41` to `+0x114`, the low word of INT_RST_STAT (`0x1fc2c388`). IRIX's bridge error clean-up writes the same value; what bits 0 and 6 mean was not decoded | clears the head's pending status before a configuration read of a slot that may be empty, and again afterwards when the read raised status bit `0x800`, tested at `+0x104`, or at `+0x174` for part `0xd002` from manufacturer `0x24` (`0x1fc47e84` to `0x1fc47ed4`) | the guarded configuration reader `0x1fc47d44` (calls at `0x1fc47d64`, `0x1fc47e2c` and `0x1fc47e9c`); the reader is called from `0x1fc42334`, `0x1fc426ec` (the per-window probe of the device scan `0x1fc4247c`), `0x1fc4355c`, `0x1fc48148` and `0x1fc48278` |

These routines write INT_ENABLE, INT_RST_STAT and INT_HOST_ERR and nothing else. **No store whose base is a bridge or PIC writes INT_MODE (`+0x118`, `+0x11c`), INT_DEVICE (`+0x120`, `+0x124`),
any INT_ADDR (`+0x130` to `+0x16c`) or a PIC force register (`+0x180` to `+0x1ff`)**, so the PROM assigns no interrupt input to any device and gives none a destination
address. That is established for the CPU PROM code region, `0x1fc00000` to `0x1fc6c000`; the rest of the payload is data.

Stores at those displacements do exist, so an offset-only scan looks like a contradiction. The code region holds 72 stores at `+0x118` to `+0x16f` and 173 at `+0x100` to `+0x1ff` (46 of them
byte stores); every one was traced to its base. Ten of the 173 have a bridge base: the head reset (`0x1fc41f7c` to `0x1fc41fb4`, five), the diagnostic (`0x1fc4cd64`, `0x1fc4cd90`, `0x1fc4ce68`, `0x1fc4cf04`) and the clear
helper (`0x1fc2c388`). Of the 72, only two do, both the INT_HOST_ERR low word (`0x1fc41f8c`, `0x1fc4cd90`). The other 70 are in these groups (counts are of the 72):

| Target and base | Sites | What is written | Runs |
|---|---|---|---|
| The kernel directory in node memory, through the uncached memory window `0x96<<56 \| nasid<<33` at node offset `0x2000`. This is RAM, not a register block: the same window holds the launch blocks at `0x2400` and the directory entry whose `+0x48` field points at the KLCONFIG list ([restart blocks](prom-restart-blocks.md), [KLCONFIG insertion](prom-baseio-io9-init.md)). A bridge or widget window is `0x92<<56 \| nasid<<33 \| widget<<24`, a bridge only for a bridge's widget number (widget 1 is the Bedrock's own register alias) | `0x1fc606ac` to `0x1fc60704` in `0x1fc60694` (8) | 0x40-byte entries: magic `+0`, offset `+8`, size `+0x18`, count `+0x20`, stride `+0x28` (fields named by position). Entry 4 at `+0x100`: offset `0x40000`, size -1, count 1, stride 0, so `+0x118` = -1, `+0x120` = 1, `+0x128` = 0. Entry 5 at `+0x140`: magic at `+0x140`, `+0x148` = `0x4c000`, `+0x158` = `0x20000`, `+0x160` = 4, `+0x168` = `0x8000`. Entry 6 at `+0x180`: offset `0x20000`, size `0x10000`, count 1 | once per node: node bring-up (call `0x1fc5808c`, then `0x1fc60564`) and the boot node after the "Initializing kldir." message (call `0x1fc60848`) |
| Saved CP0 state in RAM: Status `+0x100`, Cause `+0x108`, EPC `+0x110`, BadVAddr `+0x118`, ErrorEPC `+0x120`, CacheErr `+0x128`, LLAddr `+0x130` | `0x1fc057e8` to `0x1fc05818` (4) | the CP0 registers, each read with `mfc0` or `dmfc0` just before its store | the register-save routine that fills a context record (callers not traced) |
| The same saved CP0 record, through a pointer | `0x1fc3be84` to `0x1fc3bed8` in `0x1fc3be14` (2) | the monitor's set-CP0-register command: selectors 12, 13, 14, 8 and 30 store at `+0x100`, `+0x108`, `+0x110`, `+0x118`, `+0x120`, then it prints that it changed the saved value, not the register | only when a user sets a register at the monitor |
| A 1464-byte PROM record with a 128-byte character ring at `+0x52c` (indices at `+0x5ac` and `+0x5b0`) and a table of 24-byte entries from `+0x148` (state word -1 marks a free entry) | `0x1fc0d4c0`, `0x1fc0d54c`, `0x1fc0d5d4`, `0x1fc0d604`, `0x1fc0d9ac`, `0x1fc0da88`, `0x1fc0eaa4`, `0x1fc0f388`, `0x1fc0f3b0`, `0x1fc0f540` to `0x1fc0f54c`, `0x1fc63e54` to `0x1fc63e74`, `0x1fc64144` to `0x1fc64194`, `0x1fc67d3c` (20) | flags, counts and the free marker of that software record; the bases are record pointers passed as arguments or returned by the entry lookups `0x1fc0f2e8` and `0x1fc64198` | whenever the console path or the entry table runs |
| A card's direct-mapped window, address from the window builder `0x1fc45c2c` (widget base plus a device window of `0x200000` or more, above the bridge's own 2 MB of registers) | `0x1fc2bc68` to `0x1fc2bf90` in `0x1fc2b9fc` (8) | words at `+0x148` and `+0x144` of the card's registers, with reads of `+0x140`; the routine also programs the card's BARs through `0x1fc45d10` and `0x1fc45f7c` | a PCI card test; its callers were not traced |
| The crossbar's per-link registers at 64-byte spacing: the crossbar widget plus `(port & 7) << 6`. [The crossbar register list](../../../devices/xbow/registers.md) has link arbitration upper at `+0x118` and lower at `+0x120` | `0x1fc4bd64`, `0x1fc4bd70`, `0x1fc4d5fc`, `0x1fc4d610`, `0x1fc4d7ec`, `0x1fc4da04`, `0x1fc4da70`, `0x1fc4da90`, `0x1fc4db20`, `0x1fc4ded4`, `0x1fc4dfbc`, `0x1fc53204` (12) | the low words of the arbitration registers (`+0x11c`, `+0x124`, and the same registers of later links at `+0x19c`, `+0x1dc`): zeros, and bits 1, 2, 5 and 9 OR-ed in | link bring-up: the port walker `0x1fc4c5e4` calls `0x1fc4bd30` for each port whose part is `0xc002`, `0xd002`, `0xd102` or `0xd112` |
| Bedrock I/O interface (II) registers at `0x9200000001c00000` plus the node: `+0x100` local access protection, `+0x110` outbound and `+0x118` inbound widget access, `+0x128` link control, `+0x150` scratch ([II register list](../../../devices/bedrock_ii/registers.md)) | `0x1fc4dc0c`, `0x1fc4e8a8`, `0x1fc4eaec`, `0x1fc4eb94`, `0x1fc4ee9c`, `0x1fc4ef18`, `0x1fc4ef24`, `0x1fc4ef30`, `0x1fc4efbc`, `0x1fc57eb8`, `0x1fc58040`, `0x1fc58244`, `0x1fc58254`, `0x1fc60d28` (14) | `0xff01` into the inbound widget access mask, read-modify-writes of link control and scratch, zeros into II registers at `+0x130` to `+0x158` | node and I/O-interface bring-up |
| Bedrock network interface (NI) at `0x9200000001e80000` plus the node | `0x1fc578e0` in `0x1fc57864` (1) | zero to `+0x118` (and to `+0x100` at `0x1fc578d4`); the same routine sets `+0x10` to 1 and `+0x20` to `0x166` | node bring-up (call `0x1fc57ab4`) |
| Bedrock crossbar unit (XB) at `0x92<<56 \| 0x1f00000` plus the node | `0x1fc679ac` in `0x1fc67868` (1) | zero to `+0x120` through `+0x190` of the Bedrock block at `+0x1f00000`, in a 15-doubleword loop; the kernel's `hub_error_clear` writes the same `+0x1f00120` range ([Bedrock register list](../../../devices/bedrock/README.md)). Which unit's error-clear registers these are is inferred: the [XB register list](../../../devices/bedrock_xb/registers.md) places the crossbar's own error-clear block at `+0x700120` | node bring-up (calls `0x1fc57aac`, `0x1fc4f2d4`, `0x1fc69e34`) |

The 101 stores outside `+0x118` to `+0x16f` follow the same pattern. Besides the bridge sites above they include the Bedrock error-clear and real-time compare registers (`0x1fc172b0`, `0x1fc656bc`, `0x1fc656f4`, `0x1fc688e4`,
`0x1fc69274`, `0x1fc694bc`, `0x1fc69918`, `0x1fc69a9c`) and the byte stores at `+0x170` to `+0x17f` (`0x1fc2afcc`, `0x1fc2afdc`, `0x1fc2b3a4` to `0x1fc2b9e8`, `0x1fc45ae8` to `0x1fc45b7c`, `0x1fc472c0` to `0x1fc47988`),
which are a widget base plus `0x20000`, the configuration window of device 0, not the interrupt block (which device they program was not identified). Stores whose offset is added to the base by `ori`, `daddiu` or `li` within 30 instructions were searched
separately for the same offsets and found only Bedrock register addresses. The scan is able to find a bridge store: it finds the head reset, the diagnostic and the clear helper above.

Stores with displacement `0x3c` to `0x3f` (27 in the code region) fall in three groups, none a PCI configuration write:

- Widget interrupt-destination registers: `+0x34` and `+0x3c` are the low words of the widget's `+0x30` and `+0x38` ([crossbar list](../../../devices/xbow/registers.md)). They are written by the widget pattern test `0x1fc4be6c` (`0x1fc4c050` to `0x1fc4c274`), the port walker `0x1fc4c5e4` (`0x1fc4c6a0`, zero) and the bridge diagnostic `0x1fc4ca98` (`0x1fc4cc2c`, `0x1fc4cd58`, `0x1fc4cf0c`).
- Offset `0x3c` of an IOC3's memory-mapped BAR 0 window, zeroed beside stores to `+0x28` and `+0x34` (`0x1fc2b0c4`, `0x1fc2c158`, `0x1fc47244`, `0x1fc66930`). The IOC set-up `0x1fc2c0fc` (called from `0x1fc46f34` and `0x1fc46f48`
  after the BAR programmer `0x1fc4662c`) branches on the configuration id: `0x000310a9` writes `+0x28` = `0x7ae5e`, `+0x3c` = 0 and `+0x34` = `0x3000c0` of the BAR window, and `0x100a10a9` (the IOC4) writes `+0x20`, `+0x38` and `+0x30`;
  the serial init `0x1fc2b094` repeats the IOC3 sequence. In [the IOC3 list](../../../devices/ioc3/registers.md) `+0x28`, `+0x34` and `+0x38` are the serial control and the GPIO control registers; the list has no entry at `+0x3c`.
- Fields of PROM records: the flash record (`0x1fc1dc28`, `0x1fc1dc48`), stack buffers (`0x1fc1e9e8`, `0x1fc20400`), record copies (`0x1fc1f470`, `0x1fc4f554`) and the KLCONFIG component records (`0x1fc44df8`, `0x1fc46ab0`,
  `0x1fc51880`, `0x1fc518a0`, `0x1fc53e80`, `0x1fc53e8c`, `0x1fc542a4`, `0x1fc54794`, `0x1fc5490c`).

## PCI configuration offset 0x3c and 0x3d

None. All configuration-window access in the CPU PROM goes through the address builder `0x1fc47b04` (14 call sites in 11 functions). The functions around it are readers at fixed
offsets: `0x1fc47be8` reads `+0x0c`, `0x1fc47c9c` reads `+0x08`, `0x1fc47d44` reads `+0x00` under a fault guard (and clears the head's pending status around it, `0x1fc2c340` above). The writers are the base-address programmers
`0x1fc45d10`, `0x1fc45f7c` and `0x1fc4662c` (BARs at `+0x10` to `+0x24` and `+0x30`, the command word at `+0x04`; `0x1fc45f7c` also writes `0xff00` at `+0x0c`), the configuration diagnostic `0x1fc4247c`
(BAR 0 at `+0x10`), the IOC3 and IOC4 set-up `0x1fc2c0fc` (command word `+0x04` OR 6 and `+0x0c` = `0xff00`, only for ids `0x000310a9` and `0x100a10a9`) and one read-modify-write of the dword at `+0x50` inside `0x1fc47fe8` (`0x1fc485ac` to `0x1fc485d8`: byte `+0x52` set to 6, the OPTi USB part's workaround on [the USB page](../../../platforms/ip35/usb-ohci.md)). No call passes the constant `0x3c` or `0x3d` to an accessor (no immediate from 60 to 63 within 12 instructions before a call to any of these routines), and none of the 27 stores at displacement `0x3c` to `0x3f` has
a configuration-window base (above). So the PROM writes neither the PCI interrupt line nor
the interrupt pin.

## What the PROM does for a QLogic ISP10x0

The PROM image holds PCI identification for `1077:1020`: the id dword `0x10201077` is built from immediates (`lui 0x1020` and `ori 0x1077`) at `0x1fc4693c` to
`0x1fc46940`, and the ISP12160's `0x12161077` at `0x1fc46730` and `0x1fc467f0` (the `1077:2200` family at `0x1fc46808`). They are in the base-address programmer `0x1fc4662c`
(called from `0x1fc46dcc` and `0x1fc47fe8`, nine sites). For the id `0x10201077` the routine writes the command word `+0x04` with bits 1 and 2 set (memory and bus-master enable), writes BAR 0 and BAR 1 with the same assigned
address (`0x1fc4679c` and `0x1fc467a0`), and writes the head's Device(n) low word to point the window at it: bits 12:0 replaced by `0x1000 | (BAR >> 20)` (mask `0xffffe000`), store `0x1fc46724`. It writes no interrupt
line. So on a head the PROM scans, an ISP1040 is given memory and bus-master enable and a window, and its interrupt routing is left to the kernel's rule
([the head E page](../../../platforms/ip35/origin300-head-e-option-slots.md)). Whether the Fuel's PROM reaches this routine for head E (widget 14) is inferred: the scan loop `0x1fc4247c` has no widget-number test.

## The BaseIO monitor

Surveyed by the same method over the code region `0x13000000` to `0x130e5000` (the rest of the image is data). The CPU PROM sections above were re-traced base by base; this survey was not repeated that way. The monitor's bridge code is PIC-only: its part-number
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
