# Philips SAA7111A video decoder (analogue video input of the SGI Visual Workstation 320 and 540)

The analogue video input of the Visual Workstation is an I2C-controlled video decoder. SGI's `sgijack.sys` ("Jack Video
Interface") programs it; the video DMA engine is described in [software/visws/video-io.md](../../software/visws/video-io.md).
No datasheet is held, so this page records only what the shipped drivers and the public Linux driver support.

Also called: the VIP, "Video Decoder", `chip_7111A` (SGI's driver names), the Visual Workstation's analogue video input decoder, the Philips SAA7111A. These chips are on the Visual Workstation 320 and 540, not the O2; no held evidence puts either on an O2.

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

## Behaviour summary

Source key: [driver] is the shipped `sgijack.sys` 5.2.2 as read in [the driver page](../../software/visws/analog-video-option.md); no Philips data sheet is held (a search of the Library for the part found only Linux driver sources), so nothing here is rated established for the chip itself, only for what the driver does.

- **Reset values.** Unknown: every register's power-on value; would be settled by the Philips SAA7111A data sheet or a first-read capture before any write. The driver's default bytes are presets, not read-backs ([driver] registry and preset columns). The model resets every register to 0 (approximation).
- **Bring-up.** At start-up the driver resets the I2C master twice, then writes every register of its table through the master, taking each value from a registry entry or the register table's default ([presence and load](../../software/visws/analog-video-option.md#presence-and-load), software expectation). A failed write fails the driver's load. The initialisation list Linux uses is separate, in `saa7115.c`.
- **Interrupts and DMA.** The driver connects no interrupt and uses no DMA for this chip ([driver], software expectation); whether the part has an interrupt output is unknown, and it would be settled by the data sheet's pin list. The decoder's digital output goes to the input video channel, which does the DMA ([video-io.md](../../software/visws/video-io.md#dma-model)).
- **Ordering.** Every access is a byte transfer on the I2C master with the sequence in [the master section](../../software/visws/analog-video-option.md#the-i2c-master-at-0xff005000): address write, register number, value, retried twice on timeout. Chip-level settling times are unknown (data sheet).
- **Errors.** The decoder returns no error status; the version register and the status register `0x1f` are never checked by the driver. What the status bits mean is unknown; would be settled by the data sheet. Bus errors and missing acknowledge belong to the master.
- **Revisions.** SAA7111A rather than SAA7111 is inferred from the reserved-register set ([identification](#identification)). No other revision is described.
- **Software expectations.** The driver's register table and write masks are above; Linux `saa7115.c` supports the same family.
- **Pixel format and algorithms.** The output is a digital video stream into the input channel: [the front end](../../software/visws/video-io.md#the-analogue-front-end-sgijacksys). Unknown: the output format and levels the registers select and the colour decoding the chip performs; would be settled by the data sheet. The model decodes nothing.
- **Errata.** Unknown: no erratum source held; would be settled by a Philips errata sheet for the SAA7111A.
- **Board wiring.** The I2C write address is `0x48` on the master at `0xff005000` and its register range is `0x00` to `0x1f` (established, [driver] chip table); which jack feeds which analogue input and which video channel receives the output are unknown, held in `sgival.dll` and not decoded ([what the board is](../../software/visws/analog-video-option.md#what-the-board-is)).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers SGI's driver exposes](#registers-sgis-driver-exposes) |
| reset values | Unknown: the power-on value of each register; would be settled by the Philips SAA7111A data sheet or a read before the first write on real hardware |
| bring-up sequence | [Presence and load](../../software/visws/analog-video-option.md#presence-and-load) and [behaviour summary](#behaviour-summary) |
| interrupts | [Behaviour summary](#behaviour-summary) |
| DMA and descriptor formats | [Behaviour summary](#behaviour-summary) |
| byte order | [The I2C master](../../software/visws/analog-video-option.md#the-i2c-master-at-0xff005000): every register is one byte, sent as a serial byte transfer, so no multi-byte ordering arises |
| error behaviour | [Behaviour summary](#behaviour-summary) |
| timing and ordering | [The I2C master](../../software/visws/analog-video-option.md#the-i2c-master-at-0xff005000) and [behaviour summary](#behaviour-summary) |
| revision differences | [Identification](#identification) |
| software expectations | [Registers SGI's driver exposes](#registers-sgis-driver-exposes) and [what a model needs](#what-a-model-needs) |
| pixel formats and arithmetic | [Behaviour summary](#behaviour-summary) |
| algorithms | Unknown: the colour-decoding and gain-control algorithms inside the chip; would be settled by the Philips SAA7111A data sheet |
| errata and driver workarounds | Unknown: no erratum sheet held and the driver names no workaround; would be settled by a Philips errata sheet for the SAA7111A |
| board wiring | [Behaviour summary](#behaviour-summary) and [what the board is](../../software/visws/analog-video-option.md#what-the-board-is) |

Checklist: complete
