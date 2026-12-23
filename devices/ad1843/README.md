# ad1843

The AD1843 serial-port codec used by the O2 MACE audio interface. Register numbers are the codec's own, not MACE byte offsets, and are reached through the MACE codec command register (devices/mace_audio/registers.toml, codec_control). Each register is 16 bits. Field masks follow the published register table; bits the table does not define are not listed.

Also known as: the O2's audio codec, the codec on the analog A/V module (the MACE audio interface's "AES/codec" side), the Lithium audio codec on the Visual Workstations (see [lithium audio](../lithium/audio.md)).

Source: Analog Devices AD1843 Serial-Port 16-Bit SoundComm Codec, REV.0 (1996): register pages 28-50 and the register summary on page 52. The PDF is not stored in this repository; the behaviour summary below was checked against the Library copy (pages 7 to 10 and 28).

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md).

## Pages

- [MACE audio interface and AD1843 codec](../mace_audio/mace-audio.md)

## Common questions, answered (O2 use)

All from [the MACE audio page](../mace_audio/mace-audio.md), analog routing section; ratings as there.

- **Which codec output pin reaches which O2 jack?** Inferred reading: headphone jack on HPOUT, internal speaker on MOUT, side RCA line out on LOUT1, rear 3.5 mm stereo jack on LOUT2 (a differential pair, so the board converts it). No held document names a pin on the board, so the circuit between pin and connector is **unknown**; a schematic of the analog A/V module, or continuity from each codec output pin to its connector on a board, would settle it.
- **Which analog output do the O2 connectors drive, per the driver's routing?** DAC1's gain stage (register 9) feeds LOUT1, HPOUT and MOUT, so Headphone, Speaker and Line Out 1 share DAC1, with the mono and headphone mutes in register 8 bits 6:5. The Line Out 2 port is DAC2's gain and mute (register 10) feeding LOUT2. Established from the IRIX driver, with the pin assignment from the data sheet's routing diagram (inferred).
- **Which clock generator does IRIX select for DAC1 and the ADCs?** The driver's start-up writes register 15 = `0x0d0a`: DAC2 uses generator 3, DAC1 generator 1, and both ADC channels generator 2 (established, `a3_init_codec`; the data sheet's selector table prints code 1 twice on page 37, so the right-ADC choice is inferred from the left channel and the other selectors, as on [the MACE page](../mace_audio/mace-audio.md#sample-rates)); generator 1 sits in registers 16 to 18, generator 2 in 19 to 21 and generator 3 in 22 to 24. Linux selects differently: it puts DAC1 on generator 1, DAC2 on generator 2 and both ADC channels on generator 3, and never changes that (established, Linux `sound/mips/ad1843.c` initialisation). Both drivers write the same code into the left and right ADC fields (IRIX 2, Linux 3), which supports reading the right field as a copy of the left (inferred); the data sheet's duplicate print of code 1 stays unresolved without a clean copy of page 37.

## Behaviour summary

Pointers into the audio page for what the codec does; ratings are as stated there.

- **Reset and start-up.** A hardware reset (RESET or PWRDWN pin) returns registers 0 to 28 to the reset column of [the register reference](registers.md#registers), clears the calibration and blocks writes to registers 1 to 15, 25 and 27 until the converters leave power-down. The software power-down bit is narrower: it holds only registers 1 to 15, 25 and 27 at their reset values and rejects their writes, keeps the calibration, and leaves registers 16 to 24, 26 and 28 alone ([power and register writes](../mace_audio/mace-audio.md#power-and-register-writes); established, REV.0 pages 28 to 50). INIT clears usually within 400 to 800 microseconds after reset release, depending on the crystal circuit; leaving power-down takes about 470 ms (474 ms with an auto-calibration cycle). Established from the AD1843 REV.0 data sheet pages 10, 15, 28 to 50 and 52 as cited in [reset and startup](../mace_audio/mace-audio.md#reset-and-startup).
- **Reserved bits and the address field.** The register pages say to write 0 to every reserved bit of a control register for future compatibility; they give no read value for a reserved control-register bit and no effect for writing 1 (the status-word reserved bits are the ones the data sheet says read back as 0; REV.0 pages 22 to 25, 28 to 50). Unknown: what a control register returns for a reserved bit, and what a write of 1 does; settled by a write and read-back on a real codec. The control word carries a five-bit register address; MACE sends seven bits and the two above are reserved. What the codec does with a nonzero value there is unknown, settled by a command with address bit 5 or 6 set on a real codec. The QEMU model reads reserved bits as zero, logs a guest error when a write sets one, and drops an address of 32 or more; these are approximations (the model's `codec-registers` qtest pins the mask, not a hardware fact).
- **Command timing.** The data sheet says the command in slot 0 repeats every frame and a read or write returns the former contents in slot 1 of the following frame, so the codec side is a one-frame response (established, REV.0 serial interface text). It gives no latency inside the frame for when a write takes effect, and no delay from reset release to the codec-present bit MACE reports; the QEMU model chooses both (approximations). The PROM and IRIX, run in the emulator (not hardware), write register 26 about 100 to 170 microseconds after reset release, before the data sheet's 400 microsecond lower bound for INIT; the data sheet says control writes are blocked while INIT is set, so whether a real part accepts a write that early is unknown, settled by a write at that delay on a real O2. Unknown; a discriminating test is a write followed by the earliest read-back that sees it on a running O2, and a scope on the serial clock after reset release.
- **Clock and frame.** A 24.576 MHz crystal drives the part. As bus master it clocks SCLK at 12.288 MHz, or 16.384 MHz when SCF in register 26 is set. A frame is 32 slots, or 16 when FRS in register 26 is set, with one or two samples per frame sync to match (established, REV.0 serial-interface and master-mode timing text).
- **Interrupts.** The codec has no interrupt output: its pin descriptions list the serial interface (SCLK, SDFS, SDI, SDO, BM, CS, TSI, TSO, XCTL), the analog pins, clocks (CLKOUT, SYNC, CONV, BIT, XTAL), RESET, PWRDWN and PDMNFT, and none is an interrupt (established, AD1843 REV.0 pages 7 to 10). The O2 audio causes are raised by MACE from ring state, the volume buttons and the masked codec response word (established, MACE 2.0 specification pages 61 and 125, [interrupts](../mace_audio/mace-audio.md#interrupts)).
- **Errors.** The codec reports a DAC underrun and an ADC peak level in register 1 (reads clear them; a write of any value clears them too) with the flag-clearing rules in [power and register writes](../mace_audio/mace-audio.md#power-and-register-writes). The codec sees no DMA failure: a playback underrun at the MACE side is a fatal DMA state, not a codec event ([DMA rings](../mace_audio/mace-audio.md#dma-rings)).
- **Revision.** Register 0 bits 3:0 hold the revision, the first version of the part reads `0001`, and the register resets to `0xc001` (established, AD1843 REV.0 page 28). REV.0 is the data sheet's revision, not a stepping. A public OpenBSD 5.2-current boot capture of an O2 (NYCBUG dmesgd 2432) prints `AD1843 rev 1`, the driver's print of register 0 bits 3:0, so the part in that O2 reads revision code 1 (established for that machine). A public NetBSD capture (dmesgd 5290) prints "can't power up conversion resources" instead and no revision. Unknown: whether other O2 units or later steppings differ; settled by register 0 from another O2 or an Analog Devices revision history, which the Library does not hold (searched).
- **Errata.** None held. The parts read of Linux `sound/mips/ad1843.c` (its field table and gain helpers) and OpenBSD `mavb.c` (its first 400 lines) carry no erratum comment (established; the rest of those files was not read). Unknown: any silicon erratum; settled by an Analog Devices errata sheet for the AD1843 (a Library search for one found only the REV.0 data sheet).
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
| revision differences | Established revision code 1 on one O2 (public OpenBSD capture); unknown whether other units or later steppings differ, see the [behaviour summary](#behaviour-summary); settled by register 0 from another O2 or the vendor revision history |
| software expectations | [Common questions](#common-questions-answered-o2-use) (IRIX start-up writes and routing) and [sources](../mace_audio/mace-audio.md#sources) |
| pixel formats and arithmetic | [PCM formats and law coding](../mace_audio/mace-audio.md#pcm-formats-and-law-coding) and [sample words](../mace_audio/mace-audio.md#sample-words-in-memory) (clipping rule) |
| algorithms | [Sample rates](../mace_audio/mace-audio.md#sample-rates), [digital ADC sources and filters](../mace_audio/mace-audio.md#digital-adc-sources-and-filters) and [analog routing and levels](../mace_audio/mace-audio.md#analog-routing-and-levels) |
| errata and driver workarounds | Unknown: no erratum sheet in the Library and the drivers read name no workaround (see the behaviour summary); settled by an Analog Devices errata sheet for the AD1843 |
| board wiring | [Analog routing and levels](../mace_audio/mace-audio.md#analog-routing-and-levels) and [codec topology](../mace_audio/mace-audio.md#codec-topology) |

Checklist: complete

## Cold read

Last read at 333d1a3a9f61 on 2026-12-23: 1 gaps fixed, 5 hardware-only, 7 model approximations listed below. Partial: the IRIX start-up writes and the clock selector table on page 37 were taken from the existing page and not re-read; the Library copy of the data sheet was checked only for the serial clock, frame size and SCF/FRS text.

- A reserved control-register bit reads as zero and a write that sets one logs a guest error; the data sheet gives no read value or write effect.
- A control address of 32 or more is dropped and logs unimplemented; the data sheet does not say what the codec does.
- A command is latched once per frame, a write takes effect near the frame's end and a read returns a frame later; no frame-level timing is given.
- Codec presence rises a fixed delay after reset release; the data sheet gives none.
- INIT clears 400 µs after reset release, the lower bound of the page's 400 to 800 µs range.
- Power-up and power-down run for exactly 474 ms (470 ms without calibration) and 5 ms; the data sheet gives typical or maximum values.
- A reset pulse shorter than 100 ns is ignored; the data sheet is silent.
