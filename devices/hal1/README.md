# HAL1: the Indigo's audio converter and digital-audio logic

The audio hardware of the SGI Indigo (R3000 board IP12 and R4000 board IP20) is a Motorola DSP56001 with 32K words of static RAM,
both hung off the first peripheral controller ([HPC1](../hpc1/README.md)), plus a custom gate array that holds the analogue
converters' control, the digital-audio (AES/EBU class) receiver and transmitter interface, a sample clock selector and a small
interrupt block. The R4000 PROM calls that gate array **HAL1** (the identifier string of its audio configuration node, and the
`hinv` label is "Iris Audio Processor"); the IRIX diagnostics that drive it call it the Actel part. Labels as in
[AGENTS.md](../../AGENTS.md): **established**, **inferred**, **unknown**. The host side of the whole block is on
[the audio platform page](../../platforms/ip20/audio.md); the registers of the DSP-facing interface are in
[registers.md](registers.md) and [registers.toml](registers.toml).

## It is not a bus device

HAL1 has no address on the MIPS or GIO bus. The DSP56001 reaches it through its **port B** pins (15 general-purpose pins, which the
DSP programs for output) and its **SSI** serial port (the sample path). The MIPS never touches it: it loads a DSP program, starts
the DSP, and the DSP program drives the part. Every register fact below is therefore a fact about **what a DSP program stores to
port B**, learned from three DSP programs whose code is known: the PROM's boot-tune program (shipped in both IP20 PROMs) and
two public IRIX DSP diagnostics. **No HAL1 specification, schematic or data sheet is held.** What a given register value does is
read from the call order, the surrounding stores and the programs' own comments, never from the part's documentation. A model of
the part is a model of that observed contract; anything the programs never exercise is unknown.

## How software reaches the registers

A cycle is a store (or load) of port B's data register `x:$ffe4`, with the pins' direction in `x:$ffe2`:

| Port B bits | Use | Label |
|---|---|---|
| 7:0 | data byte (output on a write, input on a read) | established |
| 11:8 | register index 0 to 12 used | established |
| 13 | read strobe, idle high, taken low for a read | established (the word that selects a read has it low) |
| 14 | write strobe, idle high; a write stores the word three times, strobe set, clear, set | established (every write store sequence) |
| 12, 15 | never set by any word | established (absence) |

`x:$ffe0` (port B control) is set to 0, which makes all pins general-purpose I/O (DSP56001 manual, port B). The direction register
is `0x7fff` for a write cycle (all outputs) and `0x7f00` for a read cycle (low byte input), restored to `0x7fff` after the read.
The register file and its observed values are in [registers.md](registers.md). Reads are used for exactly three things:
the revision key (index 5), the interrupt status (index 8) and received non-audio data (index 3).

## The sample path (SSI) and converters

The DSP's SSI pins are made the serial port by writing `0x01f8` to the port C control register (`x:$ffe1`; PC8 to PC3 as the six
SSI pins). The programs configure SSI control register A as `0x6000`: word length bits `11` (**24-bit words**, DSP56001 manual
11.3.2.1.3), no prescaler, divide ratio one. Control register B is `0x0100` while transfer is off and `0x3100` to run: bit 12
(transmit enable) and bit 13 (receive enable) set, frame-sync length bit 8 set, clock-direction bit 5 clear (the SSI takes its bit
clock from the outside, i.e. from HAL1), asynchronous mode. **Established** for the values; the decoded meaning of control register B
follows the manual and is **inferred**, since no HAL1 document says what the external clock is.

The transmit and receive ready flags in the SSI status register (`x:$ffee` bits 6 and 7) are polled; a stereo frame is two
24-bit words, left then right, in both directions. The headphone and speaker gain converters are not behind HAL1: they are
the two registers at DSP addresses `y:$fffc` (left) and `y:$fffd` (right). The DSP program writes both (**established**);
that they are the two converters the PROM's host code clears at `HPC1+0xd30` and `+0xd34` is **inferred** from the
[HPC1 page](../hpc1/README.md)'s reading of that block as the headphone gain converters, not shown by any binary.

What the converters themselves are (codec parts, ADC and DAC part numbers, the digital transceiver part) is **unknown**: no part
number is named in any held software. The diagnostics call the digital input and output "AES" and an on-board 48 kHz clock; the
audio parameter header lists line, microphone and digital inputs, stereo analogue output, and a default sample rate of 48 kHz.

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
  the sample clock must come from this part (SSI clock input). That is a full model and is written against **unknown** behaviour;
  expect to need the IRIX audio microcode (not held) to know what else it reads.

## Evidence and open questions

Established: the port word format and every register value stored by the PROM's DSP program (the two PROM builds carry
identical tables; the port B and SSI constants in them match the public source of the same program). Inferred: the meaning of each value, the field
layout inside them, the active-low sense of the interrupt enable register. Unknown: everything the three programs do not
exercise, the part's identity, the revision value any real board returns, and why the host loader names the revision register
differently from the register index the DSP stores. Listed in [questions/ip20-audio.md](../../questions/ip20-audio.md).
