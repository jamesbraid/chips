# IP20 audio: the DSP56001 block as the host sees it

The Indigo's audio is a DSP56001 and 32K words of SRAM wired to the first HPC1, plus the [HAL1](../../devices/hal1/README.md)
gate array the DSP drives. This page is the host side: the HPC1 registers and SRAM window, how the PROM uses them, what the
programs that run on the DSP do, how IRIX's driver is organised as far as the held objects show, and what a QEMU model has to do
at two levels. Labels as in [AGENTS.md](../../AGENTS.md): **established**, **inferred**, **unknown**. The older
[Hollywood DSP page](../../devices/hollywood-dsp/README.md) lists the same registers from the shipped headers alone; this page
supersedes its **inferred** grades where cited. Register offsets are in [the HPC1 page](../../devices/hpc1/README.md#dsp-audio-interface);
the interrupt wiring is in [interrupts](interrupts.md). The ring protocol, the DSP-side registers and the DSP56001 comparison are on
[audio-rings](audio-rings.md), [audio-microcode](audio-microcode.md) and [audio-dsp56001](audio-dsp56001.md).

**Basis tags.** An **established** fact says what it rests on, so a hardware page knows what it may cite: **[PROM]** read in both shipped
PROM images; **[diag image]** read in the shipped Diagnostics 5.2 `ide.IP20` (a 1994 build, so the DSP text in it is an earlier build of the
public diagnostic); **[source]** stated only by the public 6.5.7 source or its headers, no shipped binary read. A fact with no tag is
**[source]**. A **[source]** fact is a software expectation, not hardware behaviour.

## Sources and what was not available

- **Public IRIX source (6.5.7 tree), by path:** the DSP diagnostics in the standalone diagnostic source (IP20 DSP tests: the host side and DSP side of the DSP diagnostic,
  the DSP SRAM test, the audio diagnostic DSP program with its header and the DSP include file), the PROM's own audio probe in the IP20 PROM source (its host side and DSP program), and the host-side audio test. Facts they state are **established** by the evidence order but tagged
  **[source]** here unless a shipped binary was read; the DSP programs' comments are the only description of the HAL1 registers.
- **Shipped PROM images** 070-8116-004 (4.0.5D) and 070-8116-005 (4.0.5G): the DSP program the PROM loads is in both
  (**established**); the two builds carry **identical** 396-word text tables (`0xbfc43360` in 4.0.5D, `0xbfc46480` in 4.0.5G) followed by
  the same 80 pairs. The author compared the opening of the table (56 words) with the source of the PROM audio probe DSP program; the review decoded
  words 0 to 63 by hand against the DSP56001 manual (bus control, operating mode, port B, port C, SSI, the five register stores, the
  revision read, the state words and the volume test, and the finish at `p:$e0b7`) and they match the source. The rest of the table,
  the tune player and tune data, was not decoded. The program bytes are not reproduced here.
- **Shipped kernel objects:** the IP20 `kdsp.a` archive holds three objects (`kdsp_di.o`, `kdsp_events.o`, `audutil.o`). They are
  the **device-independent** audio framework (resources, ports, connections, sample-rate conversion helpers, event queues); a
  list of their symbols shows no `HPC1` register access and no DSP loader. The Indigo-specific driver **is held**, which an earlier
  revision of this page denied: `hdsp.o` in the IRIX 5.3 `IP20boot` and `IP12boot` directories (read in full, see
  [the driver section](#irix-hdsp-driver-and-dsploader)), and in IRIX 6.5 the same code inside `indigo_dd.o`, a kdsp-framework driver in
  `IP20boot`. The 6.5 `IP20boot` directory has no `hdsp.o`; the 6.5 `master.d/hdsp` entry names no object there.
- **Shipped developer headers** `hdsp.h`, `hdsp_kern.h`, `sys/IP20.h` (names, structure, limits): software expectation, **inferred** where
  no code confirms.
- **Shipped `ide.IP20` of Diagnostics 5.2** (sha256 `744fdebc...fedf14`): the host side of the DSP functional test and the SRAM test
  was read in it and matches the 6.5.7 source on every point used below (see the tags and the Review section). The diagnostic's DSP text
  (419 words) and Y data (48 words) are in the image; its opening words and the SRAM-map test's address constants match the source.
- **DSP56001 user's manual** (1990): the SSI, port B and OMR bits and the mode 2 reset vector (sections 3.3.5.1 and 8, reset
  processing state), **established** for the manual.
- **Not available:** any HAL1 or HPC1 specification, the DSP56001 data sheet (the sine and companding ROM listings; see
  [audio-dsp56001](audio-dsp56001.md)), a DSP56001 disassembler (the DSP56300-family one in the shared tooling decodes the 56001 code in these
  images), any Indigo `hinv` capture, any hardware read. The microcode IRIX loads
  (`hdsp.lod`) **is held** in the IRIX 5.3 and 6.5 `dmedia_eoe` audio packages (an earlier revision said it was not).

## HPC1 DSP registers: what the diagnostics add

The DSP interface registers are at `HPC1+0x180` to `+0x1b4` (see the [HPC1 page](../../devices/hpc1/README.md)). The ide DSP
functional test (the DSP diagnostic (host side)) exercises them from the MIPS and its DSP program (the DSP diagnostic (DSP side)) from the DSP side, so this is the first
source that shows **behaviour**:

| Fact | Evidence | Label |
|---|---|---|
| The CPU interrupt status register (`+0x1a0`) is cleared by storing 0 (all three bits) or by storing the value read with one bit cleared; a bit set by a source stays set until then. The test reads back 0 after a store of 0. | the DSP diagnostic (host side); diag image | established as software behaviour **[diag image]** (store of 0 and the masked read test at `0x8851f1d0`, read-modify-write clears at `0x8851f328`, `0x8851f528`, `0x8851f8e4`); whether the bits are write-zero-to-clear or plain read-write bits cleared by software is not distinguishable here |
| Bit 0 is end of DMA, bit 1 the DSP wrote the handshake transmit word, bit 2 the DSP **read** the handshake receive word. | the DSP diagnostic (host side), `sys/IP20.h`; diag image | established **[diag image]** for the use (it polls bit 0 after a DMA, bit 1 before reading `+0x198`, bit 2 after storing `+0x19c`); the names of the bits are **[source]** (header) |
| The handshake: the host stores a 16-bit value to `+0x19c` (receive); when the DSP's interrupt handler reads it, status bit 2 sets (host acknowledge). The DSP then stores a value to `+0x198` (transmit) and status bit 1 sets; the host reads `+0x198`. The DSP echoes the **complement** of the 16-bit value; a stored 0 makes it return its running count of host stores instead (33 after the 32 echo cycles plus the diagnostic result word). | the DSP diagnostic (host side), the DSP diagnostic (DSP side); diag image | host side established **[diag image]**: 2 passes of 16 values (`0x8851f7e4` loop), expected value is the 16-bit complement of the value stored, a zero store (`0x8851fa28`) then expects `0x21` (33) at `0x8851fb94`. The DSP's echo and counting is **[source]**: its handler in the image's DSP text was not decoded |
| A DMA run: store the word count (`+0x180`), the memory address low 16 bits (`+0x184`) and the next 12 bits (`+0x188`, the diagnostic masks to `0xfff`, so a 28-bit address), the peripheral-bus (DSP) address (`+0x18c`), then `+0x190` with bit 0 (go). End of DMA sets status bit 0. Bit 1 of `+0x190` **set** moves data from the DSP to memory (the diagnostics' read); clear moves memory to the DSP. | the DSP diagnostic (host side); diag image | established **[diag image]**: count `0x30` to `+0x180`, low 16 address bits to `+0x184`, `(addr >> 16) & 0xfff` to `+0x188`, `0xc030` to `+0x18c`, then `+0x190` = 1 (`0x8851f588`, the run whose failure text says "from the MIPS to the DSP") and 3 (`0x8851f684`, "from the DSP to the MIPS"); this settles the HPC1 page's recorded direction conflict in favour of the shipped header (0 is memory to DSP), and the HPC1 register file now says so. The `& 0xfff` is the test's own mask: the register's width is not shown (28 bits is **inferred**) |
| The DSP address used in the DMA is `0xc000 + count` for both directions of a 48-word test. What that value is (a start, an end, or an offset into a window the DSP maps) is not shown. | the DSP diagnostic (host side); diag image | established as a fact of the test **[diag image]** (`0xc030` at `0x8851f578`), meaning unknown |
| Data moved by DMA is 24 bits per word (the readback is masked to `0xffffff`); the 32-bit slot's upper byte is not part of the contract. Folded mode (bit 2 of `+0x190`) is never used by any held code. | the DSP diagnostic (host side), header; diag image | established for the test **[diag image]** (mask at `0x8851f760`; the image stores only 1 and 3 to `+0x190`); folded mode **unknown** |
| `+0x1b0` stores: 1 holds the DSP in reset, 8 runs it with the 32K-word SRAM, `0x48` runs it with the sign-extension mode for 24-bit peripheral reads. | the DSP diagnostic (host side), the PROM audio probe (host side), the DSP SRAM test, `sys/IP20.h` | values established **[PROM]** (1 and 8 at `0xbfc01f78`, `0xbfc02040` in 4.0.5D; 9 at `0xbfc0089c`) and **[diag image]** (1 at `0x8851f110`, `0x48` at `0x8851f238`); bit meanings (reset, 32K SRAM, bits 6:4 the 24-to-32 bit signed read) are **[source]** from the header, so the meaning of `0x48` is a software expectation, not inferred |
| The SRAM test (`dsp_sram`) holds the DSP in reset (store 1), then writes and reads all **32768 words at 4-byte spacing**, checking 24 bits. | the DSP SRAM test; diag image | established **[diag image]** (`0x8851e12c`: store 1; base `0xbfbe0000`, count `0x8000`, size 4, mask `0xffffff`) |
| DSP-side view: the same registers appear as DSP Y-space words, `y:$ffe0` count, `$ffe1` address low, `$ffe2` address high, `$ffe3` peripheral address, `$ffe4` DMA control, `$ffe5` counter, `$ffe6` handshake transmit, `$ffe7` handshake receive, `$ffe8` interrupt status, `$ffe9` mask, `$ffea` interrupt configuration, `$ffeb` polarity, `$ffec` miscellaneous control, `$ffed` burst control. The DSP's status register uses its **own** bit numbers (DMA done 0, handshake transmit 5, handshake receive 6), not the CPU's 0, 1, 2; the DSP clears a bit by storing the complement. Both IRIX DSP programs store `0x0008` or `0x0048` to miscellaneous control, `0x4100` to burst control, and `0x61` or `0x3e1` to configuration. | the DSP include file, the DSP diagnostic (DSP side), the audio diagnostic DSP program; diag image | register map **[source]**; the diagnostic's own stores (`0x61`, `0x48`, `0x4100`, interrupt priority 3) are **[diag image]** (words 0 to 17 of its DSP text); the audio diagnostic DSP program's are **[source]**; the HPC1 page lists the CPU side only |
| The DSP also sees the Z85C30 serial controllers (`y:$fff2` etc., one 4-word step per controller), the real-time clock (`y:$ffc0`) and the headphone converters (`y:$fffc/$fffd`) through the HPC1 peripheral bus; the diagnostic DSP program exercises the first two. | the DSP diagnostic (DSP side); diag image | established that the diagnostic does so (`y:$ffc0`, `$fff2`, `$fff6`, `$fffa` constants appear in the image's DSP text) **[diag image]**; the HPC1 base for each stays the HPC1 page's |

### SRAM layout (established points, inferred rule)

The host window is 32K words of 24-bit values in 32-bit slots at `HPC1+0x60000` (physical `0x1fbe0000`), word *w* at byte `4w`. The
DSP's address spaces map onto it as follows; the numbers are the ones the PROM and the diagnostics actually use:

| DSP address | Host word | Used for | Label |
|---|---|---|---|
| `y:$8000` to `$8003` | 0 to 3 | the PROM's communication area (state, revision, volume, tune) | established |
| `y:$8020` and up | 0x20 | the diagnostic's test handshake, error number and parameters | established |
| `p:$e000` and up | 0x2000 | program text; the reset vector (first instruction after reset is fetched from `p:$e000`, as in DSP56001 mode 2, DSP manual section 3.3.5.1 and the reset processing state) | established **[PROM]** and **[diag image]** for the host stores at word `0x2000` and the programs' `org p:$e000`; a Usenet quote of the IRIX 5.x microcode file header also shows a load at `P E000`; the mode pins are board-wired: **inferred** (the PROM program writes the mode bits itself, to mode 2: see below) |
| `y:$c000` and up | 0x4000 | diagnostic Y data table | established **[diag image]** (host copy to word `0x4000` at `0x8851f178`, DSP table in the source at `y:$c000`) |
| PROM L-space pairs | first word at `0x2000 + n`, second at `0x6000 + n` | the X half and the Y half of a long word that `l:` accesses: the program's DSP-visible tables | established **[PROM]** for the host stores (`0xbfbe8630` and `0xbfbf8630` up) |

All points above fit one rule: P and X addresses `a` land at host word `(a - 0xc000) & 0x7fff` and Y addresses at
`(a - 0x8000) & 0x7fff`, i.e. P/X and Y share one 32K-word array with the two 16K halves swapped (the same as inverting address bit 14
between P/X and Y). The diagnostic's own SRAM-map test (`BAD_SRAM_MAP`, read in the review) states the relation the DSP is made to
verify: P and X read the same words at `$e000`-`$efff` and at `$8000`-`$8fff`, and `p:$e000` equals `y:$a000` and `p:$8000` equals
`y:$c000` over 4K words each, "exclusive-or A14" in its comment. The address constants of that test are present in the image's DSP text
**[diag image]**; the relation is **[source]** (the comparison code was not decoded). So the P = X and A14-swap relation is established as a
software expectation over those four 4K ranges, and the host word of each range is established by the host stores above. The rule over
the whole 32K array is **inferred**: untested are P/X `$c000`-`$dfff` and `$9000`-`$bfff`, Y `$8000`-`$9fff` and `$b000`-`$bfff`, any
address bits above 14, and the internal memories.

## What the PROM does

Established from both PROM builds (host code from the 4.0.5D listing in the [HPC1 page](../../devices/hpc1/README.md#dsp-audio-interface),
the DSP table from both images) and the public source of the same program:

All steps below are **[PROM]** unless tagged: the player is `0xbfc01f5c` in 4.0.5D and `0xbfc01fcc` in 4.0.5G, and the two builds differ only in
constants (the review diffed the two listings of the function).

1. Early start-up stores `9` to `+0x1b0` (reset set, 32K SRAM) at `0xbfc0089c` (4.0.5D), clears the two headphone converters.
2. The audio probe (`audio_install`, which calls the player with "no tune, just report the revision"; call site `0xbfc01f14` in 4.0.5D passes flag 1) stores `1` to `+0x1b0`; sets SRAM word 0 to
   `0xffffffff`; word 2 to the `volume` environment value (0 when only probing); word 3 to the tune type; copies the 396-word
   text table to SRAM word `0x2000` onward (`0xbfbe8000`) and the 80 pairs (first words continuing at word `0x218c`, second words
   at the same offsets plus `0x4000` words, i.e. `0xbfbf8630` and up); stores `8` to `+0x1b0`; waits 50 microseconds.
3. It reads word 0 masked to 24 bits and word 1. If word 0 is 1 or 2 and bit 7 of word 1 is clear it reports the audio
   controller present and the revision is the low byte of word 1; anything else reports no audio. That bit 7 reads set when the part is
   absent, because the pins float high, is stated only by a comment in the PROM audio probe (host side) (**[source]**); the PROM only tests the bit.
4. What the DSP does in those 50 microseconds, decoded from the shipped table (words 0 to 63 and the finish at `p:$e0b7`, **[PROM]**):
   program the bus-control register (4 wait states), write the operating mode register with 6 (mode 2 and the on-chip data ROM
   enabled, DSP manual 6.4.3), set up port B and the SSI, pulse HAL1 registers 6, 2, 9, 10 and 12 once each, read HAL1 register 5 into
   word 1, set word 0 to 1, then read word 2: if it is 0 set word 0 to 2 and halt in a loop; otherwise copy its inner player code into internal
   RAM, ramp the headphone converters up one step at a time, play the tune selected by word 3 (0 the power-on chime, 1 the power-off
   chime, 2 a graphics-failure tone) from tables in the L pairs through a four-voice linear-interpolating oscillator mixed to the
   SSI, and set word 0 to 2 when it finishes. The program is a boot chime and a revision probe, **not** a self-test of the DSP.
   (The path after the volume test is described in [the tune player section](#the-prom-tune-player) below. The chime is
   not only a source feature: 4.0.5D calls the same player with flag 0 and tune 0 at `0xbfc015fc` (start-up function at `0xbfc015c0`),
   with tune 1 at `0xbfc019e4`, `0xbfc01a10` and `0xbfc01a44`, and tune 2 at `0xbfc0306c` (4.0.5G has the same six call sites, arguments not checked); the source names what reaches
   each site (see the tune player section). Each call returns after the same 50 microsecond wait, so one hook serves them all. Whether the
   volume variable is nonzero on a given boot is the environment's business.)

### Minimal model, PROM level

A model needs: the HPC1 `+0x1b0` register storing the written value (bit 0 reset, bit 3 32K; **[source]** header names), 32K words of read/write SRAM at
`HPC1+0x60000` keeping the low 24 bits (reads return 0 in the top byte; the PROM masks anyway), and a hook on the store that
moves `+0x1b0` from reset (bit 0) to run (bit 0 clear): when it happens write word 1 = a revision byte with bit 7 clear (value
10 for the Indigo R4000: every published R4000 and R4400 Indigo `hinv` that lists audio says "Iris Audio Processor: revision 10"; the 3 from a 4D/35 post is an R3000 board; **observed**.
The PROM stores it as the audio node's `Key` and IRIX prints it, and without the node IRIX also reports a VME adapter, see [vme.md](vme.md)) and word 0 = 1, or 2 if word 2 is 0. The
PROM waits only 50 microseconds, so the hook must be synchronous with the store. Nothing else of HPC1's DSP block is read or written
by the PROM. No interrupt is taken. That model **passes the PROM check**: the PROM then adds its audio node to the configuration tree. It
produces no sound and the boot chime is silent, which is a hardware-visible difference only to someone listening.

### Minimal model, IRIX attach

Read from the held objects, see [the driver section](#irix-hdsp-driver-and-dsploader). With the PROM's audio node present, IRIX 5.3
(`hdsp.o`) and 6.5 (`indigo_dd.o`) both release the DSP and then **sleep, with no timeout, until the DSP writes a handshake word of
30 or more and interrupts**. A model with no DSP core hangs the boot there; it needs the small synthetic answer described in that
section, or no audio node at all.

## The PROM tune player

The PROM's DSP program, tune data included, is the program of the audio probe DSP program in the public IP20 PROM source (its assembled form is
the uuencoded `.lod` file in the same directory). **Established, by comparison**: the 396 program words of that assembled file equal the 396-word table of both
shipped PROMs word for word (4.0.5D at `0xbfc43360`, 4.0.5G at `0xbfc46480`), and its long-memory data (80 pairs) equals the 80 pairs the PROMs copy (the last two are zero-filled slots, `amp0` and `amp2` in the source, that
the player uses for amplitude state). The host side is the PROM audio probe's host-side code, in the same directory, which matches the PROM function read above. The tune player is therefore a **[source]** fact
with a **[PROM]** identity check, not a separate decode.

**What it plays.** Four oscillators, each stepping through the Y ROM's 256-entry sine with linear interpolation; each has a piecewise-linear amplitude envelope; the four are summed and
sent through the SSI as left and right words (the same value twice) one sample at a time. A tune is a list of notes; a note is an attack of 100 samples, a sustain of 5000 and a decay of 100
(the first note is silence) or a long decay of 48,000 for the last note of a tune.

**Where 48 kHz sits.** Each oscillator's increment is one 48-bit long word of tune data: the high half is the whole number of table entries per sample, the low half its fraction in units of 2^-24, added to a running phase once per
frame. The source builds every increment as `f * 256 / 48000` for the nominal pitch `f`, so the rate is fixed in the data, not in the player. The pitch that comes out is `increment * frame rate / 256`: it follows the SSI frame
rate exactly, and the tune's length in time follows it too. Decoding the 80 long words of tune data in both PROMs (4.0.5D at `0xbfc43360`, 4.0.5G at `0xbfc46480`; the 396 program words and the 160 data words are identical in the two) gives, for the four chord notes:

| Note | Increment (entries per sample) | At 48 kHz | At 44.1 kHz |
|---|---|---|---|
| C4 | 1.395336 | 261.63 Hz (C4, 0.0 cents) | 240.37 Hz |
| E4 | 1.758014 | 329.63 Hz (E4, 0.0 cents) | 302.85 Hz |
| G4 | 2.090642 | 391.99 Hz (G4, 0.0 cents) | 360.15 Hz |
| C5 | 2.790673 | 523.25 Hz (C5, 0.0 cents) | 480.74 Hz |

The other increments (C6 at 5.581345 and F4 at 1.862551 in the first two notes, the F-sharp chord at 0.986652, 1.973304, 3.946607 and 7.893214) land on equal-tempered pitches the same way at 48 kHz.
At 44.1 kHz every pitch is 44.1/48 = 0.91875 times its value, 146.7 cents flat (about 1.47 semitones), which lands between equal-tempered pitches (the C4 becomes 240.37 Hz, between A-sharp 3 and B3), and the power-on tune
lasts 1.900 s instead of 1.745 s. So the tune was written for a 48 kHz frame rate: **established** (the constants in both binaries, the source's explicit 48000 and the arithmetic; the equal-temperament match is exact to the
precision of the 24-bit fraction). The decode of the long-word layout (integer half, fraction half) rests on the player's own code: `add` of the long word into a phase whose fraction is the accumulator's low word, the integer part
taken as the table index step; read in the public source and equal to the shipped program words.

| Tune | Notes in order | Samples | At 48 kHz | At 44.1 kHz |
|---|---|---|---|---|
| 0, power-on | silence; C4 with a faint C6; C4 and E4; C4, E4 and G4; C4, E4, G4 and C5 (the last with the 48,000-sample decay) | 83,782 | 1.745 s | 1.900 s |
| 1, power-off | silence, then the same four notes in reverse order | 83,782 | 1.745 s | 1.900 s |
| 2, graphics failure | silence; one F-sharp chord of F#4, F#5, F#6 and F#3 | 68,182 | 1.42 s | 1.546 s |

The first silent note lasts 15,082 samples (0.314 s at 48 kHz), the next three notes 5,200 samples each and the last 53,100. The notes are those of equal temperament at A220 (C4 261.63 Hz, E4 329.63 Hz, G4 391.99 Hz,
C5 523.25 Hz, F#4 369.99 Hz) **when the frame rate is 48 kHz**. Which frame rate the board delivers with the PROM's `tx_ctl` of `0x8d` and no digital input is **unknown**; see [the clocks section](audio-microcode.md#clocks-and-timing).

**A model measurement, and a trap in it (2026-11-26).** A run of the PROM chime in the QEMU model (model behaviour, not hardware evidence; the model clocks source 3 at 48 kHz) wrote a WAV whose header says 44,100 Hz, because the
QEMU WAV backend defaults to that rate and resamples the model's 48 kHz voice to it. Read at the header's rate the file shows one stretch of 1.4312 s (68,700 samples at 48 kHz: the tune minus its silent first note, as expected) with
spectral peaks at 261.8, 329.7, 392.3 and 523.5 Hz, which agrees with the table. Read as if it were a 48 kHz file the same samples show 284.9, 358.9, 427.0 and 569.8 Hz and a 1.315 s stretch: a factor of 48/44.1 on
both, which is 146.7 cents (about 1.47 semitones) sharp and is not a property of the chime. The earlier note that the model found 260, 328, 392 and 524 Hz agrees with the corrected reading.

**Who calls it** (public source, the IP20 PROM source (board code) and the standalone diagnostic source (IP20 power-on test), flag 0):

- Tune 0 plays in the PROM's `main`, after the environment is initialised and before the remaining power-on diagnostics run (the IP20 board code, line 68 of the 6.5.7 file). The `volume` variable
  scales every tune, and a volume of 0 plays none.
- Tune 1 plays first in the PROM's `halt`, `powerdown` and `restart` routines (three call sites; the binary has three, listed above); `restart` then shows the "Okay to power off" dialogue.
- Tune 2 plays when the power-on graphics diagnostic reports a bad graphics board, immediately and before the power-on message is printed (the IP20 power-on test; one call site in the binary at `0xbfc0306c`).
- The audio probe in the PROM's inventory code calls it with flag 1 (volume forced to zero, so no tune), which is the call that decides whether the audio node exists.

The default `volume` is read from the environment variable of that name; 0 means no tune and the probe's run reads the revision only. The default is 128 in 4.0.5D and 80 in 4.0.5G
([prom-software](prom-software.md)), so the chime plays on a default boot. Which callers are reached on a given boot is the PROM's control flow, not the audio block's.

## The DSP software IRIX loads

The 1994 Usenet post names three files for the IRIX 5.x driver: `hdsp.o` in `/usr/sysgen/boot`, and a loader (`dsploader`) and
`hdsp.lod` under `/usr/etc/audio`. All three are held: the IRIX 5.3 and 6.5 `dmedia_eoe` audio packages carry `usr/etc/audio/dsploader`
and `usr/etc/audio/hdsp.lod` (identical `hdsp.lod` in both releases, 46621 bytes, 6418 words; `dsploader` differs by build), and the
objects above carry the driver. The mechanism is **established** from them: the loader writes the microcode into the SRAM window through a
mapping of physical memory and then asks the driver to run it. A Usenet quote of the head of `hdsp.lod` (message-id
`2l7r6d$4g8@linus.mitre.org`) matches the held file's first load record, `P E000` starting `08F4BE 000004`, the same first word as the PROM's table.
The held file is a DSP56000-family load file (`_START INITIALIZE ... DSP56000 3.1`, then `_DATA` records by memory space and address). The
commands the microcode accepts are carried by the ring buffers below and were not decoded.

### Host-to-DSP protocol, as the headers state it (inferred)

- Commands from the host, numbered: create a host ring buffer 1, acquire a sample ring buffer 4, free 5, change 6, change audio
  parameters 7 (numbers 2 and 3 unused).
- Shared SRAM words the host reads or writes at fixed word offsets (header): 24 monitor pass-through enable, 28 per-ring error
  flags, 32 error types, 36 error lengths, 40 error locations, 48 and 49 left and right monitor attenuation.
- Each ring buffer has a four-word header (head, tail, interrupt request, fill point) in host memory and is filled by DMA or direct
  access; sample rings are "folded" or "unfolded" (two DSP words packed per memory word, or one) and may sign-extend.
- Parameters the driver exposes (old table, same names in `hdsp.h`): input source (line, microphone, digital), left and right input
  attenuation (two sets), input and output rate (default 48 kHz), left and right output gain, monitor control and attenuation,
  speaker mute, channel mode, microphone mode, digital input rate, lock state. The set of **sample rates** the 6.5 driver offers is
  **unknown** (queried at run time from the driver; held framework strings name only Alesis, video and SMPTE clocks that belong to
  other hardware). The only rates the Indigo programs show are the internal 48 kHz clock and the AES-derived clock.

## IRIX hdsp driver and dsploader

Read on 2026-11-24 from the IRIX 5.3 install disc (the Indigo-capable general disc, sha256 `a194caea63d280109c37d50be929c34a0f80a23c3e951c3cfa2af1315a0d8cad`; its `dist/eoe1.sw` and `dist/dmedia_eoe.sw` archives
with their `.idb` manifests, extracted with the repository's tooling as described in [ip12-binaries](../../references/ip12-binaries.md)) and from the IRIX 6.5 base
media. Labels as above; the basis tags are **[5.3 hdsp.o]**, **[5.3 dsploader]**, **[6.5 indigo_dd.o]** and **[lod]** (the microcode, decoded with the
DSP56300-family disassembler in the shared tooling: its decode of the 56001 words checks out against the PROM program already read by hand, but it is not a
56001 tool, so [lod] facts are **inferred** unless a hand check is noted). Disassembly used a MIPS decoder, not Ghidra, with the ECOFF and ELF
relocations applied by hand-written readers, so each reading is a single-tool read; offsets for `hdsp.o` are `.text` offsets, for `dsploader` virtual addresses.

| Object (install path) | Release | Size | sha256 |
|---|---|---|---|
| `usr/cpu/sysgen/IP20boot/hdsp.o` (`eoe1.sw.unix`, `CPUBOARD=IP20`) | 5.3 | 17992 | `37ccd66aafb43ca974b5ebf1875ff81c9c22d0346dad328286c2af4bfc6384da` |
| `usr/cpu/sysgen/IP12boot/hdsp.o` | 5.3 | 18356 | `5c8067e46ef916e8a53d5d6e065b65280c8556060d9ea48739a36d825965fdd4` |
| `usr/cpu/sysgen/IP20boot/kernel.o` | 5.3 | 1180072 | `499ce905329b5a9888db2db6d23c3f1679144f9ecb35c63ef7d03820b883c2d2` |
| `usr/etc/audio/dsploader` (`dmedia_eoe.sw.audio`, `IP12` and `IP20`) | 5.3 | 31352 | `7a42e97046f689616a836821bc5d2838be5e56b65f1a4fd9d0c3b7bcf70caf4a` |
| `usr/etc/audio/hdsp.lod` | 5.3 and 6.5 | 46621 | `9bf17b8e33492c02b3eeb3d81e7e060ac1ce501468ac5b3930ab542607985223` |
| `etc/init.d/audio`, link `etc/rc2.d/S83audio` (`dmedia_eoe`) | 5.3 and 6.5 | 575 | `106618084e66248b168e009e22b584962ca168d57c6b9aeef30a289834461f65` |
| `usr/include/sys/hdsp.h`, `hdsp_kern.h` | 5.3 | 11279, 7292 | `e731518e6c8e6b81c542dc59ca7de9345422fd7f9ca672d5d826e6101d8eb245`, `4d4a69bd5272a31d5bf90518239d1c831a883be9ff9bceb982b844951285f4c5` |
| `usr/cpu/sysgen/IP20boot/indigo_dd.o` (`dmedia_eoe.sw.audio`, 6.5 `irix6.5_foundation1` disc) | 6.5 | 38340 | `050f6076c862644b935b570365b9d0c08d4539250d1df996a76aa586ebfa082c` |
| `usr/etc/audio/dsploader` | 6.5 | 31892 | `c96365986550ce75fd54ea9cfe9b67142adadf03a656ded06b4733c60bd2cd62` |
| `usr/cpu/sysgen/IP20boot/kdsp.a` | 6.5 | 183220 | `f13d2065d3d6382ba37fb87a3e8da5754fb00ceadcf2f34bb8f0c504340dddb2` |

The `eoe1.sw` and `dmedia_eoe.sw` archive hashes are `070ab3b3447879f5c7e44fbe27430d9d2bc6db7d2983b096e2010e1ea7b45780` and
`5628b7e48c6022cf6475269b139c8ed80b8f8bfca408f579f708e887940588ac`; the 5.3 `.idb` files `b2db306f...` (`eoe1`) and `e69e2e14f853d6681a2d2b0bd688fe539ae2c8159ec8a6d9951cc4b1a5dc9f0d` (`dmedia_eoe`).
The 6.5 `IP20boot` directory has `indigo_dd.o` and `kdsp.a` but **no `hdsp.o`**: the 5.3 and 6.5 drivers are different objects with the same protocol.

### What runs at boot

**[5.3 dsploader]** `etc/rc2.d/S83audio` (machine tag `IP12` and `IP20`, no `chkconfig` gate) runs `/usr/etc/audio/dsploader -a /usr/etc/audio/hdsp.lod` **in the
foreground**, and `/etc/rc2` is a `wait` entry of `/etc/inittab` that precedes the respawning `getty` entries, so a `dsploader` that does not return stops the boot before login. The first
boot from the miniroot never runs it, which fits a hang on the second boot only.

`dsploader` (`main` `0x4013f0`; options `-p` print only, `-a` run after load, `-d level`):

1. `open("/dev/hdsp/hdsp0control", O_RDWR)` (`0x4015b4`); failure prints "`<argv0>: Can't open /dev/hdsp/hdsp0control`" and exits 2.
2. `open("/dev/mmem", O_RDWR)`, then `mmap(0, 0x20000, PROT_READ|PROT_WRITE, MAP_SHARED, fd, 0xbfbe0000)` (`0x4016ac`): the 128 KB SRAM window (the driver's own SRAM pointer is the same KSEG1 address `0xbfbe0000`).
3. Parses the `.lod` file, then `ioctl(hdspfd, 0)` (`0x401930`): reset.
4. `LoadTheDSP` (`0x4019bc`, `writetodsp` `0x401d0c`): plain 32-bit stores of the 24-bit words into the window, no read-back, no verify. 6418 words for this file.
5. Only with `-a`: `ioctl(hdspfd, 1)` (`0x401978`): run. It **returns only after the driver returns**. Nothing else follows; exit status is 0 on success.

Placement rule, **established [5.3 dsploader]** (`getsgiaddress` `0x405b44`): for the memory space letter `X` or `P` the DSP address `a` lands at host word `((a ^ 0x4000) - 0x8000)`, for `Y` at `(a - 0x8000)`;
for `L` (a pair) the X half goes to the `X` rule and the Y half to the `Y` rule at the same address (`LoadTheDSP` `0x401ba0`). A second letter `I` or `B` makes the function return -1 (what the caller does with it was not traced).
That is the same rule the page inferred above, now read in the loader: it upgrades the P/X/Y relation to **established for every address a loader record can name** (`0x8000` to `0xffff`). The PROM's 80 pairs are
`L:` data: the PROM program reads them with `move l:(r1)+,a10` from `l:$e18c` (**[lod]/PROM table decode, inferred**), X half at host word `0x218c` and Y half at `0x618c`, which is what the PROM copies.

### What `hdsp.o` does (5.3)

Register table at `hdsp` (`.data`), **established [5.3 hdsp.o]**: HPC1 `+0x180`, `+0x184`, `+0x188`, `+0x18c`, `+0x190`, `+0x198`, `+0x19c`, `+0x1a0`, `+0x1a4`, `+0x1b0`, `+0x1b4` as KSEG1 pointers, then the SRAM base `0xbfbe0000`.
**Every HPC1 DSP register the driver touches:**

| Register | Access | Where | Label |
|---|---|---|---|
| `+0x1b0` misc control | store 9 at `hdspinit`+`0x2c`, ioctl 0 `+0x660`, ioctl 1 `+0x69c`; store **8** at ioctl 1 `+0x89c` (the run store, in the delay slot of the `splhi` call) | reset with 32K, then run with 32K | established |
| `+0x1a0` CPU interrupt status | store 0 at `hdspinit`+`0x3c`; in `hdspintr` read `+0x1828`, store `0xfffffffd` `+0x1838` (bit 1), read-modify-write clear of bit 2 (`+0x18e8`) and bit 0 (`+0x190c`) | bit 1: DSP wrote the handshake word | established for the accesses; **inferred** that the bits are write-zero-to-clear: with the mask at 6 (next row), a plain read-write register would take the `0xfffffffd` store as setting bits 0 and 2 and raise the handshake-read interrupt at once, so 5.3 only works if a store of 0 clears and a 1 leaves a bit alone. Both DSP programs clear their own status the same way |
| `+0x1a4` CPU interrupt mask | store 0 at `hdspinit`+`0x4c`, then **store 6 at `hdspinit`+`0x18c` after the `setlclvector` call at +`0x17c`**; not written again | **1 enables**: the shipped header `hdsp_kern.h` documents each bit as "1 enables, 0 disables" (end of DMA 1, DSP wrote the handshake transmit word 2, DSP read the receive word 4), and `indigo_dd.o` `dsp_init` stores 0 then 6 the same way, so 6 enables the two handshake sources and leaves end of DMA off. **Established [source] [5.3 hdsp.o] [6.5 indigo_dd.o]**. The earlier reading of this row found only the store of 0 and concluded the register was never enabled; that was a missed store |
| `+0x198` handshake transmit | read once per interrupt (`hdspintr`+`0x183c`) | DSP to host word | established |
| SRAM words | see below | | established |
| `+0x180`..`+0x194`, `+0x19c`, `+0x1b4` | **never accessed** (complete scan of `hdspinit`, `hdspioctl`, `hdspintr`; the DMA registers are programmed only by the DSP side) | | established (absence) |

`hdspinit` (`+0x0`): reads the kernel variable `dsp_rev_level` (set from the PROM's audio node `Key` by `get_dsp_hinv_info`, `-1` when there is no node; see [vme](vme.md)). With a node it adds the
"Iris Audio Processor" inventory entry and skips any probe; without one it runs a short SRAM pattern test (`0x555555`, `0xaaaaaa` at words 0 and 1; as disassembled it reads word 0 twice, so it
always ends with the driver marked absent). It then clears the ring table, and calls `setlclvector(12, hdspintr, 0)`: local interrupt source 12, the DSP line of [interrupts](interrupts.md).

`hdspopen` (`+0x1b0`): returns `ENODEV` (19) when the driver is marked absent **or `dsp_rev_level` is -1**; `EBUSY` (16) for a second client of the same minor.

`hdspioctl` (`+0x5a8`) serialises callers with a busy flag (a `sleep` at priority 0x18) and dispatches on a 18-entry table (commands above 17 return `EINVAL`); commands 0 and 1 require the control minor:

- **Command 0** (`+0x62c`): reset, store 9 to `+0x1b0`.
- **Command 1** (`+0x664`): store 9, `us_delay(50)`; create two kernel ring buffers (`hrb_kerncreate`, 301 words for commands and 21 for replies, in host memory); fill the shared SRAM
  words: word 0 and 1 the low and high 16 bits of the command ring's physical address, word 2 its size (301), words 3 to 5 the same triple for the reply ring (physical address, size 21), word `0x18` 0, words `0x30` and `0x31` `0x7fffff` (the monitor attenuation words the header names); set bit 0 of a wait flag in kernel memory; **store 8 to `+0x1b0`**;
  then **`sleep(&hdsp, 0x18)` in a loop while the flag bit is set** (`+0x8b4`), with the interrupt level raised around the test so the wake cannot be lost.
- Commands 2 to 7 and 14 to 17 (client slots, parameter get and set, direct SRAM word get and set) are used only by audio applications; none runs at boot. Setting parameters (command 4) writes a command into the ring and **immediately reads a reply from the reply ring, sleeping until the DSP answers**: without a DSP, any client that sets a parameter hangs the same way.

`hdspintr` (`+0x180c`): if status bit 1 is set, clear it (store `0xfffffffd`), read `+0x198`. A value **below 30** is a ring-buffer id: the matching client's service routine runs (`hrb_kernel_isr` wakes a sleeper on that ring, `hrb_user_isr` calls `pollwakeup`). A value **of 30 or more** is the "DSP is up" word:
if the wait flag is set, clear it and `wakeup(&hdsp)`. Bits 2 and 0 are cleared by read-modify-write and ignored.

**Does the wait time out?** **No, established [5.3 hdsp.o].** No `timeout`, `itimeout` or timed sleep appears among the object's undefined symbols, and the sleep priority 0x18 (24) is at or below `PZERO` (25 in the shipped `param.h`) with no `PCATCH`,
so a signal does not interrupt it either. `dsploader` therefore cannot be interrupted by a signal, and `rc2` waits forever. Without the interrupt the call never returns. It reads no DSP register and polls no SRAM word, which is exactly what the model run showed (6418 words, `9` then `8`, then idle).

### What the shipped microcode answers

**[lod], inferred** (decoded; not run): the first two instructions at `p:$e000` set the bus control register, and the next words load `0xffff` and **store it to `y:$ffe6`, the DSP's side of `+0x198`** (`p:$e002` to `$e004`), before anything else is configured. That is
the 30-or-more word `hdspintr` waits for. A second site (`p:$e574`) stores a ring id (a small number) to `y:$ffe6` and sets a flag: that is the per-ring interrupt. The microcode reads the six SRAM words the driver filled
(`y:$8000` to `$8005`, host words 0 to 5) into internal variables, and never reads the host handshake receive word's data; its interrupt dispatch tests the receive-full flag (bit 6 of `y:$ffe8`), but the driver never writes `+0x19c`.

### What a model without a DSP core can do

**Minimal response, an approximation** (stated as such, not hardware behaviour): on a store to `+0x1b0` that releases the DSP (bit 0 changes from 1 to 0), set `+0x198` to `0xffff`, set bit 1 of `+0x1a0`, and let the local DSP line (interrupt source 12, the INT2 local-1 `LIO_DSP` bit) follow
status bit 1 (with `+0x1a4` at 6, as the driver leaves it). Clear bit 1 when software stores 0 to it, treating the three status bits as write-zero-to-clear. That is one observable act of the shipped microcode (its first), so what it fakes is exactly the "alive" word and nothing later; the command ring is never answered, so audio applications
(anything that sets a parameter) block on the first parameter set, and nothing reads the reply ring. The hook must not also feed the PROM check: the PROM writes `0xffffffff` to SRAM word 0 before its run store and expects 1 or 2 back, while IRIX writes a ring address there, so a model can tell the two apart; the PROM level hook above still applies to the PROM's run.
Limitation, evidence, the discriminating check and review follow the repository rule for approximations: limitation above; evidence: the driver paths and the first microcode instructions read here; the check: a boot of the installed 5.3 disk past `S83audio` to the login prompt, and a `dsploader` run that returns exit 0.
A qtest can discriminate: (1) after a store of 9 then 8 to `+0x1b0`, `+0x198` reads `0xffff` and `+0x1a0` bit 1 is set; (2) the line follows status bit 1; (3) a store of `0xfffffffd` clears bit 1 and leaves bits 0 and 2 unchanged; (4) SRAM word reads return what was written, 24 bits, for every word of `0xbfbe0000` to `0xbfbfffff`.
**Not a model of the DSP**: it is a stand-in until a core runs `hdsp.lod`, which needs the HPC1 DMA engine, the DSP-side interrupt registers and the HAL1 behind port B.

### Does a normal boot need the attach?

**No, established [5.3 hdsp.o, 5.3 dsploader, 5.3 kernel.o]** for 5.3. If the PROM presents no audio node, `dsp_rev_level` is -1, `hdspopen` fails with `ENODEV`, `dsploader` prints its "Can't open /dev/hdsp/hdsp0control" line on the console and exits 2, `rc2` continues, and `hinv` lists no audio. The same absence makes IRIX report a VME adapter
([vme](vme.md): `mlreset` sets a flag at `kernel.o` `+0x51ec` when `dsp_rev_level` is -1). With the node present the boot **hangs at `S83audio`** unless the DSP answers as above. So two consistent models exist: no node (boots, no audio, VME adapter shown) or node plus the synthetic "alive" answer (boots, audio shown, silent).

### Does every IP20 board carry the DSP?

**No, per the public source, but the source's only test is the PROM's own audio probe.** The IRIX kernel board file (the IP20 kernel board code) calls the VME-based variant of the board the "V50" and notes that it has no audio; it
decides it with a single rule: `has_vmax` is set when `dsp_rev_level` is -1, that is, when the PROM presented no audio node (`is_v50()`, same file). The standalone diagnostics skip every DSP test when that
function returns 1 (the host-side audio test, the DSP diagnostic (host side), the DSP SRAM test). A V50 board therefore has either no DSP block or one whose revision byte fails the PROM's check; the source does not say which. An Indigo with the audio block
fitted always has the node (the probe above is the whole test). **Established [source]** for the rule, **unknown** for the hardware difference.

### IRIX 6.5

**[6.5 indigo_dd.o]** The 6.5 Indigo driver is `indigo_dd.o` under the kdsp framework, with the same protocol: `dsp_activate` stores 9, waits 50 microseconds, builds the same two rings and SRAM words (including `0x7fffff` in words `0x30` and `0x31`), stores 8, and **sleeps at priority 0x18 until a state word becomes 2**
(`+0x1170`); `hdspintr` (`+0x118c`) is the same split at 30 (below 30 a ring id, otherwise it sets the state to 2 and wakes). Its acknowledge is a read-modify-write of bit 1, not the all-ones store of 5.3. `dsp_probe` skips everything when `dsp_rev_level` is -1.

What runs when, in 6.5 (**[6.5 indigo_dd.o] [kdsp_di.o]**, read on 2026-11-25): at boot `indigo_edtinit` calls `dsp_probe`, which with an audio node adds the inventory entry and registers the subsystem with the kdsp
framework; `kdspstart` calls the driver's `dsp_init` (store 9 to `+0x1b0`, clear the status, hook local source 12, store 6 to `+0x1a4`). `dsp_activate` is reached only from the framework's ioctl
handler. **Established [kdsp_di.o]**: the jump table behind `kdspioctl` sends request 0 to the subsystem table's `+0x11c` operation and request 1 to `+0x120`, each only for the control minor, and
`dsp_probe` allocates that table and fills it by copying `indigo_dd.o`'s `.data` template (`kdsp_init_resource`), whose `+0x11c` and `+0x120` are `dsp_reset` and `dsp_activate`; `dsploader` issues requests 0 and 1. The caller is therefore the same user program as in 5.3: `/etc/rc2.d/S83audio` (the same script, hash above) runs `dsploader -a hdsp.lod`, which opens
`/dev/hdsp/hdsp0control` and issues ioctl 1. A 6.5 boot with the audio package installed and an audio node present runs the same wait with no timeout. The earlier note expected the open to fail on 6.5; the framework's
`kdspopen` is part of `kdsp.a`, so that expectation had no support. Whether a given 6.5 install lays the device nodes and the `dmedia_eoe` package is a property of the install.

### Can a DSP56300-family core run the PROM chime?

**Yes, with 56001 specifics; inferred from the decode and the manual.** The 396-word table (the page's `0xbfc43360` and `0xbfc46480` copies, identical) decodes as ordinary DSP56000-family code (the 56300 decoder rejects only 13 words, all the data tables at `p:$e179` to `$e18b`); the program and its 80 L-pairs are self-contained
(it copies its own player to internal program RAM at `p:$40`, its parameters to `y:$0`, the pairs to `l:$1a`, and reads only SRAM words 2 and 3 as inputs and writes words 0 and 1 as outputs). What it needs:

- **The DSP56001's on-chip Y data ROM.** It writes `6` to the operating mode register (`movec #6,omr`: mode 2 plus the data-ROM-enable bit, bit 2, **established** in the 56001 manual, section 6.4.3.2, and the manual's own example uses the same instruction) and then runs four interpolating oscillators over `y:(r0+n0)` with `r0` to `r3` at `y:$100`, `$120`, `$140`, `$160` and modulo 256:
  the table at `y:$100`-`$1ff` is the 56001's factory **four-quadrant sine ROM**. Its 256 values are tabulated in the part's data sheet, now held, and are reproduced by round-to-nearest of 2^23 x sin(2 pi n / 256) with +1.0 clamped (checked 2026-11-26; [audio-dsp56001](audio-dsp56001.md#the-factory-roms)). The usual 56300 core has no such ROM, so the table has to be supplied; the chime's pitch and timbre depend on it. No program copies a table to `y:$100`: **inferred** from that, not read.
- **56001 peripheral addresses and semantics**, not the 56300's: bus control `x:$fffe`; port B `x:$ffe0` (control, cleared: general-purpose pins, **no host port**), `x:$ffe2` (direction), `x:$ffe4` (data: the bit-banged HAL1 writes and the one read); port C control `x:$ffe1` (`0x1f8`: SSI pins);
  SSI `x:$ffec` and `$ffed` (control, 24-bit asynchronous words), `$ffee` (status, polled on bit 6), `$ffef` (data). Its address space also has the HPC1 peripheral bus at `y:$fffc` and `$fffd` (headphone converters) and the host SRAM at `y:$8000` and `p:$e000`.
- **Reset and memory map**: mode 2 reset fetch at `p:$e000` (external program memory, the SRAM), internal program RAM at `p:$0000` to `$01ff`, internal X and Y RAM at `$0000` to `$00ff`.
- **No interrupts, no host port, no timer, no DMA**: it polls the SSI transmit-ready bit and never enables an interrupt, so the interrupt vector layout differences do not matter to it. It does use modulo addressing, the `do` loop, `rep`, `movem` to program memory, long (`l:`) moves, `macr` and `mpyr`: all in the 56300 instruction set and encodings the decoder accepts, but status-register and loop-flag corner cases were not checked.

The IRIX microcode `hdsp.lod` needs far more: DSP interrupts and the vector table (`jset` on `y:$ffe8` bits 0, 5, 6 and 7), HPC1 DMA (`y:$ffe0` to `$ffe4`, `$ffec`), the handshake, HAL1 through port B, and the SSI. It is not needed to boot.

### Open after this reading

Whether the status bits are write-zero-to-clear (inferred above, with a reason, not measured); the sine and companding ROM contents are now settled in [audio-dsp56001](audio-dsp56001.md#the-factory-roms). The command loop is decoded on [audio-rings](audio-rings.md) and the polarity of `+0x1a4` is settled above. Filed in [questions/ip20-audio.md](../../questions/ip20-audio.md).

## What a full model needs

A real DSP56001 core (a user's manual is held, **no** core is implemented anywhere we hold): X, Y and P memory and the three
external spaces mapped as above; the on-chip peripherals the programs use (SSI, port B, port C control, bus control, interrupt
priority, the two external interrupts); the HPC1 DMA engine, handshake and interrupt block with the DSP-side registers at
`y:$ffe0`..`$ffed`; HAL1's register file behind port B ([HAL1](../../devices/hal1/README.md)); the SSI sample path with
transmit and receive ready flags; the microcode file the driver loads (`hdsp.lod`, held); and an audio output. The boot chime is the one
program that would run end to end, because its microcode is **held** in the PROM and its behaviour is documented; it is the natural
first test of a core.

## Open questions

See [questions/ip20-audio.md](../../questions/ip20-audio.md).

## Review (2026-11-23)

Examined revision `d1fdfb18` against both PROM images (4.0.5D `e6e1f1ed...`, 4.0.5G `ae35c097...`), the shipped `ide.IP20` of Diagnostics 5.2
(sha256 `744fdebc31843998a3e7d1452873eb8eaf0560c17b8f051da79564ba28fedf14`, disassembled with capstone, not Ghidra), the 6.5.7 files the page
cites, the DSP56001 manual and the Usenet posts. Not re-checked: the tune player and tune data in the PROM table, the DSP echo handler in the
diagnostic's DSP text, `kdsp.a` and the claim that `hdsp.o` is not held for any release (the claim was wrong; see the driver section).

Confirmed from the binaries: the 396-word table is identical in both PROMs (`0xbfc43360`, `0xbfc46480`) and followed by the same 80 pairs; the
player's whole sequence in both builds (stores of 1 and 8 to `+0x1b0`, word 0 = -1, `volume` into word 2, tune type into word 3, the copy
destinations `0xbfbe8000` and `0xbfbe8630`/`0xbfbf8630`, wait argument `0x32`, 24-bit mask on word 0, 1 or 2, bit 7 of word 1) and that the two
builds differ only in constants; the DSP words (bus control 4, mode register 6, port B `0x7fff`, port C, SSI `0x6000` and `0x3100`, port C
`0x1f8`, the five write triples for registers 6, 2, 9, 10 and 12, the read word with register field 5, word 1 and word 0 stores, the
volume test and the `p:$e0b7` finish); the SSI bit decode against the manual (WL = 11 is 24-bit words, TE and RE set, frame sync length bit 8,
clock direction clear, asynchronous); the port B word format; the host side of the diagnostic's handshake, DMA and SRAM tests in the Diagnostics
5.2 image, including the DMA direction (1 for memory to DSP, 3 for DSP to memory), which upgrades the direction, handshake, interrupt status
clearing, DMA-address and SRAM-test rows to **[diag image]**.

Corrected here: the chime is not source-only (the PROM calls the player with sound at `0xbfc015fc` and with tunes 1 and 2 elsewhere); the
mode register store was missing from the DSP step list; the manual section cited for the reset vector was the DSP56000 sibling's; the
sign-extension bits are defined by the header, not inferred; the revision-key note now carries the one hinv capture found (revision 3);
every fact now carries a basis tag, and the **[source]** ones are named as such; the HPC1 register file's direction field now matches.

New finding for the HAL1 file: the diagnostic accepts an interrupt when the tested status bit reads 0, so the status register is active low (the
register file now says inferred). The hdsp.lod quote shows the same first word as the PROM program.

Graded down or left open: the SRAM relation is established for four 4K ranges only; the whole-array rule stays inferred; the `& 0xfff` DMA
address mask is the test's, not the register's width.
