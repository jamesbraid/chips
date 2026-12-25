# HAL1: the Indigo's audio converter and digital-audio logic

The audio hardware of the SGI Indigo (R3000 board IP12 and R4000 board IP20) is a Motorola DSP56001 with 32K words of static RAM,
both hung off the first peripheral controller ([HPC1](../hpc1/README.md)), plus a custom gate array that holds the analogue
converters' control, the digital-audio (AES/EBU class) receiver and transmitter interface, a sample clock selector and a small
interrupt block. The R4000 PROM calls that gate array **HAL1** (the identifier string of its audio configuration node, and the
`hinv` label is "Iris Audio Processor"); the IRIX diagnostics that drive it call it the Actel part. Labels as in
[AGENTS.md](../../AGENTS.md): **established**, **inferred**, **unknown**. No hardware specification of HAL1 is held, so what a program stores to it (tagged **[PROM]** or **[source]** below) is **established**; only the DSP56001 manual and the IP12 board schematic establish hardware facts here. The host side of the whole block is on
[the audio platform page](../../platforms/ip20/audio.md); the registers of the DSP-facing interface are in
[registers.md](registers.md) and [registers.toml](registers.toml).

Also known as: HAL1, AUD1 (the later gate-array revision), the Actel A1020 glue logic (U22 on the IP12 board), the Iris Audio Processor (the `hinv` label), and, with its DSP, "HDSP" (the IRIX `hdsp` driver's name for the DSP56001 block on the first peripheral controller).

## Common questions, answered

Short answers; the evidence is on the linked pages. Labels as above.

| Question | Answer |
|---|---|
| Are the DSP56001 interrupt-priority fields right: SSI at bits 13:12, SCI at 15:14, so `0xb009` is IRQA and IRQB level 0, SCI level 1, SSI level 2? Is the manual held? | Yes. IRQA is bits 2:0, IRQB 5:3, host port 11:10, SSI 13:12 and SCI 15:14. The host port, SSI and SCI fields are two bits: 00 off, 01 level 0, 10 level 1, 11 level 2. The IRQA and IRQB fields are three bits: the low two carry that same level code and the top bit (bit 2 for IRQA, bit 5 for IRQB) picks the trigger, 0 level-sensitive and 1 negative-edge (manual as cited, not re-read for this edit). So `0xb009` is IRQA and IRQB at level 0 and level-sensitive (`001` in each field), SCI level 1, SSI level 2. **Established** from the DSP56000/56001 User's Manual (1990, section 8.2.2.1), which is held and cited, and from the published diagnostics' constants. [IP20 DSP56001 page](../../platforms/ip20/audio-dsp56001.md) |
| What do folded DMA packing, `$ffea`, the `$ffed` burst value, misc bits 1 and 2 and HAL1 interrupt-enable bit 4 do? | **Unknown** for all five; no shipped or published software depends on them. Folded mode is selected by nothing (header text only: a pair of 24-bit words per 32-bit word); `$ffea` = `$61` or `$3e1` marks the end-of-DMA and handshake sources edge sensing (bits 8 and 9 unknown); `$ffed` = `$4100` is a workaround value for an HPC1 bug that reads back what was written; misc bits 1 and 2 force and set the polarity of IRQA per the header (never set by any program); interrupt-enable bit 4 is never set. A model should store the bits and refuse or log use. Settled by the HPC1 specification or the bug record. [Microcode page, folded DMA section](../../platforms/ip20/audio-microcode.md) |
| Does the microcode's start-up poll need real AES block timing (4 ms, 192 frames), and what are the true clock rates? | No. The start-up uses the internal 48 kHz transmit clock and only needs each of two events (transmit block, transmit non-audio) to appear at some time after register 8 is cleared with `$1f`; any cadence works, and the event must be raisable again afterwards. The 192-frame block length is not stated for HAL1 (**unknown**: the AES3 channel-status block is 192 frames, which makes a 4 ms block at 48 kHz, **inferred** as the part's block, but no program times it; a scope capture of the transmit-block event against the sample clock, or the gate array's documentation, would settle it). The two oscillators on the IP12 board are 22.5792 MHz and 24.576 MHz (sheet readings). [Microcode page, start-up poll](../../platforms/ip20/audio-microcode.md) |
| Does the PROM chime table assume 44.1 kHz, or fall back to the 44.1 kHz crystal when `tx_ctl` selects AES receive with no digital input? | The table is a 48 kHz table (each increment is `f * 256 / 48000`; at 44.1 kHz the notes are 146.7 cents flat). The PROM writes `tx_ctl = 0x8d`: go, clock source 3 (AES receiver), no scale, no divide, plus bit 7; the 44.1 kHz crystal would be `0x85`. What clock source 3 gives with nothing on the AES input is **unknown**; a model should use 48 kHz as **inferred**. Settled by a recording of a real Indigo power-on chime (1.745 s long at 48 kHz). [Microcode page, clocks and timing](../../platforms/ip20/audio-microcode.md) |
| Which board carries audio on IP12, and where is the revision read? | On the Indigo, the IP12 CPU board itself (DSP56001, three 32K x 8 RAMs, Actel A1020 gate array, drawn on schematic sheets 29 to 36); no option board. The Personal IRIS 4D/30 and 4D/35 need an optional daughterboard for audio ([board wiring](#board-wiring)). The revision is not an HPC1 register: the PROM runs the DSP program, which reads gate-array register 5 and publishes it in DSP SRAM word 1 (`0x1fbe0004`); bit 7 set means no audio, otherwise the low byte is the revision. HPC1 `+0x5f` is in the peripheral-bus self-test. [IP12 audio page](../../platforms/ip12/audio.md) |
| Is the IP12 Rev C PROM's DSP program the IP20 PROM's? | Yes: the 396 program words and 80 table pairs (2224 bytes, sha256 `8f969d80...`) are the same in the IP12 Rev C and Rev D PROMs and the IP20 4.0.5D and 4.0.5G PROMs. The 4D/35 PROM's table differs by six words (no write to register 6). [IP12 audio page](../../platforms/ip12/audio.md) |
| How does the IRIX 5.3 `hdsp` driver differ between IP12 and IP20? | It does not, in any access: the same registers `+0x180` to `+0x1b4`, the same `+0x1b0` stores (9 at attach, 9 in two ioctl cases, 8 to boot), the same handshake and vector 12 with mask 6. Only instruction scheduling and `.bss` base differ. It does not read the board revision; it takes it from the PROM's node. [IP12 audio page](../../platforms/ip12/audio.md) |
| Which board gives audio revision 3 and which 10? | **Inferred** that 3 is the HAL1 gate array of the first (-003) assembly and 10 the later AUD1 part (and the R4000 board always AUD1). No behaviour difference between them is known. The final identification is **unknown**: no shipped binary, specification or capture decides it. [IP12 audio page](../../platforms/ip12/audio.md) |
| What do schematic sheets 29 to 36 show? | SSI clock and frame syncs come from the gate array (all six SSI pins go only to it); the DSP runs from a 40 MHz oscillator divided by two (20 MHz); converters are AD7118 + CS5336 in, YM3434 + AD1864 out, YM3436/YM3437 AES/EBU, AD7528 headphone gain; port B is wired as on IP20 for data bits 7:0 and write/read strobes, with five address lines (the IP20 programs use four). [IP12 audio page, audio sheets](../../platforms/ip12/audio.md) |
| Does a board with no audio part read bit 7 set in SRAM word 1? | **Inferred** yes: a comment in the public PROM audio probe source says the unconnected pins float high, and a Personal IRIS 4D/35 without the audio option lists no audio ([board wiring](#board-wiring)). |

## It is not a bus device

HAL1 has no address on the MIPS or GIO bus. The DSP56001 reaches it through its **port B** pins (15 general-purpose pins, which the
DSP programs for output) and its **SSI** serial port (the sample path). The MIPS never touches it: it loads a DSP program, starts
the DSP, and the DSP program drives the part. Every register fact below is therefore a fact about **what a DSP program stores to
port B**, learned from two DSP programs that touch it: the PROM's boot-tune program (shipped in both IP20 PROMs) and the public IRIX audio
diagnostic (the audio diagnostic DSP program; the other public DSP diagnostic only exercises the HPC1, the serial controllers and the clock).
**Basis tags** used below: **[PROM]** read in the shipped PROM table; **[source]** stated by the public 6.5.7 files; **[lod]** read in the shipped IRIX microcode `hdsp.lod`
(see [the microcode page](../../platforms/ip20/audio-microcode.md#hal1-as-the-microcode-drives-it)); an untagged established fact is **[PROM]** and also in the source. A **[source]** fact is established. The audio diagnostic's DSP program also ships compiled, in the data of the 6.5 `ide.IP20` ("SGI Version 6.5 IP20 IDE field Apr 29, 1998", sha256 `5ede622e...4fea0`, program table at `0xa85e2b10`), so the interrupt enable, clear, force and status-read stores tagged **[source]** below are also read in a shipped binary (**established**); the "no shipped binary" notes in [the register files](registers.md) predate this reading, and their open question on what a zero status write forces predates [the inference below](#interrupts). **No HAL1 specification, schematic or data sheet is held.** What a given register value does is
read from the call order, the surrounding stores and the programs' own comments, never from the part's documentation. A model of
the part is a model of that observed contract; anything the programs never exercise is unknown.

## How software reaches the registers

A cycle is a store (or load) of port B's data register `x:$ffe4`, with the pins' direction in `x:$ffe2`:

| Port B bits | Use | Label |
|---|---|---|
| 7:0 | data byte (output on a write, input on a read) | established **[PROM]** |
| 11:8 | register index 0 to 12 used | established **[PROM]** (5, 6, 2, 9, 10, 12); 0, 1, 3, 7, 8, 11 **[source]** and **[lod]** |
| 13 | read strobe, idle high, taken low for a read | established **[PROM]** (the read word has it low) |
| 14 | write strobe, idle high; a write stores the word three times, strobe set, clear, set | established **[PROM]** (every write triple in the table) |
| 12 | never set by any word; on the R3000 board it is wired as a fifth register-address line to the gate array (drawing, [IP12 audio page](../../platforms/ip12/audio.md#the-audio-sheets-of-the-hp-1-schematic)), so whether the part decodes it is unknown | established (absence in the programs); established (the wiring, from the schematic) |
| 15 | not a port B pin (the DSP's port B has 15 pins, bits 14:0) | established (DSP56001 manual) |

`x:$ffe0` (port B control) is set to 0, which makes all pins general-purpose I/O (DSP56001 manual, port B). **[PROM]** The direction register
is `0x7fff` for a write cycle (all outputs) and `0x7f00` for a read cycle (low byte input), restored to `0x7fff` after the read.
The register file and its observed values are in [registers.md](registers.md). Reads are used for exactly three things:
the revision key (index 5, **[PROM]**; **[lod]** reads it once and discards it), the interrupt status (index 8, **[source]** and **[lod]**) and received non-audio data (index 3, **[source]** and **[lod]**).

**Register 3, received non-audio data** (established, diagnostic and microcode): an 8-bit read-only byte with no valid bit read. The diagnostic reads it once after each receive non-audio interrupt, thirteen interrupts in a row, and stores each byte; the microcode reads it four times per block from its handler. Byte order within a block, and what the register returns with no digital input, are **unknown** (a model that returns 0 and logs the read is **inferred**; a read after each non-audio interrupt that returns the same byte twice would discriminate).

**Bits of the other writable registers** (all **[PROM]** or **[source]** values, meaning **inferred**; the full list is [registers.md](registers.md)):

| Index | Name | Bits seen |
|---|---|---|
| 2 | `aes_ctl` | bit 4 set in every "unreset and go" value (`0x17`, `0x1f`, `0x5f`), clear in "unreset, no go" (`0x07`); bit 2 set in every value the programs call unreset (`0x07`, `0x17`, `0x1f`, `0x5f`) and clear in the two called reset (`0x00`, `0x01`); bits 3 and 6 appear only in diagnostic test variants. The microcode writes 6 then 7 |
| 6 | `sim` | written `0x00` once by the PROM program, whose comment calls it a simulation register; nothing else is ever written |
| 9 | `adc_ctl` | bit 0 enables the A/D converter; bits 6:1 are the rate field (same layout as register 10's) |
| 12 | `nonaudio_type` | bits 1:0 select the transmit non-audio data type (0 channel status, 1 user, 2 general), bit 6 pulses the sample-address clock reset |

What a bit does inside the part beyond those names is **unknown**; an emulator without a DSP core may store all four registers and give them no effect.

## The sample path (SSI) and converters

The DSP's SSI pins are made the serial port by writing `0x01f8` to the port C control register (`x:$ffe1`; PC8 to PC3 as the six
SSI pins). The programs configure SSI control register A as `0x6000`: word length bits `11` (**24-bit words**, DSP56001 manual
11.3.2.1.3), no prescaler, divide ratio one. Control register B is `0x0100` while transfer is off and `0x3100` to run: bit 12
(transmit enable) and bit 13 (receive enable) set, frame-sync length bit 8 set, clock-direction bit 5 clear (the SSI takes its bit
clock from the outside, i.e. from HAL1), asynchronous mode. **Established [PROM]** for the values (all of them are in the shipped table). The bit decode follows the DSP56001 manual
(11.3.2.1 and 11.3.2.2) and was checked in review: WL = 11, TE and RE set, FSL bit 8, SCKD and SYN clear: established for the manual. That the
bit clock then comes from HAL1 is **inferred**, since no HAL1 document says what the external clock is. The PROM program also writes the DSP's
operating mode register with 6 (mode 2, data ROM on) before touching port B.

The transmit and receive ready flags in the SSI status register (`x:$ffee` bits 6 and 7) are polled; a stereo frame is two
24-bit words, left then right, in both directions. The headphone and speaker gain converters are not behind HAL1: they are
the two registers at DSP addresses `y:$fffc` (left) and `y:$fffd` (right). The DSP program writes both (established);
that they are the two converters the PROM's host code clears at `HPC1+0xd30` and `+0xd34` is **inferred** from the
[HPC1 page](../hpc1/README.md)'s reading of that block as the headphone gain converters, not shown by any binary.

What the converters themselves are (codec parts, ADC and DAC part numbers, the digital transceiver part) is **unknown**: no part
number is named in any held software. The diagnostics call the digital input and output "AES" and an on-board 48 kHz clock; the
audio parameter header lists line, microphone and digital inputs, stereo analogue output, and a default sample rate of 48 kHz.

The input gain index attenuates: each step up takes 1.5 dB off, over 45 indices (0 to 44), established from the diagnostic's tables ([registers.md](registers.md#register-adc_left)). The headphone and speaker level written at `y:$fffc` and `y:$fffd` is linear in an 8-bit value, 128 nominal ([microcode page](../../platforms/ip20/audio-microcode.md#converters-and-gain)).

## What the PROM does with it

On IP20 the PROM loads a short DSP program (a four-voice tone generator that plays the power-on chime, and a probe that reads the
revision key) through the HPC1 DSP SRAM window. On reaching its first instruction the program configures port B, sets the SSI
up, writes registers 6, 2, 9, 10 and 12 once each (values in [registers.md](registers.md)), reads register 5 and publishes the byte
for the PROM in SRAM word 1. Details, the pass criterion and what a minimal model must do are in
[the audio platform page](../../platforms/ip20/audio.md#what-the-prom-does).

## What a model of HAL1 needs

- **For the PROM check and IRIX attach (no sound):** nothing of HAL1 itself, because there is no DSP core to drive it. A model of the
  HPC1 DSP window that answers the PROM's run handshake (SRAM word 0 becomes 1 or 2, word 1 is a revision byte below `0x80`) never
  consults HAL1. See the platform page for what IRIX's driver needs beyond that: this is **unknown**.
- **With a DSP56001 core executing real microcode:** register index 5 must read a value with bit 7 clear (present), register 8 must
  report and clear the five interrupt sources (with the IRQB output raised to the DSP), registers 2, 9 and 10 gate the receive and
  transmit sides and must change the SSI ready flags the programs poll (the diagnostics time out if the ready flags never rise), and
  the sample clock must come from this part (SSI clock input). The IRIX microcode is held and decoded ([microcode page](../../platforms/ip20/audio-microcode.md#hal1-as-the-microcode-drives-it)); beyond the above it needs a
  transmit-block event (status bit 2 reading 0) after the transmitter starts, because its start-up loop polls for it, then a transmit non-audio event (bit 3), and it reads register 5 once and discards the value. The polls have no timeout and need no particular timing or clock
  rate ([the microcode page](../../platforms/ip20/audio-microcode.md#the-start-up-poll-and-the-transmit-rate) also has the transmit rate decode).

## What the production microcode adds

`hdsp.lod`, the IRIX microcode, is a fourth program that drives this part and the only one that runs while IRIX is up. Compared with the PROM program it writes `tx_ctl` = 1
(internal 48 kHz clock) at start-up rather than `0x8d`, sets `aes_ctl` to 6 then 7, `adc_left` to `0x32` and `adc_right` to `0x30`, and then runs a transmit-block and transmit
non-audio sequence. Its start-up order is on the microcode page: registers 6, 2 (value 6), 9, 10 and 12 written 0, registers 0 and 1 written `0x32` and `0x30`, register 5 read and discarded, then after the SSI is set up registers 2 = 7, 9 = 1, 10 = 1 and 8 = `0x1f`, a poll of status bit 2 then bit 3 (acknowledged with `0x18`) around the non-audio data bytes, and register 7 = 2 last. Its interrupt handling reads as active low on the status and acknowledged by writing ones, and `int_enable` as active low as well (both **inferred**: the microcode and the diagnostic agree, nothing documents the part). The rate fields of registers 9 and 10 are the `HDSP_RATE_*` fields of the
shipped `hdsp.h`. The input gain index is 1.5 dB per step (the shipped diagnostic names an AD7118). Details, with evidence and what a qtest can discriminate, are on the
[microcode page](../../platforms/ip20/audio-microcode.md); the host-to-DSP command words that select these values are on the [ring page](../../platforms/ip20/audio-rings.md).

## Short answers to the usual questions

Also searched as "Actel A1020", "AUD1", "hdsp.lod", "HDSP", "Iris Audio Processor" and "DSP56001 audio". Each answer below links the page that holds the derivation.

- **Command and reply words, head, tail, request and fill point.** Every control-ring command starts with its length in words then its command number, and every reply the same; the host produces on the command ring and the DSP on the reply ring, each side writes its data first and then stores its own index, and the DSP raises the host interrupt when the request word is non-zero and the free or queued measure falls below the fill point. Word layouts for commands 4, 5 and 7 and the update rules are on [the ring page](../../platforms/ip20/audio-rings.md#who-moves-which-index) (established, from the microcode and the 6.5 and 5.3 host drivers).
- **What `hdsp.lod` stores to HAL1, and the interrupt polarities.** `tx_ctl` 1, `aes_ctl` 6 then 7, `adc_left` `0x32`, `adc_right` `0x30`, then rate registers 9 and 10 from the client's rate (see above and [the microcode page](../../platforms/ip20/audio-microcode.md)). Interrupt status reads 0 for a pending source and is cleared by writing ones; `int_enable` is also active low. Both are **inferred** (no part document is held; the microcode and the audio diagnostic agree).
- **Clock for `tx_ctl` = `0x8d`.** Bits 3:2 = 3 select the AES receiver as the sample-clock source, bit 0 starts the transmitter. The rate that source delivers with no digital input is **unknown**; the chime tune is written for 48 kHz ([clocks section](../../platforms/ip20/audio-microcode.md#clocks-and-timing)). The production microcode uses `tx_ctl` = 1, the internal 48 kHz source.
- **Converters, word alignment and gain law.** R3000 board (schematic read): AD7118 input attenuators (1.5 dB per step, 45 steps), CS5336 ADC, YM3434 filter feeding an AD1864 DAC, YM3436 receiver, YM3437 transmitter, and one AD7528 dual multiplying DAC for headphone and speaker level (headphone gain is linear in an 8-bit value, 128 nominal). On the SSI a stereo frame is two 24-bit words, left then right. The R4000 board's converters are **unknown** (no schematic held). See [the converters section](../../platforms/ip20/audio-microcode.md#converters-and-gain) and [the IP12 audio page](../../platforms/ip12/audio.md#the-audio-sheets-of-the-hp-1-schematic).
- **DSP clock and SRAM wait states.** The R3000 board feeds the DSP56001 (20 MHz grade) a 20 MHz clock (a 40 MHz oscillator divided by two); the R4000 board's crystal is unknown. Both the PROM's program and `hdsp.lod` set the bus-control register to `0x0004`: zero wait states for the external SRAM in all three memory spaces and four for external I/O (the HPC1 interface, serial controllers and converters), established for the value written, with its meaning established by the DSP56001 manual ([microcode page](../../platforms/ip20/audio-microcode.md), bus control). Not every IP20 board carries the audio block: the VME-based variant has none ([audio page](../../platforms/ip20/audio.md#does-every-ip20-board-carry-the-dsp)).
- **Is the SCI timer vector at `$1c` raised by any shipped microcode path?** Yes, once: `hdsp.lod` enables the timer interrupt (one interrupt per 512 instruction cycles) and its handler only counts ticks; the one queued timer node does nothing ([DSP56001 page](../../platforms/ip20/audio-dsp56001.md#the-sci-timer-1c), established).

## Evidence and open questions

Established **[PROM]**: the port word format and every register value stored by the PROM's DSP program (the two PROM builds carry
identical tables; the port B and SSI constants in them match the public source of the same program). Read in the audio diagnostic only (source and compiled copy): every
value the audio diagnostic stores or reads that neither the PROM nor `hdsp.lod` does, including the soft source and the receive data order; the microcode also stores registers 0, 1, 7, 8 and 11 and reads register 3.
Inferred: the meaning of each value, the field layout inside them, the active-low sense of the interrupt enable register and of the interrupt
status reads. Unknown: everything the three programs do not
exercise, the part's identity, the revision value any real board returns, and why the host loader names the revision register
differently from the register index the DSP stores (the DSP instruction reads index 5; the diagnostic's index 7 is the interrupt enable). Listed in [questions/ip20-audio.md](../../questions/ip20-audio.md). Would be settled by the host-side loader that names the revision register (the IRIX 5.3 DSP host driver, not in the held set) or by writing and reading indices 5 and 7 on a real board.

## Revision values seen on boards

The IRIX 5.3 R3000-board kernel does not touch the audio part to print its revision: `get_dsp_hinv_info` (`kernel.o 0x4ff4`) walks the PROM's inventory list for the audio entry and keeps its state field (`dsp_rev_level`), and `hinv` prints that as `Iris Audio Processor: revision N` [binary; established]. So the printed number is the revision the PROM's DSP program read from the gate array's revision key. Published `hinv` captures (Usenet, 2026-11-27, about 100 post snippets per board family, reposts possible): R3000 Indigos print 3 (38) or 10 (25); R4000 Indigos print 10 in every one that shows it (70). No capture records the board id word, PROM revision or chip revision beside the audio revision, so which board revision gives 3 or 10 is **unknown**; see the pairings with the SCSI chip on [the IP12 platform page](../../platforms/ip12/README.md#parts-that-vary-between-boards-settled-as-far-as-software-shows).

The service parts lists for the R3000 board name two audio gate arrays, HAL1 (a programmed part, first assembly only) and AUD1 (every later R3000 assembly and the R4000 board); **inferred** that revision 3 is HAL1 and 10 AUD1 ([board revisions](../../platforms/ip12/board-revisions.md)).

## What the PROM tables and the audio diagnostic show

The two PROM builds carry identical tables, decoded by hand against the DSP56001 manual and compared with the public audio diagnostic, its host-side test source and the manual. Every port B word in the PROM table matches the file's list: registers 6, 2, 9, 10 and 12 written with `0x00`, `0x01`, `0x00`, `0x8d` and `0x00`, and the read word with index 5. A register write is three stores with the strobe on bit 14, and a read word has bit 13 low. The direction values are `0x7fff` and `0x7f00`, the presence test is word 1 bit 7, and the SSI constants are `0x6000`, `0x3100` and `0x01f8`.

- The status polarity is active low: a pending source reads 0, from the five masked tests in the diagnostic (inferred).
- The transmit and receive control rate fields follow the code layout in the host-side test source, so the PROM's `0x8d` is the AES clock source with the transmitter started.
- Interrupt enable bit 4 is set by no program, the diagnostic included.
- The calibrate stores to registers 0 and 1 and the operating-mode write are in the diagnostic.
- Of the public diagnostics, only the audio diagnostic touches HAL1.
- The revision values come from published `hinv` captures ([revision values](#revision-values-seen-on-boards)).

Register 5 against 7 stays open: the DSP instruction reads index 5 while the diagnostic's index 7 is the interrupt enable. The status polarity and everything about registers 0, 1, 3, 7, 8 and 11 rest on the diagnostic and the microcode. The shipped microcode agrees on the status read and write sense and the enable sense, and writes registers 0, 1, 7, 8 and 11 itself; the soft source and the receive data order rest on the diagnostic alone. The microcode's own traffic is on [the microcode page](../../platforms/ip20/audio-microcode.md): the register 5 read at start-up is discarded, the start-up polls (status bit 2, then bit 3) are unbounded and independent of the clock rate (internal 48 kHz source), register 7 bit 4 is never set and the soft interrupt is never raised, and the rate fields of registers 9 and 10 match the shipped header's macros with the 2/3 scaling applied before the divide (44.1 kHz is `0x05`).

The chime tune in both PROMs is equal-tempered C4, E4, G4 and C5 at a 48 kHz frame rate and 146.7 cents flat at 44.1 kHz, so it was written for 48 kHz (established; [the tune table](../../platforms/ip20/audio.md#the-prom-tune-player)). The PROM's `tx_ctl` of `0x8d` is source 3 (AES receiver) by the shipped header's macros, the diagnostic's table and the PROM source's comment; the 44.1 kHz crystal is `0x85` (established). What clock source 3 delivers with no digital input, and the sense of bit 7, stay **unknown** ([clocks section](../../platforms/ip20/audio-microcode.md#clocks-and-timing)).

## Reset values

**Unknown.** No register has a stated or relied-on reset value. The PROM's DSP program writes registers 6, 2, 9, 10 and 12 once each and reads
register 5, so it relies on nothing before its first write; the production microcode writes its own set the same way. The register 6 write of
zero may put a test or simulation register in a known state (inferred). Settled by the gate array's documentation (none is held; the Library
holds no HAL1 or Actel A1020 audio document, only this repository's notes and an emulator's notes, which are not evidence), or by a hardware read
before any write (needs the owner's approval; no Indigo is owned).

## Interrupts

- The gate array has one interrupt output, wired to the DSP's IRQB pin. The audio diagnostic's DSP program uses it at priority 0 and the
  production microcode installs the IRQB vector (established for the wiring in the programs; [microcode page](../../platforms/ip20/audio-microcode.md#interrupts-vectors-and-priorities)).
- Five sources: receive block (bit 0, used by the diagnostic only), receive non-audio (bit 1), transmit block (bit 2), transmit non-audio (bit 3)
  and a soft interrupt (bit 4), enabled by register 7 and read and cleared through register 8 (fields in [registers.md](registers.md)). Status (register 8)
  reads active low: a pending source reads 0 and writing ones clears. Enable (register 7, write only) is the
  complement of the bit (**inferred**: the microcode and the diagnostic agree; no part document says it).
- **With enable `0x0f` (bits 3:0 masked, bit 4 clear) the soft source reaches IRQB** (established, the audio diagnostic only, IRIX source): its soft-interrupt test stores enable `0x0f`, clears with `0x1f`, forces with a status write of `0x00`, waits for an IRQB interrupt and fails unless status bit 4 reads 0 in the handler. No program sets enable bit 4, so whether bit 4 gates the soft source is **unknown**. The diagnostic's block and non-audio tests wait for IRQB too, so the output carries all five sources (established, the same program).
- **A status write of 0 is used only to force the soft source**, and it does not force bits 3:0 (**inferred**). `hdsp.lod` acknowledges one source with `0x14`, `0x18`, `0x11` or `0x12`, which writes 0 to the other three while bits 0, 2 and 3 are enabled (enable `0x02`); if a 0 forced its source, each acknowledge would raise the others again and IRQB would never go quiet ([microcode page](../../platforms/ip20/audio-microcode.md#hal1-as-the-microcode-drives-it)). A special decode of the all-zero byte is not ruled out: the only program that writes it has bits 3:0 masked.
- The PROM program and the microcode never raise the soft interrupt, and no program writes a 1 to enable bit 4 (the compiled diagnostic's stores are `0x0f`, `0x0b`, `0x07`, `0x0e` and `0x0d`, **established**); only the audio diagnostic raises it.
- The host never sees this interrupt. The DSP program handles it and tells the host through the ring protocol and the HPC1 handshake
  ([ring page](../../platforms/ip20/audio-rings.md)).

## DMA and descriptors

Not applicable: HAL1 is not a bus device and moves no data by DMA. The sample path is the DSP's serial port (see
[the sample path](#the-sample-path-ssi-and-converters)); the host-memory DMA that feeds the DSP is on the
[HPC1](../hpc1/README.md) and the [audio platform page](../../platforms/ip20/audio.md), and has no descriptors.

## Byte order

Not applicable: HAL1 is reached through the DSP's byte-wide port B (one data byte and a register index per cycle) and a serial sample port, so
no multi-byte register or memory access exists to order. The sample word order on the serial port (24-bit words, left then right) is on
[the sample path](#the-sample-path-ssi-and-converters).

## Error behaviour

**Unknown.** No program reads an error or validity status from the AES receiver, and the interrupt block has no error source. The page
shows no behaviour for a missing digital input beyond the clock question below. Settled by the gate array's documentation, or by a hardware test
with the digital input unplugged and a status read.

## Timing and ordering

The register cycle (store the data word three times with the write strobe set, clear and set; read with the read strobe low) and the direction
register values are in [How software reaches the registers](#how-software-reaches-the-registers). Every HAL1 access in the microcode is
bracketed by masking the DSP's IRQA, IRQB and timer interrupts. The start-up poll needs a transmit-block event and then a transmit non-audio
event at any time after register 8 is cleared with `0x1f`, with no timeout and no particular rate
([What a model of HAL1 needs](#what-a-model-of-hal1-needs)). Which edge latches a write is unknown (not decidable from software).

## Algorithms

**Unknown.** Whether the gate array computes AES/EBU framing items (subframe parity, the channel-status CRC, the 192-frame block counter) is not
shown by any program: the programs only see the five interrupt events and the received non-audio byte. Settled by the gate array's documentation.

## Errata and driver workarounds

**Unknown.** No erratum for HAL1 is held and no shipped code is shaped by one that was found. (The `$ffed` = `$4100` store in the DSP programs
works around an HPC1 bug, not a HAL1 one; see [the question list](../../questions/ip20-audio.md).) Settled by the part's documentation or a
service note.

## Board wiring

All **established** from the IP12 schematic sheets 29 to 36 unless marked ([IP12 audio page](../../platforms/ip12/audio.md#the-audio-sheets-of-the-hp-1-schematic)):

- Port B bits 7:0 are the data byte, 11:8 the register index, 13 the read strobe and 14 the write strobe (the same wiring as on IP20, **inferred** for
  IP20 from the identical programs); bit 12 is wired as a fifth register-address line on the R3000 board, and whether the part decodes it is unknown (settled by the gate array's documentation or by the programmed Actel part's address inputs; neither is held). A model that decodes it as address bit 4 (mask `0x1f`) is **inferred**: no program sets bit 12, so a test that stores a word with bit 12 set and reads register 5 back through index 21 would tell the two apart.
- All six SSI pins go only to the gate array, which supplies the bit clock and the frame syncs; the DSP runs at 20 MHz from a 40 MHz oscillator
  divided by two; the two sample-clock oscillators on the R3000 board are 22.5792 MHz and 24.576 MHz.
- The R3000 board's converters: AD7118 input attenuators (1.5 dB per step) and CS5336 ADC in; YM3434 filter and AD1864 DAC out; YM3436 and YM3437
  digital receiver and transmitter; AD7528 dual DAC for headphone and speaker level. The gate array is the Actel A1020 at U22.
- The R4000 board's audio sheets, converters and crystal are **unknown**; settled by its schematic or a board photograph (neither held).
- On the Personal IRIS 4D/30 and 4D/35, audio is the optional "Magnum" daughterboard (**established**, sgistuff.net `hardware/systems/personal.html`), listed as part 030-8064 (`collection/systems/1104.html`). The SGI parts lists put the DSP and its RAMs on the CPU board and no gate array ([board revisions](../../platforms/ip12/board-revisions.md#the-personal-iris-boards-id-bit-15-clear)), so the gate array is on the option (**inferred**). A 4D/35 with the option prints `Iris Audio Processor, rev 10` (sgistuff.net `collection/systems/1104.html`); one without it (IP12 030-8081-003) prints no audio line (`collection/systems/1107.html`), both **established** as captures of those two machines, read 2026-12-24. So the PROM reports no audio without the gate array, which with a DSP fitted means port B bit 7 reads set (**inferred**).
- Which board carries audio, and where the revision is read, are in the table at the top of this page. A board with no audio part reads bit 7
  of the revision word set because the unconnected pins float high (**inferred** from a comment in the public PROM audio probe source; the VME-based IP20 variant has no
  audio per [the audio page](../../platforms/ip20/audio.md#does-every-ip20-board-carry-the-dsp)).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register file](registers.md#registers) |
| reset values | Unknown: no register's reset value is stated or relied on; would be settled by the gate array's documentation or a hardware read before any write ([details](#reset-values)) |
| bring-up sequence | [What the PROM does with it](#what-the-prom-does-with-it) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA and descriptors](#dma-and-descriptors) |
| byte order | [Byte order](#byte-order) |
| error behaviour | Unknown: no program reads an error or validity status and the interrupt block has no error source; would be settled by the gate array's documentation or a hardware test with the digital input unplugged ([details](#error-behaviour)) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision values seen on boards](#revision-values-seen-on-boards) |
| software expectations (IRIX, PROM, Linux) | [What the production microcode adds](#what-the-production-microcode-adds) |
| pixel formats and arithmetic | [The sample path (SSI) and converters](#the-sample-path-ssi-and-converters) |
| algorithms | Unknown: whether the gate array computes AES framing items such as parity and the channel-status CRC; would be settled by the gate array's documentation ([details](#algorithms)) |
| errata and driver workarounds | Unknown: no HAL1 erratum is held; would be settled by the part's documentation or an SGI service note ([details](#errata-and-driver-workarounds)) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at 2968f71f4f19 on 2026-12-24: 5 gaps fixed, 3 hardware-only, 10 model approximations listed below. Partial: whether enable bit 4 gates the soft source (every shipped store has it clear; a DSP program that forces with bit 4 set, or the gate array's documentation, would settle it).

- Writes take the byte on the write strobe's rising edge; the page leaves the latching edge unknown.
- Register index bit 12 is decoded as address bit 4 (mask `0x1f`); the page leaves the decode unknown.
- Reset sets status and enable to `0x1f` and clears the HAL1 registers; the page gives no reset values.
- Enable bit 4 gates the soft source (active low); the page leaves that role unknown.
- The AES receiver and video clock sources run at 48 kHz with no input; the page leaves both rates unknown (48 kHz for the AES source is its inferred model value).
- The audio revision defaults to 10 (AUD1), with 3 (HAL1) selectable; the page leaves which board revision returns which unknown.
- Reads of register 3 return 0 and log once; the page leaves byte order and the no-input value unknown.
- Transmit block and non-audio events fire every 192 frames (4 ms at 48 kHz); the page leaves the block length unknown.
- The DSP runs at 20 MHz on both boards; the page leaves the R4000 board's clock unknown.
- `tx_ctl` bit 7 has no effect; the page leaves its function and sense unknown.
