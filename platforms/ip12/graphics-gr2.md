# R3000 Indigo (IP12): the Express (GR2) board and the GR2-mode bit

Whether the R3000 Indigo takes the Express (GR2) graphics board, how the PROM and IRIX find it, and what `cpuctrl` bit 8 ("GR2 GIO bus mode") is for. The probe words and the Entry (LG1)
probes are on the [IP12 page](README.md#graphics-probes-against-ip20); this page adds what makes GR2 a supported option on this board.

Labels are **established**, **observed**, **software expectation**, **inferred**, **approximation** and **unknown** per [AGENTS.md](../../AGENTS.md). Tags: **[public]** the HP-1 CPU board schematic 032-8044-003 revision C; **[binary]** PROM 4.0.1 Rev C
(070-8088-xxx, sha256 `00b95651...54c01`; addresses are its own), the IRIX 5.3 R3000-board objects `gr2.a`, `lg1.a`, `gr1.a`, `kernel.o` and the field diagnostic `hw_field.ide` (hashes in
[ip12-binaries.md](../../references/ip12-binaries.md)), and the header `IP12.h`. Nothing was measured on a board.

## Short answers

- Does the probe at the slot base (`0x1f000000` physical, `0xbf000000` in kseg1) depend on `cpuctrl` bit 8? The PROM sets bit 8 at reset from the board's GR1-mode input and its GR2 and LG1 paths run with it set; no code read clears it, so a GR2 works while the bit is set. Whether the probe itself reads the bit, and what the bit changes inside PIC1, are **unknown** (see "The GR2-mode bit" below). Inferred.
- Should a model of the R3000 Indigo accept a GR2? Yes: the PROM probes for one, the IRIX 5.3 R3000 boot set carries its driver, and the field diagnostic's package tag names the Express board (established as software support; no held document states a shipped configuration).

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

## The PROM's graphics power-on test

What the Rev C PROM does to a GR2 at power-on, and what it needs back. [binary, established] unless marked; addresses are the PROM's own, Rev D has the same code (the DMA routine's token store is at `0xbfc07764` there).

**Call chain.** The power-on self-test (`0xbfc03150`) calls the graphics check (`0xbfc03960`). That tries an LG1 first (`0xbfc062c0`), then the GR2 probe and bring-up (`0xbfc069c0`, board base `0xbf000000`), which ends in the routine at `0xbfc210f0`: it loads the PROM's own HQ2 and GE7 images (`0xbfc21090` and `0xbfc210c0` return them, at `0xbfc3ab84` and `0xbfc38880`), writes 0 to `+0x6a070` and `+0x6a078` to start the microcode, and sends INIT, COLOR and a rectangle. If a board answered, `0xbfc07be8` runs four tests and adds their results: DAC (`0xbfc06c38`), VC1 (`0xbfc07aa0`), XMAP (`0xbfc07290`) and "CPU to bitplanes DMA" (`0xbfc07058`). A non-zero sum prints the failure, flags the board as failed (`0xbfc1eaa4`) and makes the graphics check return 2; no board gives 1; a board that passes and is taken as console gives 0 (a board that passes but cannot be made the console, when `console` is `g`, also gives 2, **inferred** from the helper's use). A return with bit 1 set makes the self-test re-run the audio probe with tune 2, which adds a second audio inventory node ([audio page](audio.md#why-the-audio-processor-line-can-print-twice)).

**The DMA test** is the routine at `0xbfc06efc` called twice from `0xbfc07058`: a 256-word ramp is written to the row y = 0 (x = 0 to 255) and read back, then the same at y = 1023, and the words that differ are counted. For each transfer it
1. builds a PIC1 descriptor array for the buffer (`0xbfc06d08`; [one descriptor per page](../../devices/pic1/README.md#graphics-dma), graphics address `(board + 0x6a068) & 0x1fffffff`, last entry marked with bit 15);
2. stores 0 to `fin1` (`+0x6a048`), then 1 (write) or 0 (readback) to the FIFO window at `+0x40684` and the four words x0, y0, x1, y1 to `+0x40000`;
3. writes the array's physical address to `dabr`, zero to `gdma_start`, and polls `sysid` bit 3 about 100 times with a 200 microsecond delay call, printing "Time out. DMA still not completed." if it never sets (`0xbfc06e64`);
4. polls HQ2 status bit 2 (`+0x6a040`, the HQ2 status register; bit 2 is finish flag 1) up to 20 times, each after a 1000 microsecond delay call, printing "DMA test: GE7 not responding." and failing when it stays clear; on success it stores 0 to `fin1` again.

The word at `+0x40684` is HQ2 FIFO slot 417, which exists only in the PROM's own microcode image, not in the microcode IRIX loads later. What that command takes and what it does is in the gr2 repository's pipeline page ("Slot 417"): five words, a rectangle transfer, and the finish flag rising at the end of the routine. The IP20 PROMs do not send it: 4.0.5G has a copy of the same routine that stores slot 9 and is never called, and 4.0.5D has none.

So a board model must, for the PROM to pass: accept the five-word command, move the DMA'd words to or from the rectangle, and make status bit 2 read 1 within 20 ms after `sysid` bit 3 sets. The PROM clears `fin1` before it starts, so (**inferred**) a model that raises it when the command has been consumed also passes. Without it the board fails its power-on test, the PROM logs "DMA test: GE7 not responding." and its inventory lists the audio processor twice (**inferred** from the code, not captured; see the [audio page](audio.md#why-the-audio-processor-line-can-print-twice)).
