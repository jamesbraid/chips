# Indigo R4000 (IP20): serial ports, keyboard and mouse

The Indigo's two serial connectors, its keyboard and its mouse are all channels of Zilog Z85C30 serial controllers behind the HPC1. The chip
is on [its own page](../../devices/z85c30/README.md); this page is how the board wires it and what the IRIX serial and keyboard drivers and
the 4.0.5D PROM do to it. Topology is not transferable: the Indy and Indigo2 (IP22) keep one Z85C30 in the I/O controller at a different address
with the keyboard on a separate controller; nothing here is taken from them.

Labels: **established**, **inferred**, **unknown** per [AGENTS.md](../../AGENTS.md). Nothing was measured on a board.

## Sources

- IRIX 6.5 IP20 boot objects: the serial driver `zduart.o`, the keyboard stream module `keyboard.o`, the mouse module `mouse.o`, the
  console keyboard routines `kern_kb.o`. Function names are the objects' own symbols; addresses are object-relative.
- PROM 070-8116-004 (4.0.5D), sha256 `e6e1f1ed...ba97f82f`, addresses in the `0xbfc00000` window. PROM 070-8116-005 (4.0.5G, sha256
  `ae35c097...`) carries the same bring-up sequence (checked byte for byte for the console port) at the same addresses for the early write
  at `0xbfc008e8` and shifted ones elsewhere; the spin loop below is at `0xbfc02b7c` in 4.0.5G.
- Zilog Z80C30/Z85C30 product specification PS011708-0115; NetBSD sgimips `zs.c` (public).
- A public emulator's board description (three chips at the same addresses, the first one's two channels being keyboard and mouse) was used
  as a cross-check only. It models the base clock as 3.6864 MHz; the shipped code's constant is 3.672 MHz, so the clock below is the code's.

## Chips, channels and ports (established)

The HPC1 decodes sixteen bytes per chip at `+0xd00`, `+0xd10` and `+0xd20` of the window (physical `0x1fb80d00`, `0x1fb80d10`, `0x1fb80d20`;
the fourth block is the headphone converters, see [the HPC1 page](../../devices/hpc1/README.md#serial-windows-keyboard-and-mouse-clock)). In
each block a channel's two ports are single bytes in the least significant lane of their own word: B control `+3`, B data `+7`, A control `+0xb`,
A data `+0xf` (big-endian CPU view). The IRIX port table (`.data` of `zduart.o`) lists six ports numbered 0 to 5 with exactly these twelve
addresses, port n being channel B of chip n/2 when n is even and channel A when odd. The PROM's own table (`0xbfc16e2c` to `0xbfc16fb8`
fills it in RAM) lists the same twelve.

| Port | Chip | Channel | Control (physical) | Data | Role |
|---|---|---|---|---|---|
| 0 | `0xd00` | B | `0x1fb80d03` | `0x1fb80d07` | mouse |
| 1 | `0xd00` | A | `0x1fb80d0b` | `0x1fb80d0f` | keyboard |
| 2 | `0xd10` | B | `0x1fb80d13` | `0x1fb80d17` | first serial connector and the PROM console |
| 3 | `0xd10` | A | `0x1fb80d1b` | `0x1fb80d1f` | second serial connector |
| 4 | `0xd20` | B | `0x1fb80d23` | `0x1fb80d27` | not driven by IP20 IRIX or the PROM's normal path |
| 5 | `0xd20` | A | `0x1fb80d2b` | `0x1fb80d2f` | as port 4 (the PROM resets this chip and clears channel A's write register 5) |

- **Mouse and keyboard.** `du_mouse_port` returns 0 and `du_keyboard_port` returns 1 (both tiny leaf functions), and the console
  keyboard code calls `du_keyboard_port` to find the port it drives. **Established.**
- **Console.** The PROM's console routines (`0xbfc0270c` onward, `0xbfc023e0` initialiser) use `0x1fb80d13` and `0x1fb80d17` only. **Established.**
  NetBSD's boot log for an Indigo attaches its console to the same chip and its swapped channels agree. The PROM's own port numbering is
  not IRIX's: its RAM table is ordered console (d13), second connector (d1b), keyboard (d0b), mouse (d03), chip 3 B and A (d23, d2b); the jump
  table at `0xbfc423f0` indexes by that order. Do not mix the two numberings.
- **Third chip.** `du_init` stores 3 in a driver variable and then walks the port table two ports at a time until the port number passes it, so
  it initialises ports 0 to 3 only, and `du_poll` (the interrupt entry) calls the handler for chips 0 and 1 only. **Established** as code;
  that the chip at `+0xd20` is not fitted on the R4000 board is **inferred**. The PROM's own port count points the same way: both 4.0.5D and
  4.0.5G set it from a one-instruction routine that always returns 1 (`0xbfc07c54` and `0xbfc0a824`; the caller picks 4 ports for a non-zero
  result, 6 for zero), so its port loop covers ports 0 to 3 only and the six-port path is dead code in these builds. The PROM resets the chip
  (write register 9 `0xc0`, then write register
  5 zero) and a public emulator marks it "V50 only", which fits a chip of the R3000 boards' variants. A model that omits the third chip must
  still return something for the PROM's access (it is write-only there: four byte stores). Nothing in either PROM or `zduart.o` reads it, and
  no probe of presence was found. Whether the chip is physically fitted stays **inferred** (absent) from the count and the missing consumers.
- **Signals.** Each chip's interrupt output is an ordinary active level; the three outputs, all channels, are ORed into INT2 local 0 bit 5 (the
  kernel's local vector number 5 is that INT2 input, not a Z85C30 vector; see [interrupts](interrupts.md) and
  [the INT2 page](../../devices/int2/README.md)). IRIX registers its handler with `setlclvector` and never uses the chip's vector or
  acknowledge cycle: write register 9 gets `0xc0` then `0x08` (master interrupt enable only; the vector-includes-status bit stays clear),
  and nothing drives an interrupt-acknowledge cycle. **Established.** The PROM polls the local 0 status
  bit for received characters and never enables chip interrupts for the console (write register 1 is not written for the console port).

## Clock and baud rate (established)

Both IRIX and the PROM compute the baud rate generator's time constant with the same expression, integer arithmetic:
`(3672000 + 16 x baud) / (32 x baud) - 2`. `0x3807c0` is the literal in both (`mips_du_config` at `0x5304`, PROM `0xbfc17978`). The Zilog
text gives time constant = f / (2 x baud x mode) - 2, so the generator input is **3.672 MHz**, with the x16 clock mode (write register 4
bits 7:6 = 1) in every program. Resulting values: 9600 baud 10 (actual 9562.5), 4800 baud 22, 1200 baud 94, 600 baud 189, 19200 baud 4.
Transmit and receive clocks both come from the generator (write register 11 `0x50`), the generator is enabled by write register 14 `0x01`
(source bit clear) after the time constant is loaded, and the TRxC pin is an input. NetBSD's `zs.c` uses the same 3,672,000 constant.
Which physical pin carries the clock (RTxC or PCLK) is **unknown**: the specification text does not fix the source bit's polarity and no
shipped code sets the bit. A model needs only the frequency: QEMU's `escc` computes `frequency / 2 / (tc + 2) / 16`, so a `frequency` of
3672000 gives 9562 baud for tc = 10.

The PROM's own per-port default speed (its configure routine at `0xbfc17120` onward) is 9600 baud for its port 0, the console, and 1200 baud
for every other port until something sets it; the keyboard is then set to 600 (`0xbfc188e0`). **Established.**

## Console bring-up in the PROM (established)

`0xbfc023e0` (same sequence in 4.0.5G, shifted) writes pairs to the console port's control register, each followed by a 100-iteration
delay loop, as `register <- value`: `9 <- 0xc0`, `4 <- 0x44`, `3 <- 0xc0`, `5 <- 0x60`, `11 <- 0x50`, `12 <- 0x0a`, `13 <- 0`, `14 <- 1`,
`3 <- 0xc1`, `5 <- 0x68`. That is: hardware reset, x16 clock with one stop bit and no parity, receiver set to eight bits, transmitter set
to eight bits, both clocks from the generator, time constant 10 (9600 baud), generator on, receiver enabled, transmitter enabled with DTR
and RTS **deasserted**. The same routine then resets the keyboard chip (`9 <- 0xc0` through the keyboard channel's control port), leaves
keyboard channel A's write register 5 at `0x02` (RTS asserted, transmitter off), and resets chip 3 (`9 <- 0xc0`, `5 <- 0`). The very
first serial access, at the reset-time routine `0xbfc008e8`, is write register 5 `<- 0x6a` on the keyboard channel (eight bits, transmitter
enabled, RTS asserted) before any reset. **Unknown** why the keyboard channel's transmitter is enabled that early (inferred: it powers or
resets the keyboard through the RTS line, since the later bring-up leaves RTS asserted and the transmitter off).

Early console output (`0xbfc0270c`, used before RAM is up, for example by the power-on test messages): wait a short delay, write a zero to
the console control port, read the control port (read register 0) and test bit 2 (transmit buffer empty), retrying up to `0x8000` times;
then write `8` to the control port (the pointer to write register 8, the transmit buffer) and the character as the next control-port write.
So **the early console sends its data through the control port, not the data port**. **Established** (`0xbfc0270c` to `0xbfc02798`). On
the part this is right: write 8 is the point-high command with pointer 0, so the next control-port write goes to the transmit buffer, and the
Zilog text says every register, the data registers included, is reachable through the pointer (programming text, printed page 32). The
PROM's later port driver (the table at `0xa8741af8` in RAM, routines from `0xbfc17a00`) and IRIX use the data port.

### What the PROM does at `0xbfc02b0c`

`0xbfc02b0c` is `b 0xbfc02b0c`: an unconditional spin on itself, not an SCC poll. It is the end of a power-on "data path test" that stores
test patterns to three groups of registers and reads them back (it prints nothing unless one fails):

1. SCSI path: HPC1 `+0x122` written `0x17`, `+0x126` read, `+0x122` written 2, `+0x126` written `0xa5` and read back (`0xa5` expected);
   failure sets mask bit 1 and later prints "WD SCSI path test *FAILED*".
2. Real-time clock path: the bytes at `+0xe57` and `+0xe5b` are written `0xa5` and `0x5a` and read back (the originals are restored on
   success); failure sets mask bit 4 and prints "RTC path test *FAILED*".
3. Interrupt controller path: `0xa5` stored to the INT2 local 0 mask (`0x1fb801c7`) and `0x5a` to the VME 1 mask (`0x1fb801db`), each read
   back; failure sets mask bit 8 and prints "INT path test *FAILED*".

If any bit is set the PROM prints "Data path test *FAILED*" and the name of each failing path on the console; if the INT path test failed
(bit 8) it then **spins at `0xbfc02b0c`** forever, and for the other two failures it returns and continues. **Established**
(`0xbfc02960` to `0xbfc02b20`; the same test with the same `0xa5`/`0x5a` constants is in 4.0.5G, spin at `0xbfc02b7c`). Besides the three
groups the routine reads `+0x5f` and stores `0x5a` to `+0x5b` without a compare; the purpose of that pair is unknown. So a model that reaches `0xbfc02b0c` has an INT2 mask register at `+0x07` or `+0x1b` of the controller that
does not hold the byte written (a plain 8-bit latch is required), and nothing about serial; a console that never shows the failure text
means the serial console also failed. Source: [INT2 page](../../devices/int2/README.md).

## IRIX serial driver (established unless marked)

`du_init` (once, first call) sets the INT2 port register's two RS-422 select bits (`0x1fb801df |= 6`), registers vector 5, then:

1. For each chip it will use (chips 0 and 1): the driver's per-chip loop writes `9 <- 0xc8` (hardware reset and master interrupt enable)
   through channel B's control port. In debug-port mode (kernel option `rdebug` non-zero) the chip that holds the debug port gets `9 <- 0x08`
   (no reset). 2 us delays and bus flushes separate every control-port store.
2. For each port: `15 <- 0x01`, then `7 <- 0x60` (write register 7 prime), then `14` is read back (`rd_uart_reg(ctrl, 14)`) and compared with
   `0x60`; a mismatch sets a driver flag. **Inferred** that this is plain-NMOS detection (the flag's consumers were not followed).
3. The mouse channel's write register 15 copy gets bit 5 (CTS interrupt) set and written; write register 1's copy gets bit 0 (external
   interrupt) set and written. The purpose of an external/status interrupt on the mouse channel is **unknown**.
4. Port 2 is configured with its default (`9600` baud, from a driver default; the kernel options `dbaud` and `rbaud` override) and port 1
   (the keyboard) with `0xbb0` and `0x258`: see below.

Per-port configure (`mips_du_config`): write register 4 from the termios flags (x16 clock always, stop bits from CSTOPB, parity
enable/odd from PARENB/PARODD), write register 3 for the receive character size (receiver disabled while reconfiguring), write register 5
for the transmit size (transmitter disabled while reconfiguring), write register 10 `<- 0`, write register 11 `<- 0x50`, time constant
(12, 13), write register 14 `<- 1`, then receiver and transmitter re-enabled. The external-clock ioctl (`du_extclk`) switches write register 11
to `0x28` (both clocks from the TRxC pin); nothing on the boot path calls it.

Interrupts (`du_handle_intr`): read register 3 through channel A's control port; for each pending bit (bit 2 B receive, bit 5 A receive, bit 1
B transmit, bit 4 A transmit, bit 0 B external/status, bit 3 A external/status) run the receive, transmit or modem-status handler on the
port; the handlers read read register 0 and the data port, issue write register 0 commands `0x10` (reset external/status) and `0x28` (reset
transmit interrupt pending) and loop until read register 3 reads zero. There is no `0x38` (reset IUS) in the handler's constants that was
seen. **Unknown** whether any path issues it.

### RS-422 or RS-232 select (established for the code, inferred for the electrical meaning)

`du_rs422(port, 1)` and `(port, 0)` are the only writers (the ioctl path). The INT2 port register (`0x1fb801df`) bit 1 belongs to port 3 and
bit 2 to every other port that reaches the function (port 2 in practice): enabling RS-422 **clears** the bit and sets the write register 5
RTS bit (`|= 2`) for that channel; going back to RS-232 **sets** the bit and clears RTS. Both bits are 1 after start-up (`du_init`: `|= 6`;
the PROM writes `0x16` there). The INT2 page labels the bits "RTS and TX+" from the shipped header; the code here shows what they select.

## Keyboard (port 1)

- **Line format (established):** 600 baud (time constant 189), eight data bits, odd parity, one stop bit. The IRIX keyboard module sets
  termios flags `0x7b0` and 600 baud through `idevChangeLineSettings` (`kbd_init_device`, data at `keyboard.o` `.data+0x30`); the console
  routine configures the same port with flags `0xbb0` and 600 (`du_init`); the PROM writes write register 4 `0x45` (odd parity) for the
  keyboard port only and the 600-baud constant (`0xbfc188e0`).
- **From the keyboard (established, `kbd_intr`):** one byte per event, no framing beyond the line format. Bit 7 set is a key release, clear
  is a press; bits 6:0 are the key number. A byte equal to the previous one is dropped by the driver. The STREAMS module generates its own
  repeat with a timer, and the keyboard has hardware repeat that the PROM and the console path switch on; see the
  [keyboard and mouse page](keyboard-mouse.md). Handshake bytes seen by the console path: `0xaa` and `0x6e` (below).
- **To the keyboard (established, `kbd_set_LEDs`, `kbd_ring_bell`, `kern_kb.o`):** one control byte at a time, a state value kept by the
  driver. The byte's layout is the published one (bit 1 short beep, bit 2 long beep, bit 3 click disable, bit 4 configuration request,
  bits 5 and 6 the Num Lock and Caps Lock lamps, bit 7 hardware repeat enable, with bit 0 selecting a second group for the other
  lamps), set out with its sources on the [keyboard and mouse page](keyboard-mouse.md#host-to-keyboard-control-bytes). The STREAMS module
  picks the short beep for a duration under 201 and the long one above; the console routine only uses the short one.
- **Console reset handshake (established, `keyboard_init` in `kern_kb.o`):** the host sends `0x10`; a keyboard answers `0xaa` (the PROM
  takes that as an older keyboard model; no source says it is a self-test result) or `0x6e` followed by one id byte (below 16) that selects the
  keymap; the host tries up to five times, pausing 10 ms after a byte it does not recognise.
  After `0x6e` and an id it sends `0x80` and keeps `0x80` as its state byte; after `0xaa` it sends `0x00` (id 0, state 0); after five
  silent tries it sends `0x80`. The STREAMS keyboard module (`kbd_init_device`) instead starts from a state byte of zero and sends it,
  then a second byte of `0x01`. `0x10` is the published "return configuration byte" request, not a reset; the id byte is a DIP switch
  value (the [keyboard and mouse page](keyboard-mouse.md#reset-handshake-and-power-up)).
- **Control lines (inferred):** RTS on channel A is a keyboard power/enable output: the PROM's lamp helper `0xbfc07a44` reads write register 5
  back through extended read and clears or sets bit 1 while it toggles the HPC1 console LED (aux register `+0x1bf` bit 0). Its three cases
  are: LED on with RTS cleared, LED on with RTS set, LED off with RTS cleared. Nothing was seen that reads DCD or CTS on the keyboard channel.

## Mouse (port 0)

- **Line format (established as what IRIX configures):** 4800 baud (time constant 22), eight data bits, no parity, one stop bit. `ms_wioctl` calls the same
  `idevChangeLineSettings` with a structure at `mouse.o` `.data+0x30` that has the same shape as the keyboard's; its cflag word is `0x4b0`
  and both speeds `0x12c0` (4800). The PROM configures the mouse like any port other than the keyboard (write register 4 `0x44`, no
  parity) with write register 15 `0x09` and write register 1 `0x01`; its baud is the PROM's second-port default (1200) unless set. The
  consumer is followed: `idevChangeLineSettings` (`idev.o`) sends the 12-word structure down as ioctl `0x54cb`; `du_tcset` takes the third
  word as the control flags (`0x4b0`: eight bits, no parity enable, one stop bit) and the fifth as the speed and calls `mips_du_config`,
  whose time-constant formula is the one above. The structure is a termios, so the baud is the decimal `4800`. This is what IRIX
  programs; the published mouse reference page gives the same wire format (4800 baud, 8N1, see the [keyboard and mouse page](keyboard-mouse.md#mouse)). `ms_wioctl` sends it on a user ioctl (`0x80046933`), not at open.
- **From the mouse (established, `ms_intr`):** five-byte packets in the common three-button serial-mouse layout. Byte 0 has bits 7:3 equal to
  `0b10000` (a mismatch resynchronises) and bits 2:0 the button state, which the driver maps through an eight-entry table (`07 03 05 01 06
  02 04 00`) indexed by those three bits; bytes 1 and 3 are signed X deltas that the driver adds, bytes 2 and 4 signed Y deltas that it
  adds and negates. Nothing is sent to the mouse.

## Control lines and interrupts for the user ports

DTR and RTS: the PROM leaves both deasserted on the console. IRIX raises them from the termios state in `mips_du_config`; DCD is read from
read register 0 bit 3 and the modem-status interrupt is enabled for every port from the driver's write register 15 copy. Whether the
Indigo's connectors wire DCD, DTR and CTS is **unknown** (no schematic held); the IRIX hang-up path (`du_con`/`du_coff`) toggles DTR.

## What QEMU's existing escc model needs for this board (inferred from reading both)

- Three instances (the third optional): `it_shift = 2`, `bit_swap = false`, `frequency = 3672000`; map each at its 16-byte block with
  byte-wide accesses (`valid`/`impl` 1 byte). Channel select is address bit 3 (B at offset 0, A at offset 8), control or data is address
  bit 2, and the register sits at offset 3 of its word, which the model decodes as word offset 0 because it drops address bits 1:0.
- Each chip has one interrupt output per channel; OR all of them (six, or four if the third chip is omitted) into INT2 local 0 bit 5.
- Use the plain serial channel type for all of them: the keyboard and mouse bytes above are not Sun's protocol, so the keyboard and mouse
  need a board-level device that queues bytes into channel A and B's receive path and sets the format above.
- **A write to write register 8 through the control port must transmit**, because the PROM's early console does exactly that. The present
  model only stores the byte (it transmits only on a data-port write), so the PROM's POST messages would never appear. Read from the
  source, not run.
- Beyond a plain 8530 the model needs write register 7 prime and extended read of at least read registers 5 and 14 after write register 15
  bit 0 is set (the PROM reads register 5 back; IRIX reads 14 back and expects what it wrote to write register 7 prime). The present model
  stores register 7 as the sync byte and reads from a separate array, so neither works yet. A note from reading the source, not a
  requirement from the shipped binaries.
- The PROM's first access after reset is a write to a chip before any reset; the model must accept writes before its first reset command.

## Questions this page leaves open

Filed in [questions/ip20-serial.md](../../questions/ip20-serial.md): the clock pin, the third chip, the keyboard commands other than lamp,
bell and reset, the purpose of the mouse channel's modem interrupts, the physical connector order and the chip part number.

## Review (2026-11-23)

Independent review against both PROMs, `zduart.o`, `keyboard.o`, `mouse.o`, `kern_kb.o`, `idev.o` and the Zilog specification. Ghidra was not
available to the reviewer: addresses were read from a capstone listing of the PROM images and of the objects (relocations applied), so they are
a cross-check of the page's addresses, not a second Ghidra pass.

Confirmed from the code: the three chip blocks and byte offsets, the six-port table (`du_mouse_port` returns 0, `du_keyboard_port` 1,
`.data` holds the twelve addresses at a stride of `0x88`), the console on `0xd13`/`0xd17`, the time-constant expression in `mips_du_config`
and the PROM at `0xbfc17978` (both add `3672000`, signed or unsigned divide), the console bring-up list at `0xbfc023e0` (identical in 4.0.5G,
shifted by `0x70`), the RS-422 select bits (bit 1 for the port compared against the variable that `du_init` sets to 3, bit 2 otherwise; clear
selects RS-422 and sets RTS), the INT path test and both spin addresses, keyboard release bit 7, the lamp bits 6:3, the mouse packet layout,
and `du_poll` visiting chips 0 and 1 only.

Corrected: the third-chip evidence (the PROM's port count), the keyboard handshake (`0xaa` is answered with `0x00`, not `0x80`) and the state
byte's bit 7, the mouse line format (consumer followed, now established as IRIX's setting), a stale page number. Not settled by the
specification: how write register 7 prime is reached (the data sheet's figure 18 shows write register 15 bit 0 as zero) and which read register
returns it. NetBSD's `zs.c` calls the 3,672,000 Hz constant the PCLK pin input; the data sheet does not give the baud generator source bit's
polarity, so the pin question in [questions/ip20-serial.md](../../questions/ip20-serial.md) stays open. The same `zs.c` lays out a chip as
B control, B data, A control, A data with three pad bytes before each port, which agrees with the byte offsets here.
