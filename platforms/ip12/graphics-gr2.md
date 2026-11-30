# R3000 Indigo (IP12): the Express (GR2) board and the GR2-mode bit

Whether the R3000 Indigo takes the Express (GR2) graphics board, how the PROM and IRIX find it, and what `cpuctrl` bit 8 ("GR2 GIO bus mode") is for. The probe words and the Entry (LG1)
probes are on the [IP12 page](README.md#graphics-probes-against-ip20); this page adds what makes GR2 a supported option on this board.

Labels are **established**, **inferred** and **unknown** per [AGENTS.md](../../AGENTS.md). Tags: **[public]** the HP-1 CPU board schematic 032-8044-003 revision C; **[binary]** PROM 4.0.1 Rev C
(070-8088-xxx, sha256 `00b95651...54c01`; addresses are its own), the IRIX 5.3 R3000-board objects `gr2.a`, `lg1.a`, `gr1.a`, `kernel.o` and the field diagnostic `hw_field.ide` (hashes in
[ip12-binaries.md](../../references/ip12-binaries.md)), and the header `IP12.h`. Nothing was measured on a board.

## An IP12 Indigo allows the GR2 board

**Yes** [binary, public, established as software and board support; no held document states a shipped configuration]:

- The PROM banner reads `LG1/GR2` and the PROM probes a GR2 at the slot base `0xbf000000` (`0xbfc1eabc` for the console, `0xbfc069c0` in the power-on diagnostic), expecting `0xdeadbeef` from the word at base
  `+0x6a07c`. It carries GR2 microcode (strings `IP12/GR2 PROM HQ Microcode` and `... GE Microcode`, named by the routine around `0xbfc210a0`, whose load path was not read) and GR2 self-tests (DAC, XMAP, VC1 and CPU-to-bitplane DMA tests,
  strings from `0xbfc32a60`).
- The IRIX 5.3 R3000 boot set carries `gr2.a` with its own reset (`Gr2Reset`), a read of the PIC1 revision (`_Gr2ProbeChipRev`), the five-pattern geometry-engine probe (`_Gr2ProbeGEs`) and the PIC1 DMA trigger
  (`_Gr2DMAtrigger`). The field diagnostic's package tag for the Indigo is `CPUBOARD=IP12+GFXBOARD=LIGHT+GFXBOARD=EXPRESS`.
- The schematic has the Express clocking built in. Sheet 26 (GIO clocks) holds a 50 MHz ECL oscillator (U45, net `EXPRESS.CLK`) and a 66.7 MHz one (U46, `BUSCLKX2`), 10H-series ECL gates and flip-flops
  (U33, U34, U38) and the outputs `GFX.CLK+/-` and `GFX.HALFCLK+/-` to the graphics backplane connector, selected by the net `EXPRESS-` that comes from the connector (sheet 23). Whether a low `EXPRESS-`
  means an Express board is fitted is **inferred** from the name.

So a model of this board should let the graphics slot hold a GR2 as well as an LG1; GR1 (the `ECLIPSE` board, `gr1.a`) belongs to the Personal IRIS (4D/35) and is not an Indigo option.

## The GR2-mode bit

`cpuctrl` bit 8 is `CONFIG_GR2` in the header, "GR2 GIOBUS mode". [binary, established] What touches it:

- **PROM.** At reset (`0xbfc002a8` to `0xbfc002bc`) it reads INT2 local 1 status bit 1 (`LIO_GR1MODE`, the board's GR1-mode input) and ORs `0x100` into `cpuctrl` when that bit is clear. A clear bit therefore
  means GR2 (GIO) mode and a set bit GR1 mode. The 4D/35 image (070-8086-002) ORs `0x120` at the same point (bits 8 and 5). No other write to the bit was found in the held PROMs; that is not an exhaustive search.
- **IRIX 5.3, not found in a sampled search.** Nothing sampled tests or writes bit 8. The kernel was sampled; `gr1`, `gr2` and `lg1` were not surveyed exhaustively. The sampled code sets other bits (`mlreset` sets bit 10, `Gr2Reset` and its GR1 counterpart toggle bit 15, `lg1_init` sets or clears bit 6).
- **Diagnostic.** The field diagnostic's "pic1 dma W/R test" requires the bit set before it starts a descriptor.

So on an Indigo the bit is set once by the PROM and left; a GR2 or LG1 board works only while it is set, because the PROM's own GR2 and LG1 paths (and the diagnostic's DMA test) run with it set and no sampled code clears it
(**inferred**: nothing was run with it clear). What the bit changes in PIC1 is **unknown**: the header calls it a bus mode, the schematic shows PIC1 pins `GFX.GRXDLY` and `GFX.GR1CLK` (sheet 8) that a mode bit
could act on, and the header's workaround for a PIC1B back-to-back write bug "in GR1 mode" says GR1 mode changes write arbitration. The effect is not decidable from software.
Route: PIC1 documentation (not held), or on hardware a run of the PROM's own graphics probe with the bit cleared by a debugger.

What a model needs: INT2 local 1 bit 1 reads **0** on an Indigo whose slot can hold an LG1 or GR2 (a model option for a Personal IRIS, which reads 1 with a GR1), so the PROM sets `cpuctrl` bit 8. The bit itself can be a stored
bit with no effect. qtest: with the strap clear, run the PROM's start-up read and check `cpuctrl` bit 8 afterwards is set; with it set, check the bit stays clear.
