# O2 PROM `firmware` segment: the MACE 16550 console driver, console open, power-on message, autoboot check and menu output

What the 4.18 `firmware` segment does to drive the two serial ports, choose and open the console, print the power-on message,
decide whether to autoboot and draw the System Maintenance Menu. The environment variables, the configuration-tree overview, the
menu's handlers and the monitor commands are on [prom-software.md](prom-software.md); keyboard and mouse behaviour is on
[prom-console-input.md](prom-console-input.md); the MACE serial and ISA registers are in
[devices/mace/README.md](../../devices/mace/README.md). This page gives the driver's register sequence, request protocol and
variable handling in detail, and the text the menu path emits.

Sources and grades: as on [prom-firmware-env.md](prom-firmware-env.md). **PROM 4.18** `firmware` segment (sha256 `11230c35...`),
run-time addresses. **Established** means read in the instructions and re-read in review. **Inferred** means read but not re-read in
review, or a reading of what a value means; such a statement says so. **Model behaviour** is what a run on a QEMU model showed
(console set to `d`, AutoLoad `No`), not hardware evidence. 4.8 was not read for this page.

## Ports and registers (established)

Two 16550s on the MACE ISA window. Register `n` of port `p` is the byte at `0xbf390007 + 0x100 * n` (port 0) or
`0xbf398007 + 0x100 * n` (port 1): one register per `0x100`, on the last byte lane. Used: 0 data (divisor low with DLAB), 1 interrupt
enable (divisor high with DLAB), 2 FIFO control, 3 line control, 4 modem control, 5 line status, 7 scratch. Each port has a record in
a table at `0x81055230` (nine words: the eight register addresses, then the address of the port's input ring). The rings are
`0x40c`-byte records from `0x81060200`.

**Hardware initialisation** (`0x81009cb4`, unit 0 or 1; an out-of-range unit asserts, `mace_16c550.c` line `0x19c`). In order:

1. Two 32-bit stores of 0 to `0xbf310004` then `0xbf310000` (the ISA ring's first doubleword, the same for both ports).
2. Line control := `0x80` (divisor latch open); scratch := `0x18`.
3. Divisor low byte to register 0 and divisor high byte (the divisor shifted right 8) to register 1. The divisor is computed twice,
   both times `0x1c2000 / (baud * 16)` (`0x81009f18`, signed; a zero divisor traps with `break 7`). 9600 baud gives 12, 19200 gives 6,
   115200 gives 1.
4. Line control := 3 (8 data bits, no parity, 1 stop); interrupt enable := 0; modem control := 3 (DTR and RTS); FIFO control := 7
   (enable, clear both).
5. The unit's input ring is emptied (cursors back to the start; the flag word is kept).

**Baud table** (`0x81055278`): 110, 300, 1200, 2400, 4800, 9600, 19200, 38400, 115200. A rate is valid when its text parses (the
decimal-or-hex-prefix converter `0x8103ec00`) to a table entry; the validator (`0x81009e6c`) returns its argument or null.
`baud_next_higher` (`0x81009de0`) returns the first entry from the second on that is above its argument, else 110 (the first entry
is never compared).

**Port speed selection** (`0x81009ae0`, unit 0 or 1; established). It reads `console` and then chooses a variable: unit 0 reads
`dbaud`, unit 1 reads `rbaud`; when `console` is the text `d2` the two swap. When `rbaud` is read and unset, the string `19200`
stands in for it. The text is validated; when valid it is parsed into the port's baud word and accepted if the rest is empty. Otherwise the
default is used (9600 for unit 0, 1200 for unit 1, from `0x2580` and `0x4b0`) and, once the environment pointer is set (after
`env_init`), `\nIllegal dbaud value: %s\n` (unit 0) or `...rbaud...` (unit 1) is printed with the validated pointer, so a bad value
prints `<NULL>` and a parsable value with trailing characters prints itself. With the defaults of `dbaud` 9600 and `rbaud` unset
both ports take the accepting path (inferred for the stock boot: argument chain read, not every branch).

## Receive and transmit

**`serial_rx_byte`** (`0x81009f58`; established). Reads line status once. Break (bit 4): the port's baud rises to the next table
entry, the hardware is initialised again and `\n\n<%d-8N>\n` is written with the raw console writer. Framing, parity or overrun (bits
3, 2, 1): nothing is read and the result is 0; when `VERBOSE` (word `0x810720d4`) is non-zero a message for each set bit is written
raw (`\nn16c550 framing error\n`, `\nn16c550 parity error\n`, `\nn16c550 overrun error\n`). Otherwise, when data is ready (bit 0), the
data register is read and the result is `0x100 | byte`; with nothing ready it is 0. Its two callers treat zero differently: the poll
(`serial_poll_receive`, `0x810095e4`) stops on a zero low byte, so a received NUL ends it, while the read routine stops on a zero
word. The poll feeds each byte to the ring's receive handler and sets the request status to 0; the idle poll calls it for every open
port (request flag 8 marks open).

**`serial_tx_byte`** (`0x8100a074`; established). While the ring has XOFF held (flag 2) it calls the idle poll; then it loops on line
status bit 5 (`0x20`, transmit holding register empty), calling the idle poll between reads, and writes the data register. **`serial_tx_raw`**
(`0x8100a120`) does the same on port 0 with no idle poll and first initialises both ports if they never were; the raw console writer
ends in it.

## Driver entry and request protocol (established)

The driver is one routine, `serial_driver_dispatch` (`0x81009a18`), called as `driver(component, request)`. A request record carries
the operation at `+0x00`, the buffer address (or the ioctl code) at `+0x0c`, the byte count (or the ioctl argument) at `+0x10`,
the status at `+0x20`, the unit (the component key) at `+0x24` and flags at `+0x2c` (bit 2 non-blocking, bit 3 open, bit 12
write-protect). Operations: 0 init, 1 open, 2 close (returns 0), 3 read, 4 write, 6 read status, 7 poll, `0x10` ioctl; anything else sets
status 7 and returns 7. The general operation list is in [prom-firmware-arcs.md](prom-firmware-arcs.md).

- **open** (`0x81009560`): a unit out of range gives 20; the write-protect flag gives 7; otherwise set the open flag, configure the
  port and initialise the hardware, return 0 (inferred: read, not re-read).
- **ioctl** (`0x81009658`; code at `+0x0c`, argument at `+0x10`): `0x7401` sets or clears ring flag 1 (control characters pass
  through); `0x7402` empties the ring; `0x7404` re-runs open (a speed change); `0x7405` sets or clears ring flag 4 (raw input);
  `0x740d` waits, idling, while the ring holds XOFF. Every other code asserts `UNIMPLEMENTED` (line 199) and returns 0 (inferred).
- **read** (`0x81009788`, mode 1): per wanted byte, drain the UART into the ring through the receive handler, then (blocking) idle
  until the ring is not empty; if it is still empty (non-blocking) the request's count becomes the bytes read so far. **write** (mode
  2): `serial_tx_byte` for each byte. Any other mode sets status 7 (inferred).
- **read status** (`0x810099b8`): count is the bytes in the ring; none sets status 3 and returns 3 (inferred).
- **init** (`0x81009900`): with no request the first call sets the port count to 2; both rings (`0x818` bytes: two `0x40c`-byte
  records) are cleared and every port configured and initialised (inferred).

## Configuration-tree nodes (`0x8100a18c`; established)

Calls init with no request, then for ports 0 and 1: adds a serial controller under the parent (class 5, type `0x13`, flags 0,
version 1, revision 10, key 0, affinity 1, no configuration data, identifier `MACE-16550`, length 10), stores the port number as that
component's key (`+0x10`), adds a peripheral under it (class 6, type `0x24`, flags `0x78` = console in, console out, input, output;
version 1, revision 10, no identifier) and stores the driver entry as the peripheral's driver (`+0x30`, through `0x8100bf24`). A
failed add asserts (`n16c550Ctlr` line 621, `n16c550Per` line 625).

## Console input ring and raw output (inferred: not re-read in review)

One ring per port, `0x40c` bytes: `+0` flags (1 pass control characters, 2 output held by XOFF, 4 raw), `+4` write cursor, `+8` read
cursor, `+0xc` 1024 data bytes. Put stores at the write cursor and advances with wrap; the ring is full when the advanced cursor equals the
read cursor (1023 usable) and a dropped byte prints `\ndropped char\n` raw under `VERBOSE`. Get panics (`console getc error`) when
empty, then reads a byte anyway. The receive handler (`0x81017f1c`): raw flag puts and finishes; XOFF (`0x13`) sets flag 2 unless
the ignore-XOFF word `0x81061824` is set, any other character clears flag 2 and XON (`0x11`) finishes; otherwise the interrupt check
(indirect through `0x81061820`) consumes the character; NUL or flag 1 puts; Ctrl-D (4) enters interactive mode; Ctrl-A (1) with a
debug block and a clear flag word executes the abort routine; then the check and put again. The interrupt list (pointer at
`0x81061788`, the word the device-control request `0x740a` stores) defaults to `{0x03}`; a listed character raises signal 2 and ESC raises signal 1
first. The ring code is at `0x81017ea0` to `0x810181d8`.

`puts_raw_console` (`0x810393e0`) writes each byte through `putc_raw_console` (a newline as CR then newline). The byte goes to the
display driver's write entry when the console is the display, otherwise to the serial raw transmit. Assertion, panic, serial-error
and baud-change messages use this path.

## Console selection and open

**`select_console`** (`0x81016d30`; the account on [prom-software.md](prom-software.md) is re-read and agrees). A null name reads
`console`; if it is still unset the table gets `console=g`. With no install record carrying a display routine (the third word of a
record), or when the console text starts with `d`, both ConsoleOut and ConsoleIn are `serial(0)`; otherwise ConsoleOut is `video()`
and ConsoleIn `keyboard()`. They are written straight into the environment string table, not flash. Run once from `env_init`.

**`open_console`** (`0x81016b84`; established in [prom-software.md](prom-software.md)): closes descriptors 0 and 1; when both names
exist it opens ConsoleIn (must return descriptor 0) and ConsoleOut (must return 1). Failures print `Cannot open %s for input` or
`output` and, when ConsoleIn's open gives error 13, `Cannot connect to keyboard -- check the cable.` first. The first failure runs
`select_console` again; the second, unless `console` is unset or starts with `d`, sets `NoAutoLoad` to `CONSOLE OPEN FAILED.` and
selects the serial port; the third panics `Cannot open any console!`. The start walk (`start_all_drivers`, inferred) bumps a
generation word and visits every component, children before the next sibling; for each with a driver entry (`+0x30`) it sends
operation 0 and marks the component failed (flags bit 0) on a non-zero answer.

## Signals and timeout (`0x8100e240` to `0x8100e42c`; established for the signal table)

The handler table starts at `0x81060b90` and holds signals 0 to 18; the pending-bits word is the next word (`0x81060bdc`), where
slot 19 would be, so a handler for signal 19 would overwrite it (the range check allows 1 to 19). Initialisation fills every slot with the default handler
(`0x8100e304`, enters interactive mode) except slot 1, which gets an ignore stub (`0x8100e324`), and clears the pending word.
`signal_set_handler` (private vector entry 7, `0x8100e2a0`): 0 < sig < 20 else returns 7; handler 0 is the default, 1 ignore, else
the address; returns the old handler. `signal_raise` (`0x8100e32c`) sets bit sig-1; `0x8100e374` returns the lowest pending number
(1-based) or 0; `0x8100e39c` clears the bit and calls the handler. The idle poll runs pending signals through these.

The timeout (`0x81023e90` to `0x81023f5c`; inferred): `timeout_arm(seconds)` reads GetRelativeTime, answers `max(deadline - now,
1)` of a previous timeout if one was armed, else 0, then sets the deadline and arms; `timeout_check` (every 16th idle poll) disarms and
raises signal 14 when armed and now is not below the deadline (unsigned); `timeout_clear` disarms.

## Power-on message (`0x8100df48`, `0x810202fc` to `0x81020448`; established)

`0x8100df48` takes the first letter of `console`: `g` or `G` asks for the window form, anything else the text form. The text form
is `printf("\n\n\n%25s%s\n\n", " ", "Running power-on diagnostics...")`: three newlines, then the text after 24 spaces and the
one-space argument (25 columns), then two newlines. The check that the message is enabled is false when `diagmode` starts with `v`,
else the display test. The window form (display consoles only) builds a window through the GUI toolkit and places it three quarters of
the way down the screen less half its height (inferred for the toolkit calls; the placement arithmetic was read). Model behaviour
(serial console): the text form is what appears.

## Autoboot check (`0x81039ac0`; established)

Reads `AutoLoad` and `NoAutoLoad`. Nothing happens unless `AutoLoad` starts with `y` or `Y` and `NoAutoLoad` is unset. Then, with the
text menu (`0x810463b0` false), the console attribute helpers run and the prompt `To perform system maintenance instead, press
<Esc>\n` is passed to the start-system routine (`0x81045a20`, an argument of 5 is the wait in seconds); with the graphical menu the
console is switched to graphical mode first and the text is null. A non-zero answer prints a newline, sets the resume entry to
interactive mode (`0x81000578`), shows the cursor, prints `Unable to boot; press any key to continue:`, waits for a key and prints a
newline. With `AutoLoad=No` it returns after the two variable reads (model behaviour: the captured boot).

## System Maintenance Menu

**The loop** (`0x810000e0`, never returns; established for the order). It ORs `0x40` into the restart block's boot status, defines
the menu (`0x810123f0`), installs the menu's signal handler (`0x810002b0`) for signal 2, clears lamp bit `0x20` (`0x81004e98`), then
forever: save a jump context (`0x810720e0`) and close stale descriptors; clear the `VERBOSE` word when the variable is unset; clear
flag 1 of every item and set it on Install and Recover when `diskless` starts with `1`; run the menu; save the context again, close stale
descriptors, idle once, set the `VERBOSE` word to 1 when the variable is unset, and run the command monitor (table `0x81054100`,
prompt `> `, `0x8103dec0`). The signal handler prints a newline unless the console is a display, sets signal 14 to ignore and jumps to
the saved context.

**Data** (`0x81058644`; established). `{item array pointer (0x81060c50, filled at run time), 1, title "System Maintenance Menu", prompt
"Option?", empty string, count 6}`. Items are 16 bytes: name, handler, flags (1 disabled, 2 password, 4 graphical only), button picture.
After the define, in order: Start System (flags 0), Install System Software (2), Run Diagnostics (2), Recover System (2), Enter Command
Monitor (2), Select Keyboard Layout (4, inferred: not re-read). Handlers are listed on [prom-software.md](prom-software.md).

**Runner** (inferred: read in a first pass, not re-read in review). It decides text or graphical (the adapter count is non-zero, `nogui`
does not start with `y`, and the console reports "display") and switches the console to graphical mode when it is. It then draws
(first time, and after every handler return and every refused or empty choice on the text menu), reads a selection, calls the
handler (a password item first needs the password check) and leaves the menu on a non-zero answer.

**Text output** (strings established; drawing order inferred). Clear the screen (nothing is sent on a serial console, since the clear is
only sent when descriptor 1 reports a terminal), `\n\n%s\n\n` with the title, then for each item `%d) %s\n` (a lone `\n` for a
disabled item, nothing for a graphical-only one); the prompt is `\n%s ` with `Option?`. A line is read as decimal digits up to NUL or
newline; a non-digit gives `Please enter a number between 1 and %d.\n`, and a number outside 1 to count, a disabled item or a graphical-only
item also prints `Item %d is not on the menu.\n` first. Model behaviour (the author's capture of a model's serial console to the first prompt, 217 bytes; not re-checked): the power-on text,
the title, five item lines (Select Keyboard Layout is graphical only) and `Option? `. The power-on text and the prompt go through the
buffered writer (`LF CR` line ends); the menu lines go through the unbuffered one (`CR LF`).

## Strings (established, run-time addresses)

`\nIllegal %s value: %s\n` (`0x8104a528`), `\n\n<%d-8N>\n` (`0x8104a578`), the three serial error texts (`0x8104a584`, `0x8104a59c`,
`0x8104a5b4`), `MACE-16550` (`0x8104a5cc`), `n16c550Ctlr` (`0x8104a5d8`), `n16c550Per` (`0x8104a5f4`), `UNIMPLEMENTED` (`0x8104a4a0`),
`console getc error` (`0x8104c95c`), `\ndropped char\n` (`0x8104c970`), `Cannot open %s for %s\n` (`0x8104c77c`), `ConsoleIn`,
`ConsoleOut` (`0x8104c794`, `0x8104c7a0`), the keyboard-cable text (`0x8104c7ac`), `input`, `output` (`0x8104c7dc`, `0x8104c7e4`),
`CONSOLE OPEN FAILED.` (`0x8104c800`), `Cannot open any console!` (`0x8104c81c`), `Running power-on diagnostics...` (`0x8104ae88`), the
format `\n\n\n%25s%s\n\n` (`0x8104eebc`), `To perform system maintenance instead, press <Esc>\n` (`0x81052a38`), `Unable to boot; press
any key to continue:` (`0x81052a6c`), `System Maintenance Menu` (`0x8104b620`), `Option?` (`0x8104b638`), the item names
(`0x8104b644` to `0x8104b6a4`), `\n\n%s\n\n` (`0x81053560`), `%d) %s\n` (`0x81053568`), `\n%s ` (`0x81053574`), `Item %d is not on the
menu.\n` (`0x8105357c`), `Please enter a number between 1 and %d.\n` (`0x8105359c`) and the escape `ESC[35h` (`0x81053948`).

## Unknown

- How the graphical menu behaves on real hardware, and what the console-mode escape `ESC[35h` selects on a display; the graphical forms
  were not run on any model.
- The paths not entered on a model: ioctl, read status, the baud step-up, the receive handler and ring put and get, the raw writers,
  the break and error paths, `timeout_arm`, signal raise and dispatch, the menu's signal handler and the graphical forms.

## Review (2026-11-23)

The text came from a differential rebuild study (a transcript and request trace of a QEMU model run, and comparisons of stock routines
run under an instruction-level emulator against the rebuild) and was reviewed independently of its author. The reviewer re-read from
the 4.18 instructions: the register addresses and the port table, the hardware initialisation (stores and their order, both
divisor computations), the baud table, the next-higher and validate routines, the speed selection
(the variable choice, the `d2` swap, the defaults `0x2580` and `0x4b0`), the receive routine (status bits, messages, `0x100 | byte`),
the transmit routine and the raw transmit, the dispatch table and its eight cases, the two tree nodes' fields (class, type, flags,
version, identifier, key, asserts), the signal table's layout and range checks, the power-on routine and its checks, the autoboot
check, the menu loop's call order, the lamp argument, the signal handler, the diskless flag, the menu structure, the password flags set by
the define, and all the strings above. About twenty-five claims were checked: none was wrong.

Corrections and regrades: results shown only in a model transcript or an emulator run are now graded from the code or marked model
behaviour; the author's rebuild module names, test scenario counts and the verification section were dropped. Not re-read, so graded inferred: the ring and receive handler,
the open, ioctl, read, status and init routines, the raw writers, the timeout, the start walk and the menu runner and its drawing.
Open items are in [questions/ip32-prom-firmware.md](../../questions/ip32-prom-firmware.md).
