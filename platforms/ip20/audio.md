# IP20 audio: the DSP56001 block as the host sees it

The Indigo's audio is a DSP56001 and 32K words of SRAM wired to the first HPC1, plus the [HAL1](../../devices/hal1/README.md)
gate array the DSP drives. This page is the host side: the HPC1 registers and SRAM window, how the PROM uses them, what the
programs that run on the DSP do, how IRIX's driver is organised as far as the held objects show, and what a QEMU model has to do
at two levels. Labels as in [AGENTS.md](../../AGENTS.md): **established**, **inferred**, **unknown**. The older
[Hollywood DSP page](../../devices/hollywood-dsp/README.md) lists the same registers from the shipped headers alone; this page
supersedes its **inferred** grades where cited. Register offsets are in [the HPC1 page](../../devices/hpc1/README.md#dsp-audio-interface);
the interrupt wiring is in [interrupts](interrupts.md).

**Basis tags.** An **established** fact says what it rests on, so a hardware page knows what it may cite: **[PROM]** read in both shipped
PROM images; **[diag image]** read in the shipped Diagnostics 5.2 `ide.IP20` (a 1994 build, so the DSP text in it is an earlier build of the
public diagnostic); **[source]** stated only by the public 6.5.7 source or its headers, no shipped binary read. A fact with no tag is
**[source]**. A **[source]** fact is a software expectation, not hardware behaviour.

## Sources and what was not available

- **Public IRIX source (6.5.7 tree), by path:** the DSP diagnostics `stand/arcs/ide/IP20/dsp/` (`dsp_diag.c`, `dsp_diag.asm`,
  `dsp_sram.c`, `audiotst.asm`, `audiotst.h`, `hdsp.inc`) and the PROM's own audio probe `stand/arcs/IP20prom/hello_tune.c` and
  `hello_tune.asm`, and the host-side audio test `audiosa.c`. Facts they state are **established** by the evidence order but tagged
  **[source]** here unless a shipped binary was read; the DSP programs' comments are the only description of the HAL1 registers.
- **Shipped PROM images** 070-8116-004 (4.0.5D) and 070-8116-005 (4.0.5G): the DSP program the PROM loads is in both
  (**established**); the two builds carry **identical** 396-word text tables (`0xbfc43360` in 4.0.5D, `0xbfc46480` in 4.0.5G) followed by
  the same 80 pairs. The author compared the opening of the table (56 words) with the source of `hello_tune.asm`; the review decoded
  words 0 to 63 by hand against the DSP56001 manual (bus control, operating mode, port B, port C, SSI, the five register stores, the
  revision read, the state words and the volume test, and the finish at `p:$e0b7`) and they match the source. The rest of the table,
  the tune player and tune data, was not decoded. The program bytes are not reproduced here.
- **Shipped kernel objects:** the IP20 `kdsp.a` archive holds three objects (`kdsp_di.o`, `kdsp_events.o`, `audutil.o`). They are
  the **device-independent** audio framework (resources, ports, connections, sample-rate conversion helpers, event queues); a
  list of their symbols shows no `HPC1` register access and no DSP loader, and `strings` finds no hardware names in them. The
  Indigo-specific driver is `hdsp.o`, a separate object that is **not held** for any release. So the host driver's register
  sequence is **unknown**; what follows about it comes from headers and the diagnostics.
- **Shipped developer headers** `hdsp.h`, `hdsp_kern.h`, `IP20.h` (names, structure, limits): software expectation, **inferred** where
  no code confirms.
- **Shipped `ide.IP20` of Diagnostics 5.2** (sha256 `744fdebc...fedf14`): the host side of the DSP functional test and the SRAM test
  was read in it and matches the 6.5.7 source on every point used below (see the tags and the Review section). The diagnostic's DSP text
  (419 words) and Y data (48 words) are in the image; its opening words and the SRAM-map test's address constants match the source.
- **DSP56001 user's manual** (1990): the SSI, port B and OMR bits and the mode 2 reset vector (sections 3.3.5.1 and 8, reset
  processing state), **established** for the manual.
- **Not available:** any HAL1 or HPC1 specification, a DSP disassembler (none held or installed here; I decoded the few
  instruction words I needed by hand against the manual's encoding and the matching source), the microcode IRIX loads
  (`hdsp.lod`, named in 1994 Usenet posts for IRIX 5.x, message `3cko8h$833@gazette.engr.sgi.com`; not held), any Indigo `hinv`
  capture, any hardware read.

## HPC1 DSP registers: what the diagnostics add

The DSP interface registers are at `HPC1+0x180` to `+0x1b4` (see the [HPC1 page](../../devices/hpc1/README.md)). The ide DSP
functional test (`dsp_diag.c`) exercises them from the MIPS and its DSP program (`dsp_diag.asm`) from the DSP side, so this is the first
source that shows **behaviour**:

| Fact | Evidence | Label |
|---|---|---|
| The CPU interrupt status register (`+0x1a0`) is cleared by storing 0 (all three bits) or by storing the value read with one bit cleared; a bit set by a source stays set until then. The test reads back 0 after a store of 0. | `dsp_diag.c`; diag image | established as software behaviour **[diag image]** (store of 0 and the masked read test at `0x8851f1d0`, read-modify-write clears at `0x8851f328`, `0x8851f528`, `0x8851f8e4`); whether the bits are write-zero-to-clear or plain read-write bits cleared by software is not distinguishable here |
| Bit 0 is end of DMA, bit 1 the DSP wrote the handshake transmit word, bit 2 the DSP **read** the handshake receive word. | `dsp_diag.c`, `IP20.h`; diag image | established **[diag image]** for the use (it polls bit 0 after a DMA, bit 1 before reading `+0x198`, bit 2 after storing `+0x19c`); the names of the bits are **[source]** (header) |
| The handshake: the host stores a 16-bit value to `+0x19c` (receive); when the DSP's interrupt handler reads it, status bit 2 sets (host acknowledge). The DSP then stores a value to `+0x198` (transmit) and status bit 1 sets; the host reads `+0x198`. The DSP echoes the **complement** of the 16-bit value; a stored 0 makes it return its running count of host stores instead (33 after the 32 echo cycles plus the diagnostic result word). | `dsp_diag.c`, `dsp_diag.asm`; diag image | host side established **[diag image]**: 2 passes of 16 values (`0x8851f7e4` loop), expected value is the 16-bit complement of the value stored, a zero store (`0x8851fa28`) then expects `0x21` (33) at `0x8851fb94`. The DSP's echo and counting is **[source]**: its handler in the image's DSP text was not decoded |
| A DMA run: store the word count (`+0x180`), the memory address low 16 bits (`+0x184`) and the next 12 bits (`+0x188`, the diagnostic masks to `0xfff`, so a 28-bit address), the peripheral-bus (DSP) address (`+0x18c`), then `+0x190` with bit 0 (go). End of DMA sets status bit 0. Bit 1 of `+0x190` **set** moves data from the DSP to memory (the diagnostics' read); clear moves memory to the DSP. | `dsp_diag.c`; diag image | established **[diag image]**: count `0x30` to `+0x180`, low 16 address bits to `+0x184`, `(addr >> 16) & 0xfff` to `+0x188`, `0xc030` to `+0x18c`, then `+0x190` = 1 (`0x8851f588`, the run whose failure text says "from the MIPS to the DSP") and 3 (`0x8851f684`, "from the DSP to the MIPS"); this settles the HPC1 page's recorded direction conflict in favour of the shipped header (0 is memory to DSP), and the HPC1 register file now says so. The `& 0xfff` is the test's own mask: the register's width is not shown (28 bits is **inferred**) |
| The DSP address used in the DMA is `0xc000 + count` for both directions of a 48-word test. What that value is (a start, an end, or an offset into a window the DSP maps) is not shown. | `dsp_diag.c`; diag image | established as a fact of the test **[diag image]** (`0xc030` at `0x8851f578`), meaning unknown |
| Data moved by DMA is 24 bits per word (the readback is masked to `0xffffff`); the 32-bit slot's upper byte is not part of the contract. Folded mode (bit 2 of `+0x190`) is never used by any held code. | `dsp_diag.c`, header; diag image | established for the test **[diag image]** (mask at `0x8851f760`; the image stores only 1 and 3 to `+0x190`); folded mode **unknown** |
| `+0x1b0` stores: 1 holds the DSP in reset, 8 runs it with the 32K-word SRAM, `0x48` runs it with the sign-extension mode for 24-bit peripheral reads. | `dsp_diag.c`, `hello_tune.c`, `dsp_sram.c`, `IP20.h` | values established **[PROM]** (1 and 8 at `0xbfc01f78`, `0xbfc02040` in 4.0.5D; 9 at `0xbfc0089c`) and **[diag image]** (1 at `0x8851f110`, `0x48` at `0x8851f238`); bit meanings (reset, 32K SRAM, bits 6:4 the 24-to-32 bit signed read) are **[source]** from the header, so the meaning of `0x48` is a software expectation, not inferred |
| The SRAM test (`dsp_sram`) holds the DSP in reset (store 1), then writes and reads all **32768 words at 4-byte spacing**, checking 24 bits. | `dsp_sram.c`; diag image | established **[diag image]** (`0x8851e12c`: store 1; base `0xbfbe0000`, count `0x8000`, size 4, mask `0xffffff`) |
| DSP-side view: the same registers appear as DSP Y-space words, `y:$ffe0` count, `$ffe1` address low, `$ffe2` address high, `$ffe3` peripheral address, `$ffe4` DMA control, `$ffe5` counter, `$ffe6` handshake transmit, `$ffe7` handshake receive, `$ffe8` interrupt status, `$ffe9` mask, `$ffea` interrupt configuration, `$ffeb` polarity, `$ffec` miscellaneous control, `$ffed` burst control. The DSP's status register uses its **own** bit numbers (DMA done 0, handshake transmit 5, handshake receive 6), not the CPU's 0, 1, 2; the DSP clears a bit by storing the complement. Both IRIX DSP programs store `0x0008` or `0x0048` to miscellaneous control, `0x4100` to burst control, and `0x61` or `0x3e1` to configuration. | `hdsp.inc`, `dsp_diag.asm`, `audiotst.asm`; diag image | register map **[source]**; the diagnostic's own stores (`0x61`, `0x48`, `0x4100`, interrupt priority 3) are **[diag image]** (words 0 to 17 of its DSP text); `audiotst.asm`'s are **[source]**; the HPC1 page lists the CPU side only |
| The DSP also sees the Z85C30 serial controllers (`y:$fff2` etc., one 4-word step per controller), the real-time clock (`y:$ffc0`) and the headphone converters (`y:$fffc/$fffd`) through the HPC1 peripheral bus; the diagnostic DSP program exercises the first two. | `dsp_diag.asm`; diag image | established that the diagnostic does so (`y:$ffc0`, `$fff2`, `$fff6`, `$fffa` constants appear in the image's DSP text) **[diag image]**; the HPC1 base for each stays the HPC1 page's |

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
   absent, because the pins float high, is stated only by a comment in `hello_tune.c` (**[source]**); the PROM only tests the bit.
4. What the DSP does in those 50 microseconds, decoded from the shipped table (words 0 to 63 and the finish at `p:$e0b7`, **[PROM]**):
   program the bus-control register (4 wait states), write the operating mode register with 6 (mode 2 and the on-chip data ROM
   enabled, DSP manual 6.4.3), set up port B and the SSI, pulse HAL1 registers 6, 2, 9, 10 and 12 once each, read HAL1 register 5 into
   word 1, set word 0 to 1, then read word 2: if it is 0 set word 0 to 2 and halt in a loop; otherwise copy its inner player code into internal
   RAM, ramp the headphone converters up one step at a time, play the tune selected by word 3 (0 the power-on chime, 1 the power-off
   chime, 2 a graphics-failure tone) from tables in the L pairs through a four-voice linear-interpolating oscillator mixed to the
   SSI, and set word 0 to 2 when it finishes. The program is a boot chime and a revision probe, **not** a self-test of the DSP.
   (The path after the volume test is **[source]**: the tune player and its data in the PROM table were not decoded. The chime is
   not only a source feature: 4.0.5D calls the same player with flag 0 and tune 0 at `0xbfc015fc` (start-up function at `0xbfc015c0`),
   with tune 1 at `0xbfc019e4`, `0xbfc01a10` and `0xbfc01a44`, and tune 2 at `0xbfc0306c` (4.0.5G has the same six call sites, arguments not checked); what reaches
   each site was not traced. Each call returns after the same 50 microsecond wait, so one hook serves them all. Whether the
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

**Unknown.** The IRIX 6.5 object that attaches the hardware (`hdsp.o`, and `kdsp.a` above it) is not held for IP20, so what the
probe reads and writes is not read. What is established from the headers and the diagnostics is the contract the driver must be
using: reset and release through `+0x1b0`; microcode load through the SRAM window or DMA; two ring buffers of host-memory commands
carried by the handshake registers (`CMDBUFSIZE` 300 and `REPLYBUFSIZE` 20 locations in the header; the driver's states are
reset, initialising and running); the interrupt through the DSP bit of the local interrupt status. A conservative guess for a
model: attach needs the microcode running and answering at least the handshake. Without a DSP core there is no microcode to run,
so **IRIX audio on a no-core model most likely fails attach or reports no audio**; whether that is a clean failure (hinv shows
no audio, boot continues) is **unknown**. The cheapest way to find out is a model run of the 6.5 miniroot on a PROM-level model.

## The DSP software IRIX loads

The 1994 Usenet post names three files for the IRIX 5.x driver: `hdsp.o` in `/usr/sysgen/boot`, and a loader (`dsploader`) and
`hdsp.lod` under `/usr/etc/audio`. So the microcode lived in a file, was loaded by a userland tool, and reached the DSP by the driver
(**inferred** for the mechanism from file names). A second 1994 post (message-id `2l7r6d$4g8@linus.mitre.org`) quotes the head of `hdsp.lod` as a load record for `P E000` starting
`08F4BE 000004`, the same first word as the PROM's table; the rest of the quote is the start of a different program. None is held; the 6.5 packaging lists `hdsp` and `kdsp` master files and `mtune/kdsp`
but no microcode file name in what was read. **Unknown:** the file name in 6.5, the load method and the commands the microcode
accepts. The shipped header gives the command numbers and shared-memory offsets, below.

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

## What a full model needs

A real DSP56001 core (a user's manual is held, **no** core is implemented anywhere we hold): X, Y and P memory and the three
external spaces mapped as above; the on-chip peripherals the programs use (SSI, port B, port C control, bus control, interrupt
priority, the two external interrupts); the HPC1 DMA engine, handshake and interrupt block with the DSP-side registers at
`y:$ffe0`..`$ffed`; HAL1's register file behind port B ([HAL1](../../devices/hal1/README.md)); the SSI sample path with
transmit and receive ready flags; the microcode file the 6.5 driver loads (not held); and an audio output. The boot chime is the one
program that would run end to end, because its microcode is **held** in the PROM and its behaviour is documented; it is the natural
first test of a core.

## Open questions

See [questions/ip20-audio.md](../../questions/ip20-audio.md).

## Review (2026-11-23)

Examined revision `d1fdfb18` against both PROM images (4.0.5D `e6e1f1ed...`, 4.0.5G `ae35c097...`), the shipped `ide.IP20` of Diagnostics 5.2
(sha256 `744fdebc31843998a3e7d1452873eb8eaf0560c17b8f051da79564ba28fedf14`, disassembled with capstone, not Ghidra), the 6.5.7 files the page
cites, the DSP56001 manual and the Usenet posts. Not re-checked: the tune player and tune data in the PROM table, the DSP echo handler in the
diagnostic's DSP text, `kdsp.a` and the claim that `hdsp.o` is not held for any release.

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
