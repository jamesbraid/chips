# IP20 audio: what the microcode and the DSP diagnostics do to the DSP's peripherals

The DSP56001 on an IP20 board runs one of three programs: the PROM's chime program, the IRIX microcode `hdsp.lod`, and the
diagnostics' two test programs. This page collects what they do to the parts of the system that are not the DSP core: the HPC1 interface
registers seen at `y:$ffe0` to `$ffed`, HAL1 behind port B, the SSI, the timer and the interrupt priority register. It is the register-level
companion of [the ring protocol](audio-rings.md) and of [the audio platform page](audio.md). Labels as in [AGENTS.md](../../AGENTS.md).

**Basis.** The tags are **[source]** (the public IRIX source tree: the standalone diagnostics under `stand/arcs/ide/IP20/dsp/`, the
PROM source under `stand/arcs/IP20prom/`, the kernel header `irix/kern/sys/IP20.h` and the shipped header `hdsp_kern.h`), **[lod]** (the
shipped microcode, read with a DSP56300-family decoder and the DSP56001 manual) and **[PROM]** (the shipped PROM table). A fact read from
a program is a **software expectation**: it shows what the program needs the hardware to do, and nothing was measured on a board. No HPC1 or HAL1
document is held. Where a short immediate is shown, the decoder's `move #$08,x1` means X1 receives `$080000` (see the
[ring page](audio-rings.md)).

## The HPC1 interface as the DSP programs use it

Offsets are the DSP's Y-space addresses; the host offset is `0x180 + 4 * (address - $ffe0)`. A DSP access to this block is an external I/O
access and takes the four wait states the programs configure (below).

| DSP address | Host | Software expectation | Grade |
|---|---|---|---|
| `y:$ffe0` | `+0x180` | transfer count in **DSP words**. The microcode never exceeds 1024 (a 4 KB page of 32-bit locations); the diagnostics use 48. The shipped headers call it 16 bits wide. | established for the unit; width 16 **[source]** |
| `y:$ffe1` | `+0x184` | bits 15:0 of the memory-side **byte** address. The microcode writes a 24-bit accumulator here, whose bits 23:16 are generally not zero, so bits above 15 must be ignored. | established **[lod]**; the width is **[source]** |
| `y:$ffe2` | `+0x188` | bits 27:16 of the byte address: the diagnostics write `$840` for `0x08400000` and mask the host-side value with `0xfff`. The microcode writes at most `$fff`. The address is 28 bits. | established **[source] [lod]** |
| `y:$ffe3` | `+0x18c` | **start address, in DSP words, of the transfer in the DSP's Y-space view** of the SRAM, counting up by one per word. The host test programs the DMA to the buffer the DSP program declares at `y:$c030` with `0xc030`. The microcode also points it at its own descriptor words, so the engine reaches any SRAM word, not only buffers. On-chip memory is not reached (inferred from the microcode keeping every DMA'd structure in external SRAM). | established **[source] [lod]** |
| `y:$ffe4` | `+0x190` | `1` starts a transfer from host memory to the DSP, `3` one from the DSP to host memory. Bit 2 (folded) is never set by any program. Whether the go bit clears itself is not shown: every program writes it afresh and waits on interrupt status bit 0. | established for 1 and 3; folded **unknown** |
| `y:$ffe5` | `+0x194` | free-running 24-bit counter, read only. The microcode timestamps sample times with it and measures instruction speed against it. The diagnostic's comment calls it the GIO bus clock; the rate is not stated in any held source. | established for the use; rate **unknown** |
| `y:$ffe6` | `+0x198` | handshake transmit: a DSP store sets host interrupt status bit 1; a host read sets DSP interrupt status bit 5 | established |
| `y:$ffe7` | `+0x19c` | handshake receive: a host store sets DSP interrupt status bit 6 (the microcode clears it and ignores it); a DSP read sets host interrupt status bit 2 | established |
| `y:$ffe8` | `+0x1a0` (the host's own status register there numbers its bits 0 to 2) | DSP interrupt status: bit 0 end of DMA, bit 5 host read the transmit word, bit 6 host wrote the receive word, bit 7 software yield (below). **Write zero to clear**: every program clears a bit by storing the complement of its mask. | established **[source] [lod]** |
| `y:$ffe9` | `+0x1a4` (the host's mask register there has its own bits) | DSP interrupt mask, **1 enables**: the diagnostic enables bits 5 and 6 with `(1<<5)\|(1<<6)`; the microcode starts with bits 0, 5, 6, 7 enabled (`$e1`) and sets and clears bits 1 to 3 around its HAL1 interrupt work (`p:$e9bf` to `$ea3a`; what those bits are is **unknown**). | established **[source] [lod]** |
| `y:$ffea` | `+0x1a8`, not named by any shipped IRIX header (the diagnostics' include file names it) | interrupt configuration: `$61` in the DSP diagnostic, `$3e1` in the audio diagnostic and the microcode (bits 0, 5, 6 always; 7, 8, 9 added). Never read back. The microcode also clears status bits 8 and 9 (`p:$e5e7`, `$e5ea`); what they are is **unknown**. | meaning **unknown** |
| `y:$ffeb` | `+0x1ac`, not named by any shipped IRIX header (the diagnostics' include file names it) | interrupt polarity: `0` at start-up; the microcode toggles bit 7 (`0` then `$80`) to raise its software-yield interrupt | bit 7 inferred, others **unknown** |
| `y:$ffec` | `+0x1b0` | the miscellaneous register the host also writes. The microcode stores `8` at start and before every header fetch and index update, and the ring descriptor's value before each data move (`8` for the control rings, `$48` for a sample ring: 24-to-32 bit sign extension on DSP-to-memory moves). Bit 0 is the host's DSP reset, so the DSP must never write 1. | established for the values; shared register inferred from the identical meaning |
| `y:$ffed` | `+0x1b4` | DMA ballistics: `$4100` in all three programs; the host driver never writes `+0x1b4`. The fields are **unknown**. | unknown |

The host side values: `+0x1a4` the host interrupt mask. **Both IRIX drivers store 6 after hooking the interrupt** (`indigo_dd` `dsp_init`; `hdsp.o`
`hdspinit`: a store of 0, then 6 once `setlclvector` has run) and the shipped header says "1 enables" for the three sources, so the
polarity is **1 enables**, bit 1 (the DSP wrote the handshake word) and bit 2 (the DSP read it) are enabled and end of DMA (bit 0) is not.
This corrects the earlier reading, which found only the store of 0. **Established [source] [6.5 indigo_dd] [5.3 hdsp]**. `+0x1a0` host status:
the 5.3 `hdsp.o` clears bit 1 with a store of all ones but bit 1 (the 6.5 driver uses a read-modify-write), which sets bits 0 and 2 if the register held a plain value; the
driver would then see its handshake-read interrupt at once and storm. Write-zero-to-clear is therefore required for 5.3 to work: **inferred**
(software expectation, one reading each).

### Worked example of one transfer

The microcode builds a byte address from a page number and an in-page offset. For a ring whose data starts at physical `0x08a45010`
the descriptor holds page `0x8a45` and offset `0x010`. It stores `offset + (page << 12)`, truncated to 24 bits, into `y:$ffe1`, and `page >> 4`
(`0x8a4`) into `y:$ffe2`; the count is the smaller of the words left in the ring, the words the host has, the SRAM buffer's room and the words
left in the page. For a data move it writes `1` or `3` to `y:$ffe4` after `y:$ffec`. When the DMA ends status bit 0 rises and the interrupt handler
continues the transfer by jumping through an address stored at `p:$e56d`. **Established [lod]** for the sequence; a qtest can discriminate:
(1) a transfer of N words reads or writes exactly N consecutive SRAM words; (2) bits above 15 of `y:$ffe1` and above 11 of `y:$ffe2` are
ignored; (3) an end of DMA sets bit 0 of both status registers; (4) a store of `$fffffffe` to the DSP status register clears only bit 0.

## Interrupts, vectors and priorities

**[lod]**, checked against the DSP56001 manual (Table 6-1 and figure 8-5 for the vector and priority bits). The microcode runs from
`p:$e000` in mode 2. It writes `$b009` to the interrupt priority register: IRQA and IRQB level-triggered at priority 0, the SCI at 1, the SSI
at 2. IRQA is the HPC1 (any enabled DSP status bit), IRQB is HAL1's interrupt output. The vectors it installs: `$08` IRQA (long, to `$e596`), `$0a` IRQB (long, to a
routine it copies into internal program RAM at `p:$74`), `$0c` and `$0e` SSI receive (fast, one `movep` into `x:(r7)+`), `$10` and `$12` SSI transmit
(fast, a `movep` from `y:(r3)` then advance r3 by n3), `$1c` the SCI timer (long, to `$eb65`; `SCR = $2000`, `SCCR = $f`). The audio
diagnostic uses only IRQB at priority 0 and the DSP diagnostic only IRQA at priority 2.
Every HAL1 access is bracketed by writing `$3000` to the priority register twice (masking IRQA, IRQB and the timer, keeping the SSI) and
restoring `$b009` afterwards.

The microcode multitasks in software. A write of `0` then `$80` to `y:$ffeb` raises DSP status bit 7; its handler (`p:$eab7`) saves every register and the whole stack
and switches to the next task, which is how the microcode yields while it waits for ring space. This needs status bit 7 to be latched from a
polarity change and cleared by a store of zero (**inferred**). The SCI timer interrupt advances the 48-bit counter that command 2 returns.

## The SSI and the sample path

**[PROM] [lod] [source]**: all three programs write the same SSI setup (the PROM program with CRB `$3100`, the microcode then
`$f100`).

- CRA `$6000`: 24-bit words (WL = 11), prescaler unused. The frame-rate divider is zero, so every word starts a frame.
- CRB `$3100`: transmit and receive enabled; clock direction zero, so the bit clock is an **input**; shift direction zero, most significant bit
  first; frame sync length bit 8 set, a one-bit-clock sync (the manual's "Intel and National" format); asynchronous mode; normal, not network, mode.
  The microcode's `$f100` adds both interrupt enables.
- The SSI therefore has no clock of its own: bit clock and frame sync come from HAL1. A stereo frame is two consecutive 24-bit words, left then right;
  the programs alternate by counting words after enabling the SSI, so the left and right assignment is by order, not by a signal the DSP sees
  (**inferred**). A word is a frame, so HAL1 must produce a frame sync for each channel word (**inferred**).
- Converter resolution: the diagnostics treat a sample as 16 bits in the **upper** 16 of the 24-bit word and drop the low 8 bits when they read them
  back ("a 16-bit value shifted left 8"). **[source]** (`get_dsp16` in `audiosa.c`). The converters' actual resolution is **unknown**; the digital interface carries
  24 bits.
- The sine used by the audio diagnostic peaks at full scale: its digital loop-back expects a mean square amplitude within 0.02 percent of a
  full-scale 16-bit sine (`4194000` to `4195000` against the full-scale value `4194304`, defined in the source's header comment). The diagnostic copies the table from the DSP's on-chip data ROM at `y:$100`, so the ROM's peak
  is within about 0.01 percent of full scale in amplitude. **Inferred [source]**; see [the DSP56001 page](audio-dsp56001.md) for the ROM contents.

## HAL1 as the microcode drives it

The port B word format and register map are on the [HAL1 page](../../devices/hal1/README.md). What the microcode adds:

- **Start-up** (`p:$ec5c`, then `$eccc`): register 6 = 0; register 2 = 6; register 9 = 0; register 10 = 0; register 12 = 0; register 0 = `$32` and
  register 1 = `$30` (input gain 12 with microphone selected; the select bits are 1 line, 2 microphone); a read of register 5, the revision. The SSI
  is then configured; register 2 = 7, register 9 = 1, **register 10 = 1** (transmit started, internal 48 kHz clock, bit 7 clear), register 8 = `$1f`.
  Then it polls register 8 until bit 2 reads 0, writes type 1 and four data bytes to registers 12 and 11, polls until bit 3 reads 0,
  clears with `$18`, writes type 2 and four bytes (0, 0, 0, `$40`), and finally writes register 7 = 2. **[lod]**.
- **Interrupt status is active low.** The handler reads register 8 and dispatches to the source whose bit reads **0**: `jclr` on bits 2, 3, 0 and 1 in that order
  (load-image addresses `$d5ff` to `$d605`; the routine runs from internal RAM at `p:$74`). Each handler acknowledges by writing register 8 with its own bit **and bit 4** set (`$14`, `$18`, `$11`, `$12`), so a written 1 returns a source to idle; the
  diagnostic's `$1f` clears all five. Writing 0 forces a source pending (the diagnostic's "cause soft interrupts"). With the idle level 1, an event pulls the bit
  to 0. **Inferred [lod] [source]**, from two independent programs agreeing on the read polarity and the write-one-to-clear sense.
- **Interrupt enable (register 7) is active low as well.** The microcode's start-up value `0x02` leaves bits 0, 2 and 3 clear, the receive block, transmit block and
  transmit non-audio sources whose handlers it needs and the polling in the start-up sequence waits for (transmit block and transmit non-audio), and the receive non-audio
  source disabled; `0x0f` in the diagnostics masks all four. **Inferred [lod]**; the opposite sense would enable only the one source whose handler the transmitter never needs.
- **Rate fields.** The HAL1 register 9 and 10 rate field is the `HDSP_RATE_*` value of the header, bit for bit: bit 1 scales by 2/3, bits 3:2 select the source
  (0 a 48 kHz crystal, 1 a 44.1 kHz crystal, 2 video, 3 the AES receiver), bits 6:4 divide by 1 to 8. The shipped diagnostic computes the nominal rate
  as source, times 2/3 if bit 1, divided by the field plus one (`comp_swf`). **Established [source]** (header and diagnostic agree). The IRIX 6.5 driver creates three master
  clocks, 48 kHz crystal, 44.1 kHz crystal and AES receiver, and no video clock (`dsp_create_mclks`): **[6.5 indigo_dd]**.
- **Register 10 in normal use** is written `(rate & 0x7e) | 1`, so the production microcode never sets bit 7, which the PROM program and the diagnostics set.
  Bit 7 has no demonstrated function on the production path; the sources call it "no diagnostic mode" while it is **clear** in normal use, so its sense is **unknown**.
  Register 10 = `0x0d` is written when the output follows a digital input.
- **Nonaudio data** (registers 11 and 12): type 0 channel status, 1 user, 2 general control, four bytes per block, written from the transmit-block and
  transmit-non-audio handlers; the sample-rate byte of channel status comes from the rate (`p:$ef3f`: 48 kHz 2, 44.1 kHz 0, 32 kHz 3, anything else 1, the consumer
  format's sampling-frequency code). **[lod]**.

### Which edge latches a write

**Unknown, and not decidable from software.** Every write is three stores of one word in which only bit 14 changes (high, low, high) and the data bits and
register index are stable throughout, in the PROM program, the diagnostics and all of `hdsp.lod` (each writer toggles the strobe with an exclusive-or of
`$4000`). Latching on the rising edge, the falling edge or while the strobe is low give the same register contents. Reads drop bit 13 around the pin read in the same way.
A model may latch at the rising edge of bit 14, as it does now. A hardware measurement or the gate array's timing would be the only way to settle it.

## Converters and gain

- **Input attenuators.** The shipped audio diagnostic names the analogue input gain part as Analog Devices' AD7118 and works in 1.5 dB steps: its table of expected powers
  falls by exactly a factor of 10^0.15 per gain index (`84461716` to `59794316`, ratio 1.4125), and its worked examples take 16.5 dB for index 11 and 21.0 dB for index 14.
  **Established [source]** for the step; HAL1 registers 0 and 1 carry the index in bits 7:2, 45 steps (index 0 to 44) in the diagnostic. The part's own data sheet is not held.
- **Headphone and speaker converters** (`y:$fffc`, `$fffd`): the microcode writes the value 0 to 255 of the client's gain parameter (after a stepped ramp from a table) and the
  diagnostic checks that the output amplitude is proportional to the value (its test divides the measured mean square by the volume squared and accepts a fixed band), with 128 the
  nominal value and the test dividing the sine for values above it to avoid clipping. So the law is **linear in the value**, 8 bits wide; whether the converter is a
  multiplying DAC (the source calls them "MDAC") with 128 as unity is **inferred**. The PROM's chime volume is the same value (default 128 in 4.0.5D, 80 in 4.0.5G).
  The mapping from the client's decibel gain to this value is computed at run time by the IRIX kernel from tables built at attach time and was not extracted.
- **Parts** other than the AD7118 are not named in any held software or header. The digital interface is called an "AES transceiver" by the PROM source; the diagnostics' comment
  on the channel-status check refers to a "3436 doc" without naming the part. **Unknown.**

## Clocks and timing

- **The PROM's `tx_ctl = 0x8d`.** The write selects source 3, the AES receiver, with no scaling and transmit enabled, and the PROM source's comment says so. The tune data in the
  same source assumes 48 kHz: every note frequency is scaled by `256/48000`, and the full chime lasts 83,782 samples, so it plays for 1.745 s at 48 kHz.
  The PROM plays the chime on every boot with the default volume, with no check for a digital input, so on a board with none connected the AES source must still deliver a usable clock, or the chime plays at whatever
  a free-running receiver yields. Which is true is **unknown**; **48 kHz is the only rate the software assumes**, **inferred**, and a model should use it for source 3 when no digital input exists.
- **Bus control** `x:$fffe` = `$0004` in the PROM program and the microcode: the register holds four 4-bit wait-state fields, X memory, Y memory, P memory and I/O from the top
  nibble down (DSP56001 manual, section 9.2.2 and figure 9-10). So the **external SRAM has zero wait states in all three spaces and external I/O has four**. Established for the
  register value and the manual's layout **[PROM] [lod]**. The I/O wait states apply to the HPC1 interface, the Z85C30s, the clock chip and the converters at `y:$ffc0` and above.
- **DSP clock.** No source states the crystal. The PROM source gives its 100-iteration `do` loop of `nop` as a 10 microsecond delay, which makes an instruction cycle 100 ns and the clock
  20 MHz, the figure the earlier note took from a third-party emulator. The audio diagnostic times a 99,996-cycle loop against the HPC1 counter, but its comment, its variable name and its arithmetic imply three different durations (0.1 s, 10 ms and 20 ms), so it
  gives no usable figure; no source is a measurement. **Inferred 20 MHz.**
- **The 50 microsecond probe.** The PROM's chime program reaches its first store to SRAM word 1 after about 150 instruction cycles including a 100-cycle delay, so it finishes
  well inside 50 microseconds at either clock figure: **inferred**.

## What a model needs to get right

- DMA: the table above, in particular byte addressing on the memory side and word addressing on the DSP side, 24-bit words with the upper byte dropped from memory and zero-extended
  (or sign-extended with `$48`) to memory, write-zero-to-clear status, and an end-of-DMA bit that the DSP waits on.
- Interrupt status read and clear sense on HAL1 as above; register 5 reads a value with bit 7 clear.
- A HAL1 transmit-block event for the start-up poll to pass; without it the microcode never leaves its start-up loop (`p:$ecf4`).
- SSI as a slave with a word clock supplied by the model, left word first.
