# IP30 PROM: keyboard detection and the console choice with no keyboard

Short answer: yes. On an Octane (IP30) or Octane2 with a graphics board fitted but no PS/2 keyboard, the PROM falls back to the serial port for `ConsoleIn` and `ConsoleOut` whenever `console` starts with anything but `d` and `nogfxkbd` is not `1`; the fallback does not alter NVRAM. The IRIX 6.5.7 source for the console setup confirms the sequence ([prom-keyboard-diagnostic.md](prom-keyboard-diagnostic.md), "Confirmation from the IRIX 6.5.7 source"). Whether the PROM stops at the diagnostics prompt depends on `console` and `nogfxkbd`, not on the graphics board: see that page's verdict table.

Question answered: on an Octane (IP30), how does the PROM find out that no PS/2 keyboard is attached to the IOC3, what does it do with the answer,
and what does it leave in `ConsoleIn` and `ConsoleOut`. Ratings follow [AGENTS.md](../../../AGENTS.md): established, observed, software expectation, inferred, approximation, unknown. Only the power-on keyboard test, the failure stop and the console-open and keyboard-install routines were read in the IP30 binary ([prom-keyboard-diagnostic.md](prom-keyboard-diagnostic.md)); the rest of this page rests on IRIX software (source not cited), on the shipped image
containing the same strings, and on the matching code in the IO6 PROM, which was decompiled ([ip27/prom-console-input.md](../ip27/prom-console-input.md)).
Nothing here is observed on hardware.

The kernel side is in kudzu `software/kernel/ip27-ip30-ioc3-pckm-absent-device.md`.

## Evidence and its limits

- Image: `root/firmware/IP30prom.bin` (`platforms/ip30/prom.bin`), the 6.5.30 PROM, flat from `0xbfc00000`. Code and data are linked at `0x9fc00000` plus
  the file offset throughout; string references are built from a per-module pool base plus an offset, which is why they are not plain `0x9fc` constants
  ([prom-keyboard-diagnostic.md](prom-keyboard-diagnostic.md) shows the evidence). Addresses below are image offsets.
- Strings present in the image, as file offsets: "IOC3 keyboard/mouse" (`0x94628`, the power-on test name), "Keyboard/mouse controller
  diagnostic *FAILED*" (`0x936d0`), "Keyboard diagnostic *FAILED*" (`0x93708`), "Mouse diagnostic *FAILED*" (`0x93768`), "Cannot connect to keyboard --
  check the cable." (`0x96e80`), "CONSOLE OPEN FAILED." (`0x96ed8`), "Cannot open any console!" (`0x96ef8`), "ConsoleIn" and "ConsoleOut" (`0x97320`,
  `0x97330`), "keyboard()" (`0x97798`), "pckbd_install: Keyboard/mouse not attached to an IOC3 or IOC4" (`0x9cc78`), `nogfxkbd` (`0x94608`, `0x9ccf6`,
  `0xd5028`), "ConsoleWarning" (`0x9d510`), "Select Keyboard Layout" (`0x987a0`). Established (the strings exist); the code that uses them is the
  library code below by inference from the identical IO6 PROM.
- IRIX 6.5.7 source (standalone I/O library and the IP30 PROM and diagnostic sources) used for the structure: the standalone I/O library driver, its console setup, the machine layer and the IP30 power-on keyboard test.

## Probe

Same driver as the IO6 PROM, so the sequence and register use are the ones in the IP27 page: clear-and-clamp write of `0xc00000` to the IOC3
keyboard/mouse control register, then `check_port` on port 0 and port 1 (identify `0xf2`, up to 3 passes, 25 reads 1000 us apart per send, 300 ms
wait after an ack), then `nogfxkbd`. Software expectation (source; the matching routine in the IO6 PROM was decompiled).

Differences on IP30:

| Item | Behaviour | Rating |
|---|---|---|
| Install guard | the install routine returns at once if it has already run (`pckbd_installed`), so the probe happens once | software expectation (source) |
| Component tree | with a keyboard port set, the PROM adds a keyboard controller (`pckbd`) and keyboard peripheral flagged ConsoleIn and Input; with a mouse port set (always) a pointer controller (`pcms`) and pointer peripheral. With no keyboard port, there is no keyboard component | software expectation (source) |
| Console strings | `ConsoleOut=video()`, `ConsoleIn=keyboard()`, serial `serial(0)` | software expectation (IRIX source) |
| Function keys | the keyboard path maps function keys to `F<n>` environment strings; irrelevant when absent | software expectation |
| Power-on keyboard test | before the probe above, the IP30 power-on tests include "IOC3 keyboard/mouse": it writes the same `0xc00000` to the control register and fails the controller check if bits 7 or 11 read set, then reads each port's receive register for a keyboard self-test result (`0xaa` pass, `0xfc` fail, `0x00` mouse after a pass) before falling back to the identify command | established (disassembly); see [prom-keyboard-diagnostic.md](prom-keyboard-diagnostic.md) |
| Test verdict | with no keyboard on either port the test fails only when `console` starts with `g` or `G` and `nogfxkbd` does not start with `1`; with any other `console`, or `nogfxkbd=1`, absence passes. The graphics board is not an input | established (disassembly) |
| Effect of a failed power-on test on the console | the failure does not change the console. It prints the failure lines and waits for one byte on the console that the standard-I/O setup opens, which is the serial port when no keyboard component exists. Details and ratings in [prom-keyboard-diagnostic.md](prom-keyboard-diagnostic.md) | established for the diagnostic code; inferred for the link to the serial read |
| Jumper | with the password jumper pulled, `console` is forced to `g` and `ConsoleWarning` is set to "PASSWD JUMPER MISSING--forced to g." | software expectation (IRIX source); that message is not in the image (a string search finds only "Password jumper %s" and "Power off system and re-install passwd jumper"), so the claim is unconfirmed |

## Console choice

Same as the IO6 PROM (`console_open` and `console_select`): `console` unset becomes `g`; if graphics is possible and `console` does not start with
`d`, ConsoleOut is `video()` and ConsoleIn is `keyboard()`; otherwise both are `serial(0)`. The input open fails with ENODEV when no keyboard component
exists, which prints "Cannot connect to keyboard -- check the cable." and "Cannot open keyboard() for input". The standard-I/O setup rebuilds the variables
once and retries, then sets `NoAutoLoad` to "CONSOLE OPEN FAILED.", rebuilds for `console=d` and opens `serial(0)`. NVRAM `console` is not changed. With
`nogfxkbd=1` the keyboard port is assigned although nothing answered, a keyboard component is added, the open succeeds and the graphics console stays.
The same applies to a failed output open (no graphics board). Software expectation (source; the IO6 PROM binary implements it).

## Mouse without keyboard, keyboard without mouse

Mouse only: the keyboard component is missing, so the fallback applies as with neither. Keyboard only: the mouse component is always present and the
open succeeds. Software expectation (source).

## What a standalone program sees after the fallback

After the serial fallback `console` stays `g`, so a standalone program that decides "graphics console" from that variable alone still takes
its graphics path. The firmware's private vector entry 8 (the textport-state call) still returns a non-null object in that state, but the
object's font table pointer is null, because the textport start-up that fills it only runs once a graphics board was opened. Observed on the
model with the stock 6.5.30 PROM, no board and `console=g`: object at `0x20f29d28`, font table field null. The consequence in `sash64` (read
null font table, bad address `0x38`, Install System Software from CD) is in kudzu `software/standalone/sash-console.md`. Observed; that a real
Octane returns the same is inferred, because the PROM routine itself was not decompiled.

**What `sash64` does with that object (established, `sbin/stand/sash64` of the 6.5.30 install, a relocatable ELF; offsets are `.text` offsets, listing read).**
The graphics-mode test `doGui` (`0x7108`) returns 0 when the `nogui` environment variable starts with `y` and otherwise returns the result of `isgraphic(1)`
(`0x375c`), which reads the `console` variable and answers 1 only when its first character is `g` or `G`; it asks for no board. The text-measuring routine
`textSize` (`0x107e0`) then takes the pointer the program keeps at `+0x10` of its 56-byte `gfxgui` object (`ld ... 16(t8)` at `0x10824`), loads the font-table pointer at
`+0x10` of that object (`0x1086c`), adds 24 times its row argument (`0x107f4` to `0x107fc`) and loads a doubleword at `+8` of the sum (`0x10874`). A null font table
therefore faults at `8 + 24 * row`, and row 2 gives the bad address `0x38` of the failing run. So with `console=g` and no board, the program takes its graphics path
and faults on the null table; `console=d` or `nogui=y` avoid it (read from the code; `nogui=y` was not run). That `gfxgui+0x10` holds the object the PROM's
textport-state call returns is **inferred** from the run above, not traced in `sash64`.

## Unknowns

1. Which routine in `IP30prom.bin` implements the jumper rule above, if any.
2. Register image of an unplugged port on a real Octane IOC3.
