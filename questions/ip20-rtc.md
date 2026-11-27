# Indigo real-time clock: what the clock page leaves open

Question. What do the Indigo's clock part and its wiring do where the held sources stop? The settled parts are on
[the clock page](../devices/dp8573a/README.md).

Status: **unknown** for everything below.

- **The part number and crystal.** The software contract is the DP8573A's. The R3000 board carries a DP8572A (HP-1 schematic, sheet 16); whether the R4000 board carries an 8572A or 8573A is not stated by any held
  file. Route: a board photograph or parts list. Hardware residue: none beyond reading the package.
- **Whether the chip's interrupt output reaches INT2.** Software writes the power-fail enable and never the periodic enables; no handler for a clock
  interrupt is registered in the IP20 kernel object. Route: the IP12 kernel, a schematic, or a boot capture that shows INT2 local 1 bit 5 moving at power loss.
- **Reads of the four unused slots (`0x3f` to `0x4b`), the two-bit register 13 and the upper 24 bits of a word read.** Route: none in software;
  hardware residue (a read of unwritten registers on a board, which needs agreement first).
- **Power-up contents of interrupt control 0 and the periodic flag test bit.** The data sheet says random. Route: a capture from a flat-battery board.
- **IP12 clock interrupt.** The IP12 PROM and kernel were read in full for the clock (2026-11-27): same register sequences, no clock interrupt handler, the same motion test. The R3000 schematic sends the chip's interrupt output to the HPC1 sheet, not an INT2 input; where it goes from there is open (route: the HPC1 interrupt wiring on sheet 13).

Settled by the 2026-11-23 review: PROM 4.0.5G (070-8116-005) has the same clock routines as 4.0.5D, with no six-failure give-up; see [the clock page](../devices/dp8573a/README.md#ip12-and-405g).
