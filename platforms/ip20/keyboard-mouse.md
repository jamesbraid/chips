# Indigo R4000 (IP20): keyboard and mouse protocol

What the Indigo's serial keyboard and serial mouse put on the wire and what the host sends back, as far as shipped software and public
sources show it. How the two devices reach the host (the Z85C30 channels, baud rate generator, 600 baud 8O1 and 4800 baud 8N1 line
formats, port numbers, interrupts) is on [the serial page](serial.md) and is not repeated here; the chip is on [its own page](../../devices/z85c30/README.md).

Labels are **established**, **inferred** and **unknown** per [AGENTS.md](../../AGENTS.md). Each fact also carries a source tag so a QEMU
manual page knows what it may cite:

- **[public]**: a published document (the reference pages as shipped with IRIX, vendor manuals) or a NetBSD or OpenBSD source file
  (name and revision). May be cited from a QEMU manual page.
- **[binary]**: read from a shipped object, file or PROM image. Can only be cited as a software expectation.
- **[source]**: read in the IRIX source tree. Fine in this repository, but **[source] facts must not be cited from QEMU manual
  pages**; a fact that rests only on [source] says so. Where a fact has a [binary] or [public] basis too, that tag is the one to cite.

Nothing was measured on a keyboard or mouse.

## Short answers (Indigo serial keyboard and mouse)

- **Key-number table and the US layout.** The 111 key numbers (0 to 110) with their US legends are [below](#keyboard-to-host); the layout the keyboard reports after reset is id 0 for US ([layout ids](#layout-ids-the-byte-after-0x6e)), and every other layout is a patch over the US map. **Established.**
- **Mouse deltas and buttons.** Five bytes: sync `10000LMR` (0 = pressed), then X1, Y1, X2, Y2 as signed counts. The host adds the two samples per axis (IRIX: X = X1 + X2, Y = -(Y1 + Y2); the PROM then doubles both); the counts are mouse steps and the mouse's resolution is **unknown**. Button table and resync rule in [Mouse](#mouse). **Established** for the packet and the decode.

## Sources

- **[public]** The reference pages keyboard(7) and mouse(7) (electrical interface, key codes, control bytes, packet) and pckeyboard(7), as
  shipped in the IRIX 6.5 base installation (`usr/share/catman/a_man/cat7/keyboard`, `mouse`, `pckeyboard`). An earlier version of this
  page read the same text from the source tree's manual-page directory; the shipped pages carry every fact used here.
- **[source]** IRIX source tree the PROM's standalone library source (keyboard driver) (the PROM's keyboard driver for IP20). Used only for names (the
  type names, `US_KBD`, the `_prom` build flag) and for the delay constant of the lamp chase; every behaviour on this page was re-read
  from the binaries. The two header files that driver includes (`sys/kbd.h`, `sys/gfx_kb.h`) are not in the tree, so the numeric values
  of the protocol constants come from the reference pages and the binaries below.
- **[public]** NetBSD `sys/arch/sgimips/dev/zs_kbd.c` 1.14 and `zs_ms.c` 1.10 (written for IP12 and IP20: keyboard on channel A at 600
  baud, mouse on channel B at 4800), `wskbdmap_sgi.c` 1.5 (key number to key symbol). OpenBSD `sys/arch/sgi/hpc/z8530kbd.c` 1.7 (the same
  driver grown to handle the configuration byte, a DIP-to-layout table and one quirk of key 110; OpenBSD does not run on IP12 or IP20, its
  GENERIC-IP22 config attaches it on the second Z85C30 chip).
- **[binary]** IRIX 6.5 IP20boot objects `keyboard.o` (STREAMS keyboard module: `kbd_intr`, `kbd_open`, `kbd_init_device`, `kbd_keybd_control`,
  `kbd_set_LEDs`, `kbd_ring_bell`, `autorepeat`), `kern_kb.o` (console reset handshake `keyboard_init`, `timedgetchar`), `gfx_kb.o`
  (`kb_translate`, `kbd_updateKeyMap`, the `kbd_types` id table), `table.o` (`kbd_keyMap_*` and `kbd_numKeys_*`), `mouse.o` (`ms_intr`,
  `ms_open`), `idev.o`; and the shipped X keycode file `usr/lib/X11/xkb/keycodes/sgi/indigo`. Offsets below are object-relative.
- **[binary]** PROM 070-8116-004 (4.0.5D) and 070-8116-005 (4.0.5G). 4.0.5D addresses first, 4.0.5G in brackets: keyboard configuration
  `0xbfc18b84` [`0xbfc1b924`], keymap selection `0xbfc191a8` [`0xbfc1bf48`], translation `0xbfc18ec8` [`0xbfc1bc68`], mouse byte handler
  `0xbfc194a8` [`0xbfc1c248`], US keymap `0xbfc4f794` [`0xbfc53244`], id table `0xbfc50214` [`0xbfc53cc4`]. The two PROMs' US maps hold the
  same 111 entries (types and strings compared after following every pointer).

## Keyboard to host

- **Byte format (established)** [public: keyboard(7), NetBSD, OpenBSD] [binary: `kbd_intr`, PROM translate]. One byte per key transition.
  Bit 7 clear is a press, bit 7 set a release; bits 6:0 are the key number. Every key has a distinct press and release byte, and several
  keys held down are all reported. There is no other framing.
- **Key numbers (established)** [public: keyboard(7) legend table] [binary: `table.o`, the PROM map]. The numbers run 0 to 110.
  The two driver tables have 111 entries indexed by key number. The table below is the keyboard(7) list with the US legend; the US
  characters are the 4.0.5D/4.0.5G PROM map (the same in both). The XKB file shipped with IRIX is this list plus 8 (key 6 Esc is X keycode
  14, key 9 Q is 17, key 110 is 118), a convenient check when mapping host keys.
- **Key 110 (established that it exists, inferred that it is the `<` `>` key).** keyboard(7) lists code 110 as the first byte of the
  configuration reply and code 111 as the German less-than key. Both PROM maps and the kernel's US table put the
  `<` `>` key at index 110 (the shipped XKB file gives it X keycode 118). OpenBSD's driver comment says the key "is supposed to be 111 but
  is apparently 110" on some or all models and maps a received 110 outside the configuration reply to key 111. So key 110 and the
  configuration prefix are the same byte (`0x6e` press, `0xee` release); a host tells them apart by context (it is waiting for a reply).
  OpenBSD's comment says the key is "only found in non-us layouts", so a US model never sends it **[public]**.
- **Other values seen (unknown).** NetBSD lists key numbers `0x70` and `0x7f` as sequences a real keyboard emits "when multiple keys are
  mashed", and OpenBSD treats any release byte `0xf0` or above as an all-keys-up event. keyboard(7) defines neither. A model need not send them.
- **Repeats of the same byte (established).** `kbd_intr` drops a received byte equal to the previous one. This does not matter while the
  keyboard sends one byte per transition, but a model must not send the same press byte twice in a row and expect two events.

### Keys and legends

The columns: key number; press and release bytes; the cap on a US keyboard; keyboard(7)'s marks (reserved: not implemented on the
keyboard; no repeat: not part of the hardware auto-repeat set; no click: no key click).

| Key | Press / release | Cap (US) | Marks |
|---|---|---|---|
| 0 | `0x00` / `0x80` | Break | reserved |
| 1 | `0x01` / `0x81` | Setup | reserved, no repeat |
| 2 | `0x02` / `0x82` | Left Ctrl | no repeat, no click |
| 3 | `0x03` / `0x83` | Caps Lock | no repeat, no click |
| 4 | `0x04` / `0x84` | Right Shift | no repeat, no click |
| 5 | `0x05` / `0x85` | Left Shift | no repeat, no click |
| 6 | `0x06` / `0x86` | Esc | no repeat |
| 7 | `0x07` / `0x87` | 1 ! |  |
| 8 | `0x08` / `0x88` | Tab | no repeat |
| 9 | `0x09` / `0x89` | Q |  |
| 10 | `0x0a` / `0x8a` | A |  |
| 11 | `0x0b` / `0x8b` | S |  |
| 12 | `0x0c` / `0x8c` | No Scroll | reserved, no repeat |
| 13 | `0x0d` / `0x8d` | 2 @ |  |
| 14 | `0x0e` / `0x8e` | 3 # |  |
| 15 | `0x0f` / `0x8f` | W |  |
| 16 | `0x10` / `0x90` | E |  |
| 17 | `0x11` / `0x91` | D |  |
| 18 | `0x12` / `0x92` | F |  |
| 19 | `0x13` / `0x93` | Z |  |
| 20 | `0x14` / `0x94` | X |  |
| 21 | `0x15` / `0x95` | 4 $ |  |
| 22 | `0x16` / `0x96` | 5 % |  |
| 23 | `0x17` / `0x97` | R |  |
| 24 | `0x18` / `0x98` | T |  |
| 25 | `0x19` / `0x99` | G |  |
| 26 | `0x1a` / `0x9a` | H |  |
| 27 | `0x1b` / `0x9b` | C |  |
| 28 | `0x1c` / `0x9c` | V |  |
| 29 | `0x1d` / `0x9d` | 6 ^ |  |
| 30 | `0x1e` / `0x9e` | 7 & |  |
| 31 | `0x1f` / `0x9f` | Y |  |
| 32 | `0x20` / `0xa0` | U |  |
| 33 | `0x21` / `0xa1` | J |  |
| 34 | `0x22` / `0xa2` | K |  |
| 35 | `0x23` / `0xa3` | B |  |
| 36 | `0x24` / `0xa4` | N |  |
| 37 | `0x25` / `0xa5` | 8 * |  |
| 38 | `0x26` / `0xa6` | 9 ( |  |
| 39 | `0x27` / `0xa7` | I |  |
| 40 | `0x28` / `0xa8` | O |  |
| 41 | `0x29` / `0xa9` | L |  |
| 42 | `0x2a` / `0xaa` | ; : |  |
| 43 | `0x2b` / `0xab` | M |  |
| 44 | `0x2c` / `0xac` | , < |  |
| 45 | `0x2d` / `0xad` | 0 ) |  |
| 46 | `0x2e` / `0xae` | - _ |  |
| 47 | `0x2f` / `0xaf` | P |  |
| 48 | `0x30` / `0xb0` | [ { |  |
| 49 | `0x31` / `0xb1` | ' " |  |
| 50 | `0x32` / `0xb2` | Return |  |
| 51 | `0x33` / `0xb3` | . > |  |
| 52 | `0x34` / `0xb4` | / ? |  |
| 53 | `0x35` / `0xb5` | = + |  |
| 54 | `0x36` / `0xb6` | grave (backquote) ~ |  |
| 55 | `0x37` / `0xb7` | ] } |  |
| 56 | `0x38` / `0xb8` | \ \| |  |
| 57 | `0x39` / `0xb9` | Keypad 1 |  |
| 58 | `0x3a` / `0xba` | Keypad 0 |  |
| 59 | `0x3b` / `0xbb` | Line Feed | reserved |
| 60 | `0x3c` / `0xbc` | Backspace |  |
| 61 | `0x3d` / `0xbd` | Delete |  |
| 62 | `0x3e` / `0xbe` | Keypad 4 |  |
| 63 | `0x3f` / `0xbf` | Keypad 2 |  |
| 64 | `0x40` / `0xc0` | Keypad 3 |  |
| 65 | `0x41` / `0xc1` | Keypad . |  |
| 66 | `0x42` / `0xc2` | Keypad 7 |  |
| 67 | `0x43` / `0xc3` | Keypad 8 |  |
| 68 | `0x44` / `0xc4` | Keypad 5 |  |
| 69 | `0x45` / `0xc5` | Keypad 6 |  |
| 70 | `0x46` / `0xc6` | Keypad PF2 | reserved |
| 71 | `0x47` / `0xc7` | Keypad PF1 | reserved |
| 72 | `0x48` / `0xc8` | Left arrow |  |
| 73 | `0x49` / `0xc9` | Down arrow |  |
| 74 | `0x4a` / `0xca` | Keypad 9 |  |
| 75 | `0x4b` / `0xcb` | Keypad - |  |
| 76 | `0x4c` / `0xcc` | Keypad , | reserved |
| 77 | `0x4d` / `0xcd` | Keypad PF4 | reserved |
| 78 | `0x4e` / `0xce` | Keypad PF3 | reserved |
| 79 | `0x4f` / `0xcf` | Right arrow |  |
| 80 | `0x50` / `0xd0` | Up arrow |  |
| 81 | `0x51` / `0xd1` | Keypad Enter | no repeat |
| 82 | `0x52` / `0xd2` | Space |  |
| 83 | `0x53` / `0xd3` | Left Alt | no repeat, no click |
| 84 | `0x54` / `0xd4` | Right Alt | no repeat, no click |
| 85 | `0x55` / `0xd5` | Right Ctrl | no repeat, no click |
| 86 | `0x56` / `0xd6` | F1 |  |
| 87 | `0x57` / `0xd7` | F2 |  |
| 88 | `0x58` / `0xd8` | F3 |  |
| 89 | `0x59` / `0xd9` | F4 |  |
| 90 | `0x5a` / `0xda` | F5 |  |
| 91 | `0x5b` / `0xdb` | F6 |  |
| 92 | `0x5c` / `0xdc` | F7 |  |
| 93 | `0x5d` / `0xdd` | F8 |  |
| 94 | `0x5e` / `0xde` | F9 |  |
| 95 | `0x5f` / `0xdf` | F10 |  |
| 96 | `0x60` / `0xe0` | F11 |  |
| 97 | `0x61` / `0xe1` | F12 |  |
| 98 | `0x62` / `0xe2` | Print Screen | no repeat |
| 99 | `0x63` / `0xe3` | Scroll Lock | no repeat, no click |
| 100 | `0x64` / `0xe4` | Pause | no repeat |
| 101 | `0x65` / `0xe5` | Insert | no repeat |
| 102 | `0x66` / `0xe6` | Home | no repeat |
| 103 | `0x67` / `0xe7` | Page Up | no repeat |
| 104 | `0x68` / `0xe8` | End | no repeat |
| 105 | `0x69` / `0xe9` | Page Down | no repeat |
| 106 | `0x6a` / `0xea` | Num Lock | no repeat, no click |
| 107 | `0x6b` / `0xeb` | Keypad / |  |
| 108 | `0x6c` / `0xec` | Keypad * |  |
| 109 | `0x6d` / `0xed` | Keypad + |  |
| 110 | `0x6e` / `0xee` | International (`<` `>`) |  |

With Num Lock on the keypad keys send their digits; with it off the PROM sends cursor sequences for 8, 2, 6 and 4 and nothing for the other
keypad digits. Keys 70, 71, 76 (comma), 77 and 78 are keyboard(7)'s "PF1" to "PF4" and comma pad keys, marked reserved: the PROM and kernel
tables carry records for them but the keyboard is not documented to have them.

### What the maps do with the keys (established) [binary: `kb_translate`, PROM translate]

The tables are `{key code, type, normal, shift, control, alt}` records indexed by key number, where the stored code is the number plus 1 for
numbers 0 to 82 and plus 60 for 83 to 110 (so the left Alt record carries 143). A record's type decides what the key does: 0 shift,
1 control, 2 and 9 alt (the binary treats them alike; the source names 9 the compose type, used only by the left Alt key **[source]**), 4 Caps Lock, 5 Num Lock, 6 letter (Caps Lock selects the shift column), 7 keypad
(Num Lock selects the shift column), 8 plain, 10 a non-US key that Caps Lock sends through the control column. A release does nothing except
clear a modifier; Caps Lock and Num Lock toggle on release and drive the lamps. Alt wins over control, control over shift. Key 0 (Break),
control with a type 10 key, and any press whose selected column is empty (most of the kernel map's function, cursor and editing keys) return a
break indication (a count of -1 with a zero byte) instead of a character.

The PROM sends the function keys, cursor keys and editing keys as ANSI-like strings, which is what a PROM console user sees: F1 to F12 are
`ESC [ 001 q` to `ESC [ 012 q`, Shift adds 12, Control adds 24 and Alt adds 36; Home is `ESC [ H`, Insert `ESC [ @`, Page Up `ESC [ 150 q`,
End `ESC [ 146 q`, Page Down `ESC [ 154 q`, Print Screen `ESC [ 209 q`, Pause `ESC [ 217 q`; the cursor keys `ESC [ A` up, `B` down, `C`
right, `D` left (the keypad 8, 2, 6, 4 do the same with Num Lock off); Shift-Tab is `ESC [ Z`. **[binary]** PROM map strings, both builds.

**IRIX console map differences (established, [binary]).** The kernel's US map in `table.o` differs from the PROM's in the single-character columns in three places: its
apostrophe key (key 49) has the double quote unshifted and the apostrophe shifted (swapped), Shift-Esc yields Esc, and Control-minus yields
nothing where the PROM yields `0x1f`. The keypad records' alt column holds the key's digit value as a binary byte in both maps, except
that the PROM leaves it out for keypad 9. The kernel map has no entries at all where the PROM has strings (F1 to F12, the cursor, editing and
Print Screen and Pause keys, Shift-Tab, the keypad cursor sequences). Only the kernel's own console translation uses `table.o`.

## Host to keyboard: control bytes

One byte per command, at the same 600 baud 8O1. Bit 0 chooses which of two groups the byte belongs to.

**[public: keyboard(7) table; NetBSD and OpenBSD constants]**, **established** against `kbd_keybd_control`, `kbd_ring_bell`, `keyboard_init`
and the PROM lamp routines in [binary]:

| Bit | Bit 0 = 0 | Bit 0 = 1 |
|---|---|---|
| 1 | short beep (0.2 s) | complement of lamps ds1 and ds2 (effect not shown by any source) |
| 2 | long beep (1 s) | lamp ds3, Scroll Lock |
| 3 | key click disable | lamp ds4, L1 |
| 4 | return configuration byte (`0x10`) | lamp ds5, L2 |
| 5 | lamp ds1, Num Lock | lamp ds6, L3 |
| 6 | lamp ds2, Caps Lock | lamp ds7, L4 |
| 7 | enable hardware auto-repeat | not used |

- Group 0 bits 3, 5, 6 and 7 are levels (the host keeps the byte and resends it with changes); bits 1, 2 and 4 are one-shot commands. NetBSD
  clears the beep and request bits after sending and always resends a group-0 and a group-1 byte as a pair (`0x10 0x01` at attach).
  IRIX also sends the pair: the STREAMS module's first two bytes, on its initialise ioctl, are `0x00 0x01` (everything off, auto-repeat
  off, `kbd_init_device`) and its keyboard-control changes send both bytes; the LED ioctl and the bell send one. Whether the keyboard needs the pair, or accepts a lone byte (the PROM and
  IRIX console send lone bytes, below), is **unknown** beyond "lone bytes work for bell, lamps and `0x10`".
- Lamps L1 to L4 exist only on older keyboards; keyboard(7) says some newer keyboards have no user-controllable lights. Num Lock, Caps
  Lock and Scroll Lock lamps are on all.
- A short beep with Num Lock lit is `0x22`.
- The PROM's lamp routines send the caps lamp as `0x40` and the num lamp as `0x20` OR-ed into its running byte, with bit 7 set
  once the keyboard is up, so its console sends bytes such as `0xe0` (`0x80` repeat enable | `0x60` both lamps). **[binary]**
- The IRIX LED ioctl `kbd_set_LEDs` writes its four-bit lamp mask into bits 6:3 of the group-0 byte, where keyboard(7) puts click
  disable, the configuration request and the two lamps, not L1 to L4. Whether that is a driver bug or the mask is arranged to match is
  **unknown**; nothing on the boot path calls it.

### Reset handshake and power-up

- **Request (established, [public + binary]).** The host sends `0x10`. The keyboard answers with two bytes: `0x6e` (key number 110) and the
  value of an eight-bit DIP switch in the keyboard. Both PROM builds and IRIX accept a DIP value below 16 as the layout id. A value of 16 or more is ignored:
  the PROM counts the keyboard as found and leaves its layout alone, the IRIX console retries.
- **Old keyboards (established as software behaviour, inferred as hardware).** A keyboard that answers `0xaa` instead is taken as an older
  model: the PROM records a keyboard type of its own (204 in the binary; the source calls it `US_KBD` **[source]**),
  loads no layout patch and drives four lamps. Which keyboards do this is **unknown**; `0xaa` is also the release
  byte of key 42 (semicolon), so an old keyboard cannot be told from a stray byte by value alone.
- **PROM (established, [binary]).** Sends `0x10` first; no receive drain was seen before it (4.0.5D `0xbfc18bc8`). Reads wait up to
  99 polls of 1 ms; a byte other than `0x6e` or `0xaa` costs a further 10 ms; up to five reads per request and three requests. On a
  DIP id it sets the layout and, when a build flag is set (nonzero in both PROM images; the source calls it `_prom` **[source]**), runs a lamp chase and a short beep once: the bytes `0x11 0x21 0x41
  0x01` at 5 ms intervals (L2, L3, L4, off; the first lamp is skipped: the binary waits 9 where the old-keyboard path sends `0x09`, and
  the source passes the same constant to its delay call **[source]**, **inferred** to be a slip), then `0x82` (auto-repeat on, short beep) on the first call and `0x80` on later ones. After `0xaa` the PROM chases all four
  (`0x09 0x11 0x21 0x41 0x01`) and ends with `0x02` or `0x00`; it never enables hardware auto-repeat for those keyboards.
- **IRIX console (established, [binary: `keyboard_init`]).** Up to five tries: drain the receiver, send `0x10`, wait up to 100 ms for a
  byte, and for `0x6e` up to 100 ms more for the id. Id below 16: set the layout, send `0x80`. `0xaa`: US, send `0x00`. Anything else: wait
  10 ms and retry. After five silent tries IRIX uses the US map, sends `0x80` and prints "gfx: no keyboard".
- **Power-up (unknown).** keyboard(7) says only that the keyboard "initializes upon power-up". No source describes unsolicited bytes at
  power-up, and IRIX's drain before its request suggests a host should not rely on there being none. A model that sends nothing until
  asked satisfies every shipped reader. The keyboard's RTS-driven power or enable line is on the [serial page](serial.md#keyboard-port-1).

### Layout ids (the byte after `0x6e`)

Both PROM builds and IRIX use the same id order. **Established** [binary: PROM id table and its name strings, `kbd_types`]:

| Id | Layout | Id | Layout |
|---|---|---|---|
| 0 | US (`USA`) | 8 | United Kingdom (`GBR`) |
| 1 | German (`DEU`) | 9 | Belgian (`BEL`) |
| 2 | French (`FRA`) | 10 | Norwegian (`NOR`) |
| 3 | Italian (`ITA`) | 11 to 13 | no table |
| 4 | Danish (`DNK`) | 14 | Portuguese (`PRT`) |
| 5 | Spanish (`ESP`) | 15 | Swiss French (`CHE-F`) |
| 6 | Swiss, see below (`CHE-D`) | | |
| 7 | Swedish (`SWE`) | | |

- **US is id 0.** Every non-US table is a patch: the loader starts from the US map and overwrites only the keys the national table lists
  (7 to 26 records, `kbd_numKeys_*`; the PROM and the kernel differ by one record for several layouts). Id 0 loads no patch. **Established** (`kbd_updateKeyMap`; PROM `0xbfc191a8`).
- **Id 6 is Swiss German only if** the PROM's `keybd` variable starts with `d` or `D`; otherwise it becomes id 15 (Swiss French). the IRIX
  console does the same with `arg_keybd` (the PROM's `keybd` setting as handed to the kernel, **inferred**). **Established** for the code.
- The PROM's `keybd` variable overrides the id: a case-insensitive match against the names above (`USA`, `DEU`, ...) selects that layout
  whatever the keyboard said. **Established** (`0xbfc191a8`). The id-6 test above runs on the result, so `keybd=CHE-D` matches entry 6 and
  then fails the `d` test on its first letter `C`, giving Swiss French (**inferred** from the code, not exercised).
- Ids 11 to 13 have no map. The PROM returns with the US map in place (`0xbfc19380`); IRIX's loader reads the missing table's count without testing it,
  so an IRIX console on such a keyboard would fault. **Inferred** from the code, not exercised.
- The two PROMs' Belgian entry points at the French table (both 26 keys); IRIX has its own 26-key Belgian table. Differences between
  the two are not followed.
- OpenBSD's driver maps the DIP value differently from 6 upward (6 Norwegian, 7 Swedish, 8 Swiss French, 9 UK, 10 Belgian, 11 Swiss
  German, 12 Dutch, 14 Portuguese). It agrees with the PROM and IRIX tables above on ids 0 to 5, 7 and 14 and disagrees on 6, 8, 9, 10, 11, 12 and 15. Software that
  shipped with the keyboard (the PROM) is the stronger evidence for what the DIP values mean; settling the disagreement needs a keyboard
  with a known DIP setting, so which is right is **unknown**.

## Typematic repeat

- **Hardware auto-repeat (established)** [public: keyboard(7), NetBSD comment]. When bit 7 of a group-0 byte is set, the keyboard repeats
  held keys itself, outside the no-repeat marks, starting after **0.65 s** and then **28 times a second**. How a repeat looks on the wire
  (a further press byte, presumably) is **unknown**.
- **PROM relies on the keyboard (established)** [binary: PROM init byte; public: keyboard(7)]: it sends bit 7 set in its init byte (`0x80`, `0x82`) and nothing in
  its translation routine repeats a key. The old-keyboard path never sets bit 7.
- **IRIX console relies on it too (established, `keyboard_init`)**: it sends `0x80`.
- **IRIX STREAMS keyboard module repeats on the host (established, [binary: `kbd_open`, `kbd_intr`, `autorepeat`])** and turns hardware
  repeat off (first state byte `0x00`). A press starts a timer of **66** ticks, then each expiry resends the press event and re-arms for
  **4** ticks; a release or another key cancels it. Every key repeats unless the X server clears its bit in a 128-bit set (all set at open).
  The tick is the STREAMS timeout tick, one clock tick; the kernel's clock constant is 100 ticks a second (10 ms; IRIX source,
  **established**), so the numbers are 0.66 s and 25 a second, close to the keyboard's own. That `timeout` counts in those ticks is **inferred** (the
  call was not decoded). A delay of 0 disables host repeat; the controls clamp delay to at least 3 ticks and period to at least 2.

## Mouse

Line format and wiring are on [the serial page](serial.md#mouse-port-0). Public confirmation of that page's line format: **[public:
mouse(7)]** says 4800 baud, one start bit, eight data bits, no parity, RS-423 levels; NetBSD programs the same. That closes the serial
page's open item about the wire format.

- **Packet (established)** [public: mouse(7), NetBSD zs_ms.c] [binary: `ms_intr`, PROM `0xbfc194a8`]. Five bytes whenever position or
  buttons change: a sync byte `10000LMR` (bits 2, 1, 0 are left, middle, right; **0 means pressed**), then X1, Y1, X2, Y2 as signed
  8-bit counts. Positive is right and up. The packet carries two position samples taken one after the other; the host adds them. Bytes
  after the fifth are ignored until the next sync byte.
- **Deltas (established).** IRIX computes X = X1 + X2 and Y = -(Y1 + Y2), sign-extending each byte, and raises a pointer event if either is
  non-zero (`ms_intr`; a sync that carries no motion produces a button event only). NetBSD adds each pair and does not negate Y. The PROM adds them, negates Y, then **doubles both** before handing them to its pointer code (4.0.5D
  `0xbfc194a8`, 4.0.5G `0xbfc1c248`, same code). So the host unit is one mouse count in IRIX's event layer before its pointer transform
  and two in the PROM; the pointer transform's defaults in `idev.o` (acceleration and scale tables) were not decoded: **unknown**.
  The mouse's own resolution and its packet rate are not stated by any source: **unknown**. At 4800 baud a packet takes 10.4 ms, so
  at most about 96 packets a second reach the host (computed from the line format).
- **Buttons (established).** IRIX maps the three low bits of the sync byte through a table to a down-mask (1 left, 2 middle, 4 right):
  index 0 to 7 gives 7 3 5 1 6 2 4 0, which is the bitwise complement with bit 0 and bit 2 swapped, so hardware bit 2 (left) becomes
  bit 0, bit 1 (middle) stays bit 1, hardware bit 0 (right) becomes bit 2. NetBSD does the same split (left `0x04`, middle `0x02`, right
  `0x01`, 0 down, passed to wsmouse with left as bit 0). The PROM hands the low three bits to its pointer code unmapped. IRIX reports
  button changes only (it compares with the last mask).
- **Resync (established, [binary]).** IRIX and the PROM restart the packet whenever a received byte has its top five bits equal to `10000`,
  including in the middle of a packet; NetBSD only looks for sync in the first position. A sample byte from `0x80` to `0x87`
  (-128 to -121) would therefore be taken as a sync byte by IRIX and the PROM, so a model keeps each sample within -120 to 127.
- **Nothing is sent to the mouse (established)** (`ms_wioctl`, `zs_ms.c`).

## Other keyboards

- **[public]** keyboard(7) says one 101-key up-down keyboard serves the 4D series (Personal IRIS), Indigo, Crimson and Onyx, with the
  mouse plugged into the keyboard; the Indy, Indigo2, O2, Octane and Onyx2 use a PS/2 keyboard with a different scan code set
  (pckeyboard(7)). The mouse is likewise the serial mouse on the same systems and a PS/2 mouse on the others (mouse(7)). So the protocol
  on this page is the 4D-series protocol, not the Indy's.
- **[public]** NetBSD's driver comment targets IP12 and IP20 together. **[source]** The PROM driver the PROM keyboard driver is built for IP20 and Everest
  and sends the same request. So the R3000 Indigo's keyboard is the same device (**inferred**, from the NetBSD comment alone for QEMU
  purposes; the R3000 PROM was not read here).
- **[public]** The keyboard connector differs between systems (DB-15, DB-9 on the 4D/20 and 4D/25, DIN-6 on newer boards); the signals
  are a keyboard transmit, a keyboard receive, a mouse transmit and power. keyboard(7) has the pin tables; the Indigo's own connector
  is **unknown** from these sources.

## What a QEMU test can discriminate

- Send `0x10` to the keyboard and read `0x6e` then the id byte (`0x00` for the US model); send `0x10` again and read it again.
- A press byte `0x09` then release `0x89` for Q; a held key with bit 7 of the control byte set repeats the press byte after about 0.65 s
  and then every 36 ms; with it clear, a key held for two seconds produces exactly one press byte.
- A group-0 byte with bit 5 set lights Num Lock, with bit 6 Caps Lock; a group-1 byte with bit 2 lights Scroll Lock; bits 1 and 2 of a
  group-0 byte sound a 0.2 s or 1 s beep once without changing the lamps.
- Mouse: a packet `0x87 dx 0 0 0` (nothing pressed, X motion only) arrives on channel B at 4800 baud and moves the pointer by `dx`;
  with the left, middle or right button down the sync byte is `0x83`, `0x85` or `0x86`, and IRIX reports one button change per change
  of those bits. A sample byte in `0x80` to `0x87` restarts the packet.

## Open items

Filed in [questions/ip20-serial.md](../../questions/ip20-serial.md): what a real keyboard sends at power-up and for the older `0xaa`
reply; the effect of group-1 bit 1; whether a lone control byte is accepted by every keyboard; the DIP values for the non-US layouts
(IRIX and PROM against OpenBSD); the mouse's resolution and packet rate and the IRIX pointer transform defaults; the physical connector
pinout on the Indigo.

## Review (2026-11-23)

Independent check of the page as first written. Re-read: the shipped keyboard(7), mouse(7) and pckeyboard(7) text, the NetBSD and OpenBSD
files, the IP20 objects `keyboard.o`, `kern_kb.o`, `gfx_kb.o`, `table.o`, `mouse.o` (disassembled, offsets object-relative) and both PROM images
(4.0.5D and 4.0.5G; the keyboard configuration, keymap selection, translation and mouse routines are the same code in both apart from data addresses).

- **Provenance fixed.** The manual pages had been read from the source tree and tagged [public], and the PROM keyboard driver was tagged [public] in several
  places. The shipped reference pages carry every fact taken from them (key legends and marks, control bytes, 0.65 s and 28 a second, the
  two-byte configuration reply, mouse packet), so they are cited as published. the PROM keyboard driver is now [source], and only the names `US_KBD`, the
  compose type and `_prom`, the claim that the driver is built for Everest, and the delay constant behind the lamp-chase slip rest on it alone.
- **Confirmed against the binaries.** All 111 key records (kernel table, +1 and +60 storage, types, strings; the two PROM maps are identical
  to each other); key bytes and the reserved, no-repeat and no-click marks for keys 0 to 109 against the shipped legend list; the XKB offset of
  8 (keys 6, 9, 54, 56, 82, 83, 110); both control-byte groups in `kbd_keybd_control`; the handshake in `keyboard_init` and the PROM routine
  (`0x10`, `0x6e` then DIP below 16, `0xaa`, 99 polls of 1 ms, five reads, three requests, 10 ms penalty, the `0x82` and `0x80` finishing
  bytes); the id table in both PROMs and `kbd_types`; the 66 and 4 tick host repeat with the clamps; mouse sync mask, signed samples, X = X1 + X2,
  Y = -(Y1 + Y2) in `ms_intr`, the PROM's negate then double, the button table `07 03 05 01 06 02 04 00` and the mid-packet resync.
- **Hardware repeat figures.** 0.65 s and 28 a second are in the shipped keyboard(7) and in a NetBSD comment; neither says how a repeat looks
  on the wire.
- **Corrected.** The kernel map returns the break indication for any press whose selected column is empty, not only Break and type 10. The map
  comparison covers only single-character columns; the kernel has no strings where the PROM has them. The serial page called `0xaa` a self-test
  result; no source says so. Key 110's cap was an HTML entity.
- **Beyond the brief, confirmed.** The kernel map swaps the quote on key 49 (`0x22` unshifted, `0x27` shifted), maps Shift-Esc to Esc and Control-minus
  to nothing. The PROM's DIP-path lamp chase calls its delay routine with 9 where the old-keyboard path sends the byte `0x09`, so L1 is skipped.
  `kbd_set_LEDs` shifts its four-bit mask into bits 6:3 of the group-0 byte, and sends that one byte.
- **New, inferred.** `keybd=CHE-D` in the PROM selects Swiss French, because the id-6 test looks at the first letter of the variable (see the
  layout id notes).
- **Not checked.** The tick rate of the STREAMS timer; the PROM compare routine at `0xbfc3cbb8` was seen to fold case per character but its
  case-folding helper was not read; NetBSD and OpenBSD revision numbers were taken from the files' own headers.
