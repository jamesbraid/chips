# IP20 audio: what the microcode and the DSP diagnostics do to the DSP's peripherals

The DSP56001 on an IP20 board runs one of three programs: the PROM's chime program, the IRIX microcode `hdsp.lod`, and the
diagnostics' two test programs. This page collects what they do to the parts of the system that are not the DSP core: the HPC1 interface
registers seen at `y:$ffe0` to `$ffed`, HAL1 behind port B, the SSI, the timer and the interrupt priority register. It is the register-level
companion of [the ring protocol](audio-rings.md) and of [the audio platform page](audio.md). Labels as in [AGENTS.md](../../AGENTS.md).

The IRIX drivers (`hdsp.o`, `indigo_dd.o`) and `hdsp.lod` are held, so the answer to "does attach succeed with no DSP core" is
known: no. With an audio node in the PROM's tree, attach sleeps with no timeout until the DSP writes its alive word, so a model
needs that word or no audio node ([minimal model](audio.md#minimal-model-irix-attach), **established** for 5.3 `hdsp.o`, read for 6.5 `indigo_dd.o`).

**Basis.** The tags are **[source]** (the public IRIX source tree: the standalone diagnostics under the standalone diagnostic source (IP20 DSP tests), the
PROM source under the IP20 PROM source, the kernel header `sys/IP20.h` and the shipped header `hdsp_kern.h`), **[lod]** (the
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
| `y:$ffe4` | `+0x190` | `1` starts a transfer from host memory to the DSP, `3` one from the DSP to host memory. Bit 2 is the folded-mode bit (`HPC1DMA_MODE`, "0 normal, 1 folded", in the kernel header `sys/IP20.h`) and no program sets it: the microcode's control words are the constants 1 and 3 and ring descriptor words that hold only 1 or 3, and the diagnostics' host side stores only the go and direction bits. Whether the go bit clears itself is not shown: every program writes it afresh and waits on interrupt status bit 0. | established for 1 and 3; folded **unknown**, see [folded mode](#folded-dma-mode-and-the-unexplained-hpc1-bits) |
| `y:$ffe5` | `+0x194` | free-running 24-bit counter, read only. The microcode timestamps sample times with it and measures instruction speed against it. The diagnostic's comment calls it the GIO bus clock; the rate is not stated in any held source. | established for the use; rate **unknown** |
| `y:$ffe6` | `+0x198` | handshake transmit: a DSP store sets host interrupt status bit 1; a host read sets DSP interrupt status bit 5 | established |
| `y:$ffe7` | `+0x19c` | handshake receive: a host store sets DSP interrupt status bit 6 (the microcode clears it and ignores it); a DSP read sets host interrupt status bit 2 | established |
| `y:$ffe8` | `+0x1a0` (the host's own status register there numbers its bits 0 to 2) | DSP interrupt status: bit 0 end of DMA, bit 5 host read the transmit word, bit 6 host wrote the receive word, bit 7 software yield (below). **Write zero to clear**: every program clears a bit by storing the complement of its mask. | established **[source] [lod]** |
| `y:$ffe9` | `+0x1a4` (the host's mask register there has its own bits) | DSP interrupt mask, **1 enables**: the diagnostic enables bits 5 and 6 with `(1<<5)\|(1<<6)`; the microcode starts with bits 0, 5, 6, 7 enabled (`$e1`) and sets and clears bits 1 to 3 around its HAL1 interrupt work (`p:$e9bf` to `$ea3a`; what those bits are is **unknown**). | established **[source] [lod]** |
| `y:$ffea` | `+0x1a8`, not named by any shipped IRIX header (the diagnostics' include file names it) | interrupt configuration: `$61` in the DSP diagnostic and the slot test program, `$3e1` in the audio diagnostic and the microcode (bits 0, 5, 6 always; 7, 8, 9 added). Never read back. The slot test's comment at its `$61` store says the end-of-DMA and the two handshake sources are edge sensing and the two peripheral-bus inputs (bits 4 and 7) level sensing, so a set bit means edge **[source]**. See [below](#folded-dma-mode-and-the-unexplained-hpc1-bits). | bits 0, 5, 6 edge: **inferred** (one comment, bit numbers agree); bits 7, 8, 9: **unknown** |
| `y:$ffeb` | `+0x1ac`, not named by any shipped IRIX header (the diagnostics' include file names it) | interrupt polarity: `0` at start-up; the microcode toggles bit 7 (`0` then `$80`, p:$e591) to raise its software-yield interrupt, status bit 7. The slot test names status bits 4 and 7 as the two peripheral-bus interrupt inputs; with edge sensing on bit 7 (above), flipping the polarity of an idle input is an edge. | bit 7 effect **inferred**, others **unknown** |
| `y:$ffec` | `+0x1b0` | the miscellaneous register the host also writes. The microcode stores `8` at start and before every header fetch and index update, and the ring descriptor's value before each data move (`8` for the control rings, `$48` for a sample ring: 24-to-32 bit sign extension on DSP-to-memory moves). Bit 0 is the host's DSP reset, so the DSP must never write 1. Bits 2:1 (the header's "force /IRQA" and "IRQA polarity") are never set by any program, host or DSP. | established for the values; shared register inferred from the identical meaning |
| `y:$ffed` | `+0x1b4` | DMA ballistics (the kernel header's name, 16 bits): `$4100` in the microcode and both diagnostics' programs, which each store it once at start-up and never read it; the PROM chime program touches no DSP-side HPC1 register; the host drivers never write `+0x1b4`. The audio diagnostic comments the store as a workaround for an HPC1 bug. The fields are **unknown**. | unknown |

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
`p:$e000` in mode 2. It writes `$b009` to the interrupt priority register (field layout, with the page references, on [the DSP56001 page](audio-dsp56001.md#the-interrupt-priority-register-xffff)):
IRQA and IRQB level-triggered at level 0, the SCI at level 1, the SSI at level 2, the host port off. IRQA is the HPC1 (any enabled DSP status bit), IRQB is HAL1's interrupt output. The vectors it installs: `$08` IRQA (long, to `$e596`), `$0a` IRQB (long, to a
routine it copies into internal program RAM at `p:$74`), `$0c` and `$0e` SSI receive (fast, one `movep` into `x:(r7)+`), `$10` and `$12` SSI transmit
(fast, a `movep` from `y:(r3)` then advance r3 by n3), `$1c` the SCI timer (long, to `$eb65`; `SCR = $2000`, `SCCR = $f`; what it does, and that nothing depends on it, is [on the DSP56001 page](audio-dsp56001.md#the-sci-timer-1c)). The audio
diagnostic uses only IRQB at priority 0 and the DSP diagnostic only IRQA at priority 2.
Every HAL1 access is bracketed by writing `$3000` to the priority register twice (masking IRQA, IRQB and the timer, keeping the SSI) and
restoring `$b009` afterwards.

The microcode multitasks in software. A write of `0` then `$80` to `y:$ffeb` raises DSP status bit 7; its handler (`p:$eab7`) saves every register and the whole stack
and switches to the next task, which is how the microcode yields while it waits for ring space. This needs status bit 7 to be latched from a
polarity change and cleared by a store of zero (**inferred**). The SCI timer interrupt advances the 48-bit counter that command 2 returns and drives one timer-queue node whose action does nothing.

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
  back ("a 16-bit value shifted left 8"). **[source]** (`get_dsp16` in the host-side audio test). The converters' actual resolution is **unknown**; the digital interface carries
  24 bits.
- The sine used by the audio diagnostic peaks at full scale: its digital loop-back expects a mean square amplitude within 0.02 percent of a
  full-scale 16-bit sine (`4194000` to `4195000` against the full-scale value `4194304`, defined in the source's header comment). The diagnostic copies the table from the DSP's on-chip data ROM at `y:$100`, so the ROM's peak
  is within about 0.01 percent of full scale in amplitude. **Inferred [source]**; see [the DSP56001 page](audio-dsp56001.md) for the ROM contents.

## HAL1 as the microcode drives it

The port B word format and register map are on the [HAL1 page](../../devices/hal1/README.md). What the microcode adds:

- **Start-up** (`p:$ec5c`, then `$eccc`): register 6 = 0; register 2 = 6; register 9 = 0; register 10 = 0; register 12 = 0; register 0 = `$32` and
  register 1 = `$30` (input gain 12 with microphone selected; the select bits are 1 line, 2 microphone); a read of register 5, the revision, whose value the microcode throws away
  (the next write to the accumulator is a `clr a` at p:$ec9d, with no use in between; no other read of register 5 exists). The SSI
  is then configured; register 2 = 7, register 9 = 1, **register 10 = 1** (transmit started, internal 48 kHz clock, bit 7 clear), register 8 = `$1f`.
  Then it polls register 8 until bit 2 reads 0, writes type 1 and four data bytes to registers 12 and 11, polls until bit 3 reads 0,
  clears with `$18`, writes type 2 and four bytes (0, 0, 0, `$40`), and finally writes register 7 = 2. **[lod]**. The polls are [their own section](#the-start-up-poll-and-the-transmit-rate).
- **Interrupt status is active low.** The handler reads register 8 and dispatches to the source whose bit reads **0**: `jclr` on bits 2, 3, 0 and 1 in that order
  (load-image addresses `$d5ff` to `$d605`; the routine runs from internal RAM at `p:$74`). Each handler acknowledges by writing register 8 with its own bit **and bit 4** set (`$14`, `$18`, `$11`, `$12`), so a written 1 returns a source to idle; the
  diagnostic's `$1f` clears all five. Writing 0 forces a source pending (the diagnostic's "cause soft interrupts"). With the idle level 1, an event pulls the bit
  to 0. **Inferred [lod] [source]**, from two independent programs agreeing on the read polarity and the write-one-to-clear sense.
- **Interrupt enable (register 7) is active low as well.** The microcode's start-up value `0x02` leaves bits 0, 2 and 3 clear, the receive block, transmit block and
  transmit non-audio sources whose handlers it needs and the polling in the start-up sequence waits for (transmit block and transmit non-audio), and the receive non-audio
  source disabled; `0x0f` in the diagnostics masks all four. **Inferred [lod]**; the opposite sense would enable only the one source whose handler the transmitter never needs.
  **Bit 4 of the enable register** is never set: the only values `hdsp.lod` stores to register 7 are `$0f` (p:$e0b3), `$02` (p:$ed5b and, in the receive non-audio handler, p:$d63a) and `$00` (p:$e5f7, in the receive block handler after its `$11` acknowledge, which enables the receive non-audio source until that handler's `$02` masks it again), and the diagnostics' `$0f`, `$0b`, `$07`, `$0e`, `$0d` all
  have it clear. The microcode also never raises the soft interrupt: it writes register 8 only with `$1f`, `$18`, `$11`, `$12`, `$14` (every one has a source bit set), never 0. So nothing exercises bit 4
  of either register 7 or the soft bit of register 8 on a production path. Meaning **unknown**; a model may ignore bit 4 on write and read back what was written.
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

## Folded DMA mode and the unexplained HPC1 bits

What the sources show for each, read in full for the microcode and the drivers; **unknown** means no shipped or published software depends on it.

- **Folded mode (`y:$ffe4` bit 2).** The kernel header `sys/IP20.h` (6.5.7 source tree) says only "mode: 0 = normal, 1 = folded"; the shipped audio header `hdsp.h` defines a ring type `HRB_FOLDED`
  as "dsp (24b,24b) pair <-> mips 32b word" against `HRB_UNFOLDED` "dsp 24b word <-> mips 32b word", and its kernel companion declares folded and unfolded mover routines. **Nothing selects it.** The 5.3 `hdsp.o`
  defines only `hrb_write_unfolded`, `hrb_read_unfolded`, `hrb_kernel_isr` and `hrb_user_isr`; the 6.5 `indigo_dd.o` calls only the unfolded pair (from `dsp_start_dma`, `dsp_stop_dma` and `dsp_set_pvlist`). The microcode's control word for a
  ring is the constant 1, or 3 when the direction word is zero, written to the descriptor at p:$d063 to $d06b; its header-fetch DMAs store the immediates 1 and 3 (p:$e1ab, $e1c6, $e3f8, $e4ca); the ring format
  flag word of the acquire command is copied and never tested. So bit 2 is never set by any program. The packing of two 24-bit words into one 32-bit word is **unknown**. A guess from the header's pairing and from the
  diagnostics' use of 16 significant bits per sample (upper 16 of each 24-bit word) is two 16-bit halves, but no software shows which half is which, so it is not a fact. What would settle it: the HPC1
  specification (not held), or a DMA with bit 2 set from a known SRAM pattern on an Indigo (needs the owner's approval under the repository's hardware rule). A model should refuse or log the bit, not guess.
- **Interrupt configuration (`y:$ffea`).** The slot test program in the public tree stores `$61` with a comment saying that the end-of-DMA, handshake-transmit and handshake-receive sources (status bits 0, 5, 6) are edge sensing
  and the two peripheral-bus inputs (bits 4 and 7, which that program calls `DUART3` and `MODEM`) level sensing, so a set bit means edge (the standalone diagnostic source (IP20 DSP slot test)) **[source]**; every program keeps bits 0, 5, 6 set.
  The microcode and the audio diagnostic store `$3e1`, which adds bit 7 (edge by the same reading) and bits 8 and 9. No live code reads status bits 8 and 9: the two routines that clear them (p:$e5e7 and $e5ea) are not referenced from any
  instruction or data word of the load file. Bits 8 and 9 are **unknown**. A model that latches each source on the event gives the same result as edge sensing for the pulses these programs rely on.
- **Interrupt polarity (`y:$ffeb`).** Zero everywhere except the microcode's toggle of bit 7 (`$e591`: store 0, then `$80`) to raise its software-yield interrupt (status bit 7, handler p:$eab7); the handler's
  acknowledge is a store of zero to the DSP status register. With bit 7 edge sensing, a polarity flip on an idle input is the edge, so the model needs: a 0-to-1 change of polarity bit 7 sets status bit 7. **Inferred**
  (mechanism), established for the stores.
- **Burst register (`y:$ffed`, `+0x1b4`).** `$4100` from the microcode and the two diagnostic programs; never read; the host drivers never write it. The audio diagnostic comments the store as a workaround for an HPC1 bug and names two
  engineers for the details, with nothing else in the file; the kernel header calls the register the "DMA ballistics register (16 bit)". The fields are **unknown**. What would settle it: the HPC1 specification or the bug record. A model stores
  16 bits and lets them change nothing; the only checkable behaviour is that a write of `$4100` reads back `$4100`.
- **Miscellaneous bits 1 and 2 (`+0x1b0`).** The header names them "force /IRQA with polarity below" and "polarity of IRQA (1 = high)" and gives no more. No program ever sets either: the stores by the PROM, both host drivers, the diagnostics and
  the microcode are 1, 8, 9 and `$48`, and every microcode ring descriptor holds `$08` (control rings) or `$48` (sample rings) in its miscellaneous word. So the force-IRQA path is unexercised. Meaning is the header's (software
  expectation, one source) and behaviour is **unknown**; nothing depends on it. A model may implement the header (bit 1 asserts the DSP's IRQA input at the level bit 2 gives) or ignore both bits; a qtest can only discriminate the
  stored value.
- **HAL1 interrupt enable bit 4** is covered with the HAL1 interrupt notes above: never set by any program, meaning unknown.

## The start-up poll and the transmit rate

**The two polls** (p:$ecf4 to $ed05 and p:$ed25 to $ed35, **established [lod]**). After the SSI is running (CRB `$f100` at p:$ecd9) the microcode writes HAL1 register 2 = 7, register 9 = 1, register 10 = 1, and register 8 = `$1f`
(clear every pending source), then loops on a read of register 8: set the port B direction to `$7f00`, store `$6800`, store `$4800` (read strobe low), read port B, store `$6800`, set the direction back to `$7fff`, mask the byte with 4 and repeat while the
result is nonzero. That is the wait for the **transmit block** event (the source reads 0 when pending). It then writes type 1 and four zero bytes, and a second loop of the same shape, masked with 8, waits for the **transmit non-audio** event.
Both loops have **no timeout and no other exit**, and run with the interrupt priority register at `$3000` (IRQA, IRQB and the SCI timer held off; the SSI interrupts keep running, which is how the
transmit words keep flowing), restored to `$b009` at p:$ed61. So the start-up either gets both events or never completes. The host's activate returns on the alive word the microcode stores first (p:$e004), before these loops, so a model without the
events still boots IRIX, but the microcode never reaches its main loop (p:$e126) and every command sent to the DSP stays unanswered.

**Does it need real timing? No.** What the loops need is that each event appear at some time after the clear of register 8, and that nothing else is read. Specifically:

- The transmitter is started with register 10 = 1, source 0 and no scaling, the **internal 48 kHz clock**. Start-up never selects the video source or the AES receiver and never reads a receiver lock or rate status (the only
  other port B reads in the program are register 8 in the interrupt handler, register 3 in the receive-non-audio handler, and the discarded register 5 above). The digital-input and video clocks are therefore not involved.
- The block length is not stated by any held software. 192 frames is the AES/EBU channel-status block length and is **unknown** for HAL1; the microcode only uses the event, and writes four channel-status bytes per event
  after a non-audio event has set its pending flag (p:$e64f, $e602). A model may raise the transmit-block event on any cadence, for example every 192 frames of its own sample clock or a fixed timer. At 48 kHz 192 frames is 4 ms.
- One ordering constraint: the event must be raised **after** the register 8 store of `$1f` at p:$eced, or be raised again later. An event latched between the register 10 store and the clear is erased and the loop waits for the next one. A
  periodic event makes this harmless; a single event at transmitter start does not.
- Both events must be able to be raised again afterwards, because the interrupt handler acknowledges them one per block from then on (writes `$14` and `$18`).
- Other delays are plain counts, not waits for hardware: a 100-iteration `do` (p:$ec95) before the revision read, and a 400,001-iteration subtract-and-jump loop (p:$eca1) after the converter and receiver reset, of the order of a tenth of a second
  at an assumed 100 ns instruction cycle (**inferred**; cycle counts per instruction not checked against a timing table).
- The scheduler's one use of the HPC1 counter (`y:$ffe5`) is self-calibrating: at start-up the microcode measures the counter across two 49,998-iteration `rep` loops (p:$e02c to $e039) and uses one tenth of the difference as its idle interval
  (p:$e12d to $e169). A counter at any rate, or one that does not move at all (interval 0), only changes how often the idle loop scans the rings; it does not hang.

**Transmit rate decode** (HAL1 register 10, `tx_ctl`; the same field layout in register 9 for the receive side). The microcode writes `(rate & $7e)` merged with the stored go bit (the shadow word at y:$d63b starts at 1 and the microcode
never clears it on the paths read), where `rate` is the `HDSP_RATE_*` value of the shipped `hdsp.h` that the driver passes with parameter 4 (output rate) or 3 (input rate); after start-up that is `(rate & $7e) | 1`.

| Register bits | Field | Meaning | Source |
|---|---|---|---|
| 0 | go | 1 runs the transmitter | PROM table, microcode |
| 1 | scale | 1 multiplies the rate by 2/3 | `HDSP_C_RATE(x) = x << 1` in `hdsp.h` **[source]**; confirmed by the standalone audio diagnostic's `comp_swf` |
| 3:2 | clock | 0 48 kHz, 1 44.1 kHz, 2 video, 3 AES receiver | `HDSP_M_RATE(x) = x << 2`; the diagnostic's comment (its own numbering is one bit lower) |
| 6:4 | divide | divide by field + 1, applied after the 2/3 | `HDSP_S_RATE(x) = x << 4`; `comp_swf` computes the 2/3 first, then divides, in integer arithmetic |
| 7 | | set in the PROM's `$8d` and in every diagnostic store, never by the microcode; sense **unknown** | PROM, diagnostics |

Frame rate = base x (2/3 if bit 1) / (field 6:4 + 1), with base 48,000, 44,100, a video-derived rate (**unknown**; the 6.5 driver creates no video master clock) or the receiver's input rate. Examples: `$01` 48,000 Hz;
**`$05` 44,100 Hz** (source 1, so `HDSP_RATE_44100 = 4`; this is what the guest writes for a 44.1 kHz stream); `$03` 32,000; `$07` 29,400; `$11` 24,000; `$15` 22,050; `$21` 16,000; `$0d` the AES input rate;
`$13` is 48,000 x 2/3 / 2 = 16,000 (the header's "alternate" entry for 16 kHz). The header's constants are all consistent with the formula, for example `HDSP_RATE_10666_7` = 48,000 x 2/3 / 3 and `HDSP_RATE_7350` = 44,100 / 6.
The SSI delivers one 24-bit word per channel, left then right (above), so the word clock is twice the frame rate; the bit clock multiple is **unknown**, any value that fits 24 bits per word within the word period will do. The PROM's `$8d` is source 3 (the AES receiver), no scale, no divide, go, plus bit 7; the 44.1 kHz crystal would be `$85` or `$05`, so `$8d` cannot select it
(three sources agree: the header's `HDSP_M_RATE(1)` for 44.1 kHz and `HDSP_M_RATE(3)` for the AES rate, the diagnostic's table and its shift, and the PROM source's own comment). What clock source 3 delivers with no digital input is **unknown**
(clocks section below). Check against the earlier pages: the field description on the HAL1 page and in the
parameter table above was right; the one refinement is that the go bit is taken from the stored shadow, not forced.

## Converters and gain

- **Input attenuators.** The shipped audio diagnostic names the analogue input gain part as Analog Devices' AD7118 and works in 1.5 dB steps: its table of expected powers
  falls by exactly a factor of 10^0.15 per gain index (`84461716` to `59794316`, ratio 1.4125), and its worked examples take 16.5 dB for index 11 and 21.0 dB for index 14.
  **Established [source]** for the step; HAL1 registers 0 and 1 carry the index in bits 7:2, 45 steps (index 0 to 44) in the diagnostic. The part's own data sheet is not held.
- **Headphone and speaker converters** (`y:$fffc`, `$fffd`): the microcode writes the value 0 to 255 of the client's gain parameter (after a stepped ramp from a table) and the
  diagnostic checks that the output amplitude is proportional to the value (its test divides the measured mean square by the volume squared and accepts a fixed band), with 128 the
  nominal value and the test dividing the sine for values above it to avoid clipping. So the law is **linear in the value**, 8 bits wide; whether the converter is a
  multiplying DAC (the source calls them "MDAC") with 128 as unity is **inferred**. The PROM's chime volume is the same value (default 128 in 4.0.5D, 80 in 4.0.5G).
  The mapping from the client's decibel gain to this value is computed at run time by the IRIX kernel from tables built at attach time and was not extracted. The [hollywood-dsp page](../../devices/hollywood-dsp/README.md) gives the host gain parameters but no dB law, so the dB-to-value map stays unknown.
- **Parts** other than the AD7118 are not named in any held software or header. The digital interface is called an "AES transceiver" by the PROM source; the diagnostics' comment
  on the channel-status check refers to a "3436 doc" without naming the part. **Unknown.**

## Clocks and timing

- **The PROM's `tx_ctl = 0x8d`.** The value is bit 0 go, bits 3:2 = 3 (the AES receiver), no 2/3 scale, no divide, and bit 7. **Established** [PROM] [source] for the decode: the header's macros
  (read in the 6.5 `hdsp.h`, sha256 `06272b5f...`, revision 1.87, byte-identical to the copy under `refs/irix-media/6.5-base`, the June 1998 base set; a sysroot copy of the same bytes records no release, and the 5.3 header of the table on the audio page was not re-read for this)
  put 44.1 kHz at source 1 and the AES-derived rates at source 3, the diagnostic's rate table and its shift-left-one into register 10 agree (its digital-play test sets rate index 6, which shifts to `$0c`, and with `$81` makes exactly `$8d`), the PROM source's comment says "use aes clock", and `$8d` differs from the 44.1 kHz value `$85` in bit 3.
  The tune data in the same source is written for a 48 kHz frame rate: each increment is `f * 256 / 48000`, which decodes in both PROMs to equal-tempered C4, E4, G4 and C5 at 48 kHz (0.0 cents) and 146.7 cents flat (about 1.47 semitones) at 44.1 kHz
  ([tune table](audio.md#the-prom-tune-player)). The full chime lasts 83,782 samples, 1.745 s at 48 kHz. So the "every note is scaled by 256/48000" reading was right and the data really is a 48 kHz table; a pitch near
  285 Hz for the C4, reported from a model run, was a 48-versus-44.1 kHz misreading of the model's WAV file, not a sign that the board runs at 44.1 kHz.
  **What clock the SSI gets with source 3 and nothing on the AES input is unknown.** The PROM plays the chime on every boot at the default volume with no check for a digital input, and its player waits on the SSI
  transmit-ready flag for each word, so the SSI frame clock must run; the tune's author tuned it to 48 kHz, which is the only rate any program assumes for the source (**inferred**, weak: a tuning constant is what the author expected, not a
  measurement of what the board does). No shipped software states a fallback. Against a fixed fallback: the shipped header has a rate value for "AES receiver PLL not yet locked" and another for "locked but rate not read yet", so the receiver
  is a PLL whose unlocked state software knows about; the microcode itself selects source 3 (`$0d`, bit 7 clear) only while following a live digital input, and branches on the source-3 case when it examines its stored transmit control word (p:$d514 to $d56e).
  The only difference between the PROM's `$8d` and the microcode's `$0d` is bit 7; that bit might be what lets the source run without a lock, but nothing states it (a hypothesis, **unknown**). A model should use 48 kHz for source 3 when no
  digital input exists, as an **approximation** that matches the tune. What would settle it: a recording of a real Indigo's power-on chime (the pitch of the C-major chord, or the length of the tune, 1.745 s against 1.900 s, tells 48 kHz from 44.1 kHz), the gate array's
  documentation, or the data sheet of the digital receiver part (not named in any held software).
- **Bit 7 of `tx_ctl`.** Set in every value the PROM program and the diagnostic store (`$8d`, `$80`, `$81` or'd with the shifted rate); never set by the production microcode, which builds the register word as `(rate & $7e) | 1`
  (re-read at p:$eefa to $ef0b and p:$ef23 to $ef34, where the rate is masked with `$7e` and merged with `$6a00` and the shadow's go bit, and the `$0d` follow case at p:$ed99). Two more register 10 writes, at p:$ee09 and p:$ee7b, OR `$6a00` into the stored word `y:$d63a`, which is `y:$d63d` masked only with `$fffffe` (p:$ede3 to $edec). What fills `y:$d63d` was not traced; whether bit 7 can reach register 10 on that path is open, though `HDSP_RATE_*` values stop at `$7e`. The two programs that set it comment it as "no diag mode" (PROM source; the diagnostic's `$80` is "don't use diag mode, 48 clock, nogo"), which sits oddly
  with a bit that production leaves clear; the diagnostic's `$6a81` comment ("adc normal") is repeated on the receive-side word `$6901`, whose bit 7 is clear, so it says nothing about bit 7. Meaning and sense **unknown**; no shipped software
  depends on it beyond these writes. Route: the gate array's documentation, or a hardware observation with it set and clear.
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
- A HAL1 transmit-block event, then a transmit non-audio event, for the start-up polls to pass; without them the microcode never leaves its start-up loops (`p:$ecf4`, `p:$ed25`). Timing may be approximate ([above](#the-start-up-poll-and-the-transmit-rate)).
- SSI as a slave with a word clock supplied by the model, left word first.
