# R3000 Indigo (IP12): keyboard and mouse

How the keyboard and mouse reach the CPU on the R3000 Indigo, and which of the [R4000 Indigo's](../ip20/keyboard-mouse.md) facts carry over. Short answer: the same device,
at the same addresses, on the same interrupt bit. There is no keyboard controller; both are channels of a Zilog Z85C30 behind the HPC1.

Labels are **established**, **observed**, **software expectation**, **inferred**, **approximation** and **unknown** per [AGENTS.md](../../AGENTS.md). Tags: **[public]** the HP-1 CPU board schematic 032-8044-003 revision C (sheets 17, 21);
**[binary]** the IRIX 5.3 R3000-board objects `sduart.a`, `keyboard.a`, `mouse.a` and header `IP12.h` (identified in [ip12-binaries.md](../../references/ip12-binaries.md)) and PROM 4.0.1 Rev C
(070-8088-xxx, sha256 `00b95651...54c01`, addresses below are its own). Nothing was measured on a board.

## Which chip, which channels

[public, established for the wiring] Sheet 17 draws two Z85C30PL chips on the HPC1's peripheral bus: U58, labelled "keyboard/mouse", and U52, "serial ports". Each is selected by its own
chip enable (`SCC.CE0-`, `SCC.CE1-`) and shares `SCC.RD-`, `SCC.WR-` and the `A/B` and `D/C` inputs from `PBUS.ADDR`. On U58 channel A carries `KBD.TXD` and `KBD.RXD`; channel B has `MOUSE.RXD` in, and its
TxDB pin (29) is on net `T1704`. Whether that transmit path is wired is unresolved at the scan's resolution, so the mouse is receive-only in software. Channel A's RTS output goes to the net `LED.SEL`, an input of the LED driver U70 (sheet 25), and channel B's DCD and CTS
inputs go to the Ethernet `CSN` and `COLL` nets; what software does with either is **unknown**. U52 channel A is `SER0` and channel B `SER1` (data, RTS, DTR, CTS, DCD each).

[binary, established] The IRIX 5.3 R3000 driver (`zduart.o` inside `sduart.a`) keeps six port records, port n being channel B of chip n/2 for even n and channel A for odd n, at the same
twelve addresses as the R4000 board ([serial page](../ip20/serial.md#chips-channels-and-ports-established)). The two leaf routines that name the console devices are the same:
`du_mouse_port` returns 0 and `du_keyboard_port` returns 1. So:

| Port | Chip (physical) | Channel | Control | Data | Role |
|---|---|---|---|---|---|
| 0 | `0x1fb80d00` (U58) | B | `0x1fb80d03` | `0x1fb80d07` | mouse |
| 1 | `0x1fb80d00` (U58) | A | `0x1fb80d0b` | `0x1fb80d0f` | keyboard |
| 2, 3 | `0x1fb80d10` (U52) | B, A | `0x1fb80d13`, `0x1fb80d1b` | `0x1fb80d17`, `0x1fb80d1f` | the two serial connectors (the PROM console is `0x1fb80d13`) |
| 4, 5 | `0x1fb80d20` | B, A | `0x1fb80d23`, `0x1fb80d2b` | `0x1fb80d27`, `0x1fb80d2f` | Personal IRIS only (below) |

The shipped header names the blocks `DUART0` to `DUART2` and the byte offsets (channel B control `+0`, B data `+4`, A control `+8`, A data `+0xc`, on the low byte lane `+3` for a big-endian
kernel). It calls the part a "DUART" throughout; the schematic's part number and the PROM's own register sequences (pointer-then-value writes to write registers 9, 5, 4, 3, 11, 12, 13, 14 and 15, reads of read
registers 0 and 1) are those of the Zilog chip, not a Signetics 2681. **Established** [binary, public].

**Board differences [binary, established from the code].** `du_init` calls `is_hp1`. On an Indigo it initialises ports 0 to 3 only (two chips); on a Personal IRIS, whose id word has bit 15 clear,
it initialises ports 0 to 5 (three chips), and `du_poll` visits chips 0 and 1, or 0, 1 and 2, the same way. The third chip is on the 4D/3x only. The PROM's table lists all six ports on both boards.
`du_init` also ORs `0x06` into the INT2 port-configuration byte (`0x1fb801df`, serial-port RTS bits for the two Indigo connectors) before registering the interrupt handler.

## Interrupt

Both chips' `/INT` outputs are the nets `SCC0.IRQ-` and `SCC1.IRQ-` (sheet 17), which enter INT2 (sheet 21) on its `DUART0\` and `DUART1\` inputs; the `DUART2\` input is tied high on the Indigo
(the pull-up `PU5`). INT2 ORs them into **local 0 status bit 5** (`0x20`, the header's `LIO_DUART`, `VECTOR_DUART` 5). **Established** [public, binary]: the IRIX driver registers `du_poll` for local vector 5
with `setlclvector` (`du_init`), and never uses the chips' own interrupt vector or acknowledge. The PROM's console and keyboard paths poll the chip's read register 0 (below), not the interrupt.
The same bit on the R4000 board is on the [INT2 page](../../devices/int2/README.md); the R3000 board differs only in which CPU line local 0 reaches (INT1, see [interrupts](README.md#interrupts)).

## What software does to the channels

- **Line settings [binary, established for the flags and table entries; baud rates inferred].** The IRIX 5.3 keyboard module's termios block (`keyboard.a` `.data`) carries control flags `0x7b8`: eight data bits, receiver on, parity enabled and odd, one stop
  bit, hang-up on close, and speed code `0x8` in the low nibble. The mouse module's block (`mouse.a` `.data`) carries `0x4bc`: eight bits, no parity, one stop bit, speed code `0xc`. The driver's
  `mips_du_config` takes the low nibble of the flags as an index (zero means hang up) into a table of baud-generator time constants (`zduart.o` `baud_table`, `.data+0x84`): entry 8 is `0x00bd` (189) and entry
  12 is `0x0016` (22), the baud figures are **inferred** from the Z85C30 time-constant formula, rate = clock / (2 × (TC + 2) × 16), at the 3.672 MHz literal (`0x3807c0`) the R4000 board also uses. By that formula entry 8 gives about 600 baud and entry 12 about 4781 (the nominal rate is 4800). No Z85C30 or Z8530 datasheet is in the Library to confirm the formula. The R4000 board's blocks are the same except that the speed is held in another
  field (`0x7b0`, `0x4b0`).
- **The PROM [binary, established].** `0xbfc21498` fills its RAM port table (1052 bytes per record, control pointer at `+0x410`, data at `+0x414`, base `0xa03965a8`, the PROM's own order): console `0x1fb80d13`/`0x1fb80d17`, port 1
  `0x1fb80d1b`/`0x1fb80d1f`, **keyboard `0x1fb80d0b`/`0x1fb80d0f` (index 2)**, **mouse `0x1fb80d03`/`0x1fb80d07` (index 3)**, then `0x1fb80d23` and `0x1fb80d2b` (indexes 4 and 5), and also writes write registers 9 (zero), 15 (`0x08`) and 1
  (`0x01`) on the mouse control port. The receive routine `0xbfc21cac` writes `0x10` (reset external/status) to the control port, reads read register 0, treats bit 7 as break, takes a character
  when bit 0 is set and reads read register 1 for parity, overrun and framing (`0x70`); it returns the data byte or zero.
- **"Press any key" [binary, established].** `0xbfc00fd8` prints `[Press any key to continue.]` (`0xbfc30710`) and calls `0xbfc094d0`, a one-byte read from file descriptor 0 (`0xbfc0cd20`). The prompt is reached only when a power-on diagnostic failed (the saved status word is non-zero at `0xbfc00fc8`);
  on a model whose caches keep no stale lines it is the [cache diagnostic](README.md#caches-and-statusisc-swc) that fails, so the key is needed on every boot until that passes. The console input is
  the PROM's graphics console when the environment variable `console` is `g` (**inferred**: the binding of descriptor 0 was not traced). That console's open routine (`gfx(0)`, `0xbfc0ff50`) opens port record 2, the keyboard,
  through `0xbfc215fc` (it stores the index 2 in the file record first), runs the keyboard handshake (`0xbfc10214`) and, on no answer, prints `dead (No keyboard)` unless `nogfxkbd` is `1`; an open failure prints
  `gfx: couldn't open keyboard`. The handshake sends `0x10` through `0xbfc21efc`, accepts `0xaa` (older keyboard) or `0x6e` followed by an id byte below 16, keeps the id for the keymap and sends `0x80`; the sequence is the R4000
  PROM's ([protocol](../ip20/keyboard-mouse.md#reset-handshake-and-power-up)).
- **The kernel [binary, established for the release bit].** `kbd_intr` in `keyboard.a` tests bit 7 of each received byte for key release as on the R4000 board; the mouse and keyboard modules are the same objects by name. The
  five-byte mouse packet and the keyboard control byte were not re-read on this board; they are the same published devices ([keyboard and mouse page](../ip20/keyboard-mouse.md)), so the protocol is **inferred** to be identical.
- **The self-test [binary, established].** The PROM's keyboard/mouse diagnostic (`0xbfc31d54`, "Keyboard/Mouse diagnostic *FAILED*") runs internal loopback, external loopback and an "Apple compatibility" test over the channels
  and refuses an external loopback on the mouse channel. That fits a mouse with no transmit path, but whether the schematic wires one is unresolved (see the wiring section).

## What a model needs, and what stays open

- Two Z85C30 models at `0x1fb80d00` and `0x1fb80d10` on the low byte lane of the HPC1 window (three on a Personal IRIS), channel A the keyboard at 600 baud 8O1 and channel B the mouse, receive-only in software, at 4800 baud 8N1,
  `/INT` of each ORed into INT2 local 0 bit 5. The generator input is 3.672 MHz. These are the same models the R4000 Indigo needs. qtest: write the pointer-then-value sequence to `0x1fb80d0b`/`0x1fb80d0f`, send the
  byte `0x10` and expect `0xaa`, or `0x6e` and an id, back in read register 0; check local 0 bit 5 follows `/INT`.
- Which of the chip's pins carry the clock, and the electrical meaning of the RTS and DCD wiring above, are **unknown** (the same open points as on [the R4000 board](../ip20/serial.md)). Whether a Personal IRIS keyboard
  or mouse is the same device is **inferred** (same driver objects; no PI board schematic is held). A hardware read would not settle anything software uses.
