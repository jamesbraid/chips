# AKM AK5380 stereo ADC (DMediaPro DM8, unverified)

Also known as: the DM8's line and microphone input converter, AK5380VT (16-pin TSSOP).

Mode: **spec-backed** for the part (AKM datasheet MS0100-E-01, 2001/7, 18 pages; page numbers below are the printed ones); **no-spec** for the board: no shipped software touches this part and its presence on the DM8 is unverified.

- **Unknown, and no software dependency.** The DM8's line and microphone input converter. The IRIX driver has no register path
  for an input converter: the only converter writes go to the two DAC chips (see [../ice1724/README.md](../ice1724/README.md)),
  and the driver reports a fixed input gain range of zero (established, code read: IRIX 6.5.30 `mad_dd.o`, IP35 build: on the Revolution path `mad_create_interfaces`, `0x7d8`, attaches the parameter table at `.data+0x640`, whose line-in and microphone gain entries point at 80 zero bytes at `.data+0x3c0`; `mad_set_analog_in_if_params`, `0x1db8`, reaches only the AC'97 gain writer, never a converter write). The AK5380 is named for the board only by secondary reviews of the
  Revolution 7.1 (guru3d, iXBT Labs, xbitlabs), not by an SGI document or a shipped file, and nothing ties the DM8 to that
  exact board except the DAC and controller match. Treat the part number as a lead.
- Route that would settle it: a DM8 board photograph or the DM8 service parts list. The part's datasheet is already held, so the
  page below is complete for the part itself; only its presence on the board is open.

## Register map

Not applicable: the part has no control port and no registers. Its only configuration is two input pins: DIF (low MSB justified, high I2S) and TTL (low CMOS levels, high TTL levels), plus PDN (datasheet p. 3).

## Reset values

Established (datasheet p. 13): there are no registers. After PDN rises the converter runs an analog initialisation cycle of 4129 LRCK periods (86 ms at 48 kHz) during which SDTO outputs zero data; in power-down SDTO is low (p. 3) and VCOM is at analog ground.

## Bring-up sequence

Established (datasheet pp. 11 and 13): bring PDN low once after power-up, then release it. The part stays powered down until MCLK and LRCK arrive, and its internal timing then starts on a rising LRCK edge (falling in I2S mode); it needs 4129 LRCK periods before the data are valid. If the clocks stop, PDN must be driven low. No driver sequence applies: the part has no host interface and the IRIX driver has no write path to an input converter (see the ICE1724 page).

## Interrupts

Not applicable: the part has no interrupt output (pin list, datasheet p. 3).

## DMA and descriptor formats

Not applicable: the part is a serial data source (SDTO with SCLK and LRCK); it has no bus master or descriptors. The controller's capture DMA is on [the ICE1724 page](../ice1724/README.md#interleaved-and-stereo-dma).

## Byte order

Established (datasheet pp. 3 and 11): output is 24-bit two's complement, MSB first, clocked out on the falling edge of SCLK; DIF picks MSB justified or I2S. 24-bit output needs SCLK of at least 48 fs; a 16-bit mode exists at SCLK = 32 fs (p. 11). The left channel is sent while LRCK is high in MSB justified mode and while it is low in I2S mode, where data starts one SCLK after the LRCK edge (p. 12).

## Error behaviour

The part reports no error. Established (datasheet p. 11): without MCLK, SCLK and LRCK in normal operation it may draw excess current and misbehave, so the clocks must not be stopped while PDN is high. Output during initialisation is zeros, not an error (p. 13).

## Timing and ordering

Established (datasheet pp. 6 and 8 to 13): PDN pulse at least 150 ns; 4129 LRCK periods from PDN rising to valid data; SCLK period at least 160 ns; an SCLK rising edge must stay at least 30 ns from an LRCK edge (p. 9); group delay 27.6 sample periods.

## Revision differences

The datasheet states the differences from the AK5353, with which it is pin compatible (p. 2): S/(N+D) 96 dB against 84, dynamic range 106 dB against 96, analog supply 4.5 to 5.5 V against 2.7 to 5.5, input resistance 15 kohm against 60, and pin 3 a no-connect instead of VREF. No revision of the AK5380 itself is documented; unknown whether the DM8's marking is the AK5380 (see the first paragraph), which would be settled by a board photograph.

## Software expectations

None: no shipped software reads or writes this part, and the IRIX driver reports a fixed input gain range of zero (first paragraph).

## Audio data and arithmetic

Established (datasheet pp. 1, 5, 6, 11 and 15). The sampling rate is 4 kHz to 96 kHz (p. 1); the master clock is 256, 384, 512 or 768 fs up to 48 kHz and 256 or 384 fs up to 96 kHz, so a controller running one 128 fs clock at 176.4 or 192 kHz gives this part no valid capture data (inferred for the DM8: the IRIX driver sets the 128x master-clock bit for every rate of 120 kHz and above in `mad_set_rate`, `0x2268`, and snaps requests of 136200 Hz and above to 176400 or 192000, so the controller would run capture at those rates too; the driver was not seen to refuse them for capture, and no source states what the part outputs outside its rated clocks). The part samples at 64 fs and decimates; the output word is 24 bits, two's complement. A digital high-pass filter removes DC offset: -3 dB at 1 Hz (fs 48 kHz) or 2 Hz (96 kHz). The decimation filter passband is flat to 0.4479 fs (-0.005 dB), stopband from 0.552 fs at 80 dB, group delay 27.6 sample periods, zero group-delay distortion. The input range is nominally 0.6 times the analog supply, peak to peak, and inputs are single-ended biased to half supply through 15 kohm (48 kHz). Output is 24-bit data: the IRIX driver shifts each captured 32-bit word right by 8 in place (`mad_update_dev`, `0x117c` and `0x11dc`; see [the ICE1724 page](../ice1724/README.md)).

## Errata and driver workarounds

No erratum is published in the datasheet held, and there is no driver, hence no workaround.

## Board wiring

Unknown: how the DM8 wires DIF, TTL, PDN and the line and microphone inputs, and whether the part is fitted; would be settled by a board photograph, the DM8 service parts list or a schematic. The controller is expected to take its data on the capture data pin ([DM8 page](../dm8/README.md#checks-against-the-controller-datasheet)); the input range check there is inferred.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | Not applicable: the part has no control port or registers; DIF, TTL and PDN pins are its only controls (datasheet p. 3) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | Not applicable: the part has no interrupt output (datasheet p. 3) |
| DMA and descriptor formats | Not applicable: serial data source with no bus master; capture DMA is on [the ICE1724 page](../ice1724/README.md#interleaved-and-stereo-dma) |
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

Last read at c00fd4a6e64b on 2026-12-24: 6 gaps fixed, 3 hardware-only, 2 model approximations listed below.

- QEMU `sgi-dm8` has no ADC model: capture passes host samples straight through, with no 4129-period zero output, high-pass filter or group delay.
- QEMU captures at any programmed rate, including 176.4 and 192 kHz, which this part is not rated for.
