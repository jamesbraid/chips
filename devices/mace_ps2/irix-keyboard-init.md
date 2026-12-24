# IRIX PS/2 keyboard init command order

The keyboard model needs the bytes IRIX sends to the keyboard during attach, reset and error recovery, and their order. This page gives them for the MACE PS/2 port (IP32 `mhpckm.o`) and the IOC3 port (IP30 `ioc3_pckm.o`).

Grades: **established** (read from the shipped code, with address), **inferred** (a reasoned reading), **unknown** (not settled; the route that would settle it is in the last section).

Every address is the `jal` that makes the call, unless it says otherwise. The byte is the second argument to the send routine, taken from the branch delay slot or the instruction before the call. The port column is the first argument.

## Sources

| Object | Path in this clone | sha256 | Send routine |
|---|---|---|---|
| IP30 IOC3 keyboard and mouse driver | `root/IP30/usr/cpu/sysgen/IP30boot/ioc3_pckm.o` | `17511cb33d8fe72cf0f843fb3e1b3b9f8b10c7c3a0a90d171aa453144b56faf6` | `pckm_pollcmd` at `0x1810` |
| IP32 MACE PS/2 keyboard and mouse driver | `root/IP32/usr/cpu/sysgen/IP32boot/mhpckm.o` | `fd0938e2ac2241d2cd8ebbd2a762bee234b4079c968dac1cbe3aa00e2d9feb06` | `_pckm_pollcmd` at `0x11e4`, wrapped by `pckm_pollcmd` at `0x14d4` |

`kbd.o` and `keyboard.a` on both platforms are the STREAMS keyboard layer. They do not send bytes to the device, so they are not used here. The IP30 keyboard setup is in `default_kbd_setting` (`0x1110`); the IP32 one is written out in `pckm_attach` and `pckm_reinit`.

`pckm_pollcmd` on IP32 takes a port index. On IP30 it takes the port structure and writes the byte to an IOC3 data register, then polls status. In both, one call sends one byte. Because the mouse uses the same routine, each table below names the port.

## Byte meanings

The meanings are the standard PS/2 keyboard command set. This pass did not check them against a held document, so they are **inferred**.

| Byte | Meaning |
|---|---|
| `F0` then one data byte | select scan code set (`03` is set 3); `F0 00` is a query |
| `F5` | disable scanning |
| `F4` | enable scanning |
| `F8` | set all keys to make and break |
| `ED` then one data byte | set LEDs |
| `F2` | read identification |
| `FA` | acknowledge (the driver compares the reply with `0xfa`) |
| `FE` | resend |
| `FC`, `14`, `76` | probably set-key commands with a key code as data (`FC` then code); the key meaning is **unknown** |

## Answers

**Does the driver send `F0 03` again after its later `F5`?**

No, not within one init chain. `F0 03` is sent once, straight after the `F5` that begins the chain, and no later `F5` in that chain is followed by a second `F0 03`.

- IP32 attach sends a probe `F5` at `0xa4` (in a loop over the two port indexes), then the keyboard `F5` at `0x1bc`. `F0 03` follows only the keyboard `F5`, at `0x43c` and `0x448`.
- IP32 reset (`pckm_reinit`) sends one `F5` at `0xc5c`, then `F0 03` at `0xc80` and `0xc8c`.
- IP30 attach sends one `F5` at `0x234`, then `F0 03` through `default_kbd_setting` at `0x1144` and `0x1150`.
- IP30 reset sends one `F5` at `0x10b8`, then `F0 03` through `default_kbd_setting` at the same addresses.

Outside those chains the two platforms differ. IP30 sends `F0 03` through `default_kbd_setting` from four more routines (`pckm_close`, `pckm_restart`, `pckm_rx`, `ioc3_lcl_pckm_setleds_lock`), and none of them sends an `F5` first. IP32 sends `F0 03` only in attach and reset. IP32 open and close never send it.

**Is the sequence the same on IP30 and IP32?**

The keyboard core is the same bytes in the same order: `ED`, LED byte, `F0 03`, `FA`, `FC 14`, `FC 76`, `F4`. The surroundings differ:

- IP32 close sends the same tail without `F0 03`, and IP30 close sends it with `F0 03`.
- IP30 sends `F4` twice on attach: once inside `default_kbd_setting` (its bit 0 is clear there), then again unconditionally at `0x260`. IP32 attach sends `F4` once.
- IP32 reset sends `F8` only when the `F4` reply is non-zero. IP30 reset sends `F8` only when a port flag bit is set. Both are **established** as branches; the meaning of the reply value is **unknown**.
- IP32 attach sets the LED byte to `00` with no state read. IP30 attach also passes `0` (the argument is zero at the call). In IP30 reset the LED byte is the port's stored field, a runtime value.
- Only IP30 sends `F0 00` (scan code set query, in `pckm_rx`), `E9`, and `FE` (resend, in `valid_data`). IP32 has none of these in its keyboard paths.

## IP32 (MACE, `mhpckm.o`)

### Attach (`pckm_attach`, starts at `0x10`)

| Step | Address | Byte | Port | Condition | Grade |
|---|---|---|---|---|---|
| 1 | `0xa4` | `F5` | port index `s0`, loop over 0 and 1 | runs for each port; reply `FA` goes on to `F2` | established (call), inferred (probe role) |
| 2 | `0x33c` | `F2` | port index `s0` | reply `FA` | established |
| 3 | `0x1bc` | `F5` | `mh_keyboard_port` | after flush at `0x1b0`; reply `FA` goes to step 4 | established |
| 4 | `0x424` | `ED` | `mh_keyboard_port` | after the `FA` branch at `0x1c8` | established |
| 5 | `0x430` | `00` | `mh_keyboard_port` | LED byte is a literal zero (`move a1,zero`) | established |
| 6 | `0x43c` | `F0` | `mh_keyboard_port` | | established |
| 7 | `0x448` | `03` | `mh_keyboard_port` | | established |
| 8 | `0x454` | `FA` | `mh_keyboard_port` | | established |
| 9 | `0x460` | `FC` | `mh_keyboard_port` | | established |
| 10 | `0x46c` | `14` | `mh_keyboard_port` | | established |
| 11 | `0x478` | `FC` | `mh_keyboard_port` | | established |
| 12 | `0x484` | `76` | `mh_keyboard_port` | | established |
| 13 | `0x498` | `F4` | `mh_keyboard_port` | after flush at `0x48c` | established |

The mouse side of attach sends `F6` at `0x258` to `mh_mouse_port`, and `default_ms_setting` runs from `0x4bc`. Neither is keyboard.

### Reset (`pckm_reinit`, starts at `0xc44`)

Entered for the keyboard only when the port argument equals `mh_keyboard_port` (branch at `0xc54`); otherwise it runs `default_ms_setting`.

| Step | Address | Byte | Port | Condition | Grade |
|---|---|---|---|---|---|
| 1 | `0xc5c` | `F5` | port argument (equal to `mh_keyboard_port`) | | established |
| 2 | `0xc68` | `ED` | port argument | | established |
| 3 | `0xc74` | LED state | port argument | the last value `pckm_setleds` stored (`.sbss+0x7800`); runtime value | established (source), unknown (value) |
| 4 | `0xc80` | `F0` | port argument | | established |
| 5 | `0xc8c` | `03` | port argument | | established |
| 6 | `0xc98` | `FA` | port argument | | established |
| 7 | `0xca4` | `FC` | port argument | | established |
| 8 | `0xcb0` | `14` | port argument | | established |
| 9 | `0xcbc` | `FC` | port argument | | established |
| 10 | `0xcc8` | `76` | port argument | | established |
| 11 | `0xcd4` | `F4` | port argument | | established |
| 12 | `0xd0c` | `F8` | `mh_keyboard_port` | only when the reply to step 11 is non-zero (branch at `0xd04`) | established (branch), unknown (reply meaning) |

### Open and close

- `pckm_open` (starts at `0x500`): `ED` at `0x5e4` to `mh_keyboard_port` (its load is at `0x5dc`), with the LED state cleared (`sw zero`). Then the LED state at `0x5f0` and `F8` at `0x5fc` to `mh_keyboard_port`. The trigger for this path is **unknown**.
- `pckm_close` (starts at `0x60c`): `FF` at `0x690` to `mh_mouse_port`, then `ED` at `0x6c4`, LED state at `0x6d0`, `FA` at `0x6dc`, `FC` at `0x6e8`, `14` at `0x6f4`, `FC` at `0x700`, `76` at `0x70c`, `F4` at `0x71c`, all to `mh_keyboard_port`. There is no `F5` and no `F0` in this path. **Established** from the code; the trigger is **unknown**.

### LED update (`pckm_setleds`, at `0x136c`)

`ED` at `0x1388` to `mh_keyboard_port`, with the new LED state as the data byte (state set just before). **Established.**

### Reset and recovery triggers

- `pckm_wput` (`0x734`) calls `pckm_reinit` at `0x7e8` when bit 0 of a message byte is set (branch at `0x7e0`), and at `0x804` when bit 1 is set (branch at `0x7fc`), both to `mh_keyboard_port`. **Established** for the branch, **unknown** for what sends the message.
- `pckm_intr` (`0xef4`) calls `pckm_reinit` at `0x1094` and `0x109c`. The branch at `0xfe0` compares a global with `s2`, and the global is not resolved in this pass. **Unknown** trigger.

## IP30 (IOC3, `ioc3_pckm.o`)

### Attach (`pckm_attach`, starts at `0x5c`)

| Step | Address | Byte | Port | Condition | Grade |
|---|---|---|---|---|---|
| 1 | `0x234` | `F5` | port structure `s1` | after flush at `0x228` | established |
| 2 | `0x240` | (reply check against `0xfa`) | | if not ACK, skip to `0x29c` | inferred (check meaning) |
| 3 | `0x254` | `default_kbd_setting(s1, a1=1, a2=0)` | `s1` | | established |
| 3a | `0x112c` | `ED` | `s1` | inside `default_kbd_setting` | established |
| 3b | `0x1138` | `00` | `s1` | LED byte is `s8`, which is `a2 = 0` | established |
| 3c | `0x1144` | `F0` | `s1` | | established |
| 3d | `0x1150` | `03` | `s1` | | established |
| 3e | `0x115c` | `FA` | `s1` | | established |
| 3f | `0x1168` | `FC` | `s1` | | established |
| 3g | `0x1174` | `14` | `s1` | | established |
| 3h | `0x1180` | `FC` | `s1` | | established |
| 3i | `0x1190` | `76` | `s1` | | established |
| 3j | `0x11b8` | `F4` | `s1` | because `s8 & 1 == 0` (branch at `0x119c`) | established |
| 4 | `0x260` | `F4` | `s1` | unconditional after step 3, so `F4` is sent twice | established |

### Reset (`pckm_reinit_core`, starts at `0x1098`)

Keyboard path only when the state field matches the port's mode (branch at `0x10b0`); otherwise `default_ms_setting` (mouse).

| Step | Address | Byte | Port | Condition | Grade |
|---|---|---|---|---|---|
| 1 | `0x10b8` | `F5` | port argument `s0` | | established |
| 2 | `0x10cc` | `default_kbd_setting(s0, a1=0, a2=field)` | `s0` | `field` is the port's stored byte at `+52` | established (call), unknown (value) |
| 2a | `0x112c` | `ED` | `s0` | | established |
| 2b | `0x1138` | field value | `s0` | runtime value | established (source), unknown (value) |
| 2c | `0x1144` | `F0` | `s0` | | established |
| 2d | `0x1150` | `03` | `s0` | | established |
| 2e | `0x115c` | `FA` | `s0` | | established |
| 2f | `0x1168` | `FC` | `s0` | | established |
| 2g | `0x1174` | `14` | `s0` | | established |
| 2h | `0x1180` | `FC` | `s0` | | established |
| 2i | `0x1190` | `76` | `s0` | | established |
| 2j | `0x11b8` | `F4` | `s0` | only when `field & 1 == 0` | established |
| 3 | `0x10e8` | `F8` | `s0` | only when `(port+4) & 2` is set (branch at `0x10dc`) | established |

### Open, close and LED update

- `pckm_open` (starts at `0x590`): `ED` at `0x7d8`, the LED state (`[port+72]+52`) at `0x7e8`, then `F8` at `0x804`. The block follows an unconditional branch at `0x7d0`, so it is entered only by a branch from elsewhere; trigger **unknown**. Open also calls `pckm_reinit_lock`, which reaches `pckm_reinit_core`.
- `pckm_close` (starts at `0x8c0`): calls `default_kbd_setting(port, 0, field)` at `0x96c`, which sends the full keyboard tail with `F0 03` and no `F5`. The `FF` at `0x97c` is behind an unconditional branch at `0x974`, so it is not in this path. **Established** for the order; trigger **unknown**.
- `ioc3_lcl_pckm_setleds_lock` (starts at `0x1a30`): `ED` at `0x1b0c` to port `s1`, then the LED state at `0x1ab4` after an ACK check, then `F4` at `0x1b38` (conditional), then `default_kbd_setting` at `0x1b5c` (conditional). The order is **established**; the conditions are **unknown**.
- `pckm_wput` (starts at `0x9a4`): `FA`, `FC`, `14`, `FC`, `76`, `F4` at `0xc88` through `0xcc4` to port `s1`, without `ED` or `F0 03`. The trigger is **unknown**.

### Error recovery

- `valid_data` (starts at `0x1ce8`): `FE` (resend) at `0x1dc4` to port `s2`. Trigger **unknown**.
- `pckm_restart` (starts at `0x2320`): `check_port` (`F2`) at `0x2344`, `default_ms_setting` at `0x23b0` (mouse, conditional), `default_kbd_setting(a1=0)` at `0x2478` (full keyboard tail with `F0 03`, no `F5`), then `F8` at `0x24a8` when the branch at `0x249c` is not taken. **Established** for the order; trigger **unknown**.
- `pckm_rx` (starts at `0x137c`): `F0` at `0x1568` (port `s0`), ACK check, `F0 00` at `0x1588`, poll, `E9` at `0x15e8` (port **unknown**), poll, `default_kbd_setting(a1=0)` at `0x164c`, `F8` at `0x1668` (port `s0`), then `default_ms_setting` at `0x167c`. **Established** for the order; trigger and port for `E9` **unknown**.

## Unknown

- IP32 `pckm_intr` reset branches (`0xfe0`, `0xff8`): the compared globals and the value of `s2` are not resolved. Route: trace the globals' GP relocations and the stores that set them.
- IP32 `pckm_wput` message byte: what sends the message. Route: the STREAMS caller of this device's write side.
- IP30 `pckm_rx` `E9` port, and the meaning of the reply checks (`data_check`, `check_port`). Route: read `data_check` and the call sites of `pckm_rx`.
- Meaning of the set-key argument sequence `FC 14`, `FC 76`. Route: the PS/2 keyboard command set (a held specification, if one is added to `references/`).
- Reply value meanings for the `F4` and `F8` branches (IP32 reset and IP30 reset). Route: the reply byte checks in `pckm_pollcmd` (IP32 `_pckm_pollcmd` return).
