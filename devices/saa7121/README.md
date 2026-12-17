# Philips SAA7121-class digital video encoder (analogue video output of the SGI Visual Workstation 320 and 540)

The analogue video output is an I2C-controlled digital video encoder. SGI's `sgijack.sys` ("Jack Video Interface") programs it
and `sgival.dll` writes the NTSC and PAL set-up. The video DMA engine that feeds it is described in
[software/visws/video-io.md](../../software/visws/video-io.md). No datasheet is held; this page records what the shipped drivers
and public Linux drivers support.

Also called: "Video Encoder", the ENC, `chip_7121` (SGI's driver names), the Visual Workstation's analogue video output encoder, an SAA7120 or SAA7121-family part. These chips are on the Visual Workstation 320 and 540, not the O2; no held evidence puts either on an O2.

## Identification

| Fact | Label | Basis |
|---|---|---|
| The encoder sits on the I2C master at physical `0xff005000` at 8-bit write address `0x88`, registers `0x26` to `0x7f` | software expectation | `sgijack.sys` 5.2.2 chip table, entry "Video Encoder" |
| The driver names the chip record `chip_7121` (nickname `ENC`), per [analog-video-option.md](../../software/visws/analog-video-option.md) | software expectation (a name in the driver) |
| The part is a Philips SAA712x-family encoder | inferred | Register names re-checked against `saa7127.c` in this pass: `0x2d` output port control, `0x38` and `0x39` RGB gains, `0x3a` input port control 1, `0x5a` chroma phase, `0x6b` receive port control and `0x6c` vertical trigger carry those names there. Names and numbers of the registers `0x5a` to `0x7c` (chroma phase, gains, black and blanking levels, burst amplitude, subcarrier bytes, closed-caption bytes, receive port control, trigger, multi control, first and last active line, MSB vertical) match Linux `drivers/media/i2c/saa7127.c` for the SAA7126 to SAA7129, and `saa7185.c` for the SAA7185B (`0x61` standard control, `0x62` burst amplitude, `0x63` to `0x66` subcarrier, `0x67` to `0x6a` caption bytes) |
| The part is an SAA7120 or SAA7121 rather than a SAA7127 | inferred | The driver has copy-guard, wide-screen-signalling and teletext registers at `0x26` to `0x2e` and `0x73` to `0x79`, and no `0x2d` output port control or `0x38` and `0x39` RGB gains, which `saa7127.c` has |
| The values SGI writes are the SAA7127-family values | software expectation | `sgival.dll` `AnalogSetTiming` (`0x6006b1be`): 525-line: burst start `0x19`, burst end `0x1d`, subcarrier bytes `0x1f 0x7c 0xf0 0x21`; 625-line: burst start `0x21`, burst end `0x1d`, subcarrier bytes `0xcb 0x8a 0x09 0x2a`; these equal the 60 Hz and 50 Hz tables in `saa7127.c` |

## Registers SGI's driver exposes

From `sgijack.sys`, the Video Encoder record at `0x13940`. Names are the driver's strings; the third column is the write mask the
driver keeps (zero means no bits are exposed to the control panels).

| Reg | Driver name | Mask | Reg | Driver name | Mask |
|---|---|---|---|---|---|
| `0x26` | wide screen signal 0 | `0xff` | `0x66` | subcarrier 3 | `0xff` |
| `0x27` | wide screen signal 1 | `0xff` | `0x67` | cc odd field first | `0xff` |
| `0x28` | burst start | `0xff` | `0x68` | cc odd field second | `0xff` |
| `0x29` | burst end | `0xff` | `0x69` | cc even field first | `0xff` |
| `0x2a` | copy guard odd 0 | `0xff` | `0x6a` | cc even field second | `0xff` |
| `0x2b` | copy guard odd 1 | `0xff` | `0x6b` | recv port control | `0xff` |
| `0x2c` | copy guard even 0 | `0xff` | `0x6c` | trigger control 0 | `0xff` |
| `0x2d` | copy guard even 1 | `0xff` | `0x6d` | trigger control 1 | `0xff` |
| `0x2e` | copy guard enable | `0xff` | `0x6e` | multi control | `0xff` |
| `0x3a` | input port control | `0x9f` | `0x6f` | cc/ttx enable | `0xff` |
| `0x5a` | chroma phase | `0xff` | `0x70` | rcv2 out start | `0xff` |
| `0x5b` | gain u | `0xff` | `0x71` | rcv2 out end | `0xff` |
| `0x5c` | gain v | `0xff` | `0x72` | msbs rcv2 out | `0x77` |
| `0x5d` | gain u/black level | `0xff` | `0x73` | ttx h start | 0 |
| `0x5e` | gain v/black level | `0xff` | `0x74` | ttx h delay | 0 |
| `0x5f` | CCR/blanking | `0xff` | `0x75` | vsync shift | `0x07` |
| `0x61` | standard control | `0x7f` | `0x76` to `0x79` | ttx odd and even v start and end | 0 |
| `0x62` | burst amplitude | `0xff` | `0x7a` | first active line | `0xff` |
| `0x63` | subcarrier 0 | `0xff` | `0x7b` | last active line | `0xff` |
| `0x64` | subcarrier 1 | `0xff` | `0x7c` | msb vertical | `0x50` |
| `0x65` | subcarrier 2 | `0xff` | `0x7e`, `0x7f` | ttx disable 0 and 1 | 0 |

The driver's "gain u/black level" and "gain v/black level" at `0x5d` and `0x5e` are `saa7127.c`'s black and blanking levels;
the names are SGI's. The encoder's data input is the 8-bit digital stream from the output video channel; its sync
inputs are the receive-port and trigger registers.

## What a model needs

An I2C slave at `0x88` that accepts byte writes to `0x26` to `0x7f` and stores them (an access to a subaddress outside that range, and any read, is never made by the shipped driver: the table above is the only set of subaddresses it names, and its cache means it does not read back; what the chip does with such an access is unknown, so a model may refuse it, and a capture of a real encoder's response to a write at `0x20` or a read of `0x26` would settle it) (the `sgival.dll` writes above are
write-only; the driver's shadow copy means it never needs to read back). No read-only status is used. Output pixels can be
dropped.

## Behaviour summary

Source key: [driver] is the shipped `sgijack.sys` 5.2.2 as read in [the driver page](../../software/visws/analog-video-option.md); [lib] is `sgival.dll` 5.2.2. No SAA7121 data sheet is held (a Library search for SAA7120 and SAA7121 finds no data sheet; the Library holds the Philips SAA7185B preliminary specification of 3 July 1996, a different encoder whose register names Linux's `saa7185.c` shares with this part, a sibling and not evidence for this chip), so ratings are for what the shipped code does, not for the chip.

- **Reset values.** Unknown: every register's power-on value; would be settled by the Philips data sheet for the part or a read before the first write on real hardware. The driver keeps a shadow copy and never reads the chip back ([driver] cache rule, software expectation). The model resets every register to 0, a choice with no hardware basis (approximation); it matters only to a guest that reads a register before writing it, which the shipped driver does not do (it writes every register of its table first, software expectation). A first-read capture of a real encoder is the test that would discriminate it.
- **Bring-up.** At start-up the driver writes every register of its table through the I2C master, from a registry entry or the table's default, and the library writes the burst, subcarrier and timing values when the standard changes: 525-line burst start `0x19`, end `0x1d`, subcarrier `1f 7c f0 21`; 625-line burst start `0x21`, end `0x1d`, subcarrier `cb 8a 09 2a` ([lib] `AnalogSetTiming`; software expectation, and the values equal Linux `saa7127.c`'s). Order beyond that is in [presence and load](../../software/visws/analog-video-option.md#presence-and-load).
- **Interrupts and DMA.** None used by the driver (software expectation). The encoder has no DMA of its own: it takes the output channel's digital stream, which the channel's DMA fills ([video-io.md](../../software/visws/video-io.md#dma-model)).
- **Ordering and timing.** Writes are byte transfers on the master ([master section](../../software/visws/analog-video-option.md#the-i2c-master-at-0xff005000)); the driver keeps a cache and retries each write twice on a timeout. Chip settling times are unknown (data sheet).
- **Errors.** The encoder has no readable status in the driver's table (the model needs no read-only status); missing acknowledge and bus errors belong to the master.
- **Revisions.** SAA7120 or SAA7121 rather than SAA7127 is inferred from the missing `0x2d` output port control and RGB gains ([identification](#identification)).
- **Pixel formats and algorithms.** Input is the 8-bit digital stream of the output video channel ([front end](../../software/visws/video-io.md#the-analogue-front-end-sgijacksys)). Unknown: the stream's format selection (`0x3a` input port control and `0x6b` receive port control bit meanings) and the encoder's modulation, filtering and gamma; would be settled by the Philips SAA7120 or SAA7121 data sheet, which no source searched here holds. Sibling hints only (inferred at best, never a fill): the driver's mask for `0x3a` is `0x9f`, which covers the colour-bar bit 7 and the five low bits that Linux `saa7127.c` and `saa7185.c` write at that subaddress (`0x80` for colour bars, `0x13`, `0x0b` and `0x0f` for the path and matrix selects), and `saa7185.c`'s comments name the four low bits VY2C, YUV2C, MY2C and MUV2C (a colour-space path select per bit, not checked against the SAA7185B specification); Linux writes `0x12` and `0x91` to `0x6b` on the two siblings, so its low and high fields differ by chip. The model drops output pixels.
- **Errata.** Unknown: no erratum source held; would be settled by a Philips errata sheet.
- **Board wiring.** Write address `0x88` on the master at `0xff005000`, registers `0x26` to `0x7f` (software expectation, [driver] chip table). Which jacks the encoder drives (composite and S-Video, inferred) and how its sync inputs reach the video channel are described in [what the board is](../../software/visws/analog-video-option.md#what-the-board-is); the pin-level wiring is unknown (a board schematic or a continuity trace from the encoder pins to the connectors would settle it; none is held).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers SGI's driver exposes](#registers-sgis-driver-exposes) |
| reset values | Unknown: the power-on value of each register; would be settled by the Philips data sheet for the part or a read before the first write on real hardware |
| bring-up sequence | [Behaviour summary](#behaviour-summary) and [presence and load](../../software/visws/analog-video-option.md#presence-and-load) |
| interrupts | [Behaviour summary](#behaviour-summary) |
| DMA and descriptor formats | [Behaviour summary](#behaviour-summary) |
| byte order | [The I2C master](../../software/visws/analog-video-option.md#the-i2c-master-at-0xff005000): every register is one byte, sent as a serial byte transfer, so no multi-byte ordering arises |
| error behaviour | [Behaviour summary](#behaviour-summary) |
| timing and ordering | [Behaviour summary](#behaviour-summary) |
| revision differences | [Identification](#identification) |
| software expectations | [Registers SGI's driver exposes](#registers-sgis-driver-exposes) and [what a model needs](#what-a-model-needs) |
| pixel formats and arithmetic | [Behaviour summary](#behaviour-summary) |
| algorithms | Unknown: the encoder's modulation and filtering; would be settled by the Philips data sheet for the part |
| errata and driver workarounds | Unknown: no erratum sheet held and the driver names no workaround; would be settled by a Philips errata sheet |
| board wiring | [Behaviour summary](#behaviour-summary) and [what the board is](../../software/visws/analog-video-option.md#what-the-board-is) |

Checklist: complete
