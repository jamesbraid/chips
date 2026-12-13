# ad1843

The AD1843 serial-port codec used by the O2 MACE audio interface. Register numbers are the codec's own, not MACE byte offsets, and are reached through the MACE codec command register (devices/mace_audio/registers.toml, codec_control). Each register is 16 bits. Field masks follow the published register table; bits the table does not define are not listed.

Also known as: the O2's audio codec, the codec on the analog A/V module (the MACE audio interface's "AES/codec" side), the Lithium audio codec on the Visual Workstations (see [lithium audio](../lithium/audio.md)).

Source: Analog Devices AD1843 Serial-Port 16-Bit SoundComm Codec, REV.0 (1996): register pages 28-50 and the register summary on page 52. The PDF is not stored in this repository, so these values were not re-checked against it here.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md).

## Pages

- [MACE audio interface and AD1843 codec](../mace_audio/mace-audio.md)

## Common questions, answered (O2 use)

All from [the MACE audio page](../mace_audio/mace-audio.md), analog routing section; ratings as there.

- **Which codec output pin reaches which O2 jack?** Inferred reading: headphone jack on HPOUT, internal speaker on MOUT, side RCA line out on LOUT1, rear 3.5 mm stereo jack on LOUT2 (a differential pair, so the board converts it). No held document names a pin on the board, so the circuit between pin and connector is **unknown**.
- **Which analog output do the O2 connectors drive, per the driver's routing?** DAC1's gain stage (register 9) feeds LOUT1, HPOUT and MOUT, so Headphone, Speaker and Line Out 1 share DAC1, with the mono and headphone mutes in register 8 bits 6:5. The Line Out 2 port is DAC2's gain and mute (register 10) feeding LOUT2. Software expectation from the IRIX driver, with the pin assignment from the data sheet's routing diagram (inferred).
- **Which clock generator does IRIX select for DAC1 and the ADCs?** The driver's start-up writes register 15 = `0x0d0a`: DAC2 uses generator 3, DAC1 generator 1, and both ADC channels generator 2 (software expectation, `a3_init_codec`); generator 1 sits in registers 16 to 18, generator 2 in 19 to 21 and generator 3 in 22 to 24. Linux selects differently.
