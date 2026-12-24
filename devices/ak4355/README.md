# AKM AK4355 six-channel DAC (DMediaPro DM8, inferred)

Also known as: the DM8's six-channel converter (centre, subwoofer and surround outputs), serial-control chip 2 of the Revolution 7.1 design, AK4355VF (28-pin VSOP).

Mode: **spec-backed** for the part (AKM datasheet below); **no-spec** for the board: the part is never named in any shipped file read here, so its presence on the DM8 is inferred.

- **Inferred.** Chip 2 of the DM8 driver's serial-control bus is an AK4355: serial chip address 3, registers 0 to 10, six
  attenuation registers (4 to 9), rate-dependent register 2 (values `0x0e`, `0x1e`, `0x2e`), chip select on GPIO bit 6
  (`mad_init_revolution`, `0x2b2c`; `mad_set_rate`, `0x2268`). The part name comes from the public Linux driver
  (`sound/pci/ice1712/revo.c`, Linux 7.2-rc7), which programs an AK4355 as chip address 3 on the board whose sub-device ID the IRIX
  driver tests for, so it is inferred. Bus protocol and values: [../ice1724/README.md](../ice1724/README.md).
- **Established (datasheet).** The fixed chip address of the AK4355's control frame is `11` (datasheet p. 17), the chip address 3 the driver uses for chip 2. That is consistent with the identity above; it does not show the DM8 carries an AK4355.
- Register fields, reset values and timing below come from the held datasheet (AKM AK4355, document MS0063-E-01, 2002/07, 24 pages; page numbers are the printed ones).

## Register map

Established (datasheet pp. 17 to 19). The control port is write-only; addresses 0BH to 1FH must not be written:

| Addr | Name | D7 | D6 | D5 | D4 | D3 | D2 | D1 | D0 |
|---|---|---|---|---|---|---|---|---|---|
| 00H | Control 1 | ACKS | SLOW | 0 | DZFE | DIF2 | DIF1 | DIF0 | RSTN |
| 01H | Control 2 | 0 | 0 | 0 | 0 | 0 | 0 | SMUTE | RSTN |
| 02H | Speed and power down | 0 | 0 | DFS1 | DFS0 | PW3 | PW2 | PW1 | RSTN |
| 03H | De-emphasis | 0 | 0 | 0 | 0 | 0 | 0 | DEM1 | DEM0 |
| 04H to 09H | ATT of LOUT1, ROUT1, LOUT2, ROUT2, LOUT3, ROUT3 | ATT7 to ATT0 | | | | | | | |
| 0AH | Control 3 | 0 | 0 | 0 | 0 | 0 | DZFB | ATS1 | ATS0 |

Three DACs, each fed by its own data pin (SDTI1 to SDTI3), give six channels. PW1 to PW3 power the DACs down individually. Attenuation is 0.5 dB per step from FFH (0 dB) down to 01H (-127 dB), 00H mute (p. 13, Table 9); ATS1 to ATS0 pick the transition speed: 7424, 1061 or 256 sample periods for a full-scale move (code 3 is listed reserved in Table 10, though the text gives it 256).

## Audio data and arithmetic

Established (datasheet pp. 10 to 14). Same five input formats as the AK4381 (16-bit LSB, 20-bit LSB, 24-bit MSB justified default, 24-bit I2S, 24-bit LSB), MSB first, two's complement, latched on the rising edge of BICK. The attenuator is logarithmic, 0.5 dB per step, and is independent of the soft-mute. The ATT registers act as FFH while RSTN is 0 and return to the written value when RSTN returns to 1 (there is no read path, so this is visible only on the analog output). This differs from the AK4381, whose attenuator is linear in amplitude (`20 log10(ATT / 255)`): a table that maps a level to attenuator data for one part does not suit the other. Established (IRIX 6.5.30 IP35 `mad_dd.o`, `mad_set_i2s_analog_gain` `0x1b84`): registers 4 to 9 take channels 3 to 8 (counting from 1) as the low byte of `kdsp_db_gain_to_regval` of the requested gain plus `0x9f`, and `0x00` (mute) for the driver's no-signal gain value (the most negative 64-bit integer). The level table `mad_revo_logtolin` ([ICE1724 page](../ice1724/README.md#converters-on-the-gpio-port-revolution-path)) feeds only chip 1. SMUTE attenuates the output to minus infinity over 1024 LRCK cycles and ramps it back to 0 dB over the same time on release; a clear inside that window cuts the ramp short (established, datasheet p. 14).

## Reset values

Established (datasheet pp. 18 and 19): PDN low sets 00H = `0x95` (ACKS 1, DIF `010`, DZFE 1, RSTN 1), 01H = `0x01`, 02H = `0x0f` (all three DACs powered, normal speed, RSTN 1), 03H = `0x01` (de-emphasis off), 04H to 09H = `0xff`, 0AH = `0x00`. RSTN low does not initialise the registers (p. 17), except that the attenuators act as FFH while it is low (p. 13).

## Bring-up sequence

Established (datasheet pp. 10, 15 and 17): reset by PDN low once at power-up after MCLK, LRCK and BICK are present; the part stays in power-down until MCLK and LRCK arrive; writes are inhibited while PDN is low or MCLK is absent; a change of MCLK ratio or DFS needs a reset by PDN or RSTN.

Established (IRIX 6.5.30 IP35 `mad_dd.o`, `mad_init_revolution` `0x2b2c`; fields decoded against datasheet pp. 18 and 19): register 1 `0x02` (soft-mute, RSTN clear), register 0 `0x06` (manual clock mode, 24-bit I2S, zero detect off), register 2 `0x0e` (three DACs powered, normal speed), register 3 `0x01`, the six attenuators `0xff`, register 0AH `0`, then register 1 `0x03` (RSTN set, still muted). It then calls `mad_i2s_mute(ctx, 0)` (`0x2a88`), which writes register 1 `0x01` (un-reset, unmuted), and drives GPIO 22 high. The public Linux table `inits_ak4355` (`sound/i2c/other/ak4xxx-adda.c`, Linux commit `db2ddb871435`) has the same order, with the attenuators muted (`0x00`) and the last register-1 write `0x01` (un-reset and unmute); its comments call registers 0 and 2 "RSTN#=0" and register 1 the un-reset.

## Interrupts

Not applicable: the part has no interrupt output. Its one status output is DZF, set after all channels have had zero input for 8192 LRCK cycles (datasheet p. 14); its board connection is unknown.

## DMA and descriptor formats

Not applicable: audio enters on three serial data pins; the part has no bus master (datasheet p. 2).

## Byte order

Established (datasheet pp. 11 and 17): audio is MSB first. The control frame is sixteen bits, MSB first: chip address (2 bits, fixed `11`), read/write bit (fixed 1, write only), register address (5 bits), data (8 bits), latched on the rising edge of CCLK and applied at the rising edge of CSN.

## Error behaviour

Established (datasheet pp. 15 and 17): writes while PDN is low or MCLK is absent are inhibited, and the port has no acknowledgement or read path to say so. Click noise occurs at PDN, RSTN and PW edges. Unknown: what a write to 0BH to 1FH does; the datasheet only says not to write them. The QEMU model logs a guest error and drops such a write (inferred, no hardware basis); a bench write to 0BH to 1FH with a read of the analog outputs and DZF would discriminate. Also unknown: what the part does with a frame of other than 16 clocks, a frame with the read bit clear, or a chip address other than `11`. The datasheet says only that the read command and chip address are not supported (p. 17). The QEMU model refuses and counts all three, which is inferred; the same bench setup settles them.

## Timing and ordering

Established (datasheet p. 6 and pp. 16 and 17): CCLK period at least 200 ns, CSN high at least 150 ns, PDN pulse at least 150 ns; RSTN takes 3 to 4 sample periods to reset internal timing and 2 to 3 to release; ATT transition times above. DZF goes high while RSTN is 0. After RSTN rises, with non-zero input, DZF falls 4 to 5 LRCK later per the zero-detect text (p. 14), but the reset figure says 2 sample periods (p. 16, Figure 7 note 5); the datasheet disagrees with itself and a DZF trace on a bench part would settle it.

Unknown: whether the RSTN bit in registers 00H, 01H and 02H is one bit or three; the datasheet lists a separate RSTN in each and does not say. The driver writes registers 0 and 2 with RSTN clear (`0x06`, `0x0e`) and register 1 with RSTN set last, and the rate values the driver later writes to register 2 (`0x0e`, `0x1e`, `0x2e`) also have bit 0 clear. If both drivers run correctly on a real board, the three bits are not simply ANDed (inferred; no source held shows either driver working on a DM8 or Revolution board). Whether they alias one bit or only register 1's counts is not stated. Would be settled by a bench test: write each RSTN alone and watch DZF.

## Revision differences

Unknown: whether other revisions of the AK4355 differ; the only datasheet held is MS0063-E-01 (2002/07) and a Library search found no other AK4355 revision. Would be settled by another AKM datasheet revision (a later one would list changes) or the DM8 part marking.

## Software expectations

Established (IRIX 6.5.30 IP35 `mad_dd.o`). The driver treats the part as write-only serial chip 2 and runs the sequence above at init. On a change of sample rate `mad_set_rate` (`0x2268`), when the record's I2S-converter flag is set, mutes through `mad_i2s_mute`, pulses MT `0x05` bit 7, and rewrites every converter register: register 1 `0x02`, 0 `0x06`, 2, 3 `0x01`, 4 to 9 from the shadow table, `0x0a` `0x00`, register 1 `0x03`, then restores the previous mute state. Register 2 is `0x0e` below 60000 Hz (normal speed), `0x1e` below 120000 Hz (double) and `0x2e` from there up (quad), decoded against datasheet p. 19 (`0x241c` to `0x2440`).

## Errata and driver workarounds

No erratum is published in the datasheet held. The IRIX driver rewrites the converter registers on each sample-rate change ([software expectations](#software-expectations)), matching the datasheet's reset-on-DFS-change rule.

## Board wiring

Established ([ICE1724 page](../ice1724/README.md#gpio-pins-and-the-converter-bus)): serial clock GPIO 1, data GPIO 3, chip select GPIO 6 (active low), mute GPIO 22. The three data pairs are probably on `PSDOUT1` to `PSDOUT3` ([DM8 page](../dm8/README.md#checks-against-the-controller-datasheet), inferred). Established (IRIX 6.5.30 IP35 `mad_dd.o`): `mad_set_eeprom` (`0x2f54`) loads the whole GPIO data word at attach; later writes go through `mad_gpio_write` (`0x2790`), called only by `mad_gpio_write_bit` and `mad_gpio_deassert_cs`, which between them drive bits 1, 3, 5, 6 and 22 and raise bit 4. Inferred: the driver toggles no GPIO as a power-down line, and PDN is on the controller's `PRST#` output, which the driver pulses through MT `0x05` bit 7 before it rewrites the registers on a rate change (`0x2324` to `0x236c`; [ICE1724 pins](../ice1724/README.md#gpio-pins-and-the-converter-bus)). A board schematic or continuity trace would settle it. Unknown: the DZF connection and the output stage; would be settled by a board photograph or schematic.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | Not applicable: the part has no interrupt output; DZF is its only status output |
| DMA and descriptor formats | Not applicable: audio arrives on serial pins; the part has no bus master (datasheet p. 2) |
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

Last read at 31e299e75343 on 2026-12-24: 5 gaps fixed, 5 hardware-only, 4 model approximations listed below.

- A write to register 0BH to 1FH is logged as a guest error and dropped; the datasheet says only not to write them.
- A frame other than 16 clocks, a frame with the read bit clear, or a chip address other than 11 is refused and counted; the datasheet says only that read and that chip address are not supported.
- The converter's analog behaviour (attenuation, soft mute, the mute line on GPIO 22, RSTN, the rate fields) is not modelled; samples pass to the host unchanged.
- PDN is ignored: the MT `0x05` bit 7 pulse does not return the converter registers to their defaults.
