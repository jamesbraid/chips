# ad1843

The AD1843 serial-port codec used by the O2 MACE audio interface. Register numbers are the codec's own, not MACE byte offsets, and are reached through the MACE codec command register (devices/mace_audio/registers.toml, codec_control). Each register is 16 bits. Field masks follow the published register table; bits the table does not define are not listed.

Also known as: the O2's audio codec, the codec on the analog A/V module (the MACE audio interface's "AES/codec" side), the Lithium audio codec on the Visual Workstations (see [lithium audio](../lithium/audio.md)).

Source: Analog Devices AD1843 Serial-Port 16-Bit SoundComm Codec, REV.0 (1996): register pages 28-50 and the register summary on page 52. The PDF is not stored in this repository; the behaviour summary below was checked against the Library copy (pages 7 to 10 and 28).

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md).

## Pages

- [MACE audio interface and AD1843 codec](../mace_audio/mace-audio.md)

## Common questions, answered (O2 use)

All from [the MACE audio page](../mace_audio/mace-audio.md), analog routing section; ratings as there.

- **Which codec output pin reaches which O2 jack?** Inferred reading: headphone jack on HPOUT, internal speaker on MOUT, side RCA line out on LOUT1, rear 3.5 mm stereo jack on LOUT2 (a differential pair, so the board converts it). No held document names a pin on the board, so the circuit between pin and connector is **unknown**.
- **Which analog output do the O2 connectors drive, per the driver's routing?** DAC1's gain stage (register 9) feeds LOUT1, HPOUT and MOUT, so Headphone, Speaker and Line Out 1 share DAC1, with the mono and headphone mutes in register 8 bits 6:5. The Line Out 2 port is DAC2's gain and mute (register 10) feeding LOUT2. Software expectation from the IRIX driver, with the pin assignment from the data sheet's routing diagram (inferred).
- **Which clock generator does IRIX select for DAC1 and the ADCs?** The driver's start-up writes register 15 = `0x0d0a`: DAC2 uses generator 3, DAC1 generator 1, and both ADC channels generator 2 (software expectation, `a3_init_codec`); generator 1 sits in registers 16 to 18, generator 2 in 19 to 21 and generator 3 in 22 to 24. Linux selects differently.

## Behaviour summary

Pointers into the audio page for what the codec does; ratings are as stated there.

- **Reset and start-up.** A hardware reset or power-down returns registers 0 to 28 to the reset column of [the register reference](registers.md#registers) and blocks writes to registers 1 to 15, 25 and 27 until the converters leave power-down. INIT clears about 600 microseconds after reset release; leaving power-down takes about 470 ms (474 ms with an auto-calibration cycle). Established from the AD1843 REV.0 data sheet pages 10, 15, 28 to 50 and 52 as cited in [reset and startup](../mace_audio/mace-audio.md#reset-and-startup).
- **Interrupts.** The codec has no interrupt output: its pin descriptions list the serial interface (SCLK, SDFS, SDI, SDO, BM, CS, TSI, TSO, XCTL), the analog pins, clocks (CLKOUT, SYNC, CONV, BIT, XTAL), RESET, PWRDWN and PDMNFT, and none is an interrupt (established, AD1843 REV.0 pages 7 to 10). The O2 audio causes are raised by MACE from ring state, the volume buttons and the masked codec response word (established, MACE 2.0 specification pages 61 and 125, [interrupts](../mace_audio/mace-audio.md#interrupts)).
- **Errors.** The codec reports a DAC underrun and an ADC peak level in register 1 (reads clear them; a write of any value clears them too) with the flag-clearing rules in [power and register writes](../mace_audio/mace-audio.md#power-and-register-writes). The codec sees no DMA failure: a playback underrun at the MACE side is a fatal DMA state, not a codec event ([DMA rings](../mace_audio/mace-audio.md#dma-rings)).
- **Revision.** Register 0 bits 3:0 hold the revision, the first version of the part reads `0001`, and the register resets to `0xc001` (established, AD1843 REV.0 page 28). REV.0 is the data sheet's revision, not a stepping. Unknown: the stepping of the part fitted in an O2 and whether later steppings exist; settled by a read of register 0 from a running O2 (which needs the physical-test approval) or by an Analog Devices revision history, which the Library does not hold (searched).
- **Errata.** None held. The parts read of Linux `sound/mips/ad1843.c` (its field table and gain helpers) and OpenBSD `mavb.c` (its first 400 lines) carry no erratum comment (software expectation; the rest of those files was not read). Unknown: any silicon erratum; settled by an Analog Devices errata sheet for the AD1843 (a Library search for one found only the REV.0 data sheet).
- **Board wiring.** Output pin to jack mapping is the inferred reading under the common questions above and in [analog routing and levels](../mace_audio/mace-audio.md#analog-routing-and-levels); sync inputs and board photographs are in [codec topology](../mace_audio/mace-audio.md#codec-topology).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) |
| reset values | [Registers](registers.md#registers) (reset column) and [reset and startup](../mace_audio/mace-audio.md#reset-and-startup) |
| bring-up sequence | [Reset and startup](../mace_audio/mace-audio.md#reset-and-startup), [power and register writes](../mace_audio/mace-audio.md#power-and-register-writes) and the clock selection in [common questions](#common-questions-answered-o2-use) |
| interrupts | [Behaviour summary](#behaviour-summary): the codec has no interrupt pin; MACE audio causes are in [MACE audio interrupts](../mace_audio/mace-audio.md#interrupts) |
| DMA and descriptor formats | [Serial link](../mace_audio/mace-audio.md#serial-link): the codec is a serial slave of the MACE rings, its slots are 16 bits, and the rings and sample words are in [DMA rings](../mace_audio/mace-audio.md#dma-rings) |
| byte order | [Sample words in memory](../mace_audio/mace-audio.md#sample-words-in-memory) |
| error behaviour | [Behaviour summary](#behaviour-summary) and [power and register writes](../mace_audio/mace-audio.md#power-and-register-writes) |
| timing and ordering | [Serial link](../mace_audio/mace-audio.md#serial-link), [sample rates](../mace_audio/mace-audio.md#sample-rates) and [reset and startup](../mace_audio/mace-audio.md#reset-and-startup) |
| revision differences | Unknown: the stepping fitted in an O2 and whether later steppings differ (register 0 resets to revision 1, see the [behaviour summary](#behaviour-summary)); settled by a read of register 0 on a running O2 or the vendor revision history |
| software expectations | [Common questions](#common-questions-answered-o2-use) (IRIX start-up writes and routing) and [sources](../mace_audio/mace-audio.md#sources) |
| pixel formats and arithmetic | [PCM formats and law coding](../mace_audio/mace-audio.md#pcm-formats-and-law-coding) and [sample words](../mace_audio/mace-audio.md#sample-words-in-memory) (clipping rule) |
| algorithms | [Sample rates](../mace_audio/mace-audio.md#sample-rates), [digital ADC sources and filters](../mace_audio/mace-audio.md#digital-adc-sources-and-filters) and [analog routing and levels](../mace_audio/mace-audio.md#analog-routing-and-levels) |
| errata and driver workarounds | Unknown: no erratum sheet in the Library and the drivers read name no workaround (see the behaviour summary); settled by an Analog Devices errata sheet for the AD1843 |
| board wiring | [Analog routing and levels](../mace_audio/mace-audio.md#analog-routing-and-levels) and [codec topology](../mace_audio/mace-audio.md#codec-topology) |

Checklist: complete
