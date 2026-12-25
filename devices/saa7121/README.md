# Philips SAA7121-class digital video encoder (analogue video output of the SGI Visual Workstation 320 and 540)

The analogue video output is an I2C-controlled digital video encoder. SGI's `sgijack.sys` ("Jack Video Interface") programs it
and `sgival.dll` writes the NTSC and PAL set-up. The video DMA engine that feeds it is described in
[software/visws/video-io.md](../../software/visws/video-io.md). No datasheet is held; this page records what the shipped drivers
and public Linux drivers support.

Also called: "Video Encoder", the ENC, `chip_7121` (SGI's driver names), the Visual Workstation's analogue video output encoder, an SAA7120 or SAA7121-family part. The driver evidence below is from the Visual Workstation 320 and 540. The O2's PROM also drives a chip at the same I2C address with the same register numbers; see [the O2 section](#the-o2-chip-at-0x88).

## Identification

| Fact | Label | Basis |
|---|---|---|
| The encoder sits on the I2C master at physical `0xff005000` at 8-bit write address `0x88`, registers `0x26` to `0x7f` | established | `sgijack.sys` 5.2.2 chip table, entry "Video Encoder" |
| The driver names the chip record `chip_7121` (nickname `ENC`), per [analog-video-option.md](../../software/visws/analog-video-option.md) | established (the name is in `sgijack.sys`; that it means this part is inferred) | `sgijack.sys` 5.2.2, chip record at `0x139a0` |
| The part is a Philips SAA712x-family encoder | inferred | Register names in `saa7127.c`: `0x2d` output port control, `0x38` and `0x39` RGB gains, `0x3a` input port control 1, `0x5a` chroma phase, `0x6b` receive port control and `0x6c` vertical trigger carry those names there. Names and numbers of the registers `0x5a` to `0x7c` (chroma phase, gains, black and blanking levels, burst amplitude, subcarrier bytes, closed-caption bytes, receive port control, trigger, multi control, first and last active line, MSB vertical) match Linux `drivers/media/i2c/saa7127.c` for the SAA7126 to SAA7129, and `saa7185.c` for the SAA7185B (`0x61` standard control, `0x62` burst amplitude, `0x63` to `0x66` subcarrier, `0x67` to `0x6a` caption bytes) |
| The part is an SAA7120 or SAA7121 rather than a SAA7127 | inferred | The driver has copy-guard, wide-screen-signalling and teletext registers at `0x26` to `0x2e` and `0x73` to `0x79` (so its `0x2d` is a copy-guard byte, not `saa7127.c`'s output port control), and marks `0x38` and `0x39` reserved, where `saa7127.c` has the RGB gains. A driver's table does not show what the chip lacks; the data sheet for the part would settle it. The Linux SAA7121 header `saa7121.h` (linux-history `981a2edd1922`) writes the burst start and end to `0x28` and `0x29` and zeros to the rest of `0x26` to `0x2e` and to `0x38` and `0x39`, so a driver for this part does address those subaddresses; the reserved marking is weak evidence, and the call rests on the `0x2d` reading, which that header does not contradict |
| The values SGI writes are the SAA7127-family values | established | `sgival.dll` `AnalogSetTiming` (`0x6006b1be`): 525-line: burst start `0x19`, burst end `0x1d`, subcarrier bytes `0x1f 0x7c 0xf0 0x21`; 625-line: burst start `0x21`, burst end `0x1d`, subcarrier bytes `0xcb 0x8a 0x09 0x2a`; these equal the 60 Hz and 50 Hz tables in `saa7127.c` |

## Registers SGI's driver exposes

From the Windows 2000 build of `sgijack.sys` 5.2.2 (20,320 bytes, SHA-256 `7f94ba7d...`, the build whose addresses [the driver page](../../software/visws/analog-video-option.md#provenance) gives), the Video Encoder register table `chipregs_7121` at `0x13400` (90 entries of 16 bytes, so it ends at the chip record `chip_7121` at `0x139a0`). Names are the driver's strings; the third column is the write mask the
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

The other 44 of the 90 entries, subaddresses `0x2f` to `0x39`, `0x3b` to `0x59`, `0x60` and `0x7d`, are named "reserved" with write mask 0 (established: the 1999 build's `sgijack.sys`, 15,216 bytes, SHA-256 `7dc0133d...`, encoder table at `0x12c08`; the 2001 build at `0x13400` was not re-read for these entries).

## What a model needs

An I2C slave at `0x88` that accepts byte writes to `0x26` to `0x7f` and stores them. The shipped driver never writes outside that range and never reads (its shadow copy answers reads), so what the chip does with a read, or with a write at an unlisted subaddress, is unknown; a model may refuse them, and a capture of a real encoder's response to a write at `0x20` or a read of `0x26` would settle it. No read-only status is used. Output pixels can be dropped.

## The O2 chip at 0x88

The O2 PROM's video timing set-up (4.18, [prom-firmware-video-i2c.md](../../software/firmware/ip32/prom-firmware-video-i2c.md#the-chips-and-tables-inferred-meaning-established-layout)) addresses a chip at 8-bit write address `0x88` on the MACE I2C master, registers `0x3a` to `0x7d`, probed by a read of its current register (established, read once). It writes every register of its table for NTSC or PAL, sets register `0x3a` to `0x80` for the colour-bars output, and sets or clears bit 3 of register `0x61` for analogue genlock (the PROM's genlock value `0x80`; any other value clears it). Register numbers `0x3a` and `0x61`, and the colour-bar value in `0x3a` that `saa7127.c` also writes, agree with this page's table, so the chip is probably the same encoder family (inferred); the part number and whether it is the same part as on the Visual Workstation are unknown; a photograph of the encoder's markings on an O2 and on a Visual Workstation would settle both. The O2's IRIX video driver names this chip 7185, not 7121, and gives the registers SAA7185 names ([O2 media modules](../../platforms/ip32/media-modules.md#module-chips-and-how-irix-identifies-them)), so the O2 part is an SAA7185 family encoder (inferred), described on [the SAA7185B page](../saa7185/README.md). For that family, bit 3 of register `0x61`, the genlock bit, is `RTCE`, real-time control of the generated subcarrier frequency by a video decoder (SAA7185B preliminary specification of 3 July 1996, subaddress `0x61` table; inferred for this chip).

## Behaviour summary

Source key: [driver] is the shipped `sgijack.sys` 5.2.2 as read in [the driver page](../../software/visws/analog-video-option.md); [lib] is `sgival.dll` 5.2.2. No SAA7121 data sheet is held (a Library search for SAA7120 and SAA7121 finds no data sheet; the Library holds the Philips SAA7185B preliminary specification of 3 July 1996, a different encoder whose register names Linux's `saa7185.c` shares with this part, a sibling and not evidence for this chip). The Linux sources are mainline `db2ddb871435` (`saa7127.c`, `saa7185.c`) and linux-history `981a2edd1922` (`saa7121.h`, a 1999 SAA7121 driver header), read through the Library and compared with the register numbers and values here. So ratings are for what the shipped code does, not for the chip.

- **Reset values.** Unknown: every register's power-on value; would be settled by the Philips data sheet for the part or a read before the first write on real hardware. The driver keeps a shadow copy and never reads the chip back ([driver] cache rule, established). The model resets every register to 0, a choice with no hardware basis (inferred); it matters only to a guest that reads a register before writing it, which the shipped driver does not do (it writes every register of its table first, established). A first-read capture of a real encoder is the test that would discriminate it.
- **Bring-up.** At start-up the driver writes every register of its table through the I2C master, from a registry entry or the table's default, and the library writes the burst, subcarrier and timing values when the standard changes: 525-line burst start `0x19`, end `0x1d`, subcarrier `1f 7c f0 21`; 625-line burst start `0x21`, end `0x1d`, subcarrier `cb 8a 09 2a` ([lib] `AnalogSetTiming`; established, and the values equal Linux `saa7127.c`'s). Order beyond that is in [presence and load](../../software/visws/analog-video-option.md#presence-and-load).
- **Interrupts and DMA.** None used by the driver (established). The encoder has no DMA of its own: it takes the output channel's digital stream, which the channel's DMA fills ([video-io.md](../../software/visws/video-io.md#dma-model)).
- **Ordering and timing.** Writes are byte transfers on the master ([master section](../../software/visws/analog-video-option.md#the-i2c-master-at-0xff005000)); the driver keeps a cache and retries each write twice on a timeout. Chip settling times are unknown (data sheet).
- **Errors.** The encoder has no readable status in the driver's table (the model needs no read-only status); missing acknowledge and bus errors belong to the master.
- **Revisions.** SAA7120 or SAA7121 rather than SAA7127 is inferred from the missing `0x2d` output port control and RGB gains ([identification](#identification)).
- **Pixel formats and algorithms.** Input is the 8-bit digital stream of the output video channel ([front end](../../software/visws/video-io.md#the-analogue-front-end-sgijacksys)). Unknown: the stream's format selection (`0x3a` input port control and `0x6b` receive port control bit meanings) and the encoder's modulation, filtering and gamma; would be settled by the Philips SAA7120 or SAA7121 data sheet, which no source searched here holds. Sibling hints only (inferred at best, never a fill): the driver's mask for `0x3a` is `0x9f`, which covers the colour-bar bit 7 and the five low bits that Linux `saa7127.c` and `saa7185.c` write at that subaddress (`0x80` for colour bars, `0x13`, `0x0b` and `0x0f` for the path and matrix selects), and `saa7185.c`'s comments name the four low bits VY2C, YUV2C, MY2C and MUV2C (a colour-space path select per bit, not checked against the SAA7185B specification); Linux writes `0x12` and `0x91` to `0x6b` on the two siblings and `0x29` on the SAA7121 header, which also writes `0x03` to `0x3a`, so the values drivers write to `0x6b` differ by part (established as driver writes; the bit meanings stay unknown). The model drops output pixels.
- **Errata.** Unknown: no erratum source held; would be settled by a Philips errata sheet.
- **Board wiring.** Write address `0x88` on the master at `0xff005000`, registers `0x26` to `0x7f` (established, [driver] chip table). Which jacks the encoder drives (composite and S-Video, inferred) and how its sync inputs reach the video channel are described in [what the board is](../../software/visws/analog-video-option.md#what-the-board-is); the pin-level wiring is unknown (a board schematic or a continuity trace from the encoder pins to the connectors would settle it; none is held).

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
| pixel formats and arithmetic | [Behaviour summary](#behaviour-summary); Unknown: the stream's format selection and the encoder's modulation, filtering and gamma; would be settled by the Philips SAA7120 or SAA7121 data sheet |
| algorithms | Unknown: the encoder's modulation and filtering; would be settled by the Philips data sheet for the part |
| errata and driver workarounds | Unknown: no erratum sheet held and the driver names no workaround; would be settled by a Philips errata sheet |
| board wiring | [Behaviour summary](#behaviour-summary) and [what the board is](../../software/visws/analog-video-option.md#what-the-board-is) |

Checklist: complete

## Cold read

Last read at e4ce86aca034 on 2026-12-24: 3 gaps fixed, 4 hardware-only, 7 model approximations listed below.

- Reset: the model clears every encoder register to 0; the page calls the power-on values unknown. Partial: the power-on value of each register.
- Reads: the model returns the stored byte for any subaddress below `0x80`; the response to a read is unknown. Partial: the response to a read of any subaddress.
- Low writes: the model stores writes to `0x00` to `0x25`; the page calls that unknown and says a model may refuse them. Partial: whether writes to `0x00` to `0x25` are stored or refused.
- High subaddresses: the model drops writes at `0x80` and up and reads them as 0; the page calls this unknown. Partial: the response to writes and reads at `0x80` and up.
- Settling: the model applies each write at once; the page calls settling times unknown. Partial: the settling time after each write.
- Acknowledge: the model always acknowledges, so a missing chip never shows; the page leaves a missing acknowledge to the master. Partial: what the master's status shows when nothing acknowledges at `0x88`.
- Pixels: the model drops output pixels, as the page states. Partial: the stream's format bits and the encoder's modulation, filtering and gamma.
