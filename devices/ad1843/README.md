# ad1843

The AD1843 serial-port codec used by the O2 MACE audio interface. Register numbers are the codec's own, not MACE byte offsets, and are reached through the MACE codec command register (devices/mace_audio/registers.toml, codec_control). Each register is 16 bits. Field masks follow the published register table; bits the table does not define are not listed.

Also known as: the O2's audio codec, the codec on the analog A/V module (the MACE audio interface's "AES/codec" side), the Lithium audio codec on the Visual Workstations (see [lithium audio](../lithium/audio.md)).

Source: Analog Devices AD1843 Serial-Port 16-Bit SoundComm Codec, REV.0 (1996): register pages 28-50 and the register summary on page 52. The PDF is not stored in this repository; page numbers are those of the Library copy.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md).

## Pages

- [MACE audio interface and AD1843 codec](../mace_audio/mace-audio.md)

## Common questions, answered (O2 use)

All from [the MACE audio page](../mace_audio/mace-audio.md), analog routing section; ratings as there.

- **Which codec output pin reaches which O2 jack?** Inferred reading: headphone jack on HPOUT, internal speaker on MOUT, side RCA line out on LOUT1, rear 3.5 mm stereo jack on LOUT2 (a differential pair, so the board converts it). No held document names a pin on the board, so the circuit between pin and connector is **unknown**; a schematic of the analog A/V module, or continuity from each codec output pin to its connector on a board, would settle it.
- **Which analog output do the O2 connectors drive, per the driver's routing?** DAC1's gain stage (register 9) feeds LOUT1, HPOUT and MOUT, so Headphone, Speaker and Line Out 1 share DAC1, with the mono and headphone mutes in register 8 bits 6:5. The Line Out 2 port is DAC2's gain and mute (register 10) feeding LOUT2. Established from the IRIX driver, with the pin assignment from the data sheet's routing diagram (inferred).
- **Which clock generator does IRIX select for DAC1 and the ADCs?** The driver's start-up writes register 15 = `0x0d0a`: DAC2 uses generator 3, DAC1 generator 1, and both ADC channels generator 2 (established, `a3_init_codec`; the data sheet's selector table itself prints code 1 twice for the right ADC (page 37), so reading code 2 there as generator 2 is inferred from the left channel and the other selectors, as on [the MACE page](../mace_audio/mace-audio.md#sample-rates)); generator 1 sits in registers 16 to 18, generator 2 in 19 to 21 and generator 3 in 22 to 24. Linux selects differently: it puts DAC1 on generator 1, DAC2 on generator 2 and both ADC channels on generator 3, and never changes that (established, Linux `sound/mips/ad1843.c` initialisation). Both drivers write the same code into the left and right ADC fields (IRIX 2, Linux 3), which supports reading the right field as a copy of the left (inferred).

- **Does the PROM chime unmute the speaker and headphones?** Yes: its last codec write is register 8 = `0x8800`, clearing MNOM (bit 6) and HPOM (bit 5) (established, PROM 4.18; [every write in order](../mace_audio/mace-audio.md#prom-start-up-codec-writes)).
- **What do XCTL0, XCTL1 and SYNC1 to SYNC3 connect to?** SYNC1 takes video output horizontal sync, SYNC2 video input horizontal sync and SYNC3 an external source (inferred mapping of the MACE specification's table 36). The XCTL pins' wiring is unknown and O2 software leaves them low ([codec topology](../mace_audio/mace-audio.md#codec-topology)).
- **Which read gives hinv's codec revision?** A register 0 read 168 microseconds after reset release, before INIT is polled, so the printed number can be a stale response ([the revision hinv prints](../mace_audio/mace-audio.md#the-revision-hinv-prints)).

## Behaviour summary

Pointers into the audio page for what the codec does; ratings are as stated there.

- **Reset and start-up.** A hardware reset (RESET or PWRDWN pin) returns registers 0 to 28 to the reset column of [the register reference](registers.md#registers), clears the calibration, and sets INIT, which blocks writes to every control register until INIT clears (established, REV.0 page 28). Writes to registers 1 to 15, 25 and 27 stay blocked until the converters leave power-down. The software power-down bit is narrower: it holds only registers 1 to 15, 25 and 27 at their reset values and rejects their writes, keeps the calibration, and leaves registers 16 to 24, 26 and 28 alone ([power and register writes](../mace_audio/mace-audio.md#power-and-register-writes); established, REV.0 pages 28 to 50). INIT clears usually within 400 to 800 microseconds after reset release, depending on the crystal circuit; leaving power-down takes about 470 ms (474 ms with an auto-calibration cycle). Established from the AD1843 REV.0 data sheet pages 10, 15, 28 to 50 and 52 as cited in [reset and startup](../mace_audio/mace-audio.md#reset-and-startup).
- **Reserved bits and the address field.** The register pages say to write 0 to every reserved bit of a control register for future compatibility; they give no read value for a reserved control-register bit and no effect for writing 1 (the status-word reserved bits are the ones the data sheet says read back as 0; REV.0 pages 22 to 25, 28 to 50). Unknown: what a control register returns for a reserved bit, and what a write of 1 does; settled by a write and read-back on a real codec. The control word carries a five-bit register address; MACE sends seven bits and the two above are reserved. What the codec does with a nonzero value there is unknown, settled by a command with address bit 5 or 6 set on a real codec. The QEMU model reads reserved bits as zero, logs a guest error when a write sets one, and drops an address of 32 or more; these are approximations (the model's `codec-registers` qtest pins the mask, not a hardware fact).
- **Command timing.** The command in slot 0 repeats every frame. The addressed register's contents (for a write, the former contents) come back in slot 1 of the following frame, and a write takes effect when the codec's current round of six slots ends, unless a register says otherwise (established, REV.0 pages 21 and 22). What "following frame" means in 32-slot mode, where a frame holds two rounds, is unknown; a logic analyser on the serial link would settle it. No held source gives the delay from reset release to the codec-present bit MACE reports (unknown; the same capture would show it).
- **Writes during INIT.** A bus-master codec keeps its serial interface down while INIT is set (established, REV.0 page 54), yet the PROM and IRIX, run in the emulator, write register 26 about 100 to 170 microseconds after reset release, under the 400 microsecond typical lower bound. The IRIX driver does poll INIT first, but its first poll issues no command: its record of the address in flight starts at 0, the register being polled, so it waits only 84 microseconds after reset release and reads MACE's response register (`a3_init_codec` at `0xf44` to `0xf90` and `do_read_codec_reg` at `0x2770`, IRIX 6.5.30 `a3_dd.o`; established for the code). A codec still initialising has sent nothing back, and the last command before the reset was the attach code's read of register 0 (`0x48` to `0x70`), so the poll passes if the response register still holds a word with bit 15 clear; what it holds across a codec reset is unknown, settled by reading it during INIT on a real O2. The register 26 write then repeats every frame until the register 28 write replaces it, about 0.46 ms after reset release (the 84 microsecond poll wait, then 84 plus 294 microseconds of driver delay after the register 26 write), so a real part takes it if INIT clears before then (inferred). The PROM polls INIT too, sending the read command and taking the response 168 microseconds later ([PROM start-up codec writes](../mace_audio/mace-audio.md#prom-start-up-codec-writes)).
- **Clock and frame.** A 24.576 MHz crystal drives the part. As bus master it clocks SCLK at 12.288 MHz, or 16.384 MHz when SCF in register 26 is set. A frame is 32 slots, or 16 when FRS in register 26 is set, with one or two samples per frame sync to match (established, REV.0 serial-interface and master-mode timing text).
- **Interrupts.** The codec has no interrupt output: its pin descriptions list the serial interface (SCLK, SDFS, SDI, SDO, BM, CS, TSI, TSO, XCTL), the analog pins, clocks (CLKOUT, SYNC, CONV, BIT, XTAL), RESET, PWRDWN and PDMNFT, and none is an interrupt (established, AD1843 REV.0 pages 7 to 10). The O2 audio causes are raised by MACE from ring state, the volume buttons and the masked codec response word (established, MACE 2.0 specification pages 61 and 125, [interrupts](../mace_audio/mace-audio.md#interrupts)).
- **Errors.** The codec reports a DAC underrun and an ADC overrange level in register 1 (reads clear them; a write of any value clears them too) with the flag-clearing rules in [power and register writes](../mace_audio/mace-audio.md#power-and-register-writes). The codec sees no DMA failure: a playback underrun at the MACE side is a fatal DMA state, not a codec event ([DMA rings](../mace_audio/mace-audio.md#dma-rings)).
- **Revision.** Register 0 bits 3:0 hold the revision, the first version of the part reads `0001`, and the register resets to `0xc001` (established, AD1843 REV.0 page 28). REV.0 is the data sheet's revision, not a stepping. A public OpenBSD 5.2-current boot capture of an O2 (NYCBUG dmesgd 2432) prints `AD1843 rev 1`, the driver's print of register 0 bits 3:0, so the part in that O2 reads revision code 1 (established for that machine). A public NetBSD capture (dmesgd 5290) prints "can't power up conversion resources" instead and no revision. Unknown: whether other O2 units or later steppings differ; settled by register 0 from another O2 or an Analog Devices revision history, which the Library does not hold (searched).
- **Errata.** None held. Linux `sound/mips/ad1843.c` (at `db2ddb871435`) and the comments of OpenBSD `mavb.c` (revision 1.22) name no erratum (established). Unknown: any silicon erratum; settled by an Analog Devices errata sheet for the AD1843 (a Library search for one found only the REV.0 data sheet).
- **Board wiring.** The codec has three sync inputs, SYNC1 to SYNC3, and clock generator n locks only to SYNCn (established, REV.0 pages 9, 37, 40 and 43). Output pin to jack mapping is the inferred reading under the common questions above and in [analog routing and levels](../mace_audio/mace-audio.md#analog-routing-and-levels); sync inputs and board photographs are in [codec topology](../mace_audio/mace-audio.md#codec-topology).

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

Last read at b2da868a4cdb on 2026-12-24: 2 gaps fixed, 6 hardware-only, 10 model approximations listed below.

- A reserved control-register bit reads as zero and a write that sets one logs a guest error; the data sheet gives no read value or write effect.
- A control address of 32 or more is dropped and logs unimplemented; the data sheet does not say what the codec does.
- A register response comes back in the next six-slot round, 16 slots later in 32-slot mode; the data sheet says "following frame" (page 21) and does not say what that means when a frame holds two rounds. The QEMU manual page's "no frame-level timing" is wrong: page 21 gives it.
- The codec-present bit rises when the serial clock first runs after INIT clears (manual page); no held source gives the delay.
- INIT clears exactly 400 µs after reset release, the lower bound of the data sheet's 400 to 800 µs range.
- Power-up takes 470 ms, or 474 ms when an auto-calibration cycle runs, and power-down 5 ms, both exact; the data sheet gives typical or maximum values.
- A reset pulse shorter than 100 ns is ignored with a guest error; the data sheet requires 100 ns and says nothing of shorter pulses.
- A DAC gain change that never reaches a zero crossing times out after 384 conversion samples; page 14 gives that and page 33 gives 10 to 12 ms, which the MACE page leaves unknown.
- BIT code F gets the extra 200 Hz when P200 is set; the MACE audio page calls this unknown.
- A write that enables an unsupported rate, filter or mix combination is ignored with an unimplemented log; the data sheet does not describe the part's response.
