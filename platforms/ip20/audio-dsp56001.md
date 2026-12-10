# IP20 audio: the DSP56001 against a DSP56300-family core, and the on-chip ROMs

The Indigo's DSP is a Motorola DSP56001. The only DSP core in the QEMU `sgi-origami` tree is a DSP56300-family interpreter written
for another machine. The two share the instruction encodings the three IP20 programs use, but not the surroundings. This page lists the
differences that matter to those programs (the PROM chime program, the IRIX microcode `hdsp.lod`, the diagnostics' two programs), and what
is in the factory ROMs and the interrupt priority register, and how the SCI timer is used. Labels as in [AGENTS.md](../../AGENTS.md).

**Sources.** The DSP56000/DSP56001 User's Manual (Motorola, 1990 edition; the section numbers and printed page numbers below are its own),
the DSP56001 technical data sheet (Motorola DSP56001/D Rev. 2, 1991, which replaces the Advance Information data sheet ADI1290; page numbers
are those of the PDF, which match the handwritten numbers on its pages), the DSP56300 Family
Manual rev. 5, the decodes on the [microcode page](audio-microcode.md), and a read of the interpreter's source in the QEMU tree
(`hw/coproc/dsp56300/`, files `dsp56300.c`, `dsp56300-ops.c`, `dsp56300-int.h`). The interpreter was read, not built or run, and only for the
points below. The decodes of the programs are single-reader readings.

## Differences that matter

| Item | DSP56001 | DSP56300 family and the QEMU core | What the programs need |
|---|---|---|---|
| Address width | 16-bit program counter and address registers; on-chip peripherals at `x:$ffc0` to `$ffff` only; the top 64 Y locations are off-chip (manual 3.2.2, printed 3-2), where the HPC1's registers sit | 24-bit addresses; the "sixteen-bit compatibility" mode (SR bit 13) clears the top eight address bits and is stored but not modelled by the core | The programs use both `movep ...,x:<<$ffffe2` (a six-bit field, which a 24-bit core reads as `$ffffe2`) and absolute `move y:$ffe5,b1` (a 16-bit address, which a 24-bit core reads as `$00ffe5`). On the 56001 these are one address. The glue must decode **both `$00ffc0` to `$00ffff` and `$ffffc0` to `$ffffff` in X space to the same peripherals**, and the Y-space HPC1 window the same way. |
| Modulo registers | `m = $ffff` is linear over the 64K space | `m = $00ffff` is modulo 65536; `$ffffff` is linear over 24 bits | Every use in the microcode sets `m = $ffff`; with addresses below 64K a 24-bit core behaves the same. A ring buffer uses a smaller modulus explicitly. |
| Interrupt vectors | `$00` reset, `$02` stack error, `$04` trace, `$06` SWI, `$08` IRQA, `$0a` IRQB, `$0c`/`$0e` SSI receive, `$10`/`$12` SSI transmit, `$14` to `$1a` SCI, `$1c` SCI timer, `$1e` NMI, `$20` to `$3c` host port, `$3e` illegal instruction (manual, table 6-1) | `$00` reset, `$02` stack error, `$04` illegal instruction, `$06` debug, `$08` trap, `$0a` NMI, `$10` IRQA, `$12` IRQB, later ones are the 56300 peripherals (family manual, table 2-2). The core builds the vector address as the vector base plus twice the index | The microcode installs vectors at `$08`, `$0a`, `$0c`/`$0e`, `$10`/`$12` and `$1c`. A 56001 glue must raise those vector addresses with the 56001 priority levels (0 to 2 for all of them), which the core's `dsp56300_irq_raise(vector, ipl)` interface allows. A core-raised trap or illegal instruction would hit the wrong 56001 meaning; no shipped program relies on either. |
| Reset | mode 2: fetch from `p:$e000`; internal program RAM `$0000` to `$01ff`; internal X and Y RAM `$0000` to `$00ff` | boot ROM and mode pins of its own | the three programs run from `p:$e000` and copy their inner loops into internal RAM at `p:$40` (the PROM program) and `p:$40` (the microcode, 165 words) |
| On-chip ROMs | X ROM `$100` to `$1ff` (mu-law and A-law tables) and Y ROM `$100` to `$1ff` (four-quadrant sine), both enabled by OMR bit 2 (DE); mode 2 is OMR bits 1:0 = 2 | none of this | the PROM chime program writes OMR = 6 and its oscillators read `y:$100` to `$1ff`; **`hdsp.lod` never writes the OMR** (no encoding of `movec ...,omr` appears in its 5,685 program words), so under IRIX the data ROMs are not enabled unless the PROM program's OMR value survived (below) |
| `do` and `rep` with count 0 | 65,536 iterations | 56300 native: no iterations; with SC set: 65,536. The QEMU core treats a zero count as 65,536 for both `do` and `rep` | microcode `do` counts come from register values; the core's behaviour matches the 56001 |
| Short immediates | `move #xx,D` is an unsigned integer for A0, A1, A2, B0, B1, B2, Rn, Nn and a signed fraction (placed in bits 23:16 or 47:40) for X0, X1, Y0, Y1, A, B (manual, 7.2.5.3.3) | same family rule | the DMA address arithmetic loads `$08` into X1 and depends on it being `$080000`. The QEMU core has a table of registers that take the short immediate as a fraction, which is the right rule. |
| System stack | 15 entries of (PC 16 bits, SR 16 bits); a 6-bit SP with underflow and error flags; a stack error vectors to `$02` | 24-bit entries; the QEMU core raises its stack error at vector 2 | the microcode's context switch pushes and pops the stack by hand with `movec sp`, `ssh` and `ssl` and relies on the depth being the same |
| SR layout | 16 bits; CCR in the low byte; scaling bits 11:10; interrupt mask 9:8; LF bit 15 | 24 bits; the same low byte; scaling bits 11:10; interrupt mask 9:8; SC bit 13, SA bit 17 | the programs clear it with `movec #$00,sr` and use scaling mode 0 only |
| Peripherals | SSI, SCI, port B (15 general-purpose pins) and port C, host port, bus control `x:$fffe`, priority register `x:$ffff` | ESSI, SHI, timers, DMA, a different register block | the glue device owns all of them; the core calls out through its `DSP56300Ops` hooks |
| Timing | one instruction cycle is two clock periods; external accesses add the wait states in the bus control register (zero for SRAM here, four for I/O) | the core reports best-case cycle counts and adds no wait states | the PROM allows 50 microseconds; the chime program reaches its first SRAM store well inside that |

**Established** for each row from the cited manual; **inferred** for the reading of the QEMU core and for the clause "the programs need"
(a decode, not a run). One consequence needs a test: any fast-interrupt vector that the glue writes for the SSI is two instructions; the 56001
executes a fast interrupt without a stack push (PC and SR are not saved), while a long interrupt (a `jsr` in the first word of the vector) does push
them. The microcode's `$0c`/`$0e`/`$10`/`$12` are fast and its `$08`, `$0a` and `$1c` are long. The core has the same long and fast
distinction (its comment at `dsp56300.c` "Run the two words at the vector"), so it is **inferred** that both are covered.

### Can the 56300 core run the chime?

The encodings: decoding the PROM program's 396 words (4.0.5D, `0xbfc43360`) with the shared 56300-family decoder leaves 13 words undecoded, and all 13 lie at `p:$e179`
to `$e18a`, which the source shows are the data words that follow the program (initial register values and tables, `y:` data loaded with the program). **Established** by that
decode. With the glue rules above the program should run; it was not run by this reading.

## The interrupt priority register (x:$ffff)

Manual section 8.2.2.1, Figure 8-5 (printed page 8-16) and Tables 8-4 and 8-5 (printed 8-17); vector table 6-1 (printed 6-4). **Established** (manual);
the layout was also checked against the audio diagnostic's own constants (below).

| Bits | Field | Meaning |
|---|---|---|
| 2:0 | IRQA | bit 2 trigger mode (0 level, 1 negative edge); bits 1:0 priority field |
| 5:3 | IRQB | the same layout: bit 5 mode, bits 4:3 priority field |
| 9:6 | reserved | read as 0 |
| 11:10 | host port | priority field |
| 13:12 | SSI | priority field |
| 15:14 | SCI | priority field (the SCI timer and the SCI data and idle interrupts) |

A priority field is **not** the level number: 00 disables the source, 01 is level 0 (the lowest maskable), 10 is level 1 and 11 is level 2. The register is
cleared by reset. A source interrupts the core only when its level is at least the interrupt mask in SR bits 9:8 (manual Table 8-3: mask 00 admits
levels 0 to 2, 01 admits 1 and 2, 10 admits 2).

- `$b009` (the microcode's value, p:$e0c9 and p:$e58e) is `1011 0000 0000 1001`: SCI field 10 (level 1), SSI field 11 (level 2), host field 00 (disabled), IRQB
  mode 0 (level-triggered) with field 01 (level 0), IRQA mode 0 (level-triggered) with field 01 (level 0). Matches "IRQA and IRQB level 0, SCI 1, SSI 2" as long as
  "level 0" is read as the level and not as the field value, which would disable the pin. **Established.**
- `$3000` (the value around every HAL1 access, p:$e586) is SSI level 2 and every other source disabled: the SCI timer, IRQA and IRQB are held off, the SSI is
  not. **Established.**
- The published diagnostics confirm the field positions and coding: the DSP diagnostic stores `$3` with the comment "IRQA at priority level 2" (field 11 is level 2), and the audio
  diagnostic stores `$8` to "enable IRQB interrupts" and `0` to disable them (the standalone diagnostic source (IP20 DSP diagnostic program), the audio diagnostic DSP program; IRQB's low priority bit is bit 3, so field 01, level 0).
  Their include file also defines `THE_IPR = $b001`, which no program uses. **Established [source].**
- No program writes the host-port field (bits 11:10). The 56300 core's own priority registers have other layouts, so the glue decodes this register itself and gives
  `dsp56300_irq_raise` the level (field value minus one) and none at all for field 00 (**inferred**, interface read only).

## The SCI timer ($1c)

Does any shipped path raise or use vector `$1c`? Yes, one, and nothing observable depends on it.

**What hdsp.lod writes** (**established [lod]**, read in full): `x:$fff0` (SCR) = `$002000` at p:$e0c5 and `x:$fff2` (SCCR) = `$00000f` at p:$e0c7, once, before IPR
(`$b009`), the HPC1 interrupt registers and `movec #$00,sr` unmask anything; the program words at p:$1c and p:$1d are `jsr $eb65` (copied from p:$e0d8 and p:$e0d9).
No other write to `x:$fff0` to `x:$fff7` occurs anywhere in the 5,685 program words, and nothing reads them back. The SCI is never used as a serial port.

**Decode** (manual 11.2.2.1.12 on printed page 11-17, 11.2.2.3 on 11-21 and 11-22, 11.2.9 on 11-61, Figure 11-36 on 11-62; **established**):

- SCR `$2000` is bit 13 only: the timer interrupt enable (TMIE). The transmit, receive and idle-line interrupts, the transmitter and receiver, and the word-select
  fields are all zero.
- SCCR `$000f` is clock divider CD11:0 = 15, prescaler SCP = 0 (divide by 1), COD = 0, TCM = RCM = 0 (internal clocks). The timer interrupt rate is the crystal frequency divided by
  64 x (CD + 1) x (8 if SCP is 1, else 1), so one interrupt every 1024 crystal periods, 512 instruction cycles.
- At 20 MHz that is 51.2 microseconds. The constants look chosen for a 20.48 MHz crystal, where the period is 50 microseconds and the start-up delay below is exactly
  5 seconds. The data sheet's slow speed grade is 20.5 MHz maximum (PDF page 22) and its reference circuit and development system use a 20.48 MHz crystal (pages 16 and 23). **Inferred**, weak;
  no IP20 source states the crystal.
- The request is cleared automatically when the interrupt is taken (manual page 11-17); nothing has to read the status register. It is a level 1 interrupt (SCI field of
  `$b009`), so it can interrupt an IRQA or IRQB handler (level 0) and is itself interrupted by the SSI (level 2).

**What the microcode does with it** (**established [lod]** for the code; "nothing else uses it" is **inferred** from a whole-program read): the vector's routine (p:$eb65 to $eba4)
adds one to a 48-bit tick counter at `l:$b02a`, compares it with the due time at the head of a 20-node timer queue (initialised at p:$ebe1) and jumps to the action of a due node. Only
one node is ever queued: p:$e095 to $e0a0 inserts one due 100,000 ticks after start-up (5.12 s at 20 MHz), whose action `$e0de` is `jmp $eb85`, a return to the queue scan, so it does
nothing. The cancel routine (p:$ebca) and a re-arming routine at p:$e0e0 have no caller. The tick counter is read by the start-up arming (p:$e097), the queue scan (p:$eb87) and command 2's handler (p:$efad), and
command 2 is sent by neither shipped driver ([ring page](audio-rings.md)).

**Contract for a model.** The microcode needs no audio, DMA, ring, HAL1 or interrupt behaviour from the timer, so writes to `x:$fff0` to `x:$fff7` may be accepted and ignored. If it
is modelled: with SCR bit 13 set, raise vector `$1c` every 64 x (CD + 1) crystal periods at IPR SCI level 1, hold it pending while the SCI field is 00 (it is during every HAL1 access)
and clear it when it is taken. A qtest can write `$2000`, `$000f` and IPR `$b009`, run, and count entries at p:$1c; a store of `$3000` to IPR must stop the entries.
Skipping the timer does not change any value the host or HAL1 sees.

## The factory ROMs

The X and Y data ROMs are at `$100` to `$1ff` in their spaces and are visible only while OMR bit 2 (DE) is set; with DE clear that range is external memory (manual 6.4.3.2, printed
page 6-13). Reset clears DE (manual 8.3, printed 8-27), so the microcode, which never writes OMR (no `movec` to OMR among its 5,685 program words), runs with the ROMs out of the address map
unless something earlier left DE set; the host resets the DSP (HPC1 miscellaneous register bit 0) before every program load, which puts DE back to 0. The PROM chime program
writes OMR = 6 and uses the Y ROM; the microcode reads neither ROM. **Established** (full read of both programs). A model that logs a Y ROM read during an IRIX boot is logging the PROM program,
which runs first, or its own OMR bookkeeping, not the microcode.

**Where the contents are.** The held manual points at the data sheet and tabulates nothing: its sections 3.3.1 and 3.3.2 (printed 3-7 and 3-8) cite an "Appendix D" mu-law and A-law table that
the 1990 manual does not contain, and the Advance Information data sheet ADI1290 for the sine table. The data sheet (DSP56001/D Rev. 2) **tabulates** both, as assembler listings with a decimal
column: Appendix C, Figure C-1 sheets 1 and 2 (PDF pages 74 and 75) for the X ROM and Appendix D, Figure D-1 sheets 1 to 3 (PDF pages 76 to 78) for the Y ROM. Neither is given as a formula. Each
table below is reproduced exactly by the formula next to it, which is how a model can generate it; the formulas were checked against the data sheet's OCR text layer (every legible entry
agrees; the layer has character errors such as 8 and B, 0 and D swapped, which were ignored) and against the page images of Figure D-1 sheets 1 and 2. **Established** for the table
contents (published specification), **inferred** that the formulas agree at the few entries the text layer garbles.

- **Y ROM, y:$100 to $1ff, 256 words**: one full four-quadrant cycle starting at phase 0. Word n is round-to-nearest of 2^23 x sin(2 pi n / 256) as a 24-bit two's-complement value, with the
  single value +2^23 (n = $40) clamped to `$7fffff`. Spot values: n = 0 `$000000`, 1 `$03242b`, 2 `$0647d9`, `$20` `$5a827a`, `$3f` `$7ff622`, `$40` `$7fffff`, `$80` `$000000`,
  `$c0` `$800000`, `$ff` `$fcdbd5`. The table is odd-symmetric (word `$100 - n` is the negative of word n) except at `$40` and `$c0`: `$c0` is `$800000`, -1.0, not the negation of the clamped `$7fffff`. The data sheet notes that it is meant for FFTs with bit-reversed addressing.
  An unrounded or `8388607 x sin` stand-in differs from this in the low bits of most words.
- **X ROM, x:$100 to $17f, 128 mu-law words**: word n is the positive-magnitude G.711 mu-law expansion of the code byte whose low seven bits are n, as a 16-bit value shifted left 8:
  take b = `~n & $7f`, exponent = b >> 4, mantissa = b & 15, magnitude = (((mantissa << 3) + $84) << exponent) - $84, word = magnitude << 8. Word 0 is `$7d7c00` (the data sheet's decimal column
  gives 8031 for it: the decimal column is the 13-bit companded value, and the word is that value times 4 times 256), word 1 `$797c00`, word `$40` `$075c00`, word `$7f` `$000000`.
- **X ROM, x:$180 to $1ff, 128 A-law words** (labels A_80 to A_ff): for code byte c = $80 + k, x = c xor `$55`, segment = (x >> 4) & 7 and t = (x & 15) << 4; magnitude = t + 8 for segment 0, t + $108 for
  segment 1, else (t + $108) << (segment - 1); word = magnitude << 8 (the data sheet's decimal column is the magnitude divided by 8: 688 for code `$80`). Code `$80` is
  `$158000`, `$d5` is `$000800`, `$ff` is `$035000`.

Not held anywhere else and not needed by any shipped IP20 software except the PROM chime: the **bootstrap ROM** (mode 1, 32 words) is unused, since no IP20 program boots the DSP that way.
An approximation is no longer needed for the chime: the Y table above is the factory table.
