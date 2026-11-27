# INT2 (Indigo interrupt controller): open questions

1. **Port register bit 4 and the power-off path.** *[route: software now for the R4000 kernel's power-off routine, which this page did not find; then the Indigo
   Owner's Guide for the polarity]* No shipped object or PROM routine clears bit 4 of `0x1fb801df`. Which polarity requests power off, and whether the front
   panel uses a different path, is unknown.
2. **Port register LED bits.** *[route: the HP-1 schematic, which was not read for this page]* Bits 1 to 3 are named LEDs by the header but used as serial select
   and the retrace latch by drivers. Which role each bit plays on the R4000 board and the LED polarity are unknown.
3. **What the PROM's three writes to `+0x30` do.** *[route: a Ghidra pass over `0xbfc008f8`..`0xbfc0096c` and the 8254 data sheet, which is not held]* The
   values `0x02`, `0x42`, `0x42` go to lane 0 of counter 0, before any control word. Whether the part ignores the lower address bits is unknown.
4. **The 8254 master clock.** *[route: the HP-1 schematic or a board photograph of the oscillator]* 1 MHz is inferred from kernel and PROM constants and the
   public drivers' statements; no document states the crystal divider.
5. **Edge or level latch of the timer interrupts, and read of the acknowledge register.** *[route: the 8254 data sheet and the HP-1 schematic]* Unknown.
6. **The R3000 board case-interlock bit.** *[route: a board read or a parts list; the IRIX 5.3 kernel and PROM were read 2026-11-27]* The CPU-line mapping is now established from the 5.3 kernel's dispatch table (see [the IP12 page](../platforms/ip12/README.md#interrupts)). Local 1 bit 1: the PROM sets `cpuctrl` bit 8 when it reads 0, nothing else reads it, and no INT2 input pin on the HP-1 schematic carries a case switch or GR1-mode signal (only an option-resistor bank on the INT2 data lines is strap-like), so which pin or line gives the bit, its level on a shipped Indigo and whether INT2 inverts it are open.
7. **The 4.0.5G PROM.** *[route: software now, once the image is in the Library under its part number]* Not compared with 4.0.5D for INT2 behaviour: the 070-8116-005 image is
   listed by checksum in `references/prom-images.md` but the Library search by part number finds only the 4.0.5D image and an unrelated parts list, so the INT2 init (`0xbfc008f8` in 4.0.5D) and
   the delay routine could not be diffed.
8. **VME status bits 1 to 7 and local 0 bit 7 behaviour.** *[route: an IP20 board with a VME option, or the V30/35 guide]* No IP20 code reads `0x13` for VME.
9. **What a write to local 0 status does, and how bit 0 latches.** *[route: the HP-1 schematic or an INT2 data sheet; the IRIX 5.3 kernel and drivers were read]* The header calls status read-only, but the 5.3 Entry-board driver writes it once with bit 4 cleared, and the IRIX kernel source says the FIFO-full condition is latched inside INT2 and absent from status. Whether the write clears a latched bit, and whether other bits have such a hidden latch, are unknown.
