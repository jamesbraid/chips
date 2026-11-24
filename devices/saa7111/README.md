# Philips SAA7111A video decoder (analogue video input of the SGI Visual Workstation 320 and 540)

The analogue video input of the Visual Workstation is an I2C-controlled video decoder. SGI's `sgijack.sys` ("Jack Video
Interface") programs it; the video DMA engine is described in [software/visws/video-io.md](../../software/visws/video-io.md).
No datasheet is held, so this page records only what the shipped drivers and the public Linux driver support.

## Identification

| Fact | Label | Basis |
|---|---|---|
| The decoder sits on the I2C master at physical `0xff005000` at 8-bit write address `0x48` | established | `sgijack.sys` 5.2.2 chip table, entry "Video Decoder"; same table gives register range `0x00` to `0x1f` |
| The driver names the chip record `chip_7111A` (nickname `VIP`), per [analog-video-option.md](../../software/visws/analog-video-option.md) | established as a name |
| The part is a Philips SAA7111 family decoder | established that SGI's library names it: `sgival.dll` 5.2.2 has a function `SAA7111IsGenlockSource` (address `0x6006abea`) | `sgival.dll` symbol file |
| The part is the **SAA7111A** rather than the SAA7111 | inferred | The driver marks registers `0x01`, `0x0f`, `0x14`, `0x18`, `0x19`, `0x1d` and `0x1e` reserved and uses `0x13`, `0x15` to `0x17` and `0x1a` to `0x1c`. Linux `drivers/media/i2c/saa7115.c` (`saa711x_has_reg`) lists exactly that set as absent on the SAA7111A; on the plain SAA7111 it lists `0x13` to `0x19` as absent |

## Registers SGI's driver exposes

From the driver's table (name, three-letter code where it has one, register number, write mask). A write mask word of `0x6ff`
marks a read-only byte; `0x2ff` a full read-write byte; `0x100` reserved. Names are the driver's strings.

| Reg | Driver name | Code | Mask | Reg | Driver name | Code | Mask |
|---|---|---|---|---|---|---|---|
| `0x00` | chip version | REV | read-only | `0x11` | output control 1 | OC1 | `0xbf` |
| `0x02` | analog input control 1 | AIC1 | `0xff` | `0x12` | output control 2 | OC2 | `0xdf` |
| `0x03` | analog input control 2 | AIC2 | `0x7f` | `0x13` | output control 3 | OC3 | `0xff` |
| `0x04` | analog input control 3 | AIC3 | `0xff` | `0x15` | V_GATE1_START | VGS | `0xff` |
| `0x05` | analog input control 4 | AIC4 | `0xff` | `0x16` | V_GATE1_STOP | VGSTP | `0xff` |
| `0x06` | horizontal sync start | HSS | `0xff` | `0x17` | V_GATE1_MSB | VGM | `0xff` |
| `0x07` | horizontal sync stop | HSTP | `0xff` | `0x1a` | text slicer status | TSS | read-only |
| `0x08` | sync control | | `0xef` | `0x1b` | text slicer byte 1 | TSB1 | read-only |
| `0x09` | luminance control | LCR | `0xff` | `0x1c` | text slicer byte 2 | TSB2 | read-only |
| `0x0a` | luminance brightness | | `0xff` | `0x1f` | status | STAT | read-only |
| `0x0b` | luminance contrast | LCST | `0xff` | | | | |
| `0x0c` | chroma saturation | | `0xff` | | | | |
| `0x0d` | chroma hue control | CHC | `0xff` | | | | |
| `0x0e` | chroma control | | `0xff` | | | | |
| `0x10` | format/delay control | FDC | `0xff` | | | | |

Established from the table in `sgijack.sys` (the `.data` section from `0x13188`, the Video Decoder record at `0x13388`).
What each bit does is the part's datasheet, not held; Linux `saa711x_regs.h` and the SAA7111 init table in `saa7115.c` name the
fields.

## What a model needs

The video drivers read the decoder only through the board's I2C master. To make the control panel and capture software report
an analogue jack, a model needs the master (see [video-io.md](../../software/visws/video-io.md#the-analogue-front-end-sgijacksys)),
a decoder that acknowledges address `0x48` and returns a non-zero chip version at register 0 (the value the driver expects is
not tested), and a status register at `0x1f` whose bits drive the "signal present" indicator (unknown which). The decoder's
digital output feeds the input video channel; how it is wired to channel 1 or 2 is held in `sgival.dll` and was not decoded.
