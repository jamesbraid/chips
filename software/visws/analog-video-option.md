# Visual Workstation 320 and 540: the analogue video chips and `sgijack.sys`

What SGI's `sgijack.sys` ("SGI 320/540 Video Jack System Driver", version 5.2.2) drives, how it reaches the hardware, and what a model
needs so the driver loads cleanly. The frame transport, the four video channel windows and their interrupts belong to a different
driver and are covered in [video-io.md](video-io.md) (`sgilivid.sys`); this page covers only the control path to the analogue
front end. The one-paragraph inventory in [nt-drivers.md](nt-drivers.md#analogue-video-option-sgijacksys-522-jack-video-interface)
is not the reference where they differ; this page is.

**Grades** follow [the directory README](README.md): *established* (read in full from a shipped binary), *inferred* (reasoned,
reasoning given), *unknown* (route that would settle it given). Addresses are virtual addresses in the driver image (image base
`0x10000`) unless stated. Function names are the ones the driver's own symbol file carries (`sgijack.dbg`, `sgijack.pdb` in the
same package); nothing is copied from the binaries.

## Short answers

| Question | Answer | Grade |
|---|---|---|
| Is it a PCI card? | No. The driver makes no PCI call, takes no PCI ID and has no interrupt or DMA. It reaches the hardware through one 32-bit memory-mapped I2C master at physical `0xff005000`, `0x20` bytes. There are no PCI IDs to model | established (imports are `HalGetEnvironmentVariable` plus memory and registry calls only; `MmMapIoSpace` at `0x11ba0`) |
| Board name | "Jack Video Interface", short name `JVI`, one board record `avb` at `0x139e8` | established (`.data` record; strings at `0x12a94`, `0x12a90`) |
| Chips on it | Three I2C parts: video decoder `chip_7111A` at write address `0x48`, video encoder `chip_7121` at `0x88`, I2C I/O expander `chip_8574` at `0x40` | established for the symbol names and addresses; that they are a Philips SAA7111A, SAA7121 and PCF8574-family part is inferred (names and register maps agree; no part markings seen) |
| Which connectors? | The decoder and encoder carry the machine's composite and S-Video input and output (the owner's guides list both as standard ports). The driver also names SDI input and output devices and a genlock input, which belong to a separate digital option | inferred, see [What the board is](#what-the-board-is) |
| Does it use DMA, interrupts, a format model? | Not this driver. It is a register-by-register control path for the three chips; pixel transport is `sgilivid.sys` | established (no `IoConnectInterrupt`, no DMA imports) |
| What does a model need for a clean load? | Nothing at all if the firmware says the hardware is absent; a status-idle I2C master that acknowledges the three addresses if it says present | established for both paths, see [Minimal model](#minimal-model) |

## Provenance

| File | Build | SHA-256 |
|---|---|---|
| `sgijack.sys` in `SGIDMediaSW522w2k.exe` (archive.org item `sgi_320_540_drivers`), Digital Media Software 5.22 for Windows 2000 | linker time 28 Oct 2001 17:43 UTC, 20,320 bytes | `7f94ba7d7f76800815fd4d38a65e3d0d28d0a3b94a913a523a7366b117e5eef1` |
| `sgijack.sys` in `SGIDMediaSW522nt4.exe` (same item), NT 4.0 | linker time 28 Oct 2001 18:05 UTC, 19,664 bytes | `d6c9d4a608bd9767c0142a2ba32517ca300531b9f9fa46eb4bea690c9fdf1a00` |
| `sgijack.pdb` in the W2K package | | `0406cbb83a079e355cfab6134f35057c2a8a314ac889f0e0e73d384f826e123e` |

Both installers are InstallShield self-extractors; the files above were unpacked with a small reader written for this work. Addresses
below are from the Windows 2000 build, which carries the I2C error handling (timeout and bus-error strings) the NT 4.0 build
lacks. The 1999 build on Recovery CD-2 (15,216 bytes) was not read again; [nt-drivers.md](nt-drivers.md) records that it has the same
three chips and window. Whether the NT 4.0 2001 build differs in table contents was not diffed table by table (unknown; the
string sets agree except for the W2K error texts).

## What the board is

- **One board record, three chips.** `avb` (`0x139e8`) is named "Jack Video Interface" and lists three chip records
  (`0x133e8`, `0x139a0`, `0x139c8`) by pointer; the count word at `0x139f2` is 3 (established).
- **Decoder**, `chip_7111A` (`0x133e8`): "Video Decoder", nickname `VIP`, I2C write address `0x48`, registers `0x00` to `0x1f`. The
  register table `chipregs_7111A` (`0x131e8`, 32 entries of 16 bytes) names them: chip version (0), four analogue-input controls
  (2 to 5), horizontal sync start and stop (6, 7), sync control (8), luminance control, brightness and contrast (9 to 0xb), chroma
  saturation, hue and control (0xc to 0xe), format/delay control (0x10), three output controls (0x11 to 0x13), vertical gate start,
  stop and MSB (0x15 to 0x17), text-slicer status and two bytes (0x1a to 0x1c) and status (0x1f). Established as the driver's own table.
- **Encoder**, `chip_7121` (`0x139a0`): "Video Encoder", nickname `ENC`, write address `0x88`, registers `0x26` to `0x7f`
  (`chipregs_7121`, `0x13400`): wide-screen-signalling (0x26, 0x27), burst start and end (0x28, 0x29), copy-guard (0x2a to 0x2e), input
  port control (0x3a), chroma phase, U and V gain and black level (0x5a to 0x5f), standard control (0x61), burst amplitude
  (0x62), four subcarrier bytes (0x63 to 0x66), closed-caption bytes (0x67 to 0x6a), receive-port and trigger control (0x6b to 0x6e),
  caption and teletext enables and positions (0x6f to 0x7c) and two teletext-disable registers (0x7e, 0x7f). Established as the driver's table.
  Every encoder register entry has flag bit 1 clear, so a read is answered from the driver's cache and never goes over I2C (see
  `read_reg`, below; established, `0x10b62`..`0x10b8e`). The chip record's own flag word `0xff00000d` also has bit 1 clear, which
  would make any hardware read use the no-sub-address form.
- **Expander**, `chip_8574` (`0x139c8`; a duplicate at `0x13190` is the unused static): "i2c Expander", nickname `IOX`, write
  address `0x40`, one register "digital in signal sense" (`DIN`, write mask `0x3f`, read-only volatile). Its flag word is zero, so it is
  accessed as a bare byte with no sub-address (established). Bits 7:6 of the byte read are not in the write mask; the driver stores
  them as the board version (below).
- **Per-standard presets.** Each register entry carries two default bytes, one per preset, chosen by a byte of the chip record
  (`+0x12`, sign-extended; established that two columns exist, `0x10fb3`..`0x10fbe`). The encoder's subcarrier registers hold
  `1f 7c f0 21` in the first column and `cb 8a 09 2a` in the second, the standard NTSC and PAL subcarrier increments, so the columns are
  NTSC and PAL (inferred). The decoder's first column is `df 23 00 00 eb e0 88 82 7f 4b 44 fe 01` for registers 2 to 0xe
  (second column differs in registers 3, 4, 5, 9 to 0xe). These are the driver's defaults, not read-back values.
- **What it is not.** `sgilivid.sys` owns the four video channel windows `0xf8000000` to `0xfb000000`, the Lithium control pairs and
  interrupt levels 16 to 19 ([nt-drivers.md](nt-drivers.md#video-capture-and-output-sgilividsys-522), [video-io.md](video-io.md)).
  Pixel data does not pass through the I2C master.

**On board or option card.** The 320 and 540 owner's guides list composite and S-Video input and output among the standard ports
([platforms/visws/README.md](../../platforms/visws/README.md#models)), and the user-mode Video Abstraction Layer (`sgival.dll`) names
"Composite (RCA) Input 1", "Y/C (S-Video) Output 1" and a "Jack Video Interface" next to "Digital Video Input 1 and 2" and
"Digital Video Output 1 and 2" with dual-link and loopback modes. The driver's eighteen devices (nine jacks and nine shared-handle
copies: composite 1 in and out, S-Video 1 in and out, SDI 1 and 2 in and out, genlock in) cover both. The three chips named above serve the
composite and S-Video jacks; the SDI jacks would need an SDI serialiser, which no register table here describes. The note
that the analogue chips are an "optional board" came from the driver's firmware checks, which gate the whole I2C path
([below](#presence-and-load)); the owner's guides say the connectors are standard. So the I2C chips are most likely on the system board
(inferred; a board photograph or schematic would settle it) and the "option" is the digital/SDI board, whose existence the expander's
"digital in signal sense" byte and the registry key `\SD1100` suggest (inferred; the name `SD1100` is the only product string).

## The I2C master at `0xff005000`

Physical `0xff005000`, `0x20` bytes, mapped uncached with `MmMapIoSpace` in `AnVidMapRegisters` (`0x11b7c`, call at `0x11ba0`);
all accesses are 32-bit (`READ_REGISTER_ULONG`, `WRITE_REGISTER_ULONG`). The driver touches three registers; no driver-internal path uses
the others; the controller get and set I/O controls read and write the 32-bit word at `base + index` for any byte index from user mode
(`0x11bce`, `0x11bfa`, established), so a user program can reach every register in the window. Meaning below is the driver's use; the hardware
documentation is not held, so every behavioural statement is a **software expectation**.

| Offset | Access | Use | Function |
|---|---|---|---|
| `+0x00` | write | reset and mode: the reset routine writes `0x80`, waits (`reset_delay`, 500 units), writes `0x00` (or `0x40` when bit 3 of the board record's byte `+0xb` is set; it is clear in the shipped record), waits again | `AnVidi2c_reset` `0x10aec` |
| `+0x10` | read, write | status when read, command when written | `0x10ea2`, `0x10cb6`, `0x10da3`, `0x10b62`, `0x10f7e` |
| `+0x18` | read, write | data byte, in and out | `0x10b62`, `0x11034` |

**Status bits** (`getUllBit` at `0x10d36` selects bit 0, 1, 2, 4, 5 or 7 of the value; the driver tests only 0, 4, 5 and 7):

| Bit | Test | Meaning as used |
|---|---|---|
| 0 | `force_bus_idle` (`0x10ea2`) | set while the bus is busy; the driver clears bit 0 of the command, waits up to `IDLE_WAIT_TIMEOUT` (1000) polls with `force_idle_delay` between, then fails with "Idle Timeout ERROR" |
| 4 | `wait_for_xfer_done` (`0x10cb6`) | set while a byte transfer is in progress; polled up to `XFER_WAIT_TIMEOUT` (1000) times, else "Xfer Done timeout ERROR" |
| 5 | `wait_for_ack` (`0x10da3`) | set while waiting for the slave's acknowledge; polled up to `ACK_WAIT_TIMEOUT` (1000) times, else "wait for ack timeout ERROR" |
| 7 | `force_bus_idle` after the idle wait | set means bus error ("Bus Error ERROR") |

A status register that reads zero is therefore "idle, not busy, acknowledged, no error" for every path (established, read in full).

**Command values written to `+0x10`**: `4` and `5` (through `force_bus_idle`, issued before an address byte; `5` is the form used for a
read or a repeated start), `1` (continue: follows an address byte, sent before a data or register byte), `3` (receive a byte) and `0`
(finish). Established as the values and their order; their names are inferred.

**Byte-write sequence** (`write_adrs` `0x11034`, `write_reg` `0x10f7e`; retried up to `retrycount` = 2 times on timeout):
`force_idle(4)`; data = chip write address; wait ack; data = register number; wait ack; command `1`; data = value; wait ack.
**Byte-read sequence** (`read_reg` `0x10b62`): for a chip with sub-addressing (decoder): `force_idle(5)`; data = write address; wait ack;
command `1`; data = register number; wait ack; `force_idle(5)`; data = write address `| 1`; wait ack; command `3`; wait xfer done;
read data; command `0`. For the expander (no sub-address): `force_idle(5)`; data = address `| 1`; wait ack; command `3`; wait; read
data; command `0`. (Established as the sequence; the `5`-before-read distinction is the code's.)

A register is served from the cache (byte `+0xb` of its table entry) instead of the bus when the driver's global
`always_read` (`0x13efc`, zero) is zero and the entry's flags (byte `+0xd`) have bit 1 clear (`0x10b77`..`0x10b8e`). Bit 2 of the
flags marks a read-only register: `write_reg` refuses it with `STATUS_IO_DEVICE_ERROR` (`0x10f7e`..`0x10f97`). The decoder's
configuration registers (flags `0x02`), version, status and text-slicer entries (flags `0x02` or `0x06`) and the expander byte are
read from hardware; the encoder registers and the decoder's reserved entries other than register 1 (flags `0x00` or `0x01`) are not. When
the driver has no analogue hardware, the controller get and set I/O controls use a 256-byte array in the driver instead (`0x13f20`).

## Presence and load

`DriverEntry` (`0x12548`) does, in order (established):

1. Creates eighteen jack devices (`AnVidCreateJackDevice` `0x10440`; names `\Device\sgijack_composite_1_in` through
   `\Device\sgijack_genlock_in_SH` with `\DosDevices\SGIJACK_*` links; list at `0x11c40`..`0x12528`) and then a main device
   `\Device\sgintjack` / `\DosDevices\SGIJACK` (`AnVidCreateDevice` `0x1286e`).
2. `AnVidQueryHardwareConfiguration` (`0x113a8`) sets `analogHardware` (`0x13ee0`). Hardware is present when **all** of these hold: the
   ARC `SystemBiosDate` (`\Registry\Machine\Hardware\Description\System`, value `SystemBiosDate`) is not a September-1998-or-earlier
   date (month 9 or less, day `0x10` or less, year 98 means "old firmware, no board"; `0x114b6`..`0x114ca`), and the node found by the identifier
   `SGI REV INFO` has a **child** `MultifunctionAdapter\3` whose configuration-data value has a non-zero word at buffer offset `0x20`
   (`0x11697`: `cmp [esi+0x20],1; jb`; the NT 4.0 build's test is at `0x11e31`). A further condition applies in the NT 4.0 build: the local flag at `[ebp-0x10]`
   must also be zero (`0x11e37`). The flag is set while the path tokens are parsed (`0x11c19` to `0x11c64`); the parse alone does not show what it records.
   The path is built as `...\System\MultifunctionAdapter\<n>`, where `<n>` is the adapter that matched the identifier,
   and the driver then appends `\MultifunctionAdapter\3`, so it reads the fourth child of the REV INFO node, not the machine's fourth top-level adapter
   (the NT 4.0 build, `AnVidQueryHardwareConfiguration` `0x11b42`, and the 1999 build, `0x11d60`, are the same; in the NT 4.0 build the `MultifunctionAdapter` string at VA `0x11ac0` has no absolute reference, so this path is inferred there). The value is queried into a raw 36-byte buffer. Offset `0x20` is its last dword, after a 16-byte full-descriptor header and a 16-byte partial-descriptor header; it is read as the first dword of the node's device data (inferred from the
   registry layout of ARC configuration data; the buffer was not traced against a real tree). The buffer size, 36 bytes, equals the 8-byte descriptor prefix plus the `0x1c` bytes of the firmware's four-data-byte nodes ([../firmware/visws/boot-path.md](../firmware/visws/boot-path.md#the-configuration-tree)), which fits a child such as `COBALT I/O` and not the `0x118`-byte nodes. **The test is "word non-zero", not a bit**: neither build looks at bit 3 or any other
   bit of it. If the firmware creates the children in the order boot-path.md tabulates (SYS TYPE, BOARD REV, COBALT, COBALT I/O, DISPLAY ENGINE, ARC PROM; creation order was
   not traced separately), child 3 is `COBALT I/O`, whose data is the Cobalt I/O generation (1 to 6, or -2 on an unknown stamp), never zero on PROM 1.1005: then the analogue
   chips are present on every machine with that firmware, and absent on firmware that lacks the node or carries a September 1998 or older date (inferred).
3. Reads two firmware environment variables with `HalGetEnvironmentVariable` (`0x12528`: `ForceOptionBoard`; `0x1253c`: `AnalogVideo`).
   Each is true when its first character is `y`. `ForceOptionBoard` sets `forceOptionBoard` (`0x13edc`); `AnalogVideo`, when the variable
   exists, overwrites `analogHardware` with whether it begins with `y`.
4. `AnVidMapRegisters` (`0x11b7c`): **returns success without mapping anything when `analogHardware` is zero**. Otherwise maps
   `0xff005000` for `0x20` bytes; a failed map makes `DriverEntry` return `STATUS_NO_MEMORY` (`0x127c3`).
5. When `analogHardware` is set: two `AnVidi2c_reset` calls (`0x127ca`..`0x127e4`).
6. `AnVidUpdateDefaultsFromRegistry` (`0x11754`): for each chip, builds a registry path `...\Parameters\sgijack0\FACTORY\7111A`
   or `\7121` (strings at `0x116fc`, `0x11738`, `0x11748`; the expander has none), asks `RtlQueryRegistryValues` for one DWORD per register
   named by the table's nickname (missing key or value is not an error; the default is `0xff`), then writes each register through
   `AnVidChipsSetValue` (`0x11b10`). A failing I2C write here makes `DriverEntry` fail.
7. `AnVidStoreOptionBoardInfoInRegistry` (`0x1110c`): reads the expander's one register through `AnVidchipsGetValue` (`0x11a32`), shifts it
   right by 6 and stores it as `Version` under `\Registry\Machine\...\SD1100` (`0x110dc`, `0x110fc`).
   `AnVidchipsGetValue` returns the cached byte, with no I2C access, when `analogHardware` is zero, or when `forceOptionBoard` is set and
   the chip is the expander (`0x11a54`..`0x11a72`).
   The expander's register entry is read from hardware otherwise (flags `0x06`: read from the bus, read-only); its cached byte is `0x02` with write mask `0x3f` (table entry at `0x13958`
   in the NT 4.0 build; the same bytes in the 1999 build at `0x131c0`), so a driver with no analogue hardware, or with `ForceOptionBoard` set, reports expander byte `0x02`: board version 0, SDI 1
   in pair `10b`, the other two pairs `00b`, and the read **succeeds without any I2C access**. `sgival.dll`'s `ProbeForDigitalOptionBoard` (`0x6006b0be`) counts any successful read of control `0xcf`
   as "the card is there", so on such a driver the probe says yes whether or not a card exists. On a driver with analogue hardware and no `ForceOptionBoard` the read is
   the bus sequence of the byte-read section (write address `0x40`, read address `0x41`, command `3`, wait for transfer done): no acknowledge from the card's side makes the
   control call fail and the probe say no. Established as code (both builds); what a fitted card returns is unknown.

The registry file shipped with the driver sets only the service dependency (`sgijack.reg`: `DependOnService` is `sgilivid`) and no
`FACTORY` values (established).

## Driver interface

Four I/O controls on any of the jack devices, base code `0x222a80` and steps of 4 (`DispatchAnVid` `0x10800`; the order and mapping are
inferred from the compare chain): get register (4-byte input, calls `0x11a32`), set register (calls `0x11b10`), controller get value
(`0x11bce`) and controller set value (`0x11bfa`, writes through a 32-bit value at `base + index`; both are in the driver's error texts
"GET_REG", "SET_REG", "CTRLR_GET_VALUE", "CTRLR_SET_VALUE"). Their user-mode callers are `sgival.dll` and the Digital Media service
(`dmJackOpen`, `dmJackSetControls`, ...); the control-panel pages in `sgivcp.exe` and the diagnostic `viddiag.exe` go through them.
Unload (`0x10578`) deletes the devices and unmaps the window.

## Minimal model

| Goal | What to provide |
|---|---|
| Driver loads and the control panel opens, board reported absent | Nothing hardware-side. Make the driver conclude there is no analogue hardware: set the firmware variable `AnalogVideo` to anything other than `y` (it overrides the tree check whenever it exists), or leave the `SGI REV INFO` data word at buffer offset `0x20` zero. `MapRegisters` then never touches `0xff005000` and every chip access is served from the cache (established, `0x11b7c`, `0x11a32`) |
| Driver loads with the board present | An I2C master at `0xff005000`, `0x20` bytes, 32-bit accesses: `+0x10` reads as `0` (idle, not busy, no ack wait, no error) after any command write, `+0x18` is a byte that returns the addressed chip's register, `+0x00` accepts writes. Three I2C slaves: `0x48` (32 registers; chip version byte at 0; status at `0x1f`), `0x88` (accept writes, never read), `0x40` (a single input byte, bits 7:6 give the board version, bits 5:0 the digital-input sense). Any value is accepted: the driver does not check the chip version or the expander value |
| Video decode or encode that does something | Out of scope for this driver: the pixel path is `sgilivid.sys` ([video-io.md](video-io.md)); no frame data crosses this window |

A status register stuck at a non-zero bit 0, 4, 5 or 7 turns every access into a timeout or bus error and makes `UpdateDefaults` fail,
which fails `DriverEntry` (established).

## Open questions

- The decoder behind `0x48` and the encoder behind `0x88`: confirm the part numbers (board photograph, service manual, or an SGI parts list).
- Which ASIC decodes `0xff005000`: Lithium's audio pages sit next to it (`0xff001000`, `0xff00f000`, `0xff010000`) but no table here covers `+0x4000`
  (also unknown for the link block of [ieee1394.md](ieee1394.md)). Route: Lithium or Arsenic documentation, or the PROM's own I2C use (a search of the
  firmware for stores to `0xff005000`, not done).
- Reset values of `+0x00`..`+0x1c`, and the real meaning of command values and status bits: no specification held.
- Whether the REV INFO node's fourth child is `COBALT I/O` (creation order in the firmware), and whether any shipped machine has the analogue chips absent: a read of the `Configuration Data` value of `...\SGI REV INFO\MultifunctionAdapter\3` on a 320 and on a 540 would settle both.
- Which jack feeds which analog input (`AI11` to `AI22`) and which channel takes the output: the input-select table in `sgival.dll` is not decoded here (see [saa7111](../../devices/saa7111/README.md)). Route: decode that table from the DLL, or trace the jacks to the chip's analog pins on a board.
- The NT 4.0 2001 build's table contents (only string-level comparison done).
