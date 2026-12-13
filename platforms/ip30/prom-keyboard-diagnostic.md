# IP30 PROM: the "IOC3 keyboard/mouse" power-on test and the "Diagnostics failed" stop

Also answers: does the Octane (IP30, Octane2) PROM fall back to the serial console when no PS/2 keyboard is present even with a graphics board fitted; whether `console=g` or `console=d` and the NVRAM `nogfxkbd` variable decide if the PROM stops at the "Diagnostics failed" prompt; whether the keyboard or mouse diagnostic needs a keyboard to answer and what counts as a pass; whether an absent keyboard fails or skips the diagnostic; and whether the "Press any key" prompt times out and which console it reads.

What the 6.5.30 Octane (IP30) PROM's "IOC3 keyboard/mouse" power-on test reads and writes, when it fails with no keyboard attached, and what the PROM does after it prints "Diagnostics failed. [Press any key to continue.]". Every fact below comes from a full read of the PROM binary's disassembly (big-endian MIPS64 `objdump` of the flat image at `0x9fc00000`, run through `retools/tools/re-run`; decompiler output was not used as evidence); no IRIX source and no emulator code was used. Ratings follow [AGENTS.md](../../AGENTS.md): **established** (read in full in the listing, address cited), **inferred** (reasoned from the listing, reasoning given), **unknown**.

The console-choice side (what `ConsoleIn` becomes when no keyboard component exists) is in [prom-console-input.md](prom-console-input.md); the same probe in the Origin I/O PROM is in [../ip27/prom-console-input.md](../ip27/prom-console-input.md).

## Short answers

1. The test does both jobs. It always exercises the IOC3 keyboard/mouse control register, then probes each of the two ports for a device. A device is required to pass only when `console` starts with `g` or `G` and `nogfxkbd` does not start with `1`. Established.
2. With no keyboard attached the test fails, it does not skip. A skip does not exist in the code. It passes only if `console` starts with something other than `g`/`G`, or `nogfxkbd` starts with `1`. The graphics board is not an input. Blank NVRAM gives `console=g` and an empty `nogfxkbd`, so it fails. Established.
3. The "Press any key" wait has no timeout in the code that issues it. It reads one byte from standard input (`ConsoleIn` as the console setup left it), ignores the value, then continues into the PROM's normal main routine. With no keyboard the console setup falls back to the serial port, so the byte comes from serial. Established for the diagnostic code and the fallback; the no-timeout behaviour of the serial read is inferred.
4. The emulator list is at the end. On a real Octane with no keyboard the same stop is expected; inferred, because the register image of an unplugged port is not known.

## Confirmation from the IRIX 6.5.7 source (established)

The public IRIX 6.5.7 source for the IP30 PROM, its standalone I/O library and the IP30 diagnostic program states the same logic the 6.5.30 binary
implements, so the readings below are established twice over (binary and source), apart from the items marked inferred:

- Keyboard test: after writing the clamp value to the keyboard/mouse control register it fails the controller check if either of the two
  pull-clock bits stays set. It then probes both ports. Two keyboards (or two mice, or a keyboard that reports a failed self-test) is a failure. With no
  keyboard on either port it fails only when `console` starts with `g` or `G`, and then `nogfxkbd` starting with `1` clears the failure. The graphics
  board is never consulted. So an absent keyboard is a failure, not a skip, with graphics selected as the console.
- Failure stop: when the power-on diagnostics failed, the PROM looks at `diagmode`. If it contains `dc` it prints that it is continuing and starts
  normally. Otherwise it prints "Diagnostics failed." and "[Press any key to continue.]" and calls one blocking character read on standard input, with no
  timeout and no retry, then enters its main routine. Standard input is whatever the console setup opened.
- Console setup: the standard-I/O setup opens `ConsoleIn` and `ConsoleOut`. If opening the input fails with the no-such-device code it prints
  "Cannot connect to keyboard -- check the cable.", rebuilds the console variables once from `console`, and if that fails again and `console` does not
  start with `d` it sets `NoAutoLoad` to "CONSOLE OPEN FAILED." and rebuilds with `console=d` (the serial port). A third failure panics. NVRAM
  `console` is not changed. With no keyboard component created, the open of `keyboard()` returns that code; this last step is the part of the chain that remains inferred in the binary.
- Password jumper: the library's NVRAM-to-environment routine forces `console` to `g` with the warning "PASSWD JUMPER MISSING--forced to g." when the jumper
  is pulled, built for IP22, IP26, IP28 and IP30. The 6.5.30 binary has no such string, so this rule is not present in the shipped image, and the
  jumper is not an input to the keyboard test.

The "Press any key" read is the same blocking standard-input read after the fallback, so it reads the serial port; that it never times out on serial is inferred (the library's serial read loop was read in the binary, below).

## The image and where code and strings sit

| Fact | Rating |
|---|---|
| `firmware/IP30prom.bin`, 879312 bytes, sha256 `ee4722ca6f9b821f...` (the inventory row in `generated/inventory/binaries.jsonl` carries the first 16 hex digits) | established |
| The whole image is linked at `0x9fc00000` plus the file offset, code and data alike. Of 1104 distinct `jal` targets in file offsets `0x30000` to `0x90000`, 622 land on a stack-adjust function prologue; the same targets shifted by `+0x1000` give 16. Every function named below starts at its listed address. Data tables hold 64-bit sign-extended pointers `0xffffffff9fcXXXXX` that name strings at file offset `0xXXXXX` (for example the name `IOC3 keyboard/mouse` at `0x94628` is pointed to from `0xb499c`) | established |
| The earlier statement that the main program's link address was not settled, and that its string references are not `0x9fc` addresses, is wrong. Code builds string addresses as a 64-bit sum: `lui`/`daddiu` of a per-module string-pool base with `0x9fc9` high half, then fixed offsets from that base. A search for `lui 0x9fc9` plus the string's own low half therefore finds nothing, which is why the strings looked unreferenced | established |
| Program variables live in RAM at `0xa800000020f.....`, outside the image; the image holds only their initial tables | established |
| IOC3 registers are reached through `0x9000000000000000 | 0x1f600000` (uncached physical window, base `0x1f600000`), always as 32-bit loads and stores | established |

String pools used below (base plus offset equals the string's file offset): the test's pool base is `0x945b0`, so `console` is base+`0x50` (`0x94600`), `nogfxkbd` base+`0x58` (`0x94608`), `%s test.` base+`0x40` (`0x945f0`); the failure-message pool base is `0x932b0`; the boot routine's pool base is `0x921c0`.

## Routines

| Address | What it is | Rating |
|---|---|---|
| `0x9fc327ec` | boot-time main routine. Calls the power-on diagnostics at `0x32d28`, re-initialises the console at `0x32da4`, handles the failure at `0x32dac` to `0x32e28` | established |
| `0x9fc37364` | power-on diagnostics routine. Calls the keyboard test at `0x37518`, prints the failure lines at `0x37730` to `0x377bc`, returns the failure bits | established |
| `0x9fc39f68` | the "IOC3 keyboard/mouse" test | established |
| `0x9fc3a110` | per-port probe, argument 0 or 1 | established |
| `0x9fc3a734`, `0x9fc3a790` | print the test's error lines, print its pass line | established |
| `0x9fc6a07c` | fills a RAM table of IOC3 register offsets and bit masks (no IOC3 access) | established |
| `0x9fc69d68`, `0x9fc69e2c`, `0x9fc69f68` | wait for transmit-pending clear, send one byte then poll for a reply, one plain read of a port's receive register | established |
| `0x9fc6c574` | busy-wait delay, argument scaled by 1000 into a nanosecond loop | established (code); microseconds inferred from the factor of 1000 and from the `300000` argument matching a 300 ms wait |
| `0x9fc86034` | environment lookup by name (returns a pointer to the value or zero) | inferred from its callers, which pass `console`, `nogfxkbd`, `diagmode`, `ConsoleIn` |
| `0x9fc8fa18` | substring search, returns a pointer or zero | established |

## The register table

`0x9fc6a07c` stores, into a RAM table, the offsets and masks every routine here uses. Established.

| Table field | Value | Meaning |
|---|---|---|
| +0x00, +0x08 | `0xa0`, `0xa4` | receive word of port 0, port 1 |
| +0x04, +0x0c | `0xa8`, `0xac` | transmit word of port 0, port 1 |
| +0x24 | `0x9c` | keyboard/mouse control word |
| +0x28 to +0x3c | `0x1`, `0x4`, `0x10`, `0x20`, `0x40`, `0x80` | port 0 control-word masks |
| +0x48 to +0x5c | `0x2`, `0x8`, `0x100`, `0x200`, `0x400`, `0x800` | port 1 control-word masks |
| +0x40, +0x44, +0x60, +0x64 | `0x4000`, `0x400000`, `0x8000`, `0x800000` | further per-port bits |
| +0x10 to +0x1c | `0x80000000`, `0x40000000`, `0x20000000`, `0xe0000000` | receive valid bits (slots 0 to 2) and their union |
| +0x78 | pointer to a receive-slot table at `0x9fcd2bf0` | |

A second, constant copy of the slot layout sits at `0x945b0`: three rows of four words, `{valid, byte mask, shift, parity-error}`: `{0x80000000, 0x00ff0000, 16, 0x04000000}`, `{0x40000000, 0x0000ff00, 8, 0x02000000}`, `{0x20000000, 0x000000ff, 0, 0x01000000}`, then a zero row. The probe walks this table. Established.

So a receive word is: bits 31:29 say byte slots 0, 1, 2 are valid; the bytes are at 23:16, 15:8, 7:0; bits 26:24 flag a parity error in slot 0, 1, 2, and a slot with its flag set is skipped.

The PROM names none of these bits. Port 0 is the keyboard connector by the order of the table and the test's flag names; inferred.

## Register accesses of the test, in order

Entry is `0x39f68`. Widths are 32 bits; "ctl" is the word at IOC3 `+0x9c`. Established.

| Step | Address | Access | Decision it feeds |
|---|---|---|---|
| 1 | `0x39fb4` | none: prints `IOC3 keyboard/mouse test.` at verbosity level 4 | shown only when `diagmode` starts with `v` (see the inputs section) |
| 2 | `0x39fbc` | none: fills the RAM table (`0x6a07c`) | |
| 3 | `0x39fdc` | write ctl = `0x00c00000` | |
| 4 | `0x39fe0` | read ctl | `ctl & 0x880 != 0` fails the test with bit `0x800` (the controller failure) and stops; nothing else is probed. Bits 7 and 11 are the last mask of each port's group, `0x80` and `0x800` |
| 5 | `0x3a014` | probe port 0 | |
| 6 | `0x3a020` | probe port 1 | |
| 7 | `0x3a02c`-`0x3a0f8` | none: combine the two probe results with `console` and `nogfxkbd` | the verdict table below |

### Probe of one port (`0x3a110`), receive word `rx` = `+0xa0` for port 0, `+0xa4` for port 1; transmit word `tx` = `+0xa8`, `+0xac`

| Step | Address | Access | Decision it feeds |
|---|---|---|---|
| a | `0x3a128`-`0x3a12c` | delay 5000 | |
| b | `0x3a180` | read `rx` | first look: is a device already announcing itself |
| c | `0x3a1ac`-`0x3a1f4` | none: decode the slots in order 0, 1, 2 | a byte `0xaa` is counted; `0xfc` sets flag 4 (self-test failed); a byte `0x00` after an `0xaa` sets flag 2 (mouse). Any other byte is ignored |
| d | `0x3a1f8`-`0x3a204` | none | with an `0xaa` seen and no mouse flag, flag 1 (keyboard) is set. If any flag is set the probe returns the flags now and sends nothing |
| e | `0x3a238`-`0x3a23c` | delay 5000 | |
| f | `0x3a240` | read `rx` (plain flush; `0x69f68`) | |
| g | `0x3a24c` | send `0xf2` (`0x69e2c`): read ctl, and while the port's pending bit (ctl bit 0 for port 0, bit 1 for port 1) is set, delay 1000 and read again, at most 25 times; write `tx` = `0xf2`; then up to 25 times: delay 1000, read `rx`, stop at the first read with any of bits 31:29 set | the last `rx` value read is the reply |
| h | `0x3a264`-`0x3a2fc` | none: decode the reply | `0xfa` is counted as an acknowledge; `0xab` is counted; `0x83` with an acknowledge and an `0xab` already counted sets flag 1; `0x47` is counted, then `0x53` with an acknowledge and a counted `0x47` sets flag 1; `0x00` with an acknowledge sets flag 2; other bytes are ignored. The counters carry over between passes |
| i | `0x3a300` | none | any flag set: return the flags |
| j | `0x3a36c`-`0x3a384` | with no acknowledge counted: delay 5000, read `rx`, send `0xf2` again (steps f and g) | |
| k | `0x3a314`-`0x3a334` | with an acknowledge counted but no identity: delay 300000, read `rx` | |
| l | `0x3a330` | | repeat from h for at most 3 passes in total, then return the flags (0 if none) |

With no device at all the probe sends `0xf2` four times (once before pass 1 and once after each pass), each send waiting about 25 ms for a reply, plus the 5 ms delays: about 125 ms per port, about 250 ms for both, if the pending bit reads clear. A stuck pending bit adds up to 25 ms per send. Delays are timed with a CPU-calibrated busy loop (`0x6c574`, `0x6c740`), not an interrupt or a device event, so an emulator that stops the CPU's clock still passes them.

One quirk: the `0x47`/`0x53` branch compares against a counter that is initialised from a stack word the function never writes (the load at `0x3a264`). It only matters for that alternate identity; a keyboard that answers `0xfa 0xab 0x83` does not reach it. Established.

## Verdict (`0x3a02c` to `0x3a108`)

Let f0 and f1 be the flags returned for ports 0 and 1 (1 keyboard, 2 mouse, 4 self-test failed), established.

| Condition | Result | Address |
|---|---|---|
| `f0` and `f1` both have flag 1 | fail bit `0x1000` (keyboard diagnostic failed) | `0x3a03c`-`0x3a100` |
| `f0` and `f1` both have flag 2 | fail bit `0x2000` (mouse diagnostic failed); replaces `0x1000` | `0x3a048`-`0x3a05c` |
| `f0` or `f1` has flag 4 | fail bit `0x1000` | `0x3a064`-`0x3a09c` |
| neither port has flag 1, `console` is unset | no further failure | `0x3a0b0`-`0x3a0b8` |
| neither port has flag 1, first byte of `console` is not `g`/`G` | no further failure | `0x3a0c0`-`0x3a0d0` |
| neither port has flag 1, `console` starts `g`/`G`, `nogfxkbd` is unset | fail bit `0x1000` | `0x3a0d8`-`0x3a0f8` |
| neither port has flag 1, `console` starts `g`/`G`, `nogfxkbd` starts `1` | bit `0x1000` cleared | `0x3a108` |
| neither port has flag 1, `console` starts `g`/`G`, `nogfxkbd` set to anything else | fail bit `0x1000` | `0x3a0f8` |
| exactly one port has flag 1, or none of the above applies | pass | `0x3a078`-`0x3a088` |

A mouse alone does not count as a keyboard. A keyboard on either connector passes, whichever it is. A pass prints `Test completed with no errors.` at level 4 (`0x3a790`); a failure prints `- ERROR -` and `Hardware failure detected in IOC3 keyboard/mouse test` at level 1 (`0x3a734`). The test returns the failure bit, or 0.

`0xfc` on a port makes flag 4, which fails the test even with a good keyboard on the other port; with no flag 1 anywhere it is the one failure that `nogfxkbd=1` clears (`0x3a108`). Established.

## What the failure bits print

The power-on routine ORs the test's result into its own failure mask (`0x37518`-`0x37530`) and, for each bit, prints a line at level `0x2000`:

| Bit | Line (pool `0x932b0`) | Second line | Address |
|---|---|---|---|
| `0x800` | `Keyboard/mouse controller diagnostic *FAILED*` (`0x936d0`) | `Check or replace:  System board (IP30)` | `0x37730`-`0x3776c` |
| `0x1000` | `Keyboard diagnostic *FAILED*` (`0x93708`) | `Check or replace: keyboard and cable` (`0x93741`) | `0x37770`-`0x37790` |
| `0x2000` | `Mouse diagnostic *FAILED*` (`0x93768`) | `Check or replace: mouse and cable` (`0x937a1`) | `0x37794`-`0x377b4` |

Established. The routine returns the mask with bit 0 cleared (`0x378ac`-`0x378d0`); any nonzero mask is a failed diagnostic.

## Inputs that change the verdict

| Input | Where read | Effect | Rating |
|---|---|---|---|
| NVRAM `console` | environment lookup at `0x3a0b0`; first byte compared with `g` (`0x67`) and `G` (`0x47`) at `0x3a0c4`-`0x3a0d0` | absence of a keyboard fails only for `g`/`G` | established |
| NVRAM `nogfxkbd` | lookup at `0x3a0d8`; first byte compared with `1` (`0x31`) at `0x3a0ec` | `1` makes the absence pass | established |
| The two ports' receive words | `0x3a180`, `0x3a24c` and later | flags 1, 2, 4 | established |
| Control word read-back | `0x39fe0` | `0x880` fails with `0x800` | established |
| Graphics board | not read by the test or its callees (`0x39f68`, `0x3a110`, `0x69d68`, `0x69e2c`, `0x69f68`, `0x6c574` touch only IOC3 registers, the RAM table and the two lookups above) | none | established |
| `diagmode` | `0x37444` (first byte `v` raises the message level to 4, otherwise 0); `0x32dc8` (see below) | only which messages print, and whether the wait happens; never the verdict | established for the code; the level test inside the print routine (`0x379e4`) is read only as far as the compare against the level variable, so which lines show at level 0 is inferred |

With blank NVRAM the PROM's default for `console` is `g` and for `nogfxkbd` empty ([prom-environment.md](prom-environment.md)); with neither port answering, the test fails regardless of whether a graphics board is fitted. The password jumper is not an input here: no string for forcing `console` to `g` is in the image (the two jumper strings found are "Power off system and re-install passwd jumper" at `0x18fc0` and "Password jumper %s" at `0x92578`); the earlier claim that the forcing message was in the image is withdrawn. Established (string search); the jumper's effect on `console` is unknown.

## After the failure

`0x9fc327ec` calls the power-on routine at `0x32d28` and keeps its result. Between that and the wait it does, in order (established):

1. `0x32d38`: looks up `fastfan`; only a RAM halfword changes (`0x330b8`). No effect on the wait.
2. `0x32da4`: calls the re-initialisation routine `0x333f0` with argument 0. When the running CPU matches the word at `0xa800000000000410` (taken to be the boot CPU; inferred) it runs the standard-I/O setup `0x4c7d8` (at `0x334e8`), which opens the console (`0x4c978` calls the console-open routine `0x4caa4`).
3. `0x32dac`: a zero result jumps to the normal start (`0x32f2c`). Nonzero continues.
4. `0x32db4`: looks up `diagmode`. If it is unset, go to the wait. If set, `0x32dc8` searches it for the substring `dc` (`0x8fa18`); a match prints one string (`0x92238`) whose lines are `Diagnostics failed.` and `Continuing with diagmode=dc.`, and returns without waiting. No match goes to the wait.
5. The wait, `0x32df4`-`0x32e28`: `0x8a1cc(0x3498c, 1, 1)`, then print `\nDiagnostics failed.\n[Press any key to continue.]` (`0x92270`, via `0x8bab0`), then `0x8a468`, then `0x3498c`. The returns of `0x8a1cc` and `0x8a468` are not examined.

What each piece does:

- `0x8a468` calls the PROM's read entry (`0x4f7f0`) once on handle 0 for one byte and returns the byte, or -1 on an error or when the read count is not 1. There is no timer, no loop and no retry around it, and the byte is not compared with anything: any one byte, or an error return, ends the wait. Established.
- `0x8a1cc` does anything only when `0x8061c(1)` is true: before the console is open that tests that `console` starts `g`/`G`; afterwards it asks handle 1 for its device class and tests for the value `0x14` (`0x4cfc4`-`0x4cfdc`), which I take to mean a display. In that case it stores `0x3498c` in a record and issues two control calls on handle 1. After the serial fallback handle 1 is serial and it does nothing. What it shows on a display is inferred from the arguments and not traced.
- After the byte, `0x3498c` is the PROM's main routine; the normal pass path calls the same address (`0x32f58`, `0x331ec`, `0x337c4`). Everything that follows (autoboot, menu, command monitor with its `>> ` prompt in pool `0x92ab0`) is that routine's, not the diagnostic's. Established that the same routine is reached; its internals were not traced.

### Which console the byte comes from

Handle 0 is whatever the console-open routine (`0x4caa4`, run at step 2 above) left, established:

1. It looks up `ConsoleIn` and `ConsoleOut` and opens the input read-only (`0x4cb74`-`0x4cba4`); the output is opened next (`0x4cbb4`) and a failure there is handled the same way.
2. A failure code of 13 (compare at `0x4cb10`) prints `Cannot connect to keyboard -- check the cable.` (`0x96e80`) and then a second line naming the path and `input`.
3. The first failure rebuilds `ConsoleIn`/`ConsoleOut` from `console` (`0x4cc64(0)`) and retries (`0x4cbe8`).
4. A second failure, with `console` not starting `d`, sets `NoAutoLoad` to `CONSOLE OPEN FAILED.` (`0x4cb4c`-`0x4cb54`), rebuilds with `console` = `d` (`0x4cb58`, argument `d` at `0x96ef0`) and opens again, now the serial port. `console` in NVRAM is unchanged. A third failure panics with `Cannot open any console!`.

Whether the first open fails with no keyboard: the keyboard component is added by the installer at `0x6a184` (named by the string `pckbd_install`, reached through the table entry at `0xa351c`). It has an already-installed guard (`0x6a1a4`), fills the same RAM table (`0x6a1f4`), writes `0x00c00000` to ctl (`0x6a224`-`0x6a22c`), then identifies each port (`0x6a580`, identify routine `0x6a6b8`: flush read, send `0xf2`, same reply decode as the power-on probe, result `0x83` or `0x47` keyboard, `0` mouse, `13` nothing). A keyboard port of 13 skips creating the keyboard component (`0x6a230`-`0x6a238`); the mouse port always ends up set, so the pointer component is always created (`0x6a2f0`-`0x6a30c`). With `nogfxkbd` starting `1` and no keyboard found, the keyboard port is set anyway to the connector the mouse did not answer on (`0x6a620`-`0x6a68c`). Established. That a missing keyboard component makes the open of `keyboard()` return 13 is inferred from the identical library behaviour documented for the Origin I/O PROM; the path from the open call to the return was not traced in this image.

So, with a graphics board, no keyboard, blank NVRAM: the test fails, the console falls back to serial, `NoAutoLoad` is set, the failure lines and the "Press any key" line are printed, and the PROM blocks reading serial. That matches the behaviour seen in the emulator. Inferred end to end; each step is established except as marked.

### Does the serial read time out

The serial driver's read loop (`0x5e084`-`0x5e164`) spins calling the PROM's poll hook (`0x4d004`) while its receive ring is empty (`0x5e0d0`-`0x5e0e0`), and only returns early when a per-handle flag (bit 4 of the handle's flag word, tested at `0x5e134`-`0x5e140`) is set, in which case it returns the bytes it has. Nothing on the diagnostic's path sets that flag. That this loop is the read function behind handle 0 (the link from the handle to `0x5e084` was not traced) makes "waits forever on serial" inferred; "no timeout in the diagnostic code" is established.

## What an emulator's IOC3 PS/2 ports must do

For the PROM to reproduce a real Octane's behaviour:

1. Accept a 32-bit write of `0x00c00000` at `+0x9c`; read it back with bits 7 and 11 (`0x880`) clear. Anything else fails the test with "Keyboard/mouse controller diagnostic" before any port is probed. Software expectation (what the PROM requires).
2. Keep ctl bits 0 and 1 (transmit pending) clear after a transmit write. If they stay set, each send costs up to 25 ms of extra polling; the PROM does not fail on it. Software expectation.
3. Make `+0xa0` and `+0xa4` read-only 32-bit receive words: bits 31:29 valid flags for slots 0 to 2, bytes at 23:16, 15:8, 7:0, parity flags at 26:24 clear. Absent device, as the PROM reads it: all of bits 31:29 and 26:24 clear. Software expectation; what a real unplugged port reads is unknown (item 1 below).
4. Accept 32-bit writes at `+0xa8` and `+0xac`; the PROM writes the byte `0xf2` in the low bits. Software expectation.
5. For a keyboard: have `0xaa` in slot 0 of the receive word when the port is first read, about 5 ms after the test starts (that alone passes the test), and answer an `0xf2` write within 25 ms with `0xfa`, `0xab`, `0x83` (the three slots of one word, or across reads). No `0xfc` ever. Software expectation. The later installer needs the `0xf2` answer, not the `0xaa` (it never relies on the self-test byte).
6. For a mouse: `0xaa` then `0x00` in slots 0 and 1; and `0xfa` then `0x00` after `0xf2`. Never present a keyboard on both ports or a mouse on both. Software expectation.
7. A read of `rx` that returns the same valid bytes again is harmless for these two probes; whether a real part clears valid bits on read is unknown, so do not rely on either.

With no keyboard model attached (all of 3's flags clear), expect on a real Octane: with `console=g` and `nogfxkbd` empty, fail, console falls back to serial, wait on serial. Setting `nogfxkbd=1` passes the test and keeps the graphics console. With `console=d`, no failure and no keyboard use at all. Inferred for real hardware (no capture of a keyboard-less Octane is held); established for what the code does given those register images.

## Still unknown, and what would settle it

1. The receive and control register image of an unplugged PS/2 port on a real IOC3 in an Octane (do bits 31:29 stay clear? do `0x80` and `0x800` read clear?). A read-only capture from a real Octane with the ports empty would settle it; none is held.
2. What the control-word bits `0x80`, `0x800` and the rest of the two six-mask groups are called and mean in the chip; the binary only gives the masks. The IOC3 register reading in [devices/ioc3](../../devices/ioc3/README.md) names the register but not these fields from the PROM's side.
3. Whether reading `+0xa0`/`+0xa4` removes the bytes it returns (the PROM reads the same port up to 30 times). A chip datasheet or a capture of two back-to-back reads settles it.
4. Whether the secondary CPU also runs the power-on diagnostics (a second path reaches `0x32d20` at `0x33138`). It does not change the single-CPU result; tracing `0x327ec` for the non-boot CPU would settle it.
5. Which output the failure lines and the "Press any key" line go to (the early message path `0x379e4` and `0x8bab0` were not traced), and whether they appear on the graphics console as well as serial.
6. The path from the open of `keyboard()` to the return of 13 when no keyboard component exists, and the link from handle 0 to the serial read at `0x5e084`. Reading the open routine (`0x4f428`) and the handle setup would settle both.
7. What the PROM does after the byte beyond reaching `0x3498c`, in particular where `NoAutoLoad` is consumed (the string is at `0xa0ac0`). Reading the routine that owns that string settles it.
8. How the password jumper sets `console` (see the inputs section): no string for it is in the image.
