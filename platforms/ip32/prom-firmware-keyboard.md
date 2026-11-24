# O2 PROM `firmware` segment: the PS/2 keyboard and mouse driver, probes, tree nodes and layout table

What the 4.18 `firmware` segment does to talk to the two MACE PS/2 ports: the transmit and retry rule, the keyboard and mouse probes, the configuration-tree nodes, the driver
entry, and the keyboard layout lookup. How the PROM reacts when no device answers (console choice, the cable message) is on [prom-console-input.md](prom-console-input.md);
the MACE register layout is in [devices/mace/README.md](../../devices/mace/README.md). The segment layout is in [prom-software.md](prom-software.md).

Sources and grades: as on [prom-firmware-env.md](prom-firmware-env.md). **PROM 4.18** `firmware` segment (sha256 `11230c35...`), flat code at `0x81000000`, run-time addresses.
4.8 (sha256 `820585be...`) was checked for the layout table only. **Established** means read in the instructions and re-read in review. **Inferred** means read but not re-read, or a reading of
what a value means. **Model behaviour** is what a run on a QEMU model showed (console `d`, AutoLoad `No`); it is not hardware evidence. The text came from a differential rebuild study
(a model trace plus runs of the stock decoder and layout routines under an instruction-level emulator) and was independently reviewed (see Review).

## The ports (established)

Two ports on the MACE peripheral block at `0xbf320000` (keyboard, port 0) and `0xbf320020` (mouse, port 1), accessed as 64-bit registers: transmit `+0x00`, receive `+0x08` (low byte data),
control `+0x10`, status `+0x18`. Status bits used: `0x08` transmit buffer empty, `0x10` receive buffer full, `0x40` parity error, `0x80` framing error. A transmit writes control 0, waits
100 us, writes the byte, then writes control `0x12`. The firmware never writes an interrupt enable. One more read: `0xbf310004` (low word of the ISA ring-base register, see the MACE page's `mace_rev` entry):
bit 4 clear means a received byte arrives "shifted" (flag word at `0x81059fc0`, initially -1, set to 1 when clear and 0 when set by the mouse init, once). Model behaviour: the bit reads 0 so the flag is 1.

## Send and retry (established)

`send_wait_ack` (`0x8101fb78`, port and byte): wait for transmit-empty, send, then up to 400 status polls 250 us apart. A receive-full status takes the answer: `0xff` is ignored (idle line); `0xfe` (resend)
sends again; with the shift flag 0 a parity error in the status also reads and drops the byte and sends again; running out of polls sends again. At most three re-sends (four sends), then the result is -1. A normal answer
is `0xfa`. With the shift flag at 1 the received byte is `(byte >> 1)`, with `0x80` ORed in when the status shows the parity-error bit.

`wait_transmit_empty` (`0x8101f97c`): up to `0x5162` iterations of 2 us then a status read; while receive-full it waits 4 us, reads the byte (a keyboard byte also goes through the scancode decoder, the result dropped) and waits 4 us.
`drain_input` (`0x8101fd44`): 2 us, a status read; while receive-full (at most `0x61a7` = 24999 times) it waits 2 us, reads and decodes (keyboard only), waits 2 us, reads the status.

## Probes and port set-up (established)

- `probe_keyboard` (`0x8101f740`): drain port 0, send `0xf5` repeatedly while the answer is `0xaa`; -1 returns 13. Otherwise drain, then `0xf0 3` (scan set 3), `0xfa`, `0xfc 0x14`, `0xfc 0x76`; returns 0. A call through the word at `0x81054260` precedes the
  drain. That word is not zero: the entry stub stores 1 there (`0x8100007c`), and the routine called (`0x81002a60`) returns 0 immediately. Model behaviour: runs.
- `probe_mouse` (`0x8101f6b4`): drain port 1, send `0xf6`, once more if the answer is not `0xfa` (two sends at most); on `0xfa` drain and send `0xf3 0x28`; returns 0, or 13 when the second answer is not `0xfa`.
- `mouse_port_init` (`0x8101f808`): 250 us, drain, `0xf3 0x28`, 250 us, drain, `0xf4`, then 20 times 250 us and one read of the receive register. `keyboard_port_init` (`0x8101f8a4`): 250 us, drain, the set-3 sequence, 250 us, drain, `0xf4`. `set_leds(bits)` (`0x8101f93c`): `0xed`, and if answered `0xfa`, `bits & 7`.

## Tree nodes (`0x8101fe70`; established)

Under the root: a keyboard controller (class 5, type `0x18`, identifier `pckbd`, length 7) always; the keyboard peripheral (class 6, type `0x22`, flags `0x2a`) when the node flag (`0x810621dc`) is already set, `probe_keyboard` returned 0, or `nogfxkbd` starts with `1`;
it gets the driver entry, the layout lookup runs and the flag is set. Then a pointer controller (class 5, type `0x17`, `pcms`, length 4) and, when its flag (`0x810621e0`) is set or `probe_mouse` returned 0, a pointer peripheral (class 6, type `0x21`, flags `0x22`) with the same driver entry.
All four have version 1, revision 10. The flags persist: a second tree build skips the probes. A failed add of the controller reports `pckbd ctrl` (and `pcms ctrl`) and carries on with a null parent. The record hook at `0x810200c0` is a separate install-table entry that the
table walker does not reach by its tag (inferred from the walker, not re-read); it is run from the mouse init.

## Driver entry (`0x8101f160`)

Called as (component, request); the pointer peripheral is told by type `0x21`. Operations 0 init, 1 open, 2 close (returns 0), 3 read, 6 read status, 7 poll, `0x10` ioctl; others set status 7 and return 7. Established: dispatch, init for both nodes.
`mouse_init` (`0x8101ebd0`): pointer flag clear gives status 13 and -1; else the record hook (clears 12 bytes at `0x81062318` and stores 7 in the first byte; the mouse packet assembler's state), `mouse_port_init`, and once the shift-flag read. `keyboard_init` (`0x8101ec98`): flag clear gives 13 and -1;
else modifier and LED state cleared and the LEDs sent. Open, read, poll, ioctl, read-status and `poll_input` (`0x8101f250`, which resets a port on a framing or parity error or a `0xaa` byte and feeds mouse bytes to the assembler at `0x810200f0`) were read once: **inferred**.
Model behaviour: the model boot runs the probes, both inits, the layout lookup and no other driver operation.

## Scancode translation (`0x8101f438`; established in outline, inferred in detail)

Scan set 3. `0xf0` marks the next code as a release (it is stored in a word at `0x81062304`); codes of `0x8e` and above are ignored. Each key is a 12-byte record at `0x8105a21c`: scancode and flags halfwords, then four NUL-ended strings
(plain, shifted, control, alt) packed in 8 bytes or given by a pointer when the first byte is `0xff` (the pointer table at `0x8105b38c` names `ESC [ 001 q` to `ESC [ 012 q` and `ESC [ A`, `B`, `D`, `C`). A map of 142 halfwords at `0x810621e8` takes a scancode to a record index. Flags: 1 keypad, 2 letter, 4 modifier, 8 lock.
Lock keys xor the LED and modifier words with the record's data bytes and send the LEDs; modifier keys set or clear their mask word (`0x810621d4`; mask bits `0x18` alt, `0x60` shift, `0x180` control). The string choice by alt, control, shift and caps lock was read once: **inferred**.

## Layout lookup (`0x8101ffb8`; established)

Copies the 284-byte default map (`0x8105a100`) over the live map, then, when `keybd` names a layout in the table at `0x8105a054` (pairs of name and range pointer, ended by a null name), writes each key's record index into the map over the range's inclusive
record numbers. Names: US (no range), DE, FR, IT, DK, ES, de_CH, SE, FI (same range as SE), GB, BE, NO, PT, JP, fr_CH, and D, d (de_CH), F, f (fr_CH). An unknown name keeps the default. Ranges (first to last record): fr_CH 104 to 126, de_CH 127 to 149, PT 150 to 168, NO 169 to 187,
GB 188 to 194, SE 195 to 216, DE 217 to 240, FR 241 to 266, BE 267 to 293, IT 294 to 311, DK 312 to 331, ES 332 to 350, JP 351 to 369. 4.8 has the same table and ranges.

## Known defects in the shipped PROM

- **The fr_CH range writes past the map (4.18 and 4.8).** The range starts at records 104 and 105, whose scancodes are 147 and 148. The live map has 142 halfwords (0 to 141), so choosing `fr_CH`, `F` or `f` stores two halfwords past its end, at `0x8106230e` and `0x81062310`, ten and twelve bytes past the map's end (`0x81062304`, which holds the previous-scancode word). The second store hits the high half of the word at `0x81062310`, which the console code at `0x810201b4` and `0x810201f8` loads as a pointer. The loop has no bound.
  The two placeholder records have a blank plain string. Established (range, records and map size read).
- **Each layout range starts two records before its own keys (inferred).** The range of DE begins with scancodes 91 and 113 whose plain strings are `0xa8` and NUL, followed by DE's own `^`, `<`, `q`...; the records for DE's own `+` and keypad `,`  (scancodes 91 and 113) sit at the start of the FR range, 241 and 242.
  If that is the cause, choosing DE gives the wrong keys for those two scancodes. The table was dumped and compared by scancode; the reading that this is a shipped data error rather than intent is **inferred**.

## Not re-read in review

Open, read, poll, ioctl, read status, `poll_input`, `keyboard_port_init`'s timing, the decoder's string selection, and the mouse packet assembler. Open items: [questions/ip32-prom-firmware.md](../../questions/ip32-prom-firmware.md).

## Review (2026-11-23)

The text came from a differential rebuild study and was reviewed independently of its author. The reviewer extracted the 4.18 and 4.8 `firmware` segments (sha256 `11230c35...`, `820585be...`) and disassembled the code. Re-read: the port addresses and the transmit sequence, the send and retry routine
(poll counts, delays, the three re-sends, the `0xff`, `0xfe` and parity rules, the shift rule), both wait routines and their counts, both probes, `mouse_port_init`, `keyboard_port_init`, `set_leds`, the node installer, the driver dispatch table, `mouse_init` and `keyboard_init`, the layout lookup and every range of the layout table (both images). About twenty-five claims were checked.

Corrections to the proposal: the word at `0x81054260` is **not** zero (the entry stub stores 1, so the hook call runs, and it does nothing); the map has **142** halfwords, not 149; the map overrun is the fr_CH placeholder records, which the proposal also described as a separate "two records off" error (the second finding is kept as
inferred); the record hook is run from the mouse init, not the table; statements about the decoder were downgraded to inferred.
