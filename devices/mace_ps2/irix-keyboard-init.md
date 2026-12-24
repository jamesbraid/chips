# IRIX PS/2 keyboard init command order

The keyboard model needs the bytes IRIX sends to the keyboard during attach, reset and error recovery, and their order. This page gives them for the MACE PS/2 port (IP32 `mhpckm.o`) and the IOC3 port (IP30 `ioc3_pckm.o`).

Grades: **established** (read from the shipped code, with address), **inferred** (a reasoned reading), **unknown** (not settled; the route that would settle it is in the last section).

Every address is the `jal` that makes the call, unless it says otherwise. A real IRIX 6.5.30 boot on an emulated O2 contradicted an earlier reading of the IP32 branches; the IP32 sections below replace it. The byte is the second argument to the send routine, taken from the branch delay slot or the instruction before the call. The port column is the first argument.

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

- IP32 attach sends a probe `F5` at `0xa4` (in a loop over the two port indexes), then the keyboard `F5` at `0x1bc`. `F0 03` follows only the keyboard `F5`, at `0x43c` and `0x448`, and only when that `F5` decodes as `FA` (see [How a polled reply is decoded](#how-a-polled-reply-is-decoded)).
- IP32 reset (`pckm_reinit`) sends one `F5` at `0xc5c`, then `F0 03` at `0xc80` and `0xc8c`.
- IP30 attach sends one `F5` at `0x234`, then `F0 03` through `default_kbd_setting` at `0x1144` and `0x1150`.
- IP30 reset sends one `F5` at `0x10b8`, then `F0 03` through `default_kbd_setting` at the same addresses.

Outside those chains the two platforms differ. IP30 sends `F0 03` through `default_kbd_setting` from four more routines (`pckm_close`, `pckm_restart`, `pckm_rx`, `ioc3_lcl_pckm_setleds_lock`), and none of them sends an `F5` first. IP32 sends `F0 03` only in attach and reset. IP32 open and close never send it.

**Is the sequence the same on IP30 and IP32?**

The keyboard core is the same bytes in the same order: `ED`, LED byte, `F0 03`, `FA`, `FC 14`, `FC 76`, `F4`. The surroundings differ:

- IP32 close sends the same tail without `F0 03`, and IP30 close sends it with `F0 03`.
- IP30 sends `F4` twice on attach: once inside `default_kbd_setting` (its bit 0 is clear there), then again unconditionally at `0x260`. IP32 attach sends `F4` once.
- IP32 reset sends `F8` only when the keyboard is open (port flag bit 1). IP30 reset sends `F8` only when a port flag bit is set. Both **established**.
- IP32 attach sets the LED byte to `00` with no state read. IP30 attach also passes `0` (the argument is zero at the call). In IP30 reset the LED byte is the port's stored field, a runtime value.
- Only IP30 sends `F0 00` (scan code set query, in `pckm_rx`), `E9`, and `FE` (resend, in `valid_data`). IP32 has none of these in its keyboard paths.

## IP32 (MACE, `mhpckm.o`)

### How a polled reply is decoded

`pckm_pollcmd` (`0x14d4`) only calls `_pckm_pollcmd` (`0x11e4`), which sends the byte, then polls Status (`+0x18`) up to 400 times, 250 us apart. It returns one byte, or -1; no status bits come back. **Established.**

The flag `mace_rev` is bit 4 of the 64-bit register at `0x1f310000`, read once by `pckm_attach` (`0x40` to `0x64`, and `0x394` to `0x39c`): set gives 1, clear gives 0. **Established.**

| Address | Test | Taken | Not taken |
|---|---|---|---|
| `0x124c` | `beqz mace_rev` | `mace_rev` 0: go to `0x1264` | `mace_rev` non-zero: test status bit 6 |
| `0x1258` | `beqz status&0x40` | bit 6 clear: go to `0x1268` | bit 6 set (parity error): `0x1260` |
| `0x1260` | `bnez resends` (starts at 2) | read and discard the receive buffer, resend (`0x12f0`) | go on to the receive-full test |
| `0x1268` | `beqz status&0x10` | not full: wait 250 us and poll again; when the 400 polls run out, resend, or return -1 if no resends remain | full: read the receive buffer (`+0x8`) |
| `0x1290` | `beqz mace_rev` | `mace_rev` 0: at `0x1304`, byte = (data >> 1), with bit 7 set from status bit 6 | byte = data bits 7:0 |
| `0x1298` | `byte == 0xfe` | resend if any resends remain, else go on | go on |
| `0x12a0` | `byte == 0xff` | treated as no reply (`0x12cc`) | return the byte (`0x12a8`) |

**Established.** With `mace_rev` 0 and a receive word of `0x18fa` (status `0x18`, bit 6 clear, data `0xfa`) the result is `0x7d`, not `FA`.

Only the polled path shifts. `pckm_intr` passes receive bits 7:0 to `pckm_rx` unchanged (`0x1084`), and so do the two identification reads in `pckm_attach` (`0x3cc`, `0x3e4`) and `check_port`. **Established.** So a part with the flag clear is expected to present a shifted byte only for the first reply after a send (**inferred**; the reason is under [the driver send and reply sequence](mace-ps2.md#send-and-reply-sequence-in-the-irix-and-netbsd-drivers)). To decode as `FA` there, the receive buffer must hold `0xf4` with status bit 6 set.

### Attach (`pckm_attach`, starts at `0x10`)

For port 0, then port 1 (loop from `0x94` to `0xd8`):

| Address | Instruction | Taken | Not taken |
|---|---|---|---|
| `0xb0` | `beq reply, 0xfa` after `F5` (`0xa4`) | `0x330`: flush, send `F2` (`0x33c`) | reply not `FA`: wait 200 us, next port. No `F2` |
| `0x348` | `beq reply, 0xfa` after `F2` | `0x3c0`: read the receive buffer twice, 2.5 ms apart | print, next port |
| `0x3f8` | `beq first, 0xab` | second byte `0x83`: this port is the keyboard | first and second both zero: this port is the mouse |

If neither port is identified, port 0 is the keyboard and port 1 the mouse; if one is, the other port gets the other role (`0xe0` to `0x4e4`). Then:

| Address | Instruction | Taken | Not taken |
|---|---|---|---|
| `0x1c8` | `beq reply, 0xfa` after the keyboard `F5` (`0x1bc`) | `0x418`: flush, send `ED 00 F0 03 FA FC 14 FC 76`, flush, `F4` (`0x424` to `0x498`) | `0x1d0`: skip the whole block and go on to the mouse |
| `0x4a4` | `bne reply, 0xfa` after `F4` | `0x1d0`: go on to the mouse | set keyboard flag bit 0 (present), go on to the mouse |
| `0x264` | `beq reply, 0xfa` after the mouse `F6` (`0x258`) | `default_ms_setting` (`0x4bc`), set mouse flag bit 0 | mouse type field set to -1 |

The replies to the bytes inside the keyboard block are not checked. **Established** for both tables.

### Mouse setting (`default_ms_setting`, `0x14f0`)

`E8 03 F4`, then, with `pcmouse_mode` 0, `F6 E6 F3 64 E8 03 F4`. Modes 1 and 2 send sample-rate sequences and `F2` instead. **Established**; mode 0 is what the boot trace shows.

### Reset (`pckm_reinit`, starts at `0xc44`)

The argument is a port index. When it is not `mh_keyboard_port` (branch at `0xc54`) the routine runs `default_ms_setting` and enables interrupts. For the keyboard it sends, without checking any reply:

`F5` (`0xc5c`), `ED`, the stored LED state (`0xc74`), `F0 03` (`0xc80`, `0xc8c`), `FA FC 14 FC 76`, `F4` (`0xcd4`).

Then `beqz flags&2` at `0xd04`: keyboard open, send `F8` (`0xd0c`); not open, skip it. Both paths end in `pckm_enable_interrupt`. **Established.**

### What calls the reset

| Caller | Event | Call |
|---|---|---|
| `pckm_rx`, keyboard port (flag bit 2 clear) | a received byte `0xaa` (self-test passed, sent after power-up or hot plug) or `0xfc` (self-test failed), branches `0xd50`, `0xd5c`, `0xde0` | `dtimeout(pckm_reinit, mh_keyboard_port, 1 tick)` at `0xee4` |
| `pckm_rx`, mouse port | a received byte `0xaa` only (`0xde8`; `0xfc` is taken as data) | `dtimeout(pckm_reinit, mh_mouse_port, 1 tick)` at `0xe04` |
| `pckm_wput` | a data message: first byte bit 0 resets the mouse (`0x7e8`), bit 1 the keyboard (`0x804`); later bytes are LED values | direct |
| `pckm_intr` | parity or framing error (status & `0xc0`) with the `nogfxkbd` kernel option set to 1 | both ports, `0x1094`, `0x109c` |

The self-test tests come before the open test, so they act whether or not the device is open. **Established.** The meanings given to `0xaa` and `0xfc` are the standard PS/2 ones (**inferred**). One tick is 10 ms if the clock runs at 100 Hz (**inferred**).

### Open and close

- `pckm_open` (`0x500`): mouse port (flag bit 2, branch at `0x5b4`) runs `default_ms_setting`. Keyboard port sends `ED 00 F8` (`0x5e4`, `0x5f0`, `0x5fc`).
- `pckm_close` (`0x60c`): mouse port (branch at `0x684`) sends `FF` only (`0x690`). Keyboard port sends `ED 00 FA FC 14 FC 76 F4` (`0x6c4` to `0x71c`).

Neither sends `F5` or `F0`, so the scan set chosen at attach or reset stays. **Established.**

### LED update (`pckm_setleds`, `0x136c`)

Nothing is sent when the value equals the stored one (`0x1378`). Otherwise `ED` (`0x1388`) then the value (`0x139c`); a reply to `ED` other than `FA` is logged and the value is still sent. **Established.**

### The boot trace replayed

The IRIX part of a 6.5.30 boot on an emulated O2 has 215 bytes written to the two ports. That model reads `mace_rev` as 0 and answers each command with an unshifted `FA` (receive word `0x18fa`).

- With `mace_rev` 0 the rules above give `F5` (keyboard), `F5` (mouse), `F5` (keyboard), `F6` (mouse) at attach, which is what the trace shows. The other 211 bytes are keyboard open and close, mouse setting and mouse close sequences from the sections above, including a mouse setting run after a received `AA`, which the unshifted interrupt path explains.
- With `mace_rev` 1 and the same replies, attach would send `F2` as its second byte, so the trace is not from that path.

The order of the open and close calls is taken from the trace; only attach depends on reply values. An emulator run is evidence about the model, not about the part.

### What a model keyboard must do for IRIX to select set 3

Either read `0x1f310000` bit 4 as 1 and deliver clean bytes, or read it as 0 and deliver every reply to a command in the shifted form. With bit 4 set, attach sends on the keyboard port `F5 F2`, then `F5 ED 00 F0 03 FA FC 14 FC 76 F4`, and the model must:

- answer every byte, data bytes included, with `FA`;
- follow the `FA` for `F2` with `AB` and `83`, ready 2.5 ms and 5 ms after it;
- for the mouse port, follow the `FA` for `F2` with `00`.

A later `AA` from the keyboard makes IRIX send `F0 03` again.

## `mace_rev` outside the IRIX kernel

Searched: the IP32 kernel objects and archives, `symmon.IP32`, `ide.IP32` and the PROM image, for constant addresses of `0x1f310000` (and one `ide` address table). Accesses through other computed pointers would be missed. PROM places are file offsets; the firmware segment loads so that file offset `0x9300` is at `0x81000000` (**inferred** from `jal` targets that resolve only there).

| Binary (sha256) | Place | Access |
|---|---|---|
| `mhpckm.o` (above) | `0x40` | reads, tests bit 4 |
| `ide.IP32` (`9c2ded7e65b68405131606bc34389872c89307c8089fe2f7df5b01454aafea13`) | `0xa00ff5f0` | reads, tests bit 4; keeps the inverse as its own flag and shifts replies when bit 4 is clear (`0xa0100684`) |
| `ide.IP32` | `0xa00e2600` | writes 0 |
| `ide.IP32` | `0xa00cacc8`, `0xa00cb280` | reads and writes back with bit 0 cleared (bit 4 kept) |
| `ide.IP32` | `0xa00bc340` | writes an allocated buffer's physical address |
| PROM (`11230c353cb14fcc50ede286df228e169e32fc9e5a2206276ae29c259fafb23c`) | `0x27f20` | reads, tests bit 4, same inverse flag; the poll routine shifts replies when bit 4 is clear (`0x28fa8`) |
| PROM | `0x7b8`, `0x7d0`, `0x54b4`, `0x73a4`, `0x13010` | write 1, 0, 0, 0, 0 |
| `symmon.IP32` (`12d8ecedae658546c92999b23e3a6526e166d7af8d14ff8cc91fc1a67a69d2d7`) | `0xa0020768` | writes 0 |
| `kernel.o` (`ebf09eeae80f3726d7b324e2d829983adee15f79af215d256b6d33ed24cef3b6`) | `0x9038` | writes the ring buffer address |
| `ecplp.o` (`10704560a8444e289af222787c8043be8b522e0843ff4921160b878bf74a496e`) | `0x27d4`, `0x27ec` | reads and writes back with bit 0 cleared |

No write found sets bit 4 on purpose. **Established** for the listed accesses. Which level a real O2 reads there is **unknown**; a read of `0x1f310000` on one would settle it.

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

- Bit 4 of `0x1f310000` on a real O2. Route: one read on a machine.
- IP32 `pckm_wput` reset message: what sends it. Route: the STREAMS caller of this device's write side.
- IP30 `pckm_rx` `E9` port, and the meaning of the reply checks (`data_check`, `check_port`). Route: read `data_check` and the call sites of `pckm_rx`.
- Meaning of the set-key argument sequence `FC 14`, `FC 76`. Route: the PS/2 keyboard command set (a held specification, if one is added to `references/`).
