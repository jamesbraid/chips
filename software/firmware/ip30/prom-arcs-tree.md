# IP30 PROM: the ARCS component tree and its identifier strings

Question answered: which class, type, flags and identifier string does the Octane (IP30) 6.5.30 PROM give each node of its ARCS configuration tree, and
is there a node called "IP30-Internal Bus"? Ratings follow [AGENTS.md](../../../AGENTS.md): **established** (read in the disassembly, address cited),
**inferred** (reasoned, reasoning given), **unknown**. Nothing here was read from a real Octane.

Evidence: `root/firmware/IP30prom.bin` (`platforms/ip30/prom.bin`, 879,312 bytes, sha256 `ee4722ca…`, banner Rev 4.17), flat at `0x9fc00000`, read as
big-endian MIPS64 with `objdump`. Addresses are program addresses. The image holds an older stage (banner Rev 4.9) near file offset `0x19000` with a second
copy of the root template at file offset `0x21ee0`; the main firmware is the copy from `0x30000` up and is the one read here.

## Short answers

1. The PROM has no node, template or string named "Internal Bus" or "IP30-Internal Bus". A search of the image's strings finds "SGI-IP30", "MIPS-R10000",
   "pckbd" and "ioc3" but no "Internal Bus" in any case (a positive control: "Internal controller error" and "Internal (0)" are found by the same search).
   The only bus-level adapter records are `heart` and the widgets behind it (below). Established for the image; the hardware graph an IRIX kernel builds
   later is a different thing.
2. The root identifier is `SGI-IP30`, the processor `MIPS-R10000` (or `-R12000` or `-R14000`), the floating-point unit `MIPS-R10010FPC` (or `-R12010FPC`,
   `-R14010FPC`). Established.
3. Keyboard controller identifier `pckbd` and pointer controller identifier `pcms`; their peripherals carry no identifier. Established.

## Node records

Each record is `0x38` bytes of big-endian words: `+0x00` class, `+0x04` type, `+0x08` flags, `+0x0c` version and revision halfwords (the constant `0x00400000`,
so version `0x40`, revision 0, in every record), `+0x10` to `+0x2b` key, affinity and configuration size (the word at `+0x1c`, the affinity mask, is 1 in the processor, cache,
memory, serial, keyboard, pointer, Ethernet and SCSI records and 0 in the root, `heart`, widget and IOC3 records), `+0x2c` identifier length, `+0x30` identifier pointer (64-bit, `0xffffffff9fc…`, or 0). The records are static templates in the image, copied
by the PROM's `AddChild` (`0x9fc4be74`) when it builds the tree. Class and type numbers use the standard ARCS enumerations with `Memory` as class 3 and type 8,
which the records themselves confirm (the keyboard controller is class 5, type 23; the keyboard peripheral class 6, type 33; the network controller type 19).
Established for the numbers; the enumeration names are the ARCS ones.

| Node | Class / type | Flags | Identifier | Template | Built at |
|---|---|---|---|---|---|
| Root | 0 system / 0 ARC | 0 | `SGI-IP30` | `0x9fcc14e8` | `0x9fc513a4` |
| Processor | 1 / 1 CPU | 0 | `MIPS-R10000`; `MIPS-R12000` when PRId implementation (bits 15:8) is `0x0e`; `MIPS-R14000` when `0x0f` | `0x9fcc1520` | `0x9fc5141c` |
| Floating-point unit | 1 / 2 FPU | 0 | `MIPS-R10010FPC`; `MIPS-R12010FPC`; `MIPS-R14010FPC`, chosen by the same PRId test | `0x9fcc1558` | `0x9fc5141c` |
| Primary instruction cache | 2 / 3 | 0 | none | `0x9fcc1590` | `0x9fc5141c` |
| Primary data cache | 2 / 4 | 0 | none | same record, type rewritten at `0x9fc515d8` | `0x9fc5141c` |
| Secondary cache | 2 / 7 | 0 | none | same record, type rewritten at `0x9fc51650`, added only when the secondary-cache word is non-zero | `0x9fc5141c` |
| Memory | 3 / 8 | 0 | none | `0x9fcc15c8` | not traced |
| HEART | 4 adapter / 38 | 0 | `heart` | `0x9fcc5558` | `0x9fc5b9e4` |
| Widget behind HEART (Bridge or XBridge) | 4 / 39 | 0 | the "Name:" field of the Bridge's one-wire part, read at run time | `0x9fcc1f88` | `0x9fc52f04` |
| IOC3 | 4 / 13 multifunction | 0 | `ioc3` | `0x9fcc74b8` | not traced |
| Serial controller | 5 / 18 | 0 | `IP30 tty` | `0x9fcc7418` | `0x9fc5ea34` |
| Serial line | 6 / 35 | `0x78` (ConsoleIn, ConsoleOut, Input, Output) | none | `0x9fcc7450` | `0x9fc5ea4c` |
| Keyboard controller | 5 / 23 | 0 | `pckbd` | `0x9fcd2c30` | `0x9fc6a260` |
| Keyboard | 6 / 33 | `0x2a` (ConsoleIn, Input, ReadOnly) | none | `0x9fcd2c68` | `0x9fc6a298` |
| Pointer controller | 5 / 22 | 0 | `pcms` | `0x9fcd2ca0` | `0x9fc6a31c` |
| Pointer | 6 / 32 | `0x22` (Input, ReadOnly) | none | `0x9fcd2cd8` | `0x9fc6a33c` |
| Ethernet controller | 5 / 19 | 0 | `ef0` | `0x9fcba660` | `0x9fc459d0` |
| Ethernet | 6 / 36 | `0x60` (Input, Output) | `ef0 ethernet (100/10 base-T)` | `0x9fcba698` | `0x9fc459d0` |
| SCSI adapter | 4 / 11 | 0 | `QLISP1040` | `0x9fcba318` | not traced |
| SCSI peripheral | 6 / 30 as stored | 0 | none in the template | `0x9fcba628` | `0x9fc3af70` |

Notes, all established unless said otherwise:

- Processor and floating-point identifiers: the builder reads the processor revision register (`mfc0 $15` at `0x9fc54034`) twice, tests bits 15:8 against `0x0e` and
  `0x0f`, and overwrites byte 7 of the identifier with `'2'` (`0x32`) or `'4'` (`0x34`) at `0x9fc516b8` to `0x9fc51704`. Both tests use the processor revision
  register (the second call is to the same routine, not the floating-point revision routine at `0x9fc54048`). A part with another implementation code keeps the
  `R10000` strings.
- The caches have no identifier; their key word packs three small fields computed from cache-size words held in RAM (`0x9fc51510` to `0x9fc5165c`); not decoded further.
- The Bridge widget node's identifier is a heap copy of the text after `Name:` in the Bridge NIC string (`0x9fc52fd8` to `0x9fc5320c`: read with `0x9fc6de58`, then the
  `Name:` token search at `0x9fc6dd9c`). Its value on the system board is inferred to be `IP30`: the power-on test compares the system-board NIC string with
  `Name:IP30` (string at `0x93a60`). What the module's Bridge reports is unknown (no capture). The IRIX 6.5.7 power-on test makes the same comparison against the Bridge NIC register at offset `0xb0` (software expectation), so the system-board record is read from the Bridge's NIC pin; see [the board-record section](prom-environment.md#one-wire-board-records-the-power-on-test-expects). That a stock PROM 4.17 reads the same register is inferred from the shared `Name:IP30` string.
- The widget builder `0x9fc5b938` runs for widgets 15 down to 9 (loop at `0x9fc5ba1c` to `0x9fc5ba3c`, so widget 14 is tried too, widget 8 is not): it first tests the
  Crossbow link (`0x9fc6b0d4`), then reads the widget id word. See [../../../platforms/ip30/xio-slots.md](../../../platforms/ip30/xio-slots.md#how-the-prom-probes-widgets).
- SCSI peripheral, disk controller, and further SCSI nodes take class and type from the device's inquiry data at run time; their identifiers were not traced.
- The graphics board has no template of its own in the image (no display-controller record, class 5 type 20, is found by the template scan). The console path
  string `video()` is a path name, not a tree identifier. Inferred from the scan; the code that adds the XIO option boards (class 4 records) was not read.
- Order below the root, and the memory and IOC3 builders: unknown, not read.

## Keyboard and mouse identifiers against the O2

The O2 PROM uses the same two identifiers (`pckbd` with length 7, `pcms` with length 4, see
[../ip32/prom-firmware-keyboard.md](../ip32/prom-firmware-keyboard.md)) but numbers the types one higher (keyboard controller 24, pointer controller 23): the two
PROMs use different type enumerations, so a type number cannot be copied between them. Established for both images.

## What a Windows NT loader can rely on

A loader or HAL that looks for a node by identifier can use `SGI-IP30` for the root and `pckbd`, `pcms`, `ioc3`, `heart`, `IP30 tty`, `ef0` for the controllers; one
that wants an adapter named for an internal bus will find none. The identifiers are those of the 6.5.30 PROM; the older Rev 4.9 stage carries `SGI-IP30` too and was not read further.
