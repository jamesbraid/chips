# Philips SAA7121-class digital video encoder (analogue video output of the SGI Visual Workstation 320 and 540)

The analogue video output is an I2C-controlled digital video encoder. SGI's `sgijack.sys` ("Jack Video Interface") programs it
and `sgival.dll` writes the NTSC and PAL set-up. The video DMA engine that feeds it is described in
[software/visws/video-io.md](../../software/visws/video-io.md). No datasheet is held; this page records what the shipped drivers
and public Linux drivers support.

## Identification

| Fact | Label | Basis |
|---|---|---|
| The encoder sits on the I2C master at physical `0xff005000` at 8-bit write address `0x88`, registers `0x26` to `0x7f` | established | `sgijack.sys` 5.2.2 chip table, entry "Video Encoder" |
| The driver names the chip record `chip_7121` (nickname `ENC`), per [analog-video-option.md](../../software/visws/analog-video-option.md) | established as a name |
| The part is a Philips SAA712x-family encoder | inferred | Names and numbers of the registers `0x5a` to `0x7c` (chroma phase, gains, black and blanking levels, burst amplitude, subcarrier bytes, closed-caption bytes, receive port control, trigger, multi control, first and last active line, MSB vertical) match Linux `drivers/media/i2c/saa7127.c` for the SAA7126 to SAA7129, and `saa7185.c` for the SAA7185B (`0x61` standard control, `0x62` burst amplitude, `0x63` to `0x66` subcarrier, `0x67` to `0x6a` caption bytes) |
| The part is an SAA7120 or SAA7121 rather than a SAA7127 | inferred | The driver has copy-guard, wide-screen-signalling and teletext registers at `0x26` to `0x2e` and `0x73` to `0x79`, and no `0x2d` output port control or `0x38` and `0x39` RGB gains, which `saa7127.c` has |
| The values SGI writes are the SAA7127-family values | established | `sgival.dll` `AnalogSetTiming` (`0x6006b1be`): 525-line: burst start `0x19`, burst end `0x1d`, subcarrier bytes `0x1f 0x7c 0xf0 0x21`; 625-line: burst start `0x21`, burst end `0x1d`, subcarrier bytes `0xcb 0x8a 0x09 0x2a`; these equal the 60 Hz and 50 Hz tables in `saa7127.c` |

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

An I2C slave at `0x88` that accepts byte writes to `0x26` to `0x7f` and stores them (the `sgival.dll` writes above are
write-only; the driver's shadow copy means it never needs to read back). No read-only status is used. Output pixels can be
dropped.
