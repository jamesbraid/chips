# IP20 audio: the DSP56001 against a DSP56300-family core, and the on-chip ROMs

The Indigo's DSP is a Motorola DSP56001. The only DSP core in the QEMU `sgi-origami` tree is a DSP56300-family interpreter written
for another machine. The two share the instruction encodings the three IP20 programs use, but not the surroundings. This page lists the
differences that matter to those programs (the PROM chime program, the IRIX microcode `hdsp.lod`, the diagnostics' two programs), and what
is and is not known about the factory ROMs. Labels as in [AGENTS.md](../../AGENTS.md).

**Sources.** The DSP56000/DSP56001 User's Manual (Motorola, 1990 edition; the section numbers below are its own), the DSP56300 Family
Manual rev. 5, the decodes on the [microcode page](audio-microcode.md), and a read of the interpreter's source in the QEMU tree
(`hw/coproc/dsp56300/`, files `dsp56300.c`, `dsp56300-ops.c`, `dsp56300-int.h`). The interpreter was read, not built or run, and only for the
points below. The decodes of the programs are single-reader readings.

## Differences that matter

| Item | DSP56001 | DSP56300 family and the QEMU core | What the programs need |
|---|---|---|---|
| Address width | 16-bit program counter and address registers; on-chip peripherals at `x:$ffc0` to `$ffff` and `y:$ffc0` to `$ffff` | 24-bit addresses; the "sixteen-bit compatibility" mode (SR bit 13) clears the top eight address bits and is stored but not modelled by the core | The programs use both `movep ...,x:<<$ffffe2` (a six-bit field, which a 24-bit core reads as `$ffffe2`) and absolute `move y:$ffe5,b1` (a 16-bit address, which a 24-bit core reads as `$00ffe5`). On the 56001 these are one address. The glue must decode **both `$00ffc0` to `$00ffff` and `$ffffc0` to `$ffffff` to the same peripherals**. |
| Modulo registers | `m = $ffff` is linear over the 64K space | `m = $00ffff` is modulo 65536; `$ffffff` is linear over 24 bits | Every use in the microcode sets `m = $ffff`; with addresses below 64K a 24-bit core behaves the same. A ring buffer uses a smaller modulus explicitly. |
| Interrupt vectors | `$00` reset, `$02` stack error, `$04` trace, `$06` SWI, `$08` IRQA, `$0a` IRQB, `$0c`/`$0e` SSI receive, `$10`/`$12` SSI transmit, `$14` to `$1a` SCI, `$1c` SCI timer, `$1e` NMI, `$20` to `$3e` host port (manual, table 6-1) | `$00` reset, `$02` stack error, `$04` illegal instruction, `$06` debug, `$08` trap, `$0a` NMI, `$10` IRQA, `$12` IRQB, later ones are the 56300 peripherals (family manual, table 2-2). The core builds the vector address as the vector base plus twice the index | The microcode installs vectors at `$08`, `$0a`, `$0c`/`$0e`, `$10`/`$12` and `$1c`. A 56001 glue must raise those vector addresses with the 56001 priority levels (0 to 2 for all of them), which the core's `dsp56300_irq_raise(vector, ipl)` interface allows. A core-raised trap or illegal instruction would hit the wrong 56001 meaning; no shipped program relies on either. |
| Reset | mode 2: fetch from `p:$e000`; internal program RAM `$0000` to `$01ff`; internal X and Y RAM `$0000` to `$00ff` | boot ROM and mode pins of its own | the three programs run from `p:$e000` and copy their inner loops into internal RAM at `p:$40` (the PROM program) and `p:$40` (the microcode, 165 words) |
| On-chip ROMs | X ROM `$100` to `$1ff` (mu-law and A-law tables) and Y ROM `$100` to `$1ff` (four-quadrant sine), both enabled by OMR bit 2 (DE); mode 2 is OMR bits 1:0 = 2 | none of this | the PROM chime program writes OMR = 6 and its oscillators read `y:$100` to `$1ff`; **`hdsp.lod` never writes the OMR** (no encoding of `movec ...,omr` appears in its 5,685 program words), so under IRIX the data ROMs are not enabled |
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

## The factory ROMs

- **X ROM, `$100` to `$1ff`**: positive mu-law expansion table (128 entries) and A-law expansion table (128 entries), 24-bit values. **Unknown values**: the held manual
  refers to them as listed in "Appendix D" of a later edition and in a data sheet.
- **Y ROM, `$100` to `$1ff`**: a full four-quadrant 24-bit sine, 256 entries, one cycle across the table. What the shipped software tells us is
  only: it is read at 256 entries with modulo 256 by the PROM chime program (frequency `f` is added as `f * 256 / 48000` of a table step per sample);
  the audio diagnostic copies it to RAM, sends it through the SSI and expects the result at a full-scale 16-bit sine's power to about 0.01 percent in amplitude. Entry 0 is at
  address `$100`; the phase of entry 0 and the rounding of each value are **unknown**.
- **Where the contents come from.** The manual says the values are in the **DSP56001 Advance Information Data Sheet, Motorola document ADI1290**, which the Library does not
  hold (the 1990 manual held here has Appendices A to C only, and the cross-reference to a mu-law and A-law appendix has nothing behind it). No program
  in the IRIX tree or the shipped binaries carries the table. A listing from that data sheet, or from the later DSP56001 data sheet, is the needed document; whether
  a copy may be committed depends on the licence of the source it comes from, so record the table's origin in the datasheet and do not commit a dump of it without
  checking. A generated sine of the right peak (`round(8388607 * sin(2 * pi * n / 256))` is the obvious candidate) would be an **approximation**: it changes the timbre and level of the chime a
  little, not its notes.
- **Bootstrap ROM** (mode 1, 32 words): not used; no IP20 program boots the DSP that way.
