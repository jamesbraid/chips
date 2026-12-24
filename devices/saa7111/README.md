# Philips SAA7111A video decoder (analogue video input of the SGI Visual Workstation 320 and 540)

The analogue video input of the Visual Workstation is an I2C-controlled video decoder. SGI's `sgijack.sys` ("Jack Video
Interface") programs it; the video DMA engine is described in [software/visws/video-io.md](../../software/visws/video-io.md).
The Philips SAA7111 preliminary specification (30 October 1996) is held in the Library but not the SAA7111A data sheet, so register-field meanings below come from the shipped driver and Linux unless a page of that specification is cited.

Also called: the VIP, "Video Decoder", `chip_7111A` (SGI's driver names), the Visual Workstation's analogue video input decoder, the Philips SAA7111A. The Visual Workstation 320 and 540 carry this chip too. The O2 analog video module carries a SAA7111-family decoder as well, per the driver's chip number and addresses (inferred); its register writes are on [the SAA7111 on the O2 module](av-module.md) and the module's identification is on [O2 media modules](../../platforms/ip32/media-modules.md).

## Identification

| Fact | Label | Basis |
|---|---|---|
| The decoder sits on the I2C master at physical `0xff005000` at 8-bit write address `0x48` | established | `sgijack.sys` 5.2.2 chip table, entry "Video Decoder"; same table gives register range `0x00` to `0x1f` |
| The driver names the chip record `chip_7111A` (nickname `VIP`) | established (a name in the driver) | [analog-video-option.md](../../software/visws/analog-video-option.md) |
| The part is a Philips SAA7111 family decoder | established | SGI's library names it: `sgival.dll` 5.2.2 has a function `SAA7111IsGenlockSource` (address `0x6006abea`), from its symbol file |
| The part is the **SAA7111A** rather than the SAA7111 | inferred | The driver marks registers `0x01`, `0x0f`, `0x14`, `0x18`, `0x19`, `0x1d` and `0x1e` reserved and uses `0x13`, `0x15` to `0x17` and `0x1a` to `0x1c`. Linux `drivers/media/i2c/saa7115.c` (`saa711x_has_reg`) lists exactly that set as absent on the SAA7111A; on the plain SAA7111 it lists `0x13` to `0x19` as absent |

## Registers SGI's driver exposes

From the driver's table (name, three-letter code where it has one, register number, write mask). Each entry in the driver's table is a word whose low byte is the write mask and whose bits 11:8 are flags: flags `6` marks a byte read from the bus and read-only (word `0x6ff`), flags `2` a read-write byte (word `0x2ff` for a full mask, `0x2bf` for a mask of `0xbf`), flags `1` a reserved byte (`0x100`). The Mask column prints the write mask of the read-write bytes and says read-only for flags `6` (established; the flag meanings follow the expander entry read in [the driver page](../../software/visws/analog-video-option.md)). Names are the driver's strings.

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

Established, read from the table in `sgijack.sys` (the `.data` section from `0x13188`, the Video Decoder record at `0x13388`).
What each bit does is the part's datasheet, not held; Linux `saa711x_regs.h` and the SAA7111 init table in `saa7115.c` name the
fields.

## What a model needs

The video drivers read the decoder only through the board's I2C master. The shipped driver needs the master (see [video-io.md](../../software/visws/video-io.md#the-analogue-front-end-sgijacksys)) and a decoder that acknowledges write address `0x48`, accepts a write to each register of its table and answers register reads; it checks no chip version or status value, so a decoder whose register 0 and register `0x1f` read 0 loads and the control panel opens ([the driver page](../../software/visws/analog-video-option.md#minimal-model); established). A reset value of 0 for register 0 is therefore enough for this driver.

Linux `saa7115.c` is stricter and probes the part. It writes each index 0 to 15 to the sub-address 0 and reads register 0 back after each write. The low nibble of the read after index `n` is character `n` of the chip name; Linux requires indices 1 to 4 to give `f`, `7`, `1`, `1` and takes index 5 as the family digit (`1` for the SAA7111 family), and does not test index 0's low nibble. The high nibble of the read after index 0 (bits 7:4 of that read, not of the name) is non-zero on the A part and zero on the plain SAA7111 (established, Linux). What value the high nibble takes is not stated by Linux or the SAA7111 specification, and the Philips SAA7111A data sheet that would name it is not held (unknown; the public data sheet would settle it). A model that must pass the Linux probe makes register 0 read back an index that selects the name nibbles; the index write does not otherwise change the decoder (inferred from the driver doing nothing else with it). The user library tests bits 0 and 5 of register `0x1f` to report a jack's signal (see [what the user library does](#what-the-user-library-does)).

## What the user library does

Read from the 1999 OEM CD build of `sgival.dll`, not the 5.2.2 one (72,976 bytes, SHA-256 `8a6da6ad329184e0787b2fec0ed035398471c5435b67be2b3fdb6ea6636124b8`, held in the Library as `library/cache/drivers/visws/oemcd/data1.cab__Li_Video_Software_sgival.dll`, symbols in `Symbols_dll_sgival.dbg`). It carries its own control table (`0x6006fbe8`: register, mask and shift per control) and reaches the chip through two `sgijack.sys` requests, get register (`0x222a80`) and set register (`0x222a84`), wrapped in a masked read (`0x6006c310`) and a read-modify-write (`0x6006c1b0`). That the 5.2.2 build does the same is inferred; reading it would settle that.

- **Signal presence.** `HardwareGetSignalPresent` (`0x6006c440`), for an analog input, reads the whole of register `0x1f` and reports 0 when bit 0 (`CODE`) is clear, otherwise 1 when bit 5 (`FIDT`) is set and 2 when it is clear (established). With the specification's meaning of `FIDT`, 1 is a 525-line source and 2 a 625-line one (inferred). It tests no other bit of the register.
- **Input selection.** `AnalogSetSourceJack` (`0x6006c660`) writes `MODE` (register `0x02` bits 2:0) and `BYPS` (register `0x09` bit 7): 0 and 0 for the composite input, 7 and 1 for the other analog input, S-Video (established). Mode 0 takes CVBS from `AI11`; mode 7 takes Y from `AI12` and C from `AI22` ([spec] page 39, figures 28 and 35). So the composite jack is wired to `AI11` and the S-Video jack to `AI12` and `AI22` (inferred).
- **Input channel.** The decoder is not tied to one video channel: `valOpenPath` (`0x60069500`), for any input path, opens `SGILIVI2` and, if that open fails, `SGILIVI1` (established). So either input channel can take the decoder's stream, with the source chosen in software (inferred; see [video-io.md](../../software/visws/video-io.md)).

## Behaviour summary

Source key: [spec] is the Philips SAA7111 Video Input Processor preliminary specification of 30 October 1996 (printed page numbers; Library `library/cache/video/philips-saa7111-preliminary-19961030.pdf`, origami-docs root). It describes the SAA7111, not the SAA7111A; it marks subaddresses `0x13` to `0x19` reserved while SGI's driver uses `0x13` and `0x15` to `0x17`, which fits the A part adding registers (inferred; no A data sheet is held, searched). [driver] is the shipped `sgijack.sys` 5.2.2 as read in [the driver page](../../software/visws/analog-video-option.md). Ratings: [spec] facts are established for the SAA7111 and inferred for the SAA7111A; [driver] facts are established.

- **Reset values.** The power-on reset puts all outputs in 3-state and the specification gives no power-on register contents; it lists recommended start-up values instead, for example `0xc0` in register 2, `0x23` in 3, `0xeb` and `0xe0` in 6 and 7, `0x88` in 8, `0x80` brightness, `0x47` contrast, `0x40` saturation, `0x1c` in `0x11` (established, [spec] pages 13 and 56). Whether those are also the reset contents is unknown; settled by a first-read capture before any write on real hardware. The sgi-origami model (`rust/hw/i386/sgi-visws-io/src/jack.rs` at QEMU `d21ddde88792`) resets every register to 0, a choice with no hardware basis (inferred; the manual page `docs/system/i386/sgi/analog-video.rst` at the same revision gives the real reset values as unknown); a first-read capture of a real chip before any write is the test that would discriminate it, and it only matters to a guest that reads a register before writing it, which the shipped driver does not do (established: it writes every register of its table first).
- **Bring-up.** After reset the host writes the start-up table of [spec] page 56 over I2C; subaddress 0 must be initialised with 0 before it is read; HREF, VREF, HS and VS stay in 3-state until activated through the I2C registers (established, [spec] pages 13, 36 and 56). The driver resets the I2C master twice and then writes every register of its table, from a registry entry or, when none is set, a default of `0xff`, and a failed write fails its load ([presence and load](../../software/visws/analog-video-option.md#presence-and-load); established).
- **Interrupts.** The specification's block diagram and application diagram show no interrupt output; status is polled over I2C, including the text slicer's ready bits (established, [spec] pages 13 to 16 and 34). The driver connects no interrupt either (established).
- **DMA.** None: the chip is not a bus master. Its 16-bit video output bus feeds the input video channel, which does the DMA ([video-io.md](../../software/visws/video-io.md#dma-model)).
- **Byte order.** Registers are single bytes; a multi-byte I2C transfer auto-increments the subaddress (established, [spec] page 36). The `VPO` output formats are YUV 4:2:2 16-bit, YUV 4:1:1 12-bit, CCIR-656 8-bit and RGB 565 or 888 per `OFTS1:0` of register `0x10` (established, [spec] page 46); which one SGI selects is a per-standard preset in the driver (established).
- **Errors and status.** Register `0x1f` returns `CODE` (colour signal detected, bit 0), `SLTCA` (bit 1), `WIPA` (bit 2), `GLIMB` (bit 3) and `GLIMT` (bit 4) (gain limits), `FIDT` (bit 5, 60 Hz when high), `HLCK` (bit 6, high means horizontal lock lost) and `STTC` (bit 7, VTR time constant) (established, [spec] page 49). Register `0x1a` carries the text slicer's field-ready and valid bits and `0x1b`, `0x1c` its two decoded bytes with parity bits (established, [spec] page 49). `sgijack.sys` never checks any status register (established); the user library reads register `0x1f` for signal presence ([what the user library does](#what-the-user-library-does)).
- **Timing and ordering.** I2C write addresses are `0x48` or `0x4a` by the `IICSA` pin, with reads at `0x49` and `0x4b` (established, [spec] page 36); the clock is a 24.576 MHz third-overtone crystal (established, [spec] pages 22 and 33); the processing delay from ADC to output is 139 line-locked clock periods with `YDEL` at 0 (established, [spec] page 22). The SGI address `0x48` matches `IICSA` low.
- **Revisions.** Subaddress 0 reads 0 in bits 7:4 as the chip version number, with bits 3:0 reserved for the chip name (established, [spec] page 38). SAA7111A rather than SAA7111 is inferred (see above). No other revision is described.
- **Software expectations.** The driver's register table and write masks are in [registers SGI's driver exposes](#registers-sgis-driver-exposes); Linux `saa7115.c` supports the family.
- **Pixel formats and arithmetic.** Luminance output is `Int(CONT / 71 x (Y - 128)) + BRIG` and chroma output `Int(SATN / 64 x (C - 128)) + 128`, both limited to 1 through 254 for CCIR-601 and 656 compliance; the default `CONT` is `0x47` and `SATN` `0x40` so the defaults are identity (established, [spec] page 33 and 56).
- **Algorithms.** Analog gain control (`AGC` with white-peak limiting), clamping, chroma demodulation with four bandwidths, the luminance filters and the line-21 text slicer are described functionally in [spec] sections 8.1 to 8.11 (pages 11 to 13) and the filter curves in section 17 (pages 50 to 55); the register meaning of every control bit is in section 16.2 (pages 38 to 49). Exact filter coefficients and the AGC loop constants are not published: unknown; settled by measurement on hardware.
- **Errata.** Unknown: no erratum sheet is held (a Library search for the part found this specification and Linux sources) and the driver names no workaround; settled by a Philips errata sheet for the SAA7111A.
- **Board wiring.** The decoder is at I2C write address `0x48` on the master at `0xff005000`, registers `0x00` to `0x1f` (established, [driver] chip table; the specification's register range agrees). The composite jack feeds `AI11` and the S-Video jack `AI12` (Y) and `AI22` (C) (inferred, from [the input selection](#what-the-user-library-does)). Either input video channel can receive the output (inferred, [what the user library does](#what-the-user-library-does); see also [what the board is](../../software/visws/analog-video-option.md#what-the-board-is)).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers SGI's driver exposes](#registers-sgis-driver-exposes) |
| reset values | Unknown: the power-on register contents (the specification gives start-up values, not reset contents); settled by a first-read capture before any write on real hardware; see the [behaviour summary](#behaviour-summary) |
| bring-up sequence | [Behaviour summary](#behaviour-summary) and [presence and load](../../software/visws/analog-video-option.md#presence-and-load) |
| interrupts | [Behaviour summary](#behaviour-summary): no interrupt output |
| DMA and descriptor formats | [Behaviour summary](#behaviour-summary): the chip is not a bus master |
| byte order | [Behaviour summary](#behaviour-summary) |
| error behaviour | [Behaviour summary](#behaviour-summary) (status byte) |
| timing and ordering | [Behaviour summary](#behaviour-summary) and [the I2C master](../../software/visws/analog-video-option.md#the-i2c-master-at-0xff005000) |
| revision differences | [Identification](#identification) and [behaviour summary](#behaviour-summary) |
| software expectations | [Registers SGI's driver exposes](#registers-sgis-driver-exposes) and [what a model needs](#what-a-model-needs) |
| pixel formats and arithmetic | [Behaviour summary](#behaviour-summary) |
| algorithms | Unknown: filter coefficients and AGC loop constants (the functional description is in the [behaviour summary](#behaviour-summary)); settled by measurement on hardware |
| errata and driver workarounds | Unknown: no erratum sheet held and the driver names no workaround; settled by a Philips errata sheet for the SAA7111A |
| board wiring | [Behaviour summary](#behaviour-summary) and [what the board is](../../software/visws/analog-video-option.md#what-the-board-is) |

Checklist: complete

## Cold read

Last read at eae4dce72f20 on 2026-12-24: 4 gaps fixed, 2 hardware-only, 6 model approximations listed below. Partial: the high nibble of register 0 on the A part (Linux says only that it is non-zero, and no SAA7111A data sheet is held); the function addresses of the 1999 OEM `sgival.dll` (the Library file matches the stated SHA-256 but was not disassembled in this read).

- Reset: every register reads 0 from power-on; the reset contents are unknown.
- Write masks: the model stores every written bit, so bits the driver masks off (for example bit 4 of `0x08`) read back.
- Read-only registers: `0x00`, `0x1a` to `0x1c` and `0x1f` accept writes and read back what was written.
- Reserved registers: `0x01`, `0x0f`, `0x14`, `0x18`, `0x19`, `0x1d` and `0x1e` are stored and read back, not absent.
- Status: `0x1f` reads 0 unless written, so the user library reports no signal on either analog input, and `HLCK` at 0 reads as horizontal lock.
- Probe: register 0 reads back the last value written to it (Linux writes the index there), so Linux's probe does not find `f711` and the high nibble of register 0 on the A part is never set.
