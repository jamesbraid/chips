# Indigo audio: what the DSP block pages leave open

Question. What does the Indigo's audio block (DSP56001, its SRAM, the HPC1 DSP interface and the HAL1 gate array) do where the held
sources stop? The settled parts are on [the audio platform page](../platforms/ip20/audio.md), the [ring protocol](../platforms/ip20/audio-rings.md),
the [microcode page](../platforms/ip20/audio-microcode.md), the [DSP56001 page](../platforms/ip20/audio-dsp56001.md) and [the HAL1 page](../devices/hal1/README.md).

Status: **unknown** for everything below. Answered since the last revision of this page: the driver's register sequence and the polarity of `+0x1a4`
(both drivers store 6, and 1 enables), the ring command and reply words, the microcode's HAL1 traffic and its use of the HPC1 DMA, the
tune player and its call sites, what calls `dsp_activate` in 6.5, and the boards without audio.

- **Folded DMA mode.** No shipped or published program selects it (re-checked 2026-11-26: the microcode's DMA control words are the constants 1 and 3; the 5.3 and 6.5 drivers have only unfolded movers). The packing of two 24-bit DSP words into a 32-bit memory word, and which half carries which, are unknown.
  Route: the HPC1 specification; nothing in shipped software decides it.
- **The HPC1 burst register and the interrupt configuration and polarity registers** (`+0x1b4`, `+0x1a8`, `+0x1ac`). Every DSP program writes fixed values (`$4100`; `$61` or
  `$3e1`; `0` then `$80` on bit 7 for a software-raised interrupt) and the host drivers never touch them. The burst fields and configuration bits 8 and 9 are unknown; a set configuration bit means edge sensing for bits 0, 5, 6 (one comment in the slot test program), and miscellaneous bits 1 and 2 are never set by any program.
  Route: the HPC1 specification.
- **The rate of the HPC1 counter** (`+0x194`). The diagnostic's comment says the GIO bus clock; no held document gives its frequency, and the diagnostic's own timing arithmetic
  disagrees with itself. Route: the HPC1 specification, or a measurement on an Indigo (none is owned).
- **Whether the status bits at `+0x1a0` are write-zero-to-clear.** Inferred from the 5.3 driver's store; not measured.
- **HAL1's identity and register fields beyond the programs.** No data sheet or schematic is held. Unknown: the AES clock behaviour when no digital input is present, the sense of
  `tx_ctl` bit 7 (set in the PROM's `0x8d` and every diagnostic store, clear in the production microcode's, which differs from the PROM's value only there), what register 6 (called a simulation register) does, and which register index is the revision key. The DSP and the PROM read index 5 ([the HAL1 page](../devices/hal1/README.md)); index 7 is the diagnostic's interrupt enable there, and the host loader's naming of the revision register is not in the held set. Unknown which index a real board answers to; a read of indices 5 and 7 on a board, or the IRIX DSP host driver, would settle it.
  Route: the Indigo hardware guide or schematic, or the part's data sheet.
- **What clock the SSI gets when the PROM writes `tx_ctl` = `0x8d`.** The value selects the AES receiver (the 44.1 kHz crystal would be `0x85`); the tune data is written for a 48 kHz frame rate (decoded 2026-11-26: equal-tempered
  C4, E4, G4 and C5 at 48 kHz, 146.7 cents flat (about 1.47 semitones) at 44.1 kHz); the PROM plays the chime without checking for a digital input. No software states what the receiver source delivers with no input.
  Route: a recording of a real Indigo's chime (pitch, or length 1.745 s against 1.900 s), the gate array's documentation, or the receiver part's data sheet.
- **Which edge latches a HAL1 write.** Not decidable from software: only bit 14 changes between the three stores. Route: the gate array's timing.
- **The SSI word clock and frame format.** The programs fix the DSP side (24-bit words, one per frame, slave to external clock and sync, left word first); the rate follows `tx_ctl` and the
  bit clock multiple is not stated. Route: the gate array's documentation.
- **The converters.** The shipped diagnostic names an AD7118 for the input attenuators (1.5 dB per step); the DACs, ADCs, the headphone converters' part and resolution and the digital
  transceiver are not named in any held software. **Answered 2026-12-09 for the R3000 board** by its schematic ([IP12 audio page](../platforms/ip12/audio.md#the-audio-sheets-read-from-the-drawing-2026-12-09): CS5336, AD1864, YM3434, YM3436, YM3437, AD7528); the R4000 board's audio sheets are not held. Route for the R4000 board: its schematic or the hardware guide.
- **The factory Y and X ROM contents of the DSP56001** (sine, mu-law, A-law): **answered 2026-11-26.** The Motorola DSP56001 data sheet (Rev. 2, 1991) is now held and tabulates them (Appendices C and D); the contents, with the formulas that reproduce them, are on
  [the DSP56001 page](../platforms/ip20/audio-dsp56001.md#the-factory-roms). Still unknown: the bootstrap ROM, which no IP20 program uses.
- **The DSP crystal frequency.** 20 MHz is inferred from a comment in the PROM source; the diagnostic's calibration disagrees. **Answered 2026-12-09 for the R3000 board:** its schematic divides a 40 MHz oscillator by two for the DSP clock input ([IP12 audio page](../platforms/ip12/audio.md#the-audio-sheets-read-from-the-drawing-2026-12-09)). The R4000 board is open: a board photograph of the crystal marking, or its schematic.
- **The 6.5 gain tables.** The mapping from a client's decibel gain to the converter value is computed at attach time from tables that were not extracted. Route: dump the `indigo_dd` parameter tables
  or run the driver.
- **What reaches each PROM tune call in a particular boot.** The call sites are named by the public source; which are reached depends on the environment (`volume`, the graphics diagnostic result).
  Route: boot captures of a model with each condition.
- **Which board revision gives HAL1 revision 3 or 10.** *[settled-unknown 2026-12-12 (final); route was: the published hinv captures and the diagnostic's count rule; the parts notes of the Indigo Owner's Guide were not checked]* Settled in part (2026-11-27): hinv captures show 10 on every R4000 Indigo that prints it (70) and 3 (38) or 10 (25) on R3000 Indigos; the diagnostic requires more than 1. Open: no capture names the board revision. Settled-unknown 2026-12-12 (final): no shipped binary, published specification or capture decides it, and no hardware measurement is planned. Also searched: the Library title search for the Indigo Owner's Guide and for the Personal IRIS guide found no such guide, and the "Indigo" search returned brochures and third-party datasheets with no parts notes; no hardware measurement is planned.
- **How the DSP's address spaces fold onto the host SRAM window** over the whole 32K array outside the four 4K ranges the diagnostic tests and the addresses a loader record can name, and whether the DMA reaches on-chip DSP
  memory or the peripherals. Route: the HPC1 specification.
