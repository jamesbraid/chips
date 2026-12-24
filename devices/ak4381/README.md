# AKM AK4381 stereo DAC (DMediaPro DM8, inferred)

Also known as: the DM8's front-pair converter, serial-control chip 1 of the Revolution 7.1 design, AK4381VT (16-pin TSSOP).

Mode: **spec-backed** for the part (AKM datasheet below); **no-spec** for the board: the part is never named in any shipped file read here, so its presence on the DM8 is inferred.

- **Inferred.** Chip 1 of the DM8 driver's serial-control bus is an AK4381. The binary side is established: the IP35
  `mad_dd.o` writes registers 0 to 4 of a device with serial chip address 1 over GPIO (`mad_init_revolution`, `0x2b2c`;
  `mad_gpio_write_spi_register`, `0x28d8`), with a rate-dependent register 1 (values `3`, `11`, `19`) and two attenuation
  registers (3 and 4). The reasoning that makes it an AK4381: the public Linux driver (`sound/pci/ice1712/revo.c`, Linux 7.2-rc7)
  programs an AK4381 as chip address 1 on the board whose PCI sub-device ID (`1412:3630`) the IRIX driver tests for. The part
  name rests on that sibling-board match, so it is inferred, not established. Full register tables and the bus protocol:
  [../ice1724/README.md](../ice1724/README.md).
- **Established (datasheet).** The fixed chip address of the AK4381's control frame is `01` (datasheet p. 16), which is the chip address the driver uses for chip 1. That is consistent with the part identity above; it does not show the DM8 board carries an AK4381.
- Register fields, reset values and timing below come from the held datasheet (AKM AK4381, document MS0152-E-00, 2002/5, 22 pages; page numbers are the printed ones).

## Register map

Established (datasheet pp. 16 to 18). The control port is write-only, five registers, addresses 05H to 1FH must not be written:

| Addr | Name | D7 | D6 | D5 | D4 | D3 | D2 | D1 | D0 |
|---|---|---|---|---|---|---|---|---|---|
| 00H | Control 1 | ACKS | 0 | 0 | DIF2 | DIF1 | DIF0 | PW | RSTN |
| 01H | Control 2 | DZFE | DZFM | SLOW | DFS1 | DFS0 | DEM1 | DEM0 | SMUTE |
| 02H | Control 3 | 0 | 0 | 0 | 0 | 0 | DZFB | 0 | 0 |
| 03H | Lch ATT | ATT7 to ATT0 | | | | | | | |
| 04H | Rch ATT | ATT7 to ATT0 | | | | | | | |

ACKS 1 selects automatic detection of the master clock ratio (DFS ignored); DIF2 to DIF0 pick the input format (table below); DFS1 to DFS0 give normal (00), double (01) or quad (10) speed; DEM1 to DEM0 `01` is de-emphasis off; SMUTE 1 soft-mutes both channels; DZFE, DZFM and DZFB control the two zero-detect output pins (enable, AND the channels, invert polarity). Attenuation is `20 log10(ATT / 255)` dB, with 00H a mute (pp. 17 and 18).

## Audio data and arithmetic

Established (datasheet pp. 10 to 13). Serial input is MSB first, two's complement, latched on the rising edge of BICK. DIF2 to DIF0 select 16-bit LSB justified (000), 20-bit LSB justified (001), 24-bit MSB justified (010, the default), 24-bit I2S (011) or 24-bit LSB justified (100). The digital attenuator is linear in amplitude, 256 steps, 0 dB to about -48 dB and mute; a change moves one level per 4 LRCK cycles at normal speed (8 double, 16 quad), so a full 255-to-0 move takes 1020 LRCK cycles. Soft mute ramps the output to minus infinity, and back to the set level on release, over ATT_DATA times the one-level time (1020 LRCK cycles at ATT 255, normal speed; p. 13). The interpolation filter is 8x, sharp or slow roll-off by SLOW. Zero detect raises DZF after 8192 LRCK cycles of zero input on a channel.

## Reset values

Established (datasheet pp. 17 and 18): PDN low sets 00H = `0x8b` (ACKS 1, DIF `010`, PW 1, RSTN 1), 01H = `0x02` (de-emphasis off), 02H = `0x00`, 03H and 04H = `0xff` (0 dB). Clearing RSTN or PW does not initialise the registers (pp. 16 and 17); only PDN does, and all registers can be written while PW or RSTN is 0 (p. 16 note). After PDN rises the part is in automatic clock-detect mode (p. 9) and stays in power-down until MCLK and LRCK arrive (p. 14).

## Bring-up sequence

Established (datasheet pp. 9, 14 and 16): bring PDN low after power-up with MCLK, BICK and LRCK present, release it, then write the control registers; writes are inhibited while PDN is low or MCLK is absent. A change of MCLK frequency or of DFS needs a reset by PDN or RSTN. While RSTN is 0 the DAC is powered down, the analog outputs sit at VDD/2 and both DZF pins read high; they fall 2 sample periods (Figure 7, p. 15) or 2 to 3 (p. 13) after RSTN returns to 1, which the datasheet states both ways.

Established (IRIX 6.5.30 IP35 `mad_dd.o`, `mad_init_revolution` `0x2b2c`; decoded against the datasheet): register 0 `0x0c` (manual clock mode, 24-bit I2S, PW and RSTN clear), register 1 `0x03` (de-emphasis off, soft-mute on, normal speed), register 2 `0`, both attenuators `0xff`, then register 0 `0x0f` to release the part. After the second converter's registers it calls `mad_i2s_mute(ctx, 0)` (`0x2a88`), which writes register 1 again from the driver's copy with SMUTE clear (`0x02`).

Established (same object, `mad_set_rate` `0x2268`): on a change of rate, when the record's I2S-converter flag is set, the driver mutes through `mad_i2s_mute`, pulses MT `0x05` bit 7, writes register 0 `0x0c`, register 1 (`0x03` below 60000 Hz, `0x0b` below 120000 Hz, `0x13` from there up: normal, double and quad speed, mute set), register 2 `0`, the two attenuators from its copy and register 0 `0x0f`, then restores the previous mute state (`0x2368` to `0x23ec`, `0x2500`).

Established (public Linux `sound/pci/ice1712/revo.c` with `sound/i2c/other/ak4xxx-adda.c`, commit `db2ddb87143519e20a95aa36c60b36107b736a58`): the front DAC (chip address 1) is started with registers 0 to 4 = `0x0c`, `0x02`, `0x00`, `0x00`, `0x00`, then register 0 = `0x0f`. IRIX ends initialisation with the same register 1 value; the attenuators (registers 3 and 4) are `0x00` (mute) in Linux's table and `0xff` (0 dB) in IRIX, and Linux's mixer sets the attenuation later. `revo_set_rate_val` selects DFS (register 1 bits 4:3) 0 up to 48 kHz, 1 up to 96 kHz and 2 above, where IRIX switches at 60000 and 120000 Hz, the edges of the AKM ranges (datasheet p. 9); the two give the same DFS at all 15 rates in the IRIX driver's [rate table](../ice1724/README.md#converters-on-the-gpio-port-revolution-path). On a rate change Linux rewrites the converter only when DFS changes (register 0 `0x0c`, then `0x0f` and registers 1 to 4). The field meanings are established by the AK4381 datasheet (pp. 17 and 18); that these are the DM8's chips is inferred.

## Interrupts

Not applicable: the part has no interrupt output. Its only status outputs are the zero-detect pins DZFL and DZFR (datasheet pp. 2 and 13); how the DM8 connects them is unknown (see board wiring).

## DMA and descriptor formats

Not applicable: audio enters on a serial data pin (SDTI, with BICK and LRCK); the part has no bus master and no descriptors (datasheet p. 2).

## Byte order

Established (datasheet pp. 10 and 16): audio data are MSB first. The control frame is sixteen bits, MSB first: chip address (2 bits, fixed `01`), read/write bit (fixed 1, write only), register address (5 bits), data (8 bits). The part latches on the rising edge of CCLK and applies the write on the rising edge of CSN.

## Error behaviour

Established (datasheet pp. 9 and 16): a write while PDN is low or MCLK is absent is inhibited, and the port has no acknowledgement or read path to say so. Without MCLK, BICK and LRCK in normal operation the part may draw excess current and behave unpredictably. Click noise occurs at PDN and RSTN edges. Unknown: what a write to 05H to 1FH does, the datasheet only says it must not be done; would be settled by a bench write and read-back of the output, since the port has no read path (that test needs the owner's agreement for physical hardware). The QEMU model logs a guest error and drops such a write (inferred, no hardware basis); the same bench write would discriminate. Also unknown: what the part does with a frame of other than 16 clocks, a frame with the read bit clear, or a chip address other than `01`; the datasheet says only that the read command and chip address are not supported (p. 16). The QEMU model refuses and counts all three, an approximation, and the same bench setup settles them.

## Timing and ordering

Established (datasheet pp. 6 and 15): CCLK period at least 200 ns, CCLK high and low at least 80 ns, data setup and hold 40 ns, CSN high at least 150 ns, CSN fall to CCLK rise 50 ns and CCLK rise to CSN rise 50 ns; PDN pulse at least 150 ns. RSTN takes 3 to 4 sample periods to reset internal timing and 2 to 3 to release. Established: the IRIX bit-banging holds each clock phase for about 1 microsecond (see the ICE1724 page), which meets the 200 ns period.

## Revision differences

Unknown: whether other revisions of the AK4381 differ in registers or timing; the only datasheet held is MS0152-E-00 (2002/5). The datasheet names the AK4382A as pin compatible (p. 1) and says nothing about its registers. Would be settled by a later AKM datasheet revision or the DM8 part marking.

## Software expectations

IRIX `mad_dd.o` (IP35 build) treats the part as write-only serial chip 1: the register writes and the unmute under bring-up, an attenuator write per channel, and the soft-mute bit through `mad_i2s_mute`. Linux `revo.c` programs the same chip at address 1 on the same card family. Both are software expectations.

## Errata and driver workarounds

No erratum is published in the datasheet held. The IRIX driver rewrites the converter registers on each sample-rate change (ICE1724 page), which fits the datasheet's rule that a DFS change needs a reset.

## Board wiring

Established (public Linux Revolution 7.1 table and the IRIX driver, see [the ICE1724 page](../ice1724/README.md#gpio-pins-and-the-converter-bus)): the converter's serial clock is GPIO 1, data GPIO 3, chip select GPIO 5 (active low), mute GPIO 22. The front pair is probably on `PSDOUT0` ([DM8 page](../dm8/README.md#checks-against-the-controller-datasheet), inferred). Established (IRIX 6.5.30 IP35 `mad_dd.o`): the driver's bit writes drive GPIO 1, 3, 5, 6 and 22 and raise GPIO 4; the GPIO data write (`mad_gpio_write`, `0x2790`) is called only by `mad_gpio_write_bit` and `mad_gpio_deassert_cs`. Separately, `mad_set_eeprom` copies EEPROM bytes 16 to 18 into the whole GPIO data register during card setup (`0x3044`, `0x3068`). Inferred (Linux pin table): none of the bit-written lines is a power-down line. A line held only by the EEPROM value is not excluded; the DM8's EEPROM contents and board wiring would settle it. Inferred: PDN is on the controller's `PRST#` output, which the driver pulses through MT `0x05` bit 7 before it rewrites the registers on a rate change (`0x2324` to `0x236c`; [ICE1724 pins](../ice1724/README.md#gpio-pins-and-the-converter-bus)). A board schematic or continuity trace would settle it. Unknown: the DZF connections and the analog output stage on the DM8; would be settled by a board photograph or schematic.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | Not applicable: the part has no interrupt output; the zero-detect pins are the only status outputs |
| DMA and descriptor formats | Not applicable: audio arrives on a serial pin; the part has no bus master (datasheet p. 2) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | [Audio data and arithmetic](#audio-data-and-arithmetic) |
| algorithms | [Audio data and arithmetic](#audio-data-and-arithmetic) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at 31e299e75343 on 2026-12-24: 4 gaps fixed, 5 hardware-only, 4 model approximations listed below.

- A write to register 05H to 1FH is logged as a guest error and dropped; the datasheet says only not to write them.
- A frame other than 16 clocks, a frame with the read bit clear, or a chip address other than 01 is refused and counted; the datasheet says only that read and that chip address are not supported.
- PDN, PRST# and a missing MCLK do not inhibit writes or reset the registers, and the controller's soft reset leaves them; only a full device reset (system reset, or the D3hot to D0 transition) restores the defaults.
- The converter's analog behaviour (attenuation, soft mute, the mute line on GPIO 22, PW, RSTN, the rate fields) is not modelled; samples pass to the host unchanged.
