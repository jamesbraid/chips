# National Semiconductor PC87307 Super I/O (marked NS87307, also PC97307, SIOC1, SIOC2, PMC2) as wired in the Visual Workstation 320 and 540

Also called the Super I/O, SuperI/O, the "307" (the PROM's label for its 64-byte clock RAM), the NS87307 or the PC87307VUL/VJC package marking. Mode: **spec-backed**. The datasheet is held (see [documents](../../platforms/visws/documents.md)): *PC87307/PC97307 Plug and
Play Compatible PC97 SuperI/O*, National Semiconductor, Preliminary, March 1998, 218 pages; page numbers below are printed
pages, which equal file pages. The two parts it covers differ in the identification register and a stepping register. The
board's documents call the chip the NS87307; reading that as the PC87307 is inferred from the shared number. Registers:
[registers.md](registers.md) (111 registers). The board is in [platforms/visws](../../platforms/visws/README.md).

**Grades** as on the [PIIX4 page](../piix4/README.md): *established* is a datasheet page; a shipped routine read in
full is **established**, not a measurement and not established; *inferred* is a reasoned reading; *unknown* is not settled.
Reset values are the datasheet's; none was read from a board.

## Configuration protocol (established, pp.24-27)

The part is configured through an index port and a data port. Two strap pins choose how it wakes. With the base address
straps at 11 it is in Plug and Play motherboard mode: index port 0x2e, data port 0x2f, both read/write, and it wakes in the
Config state, so no key sequence is needed. Other straps give 0x15c and 0x15d, or full Plug and Play ISA mode with the
write-only ports 0x279 and 0xa79. The PROM, the HAL and Linux write 0x2e and 0x2f directly, so the board uses the
motherboard mode (established). A write selects a register by index, the data port then reads or writes it, a read
of the index port returns the last index, and reserved bits are kept, so software uses read-modify-write. Index 0x07 selects
a logical device and then indexes 0x30 to 0xff address that device. Index 0x02 bit 0 is the soft reset.

## The nine logical devices

| No. | Device | Register space | Board use |
|---|---|---|---|
| 0 | Keyboard controller | `ld0_*` | the PROM activates it; the HAL selects it to steer IRQ 1; the board's keyboard controller may be this one (inferred from the PIIX4's XBCS write) |
| 1 | Mouse controller | `ld1_*` | the HAL selects it to steer IRQ 12 |
| 2 | Real-time clock and advanced power control | `ld2_*` | the PROM activates it; it is the "307 64 byte CMOS" the PROM dumps; the time of day is the PIIX4's ([clock](#clock-and-straps)) |
| 3 | Floppy disk controller | `ld3_*` | PROM activates it; floppy recovery; the HAL steers IRQ 6 |
| 4 | Parallel port | `ld4_*` | PROM activates it; its ARC tree puts the port at 0x378 |
| 5 | Second UART with infrared | `ld5_*` | COM2 at 0x2f8, IRQ 3 (the reset values), the firmware's second serial port |
| 6 | First UART | `ld6_*` | COM1 at 0x3f8, IRQ 4 (the reset values): the PROM's serial console, 9600 8N1 |
| 7 | General-purpose I/O | `ld7_*`, `p1_*`, `p2_*` | base 0xfc0; its data byte carries the board revision |
| 8 | Power management | `ld8_*`, `fer1`, `fer2`, `pmc*`, `wd*` | base 0xfc8 |

Each logical device has the standard Plug and Play registers (activate at 0x30, I/O range check at 0x31, base address at 0x60
and 0x61, interrupt select at 0x70, interrupt type at 0x71, two DMA selects at 0x74 and 0x75) with per-device reset values
and read-only bits, and a few device-specific configuration registers at 0xf0 and 0xf1 (Tables 2-12 to 2-20, pp.30-34). A
device is active only while its activate bit and its function enable bit in the power management block are both set (FER1
for devices 0 and 2 to 6, FER2 bit 7 for the GPIO ports); a hard reset sets both function enable registers to 0xff. The function enable tables (pp.173-174) name no bit for the mouse controller (device 1), so whether its activate bit alone gates it or the KBC bit (FER1 bit 0) gates it too is unknown; would be settled by clearing that bit on a real board and testing the mouse.

## What the firmware, the HAL and Linux do to it

Sources: [boot-path.md](../../software/firmware/visws/boot-path.md), [nt-hal.md](../../software/visws/nt-hal.md),
[boot-and-detection](../../platforms/visws/boot-and-detection.md).

- **Boot block, set-up step for the Super I/O.** Twenty-six index and data writes through 0x2e and 0x2f activate logical
  devices 0 to 8, put the GPIO block at 0xfc0 and the power management block at 0xfc8, and end by writing function enable
  register 2 with bit 7 set. The count and the values are established (PROM disassembly); the values are decoded in [Clock and straps](#clock-and-straps). The self-test activates the UARTs again.
- **Linux.** Selects device 7, writes the base 0xfc0 to 0x60 and 0x61 and 1 to 0x30; selects device 8 the same way with
  0xfc8; writes `fer2` bit 7 (the comment says it enables the GPIO registers); reads the GPIO data byte and keeps seven
  bits as the board revision (below 6 is revision 4, below 12 revision 5, otherwise 6 on a 320; the 540 is always 2). The
  2.2.0 and 2.4.0 kernels (`traps.c`, `superio_init`) also write 0 (no IRQ line) to the interrupt select of device 6 on a 320 revision 5 board, whose legacy interrupts reach Cobalt directly; their comments call device 5 "not wired up" and device 6 the serial port. The 2.6.23 tree has no such code (established, Linux trees).
- **HAL.** `Ns307InitChip` reads the GPIO and power management bases back through devices 7 and 8, and the interrupt steering
  routine selects device 0, 5, 6, 3, 4 or 1 and writes bits 0 (level) and 1 (polarity) of the interrupt type register for
  IRQs 1, 3, 4, 6, 7 and 12. It does so only on the no-8259 route table and the 540 revision 0 table.
- **PROM, serial.** UART 1 is the PROM's console and UART 2 its second port, both 16550 compatible, initialised with line
  control 0x80, divisor (12 for 9600), line control 3, interrupt enable 0, modem control 3 and FIFO control 7.

- **Floppy status register A (port 0x3f0).** The PROM's `dir fd(0)\` on a one-file FAT12 disk lists the file without an "IO error" when this register does not read with bit 7 permanently set; with bit 7 always set (the value of an unclaimed port) the same command fails on the Visual Workstation 320 (inferred; seen on an emulator run of the model, not on hardware, so the requirement is that the register be claimed by the floppy controller and not read as an unclaimed port). The reading is that the PROM waits for bit 7 (interrupt pending) after a READ ID command; the emulator run is the only source for the port and bit, and the PROM's floppy register list in [boot-path.md](../../software/firmware/visws/boot-path.md) omits `0x3f0`, so the disassembly has not confirmed it. The datasheet says status register A is valid only in the PS/2 drive mode and that in the PC-AT mode all its bits are tri-state on a read (Section 5.3.1, p. 70); the part resets to PC-AT mode (`sioc1` bit 2 = 1, [registers.md](registers.md)), and no held software writes `sioc1`. What a real board returns at `0x3f0` in the PC-AT mode is unknown (an open ISA bus may read all ones); it would be settled by a PROM `ioread` of `0x3f0` before and after a READ ID on a real board (last-resort read, owner's approval), or by finding the routine's read of `0x3f0` in the 1.1005 floppy driver.


## Board wiring

- **Sixteen GPIO signals.** Established (National Semiconductor, *PC87307/PC97307 Plug and Play Compatible PC97 SuperI/O*, Preliminary, March 1998, features list, printed p. 3: "16 single-bit General Purpose I/O ports"; pin list printed p. 17): two ports of eight, GPIO10 to GPIO17 (port 1) and GPIO20 to GPIO27 (port 2), each with a programmable direction. Several pins are shared with other functions: GPIO17 with the watchdog output, GPIO20 and GPIO21 with the infrared select and ID pins, GPIO22 with the power-on-reset output, GPIO23 with RING, and GPIO24 to GPIO27 with the external-data lines XD2 to XD5. A board that uses those functions has fewer than sixteen usable GPIO pins; which pins this board uses for them is unknown (the unknown on GPIO wiring, later on this page).
- **GPIO at 0xfc0.** The block's data byte `p1_data`. The low seven bits are the board revision per Linux and the PROM; the
  registry export of one 320 reports 0x11. That pins carry the revision is the software's reading; the wiring is unknown.
- **Power management at 0xfc8.** The firmware and Linux write only `fer2`; the watchdog and the clock controls are not
  touched by held software.
- **Legacy interrupts.** The UARTs, floppy and parallel port reach the processors through the PIIX4's 8259 pair and Cobalt
  entry 12 ([PIIX4 page](../piix4/README.md)), except where the HAL's no-8259 table steers an interrupt directly through
  the interrupt type register.

## Clock and straps

Read in PROM 1.1005 (boot block, self-test module and main module), `halborg.dll` 1.3 and the Linux trees 2.2.0, 2.4.0, 2.4.37.11, 2.6.23 and 2.6.39.

**The boot block's 26 writes, decoded** (step `0x10`, table of index and data bytes at `1.1005:flash+0x7c659`, loop at `flash+0x7c398`; the table is the same list that was counted and not decoded). Established (PROM disassembly):

| Logical device | What the table writes | Notes |
|---|---|---|
| 0 keyboard, 1 mouse, 2 clock, 3 floppy | index `0x30` (activate) = 1 for each | no base, interrupt or DMA programmed: the reset values stand (datasheet Tables 2-12 to 2-15) |
| 4 parallel | base MSB `0x60` = `0x03`, interrupt type `0x71` = 2, DMA select `0x74` = 3, configuration `0xf0` = `0xe2`, activate | base becomes 0x378 with the reset LSB; `0xf0` is the reset `0xf2` with bit 4 (configuration registers accessible) cleared; the main module later rewrites `0xf0` to `0x02`, `0x22`, `0x62` or `0xe2` for the monitor's parallel-port mode (`1.1005@0x11027e9`) |
| 5 second UART, 6 first UART | activate = 1 | reset bases 0x2f8 and 0x3f8 |
| 7 GPIO | base MSB `0x60` = `0x0f`, base LSB `0x61` = `0xc0`, activate | base 0xfc0 |
| 8 power management | base MSB = `0x0f`, base LSB = `0xc8`, activate | base 0xfc8 |
| then, through the block just placed | port `0xfc8` = 1 (index), port `0xfc9` = `0x80` | function enable register 2 bit 7 (GPIO enable); function enable register 1 is never written, so it keeps its hard-reset value `0xff` and the clock function stays enabled |

**Clock function.** The PROM activates the clock logical device at its reset base `0x70` (datasheet p.31 Table 2-14), interrupt 8, and the PROM's own `dumpcmos` command labels the device behind ports `0x70` and `0x71` with the PIIX4's RTCCFG
bit 0 clear "307 64 byte CMOS" (`1.1005@0x1101860`, string at `0x1190b9c`) next to "PiiX4 256 byte CMOS" ([PIIX4 page](../piix4/README.md#the-boards-clocks-and-the-8254-which-chip-keeps-time)). Established (PROM strings and code): the board has the Super I/O's
clock logical device live on the ISA side and the PROM uses 64 bytes of its RAM (a 16-byte tag at bytes `0x30` to `0x3f` and a one-shot marker in bytes `0x2e` and `0x2f`). Neither the HAL (it selects logical devices 0, 5, 6, 3, 4 and 1 only, for interrupt steering) nor
Linux touches it. Whether it also keeps time, and what drives its clock input and battery: unknown. The keyboard and mouse
controllers are the part's own (device 0 and 1 are activated and the PIIX4's external keyboard chip select is turned off by the boot block's XBCS write): inferred. Two more readings point the same way: the HAL's no-8259 route table programs the interrupt type of device 0 and device 1 for IRQ 1 and IRQ 12, which only means something if those two lines come from this part, and the NT HAL's reset pulse is a write of `0xfe` to port `0x64` ([nt-hal.md](../../software/visws/nt-hal.md#the-ns87307-super-io-and-the-piix4)). Neither shows a keyboard controller on the PIIX4's chip select, and no held software tells the two apart on the wire, so it stays inferred; the PROM's first port `0x60`/`0x64` access is in the main module's keyboard routine (`1.1005@0x110953b`), after step `0x10`.

**Straps and configuration registers.** No held software reads the identification register (`0x20`), the two configuration registers (`0x21`, `0x22`) or anything else that would show the CFG0 to CFG3, SELCS or base-address strap levels: the PROM activates devices 0 to 8
by explicit writes (so the wake-up state of devices 0, 2 and 3 does not matter to it), the HAL reads only the GPIO and power-management bases, and Linux writes the same bases. The clock source (crystal or external clock, and the oscillator behind the RTC) is not selectable by any register
the software touches. Valid end state for software: no dependency. The strap levels stay unknown without the board schematic or a read of `0x20` to `0x22` on a real board (the PROM monitor's `ioread` could do it, a last-resort read that needs the owner's approval).

## Where sources disagree or say more than the datasheet

- **Parallel port base.** The reset base is 0x278 (base high byte 0x02, low byte 0x78, datasheet Table 2-16, p.32). The boot
  block's table writes the base high byte (index 0x60) = 0x03 and leaves the low byte, so the base becomes 0x378, which
  matches the PROM's ARC configuration tree (established, from the decoded 26 writes in
  [Clock and straps](#clock-and-straps)). The floppy controller's 0x3f2 and the UARTs' 0x3f8 and 0x2f8 match the reset values.
- **Strap-dependent reset values (`sioc1`, `sioc2`, `pmc2`).** The datasheet gives these as ranges tied to the strap pins
  (pp.25, 34-35, 174), not as one value; the board's strap levels are unknown, so the table is the answer. Established:
  `sioc1` (index 0x21) resets to 0x04, 0x06, 0x14 or 0x16: bit 2 (PC-AT drive) always 1, bit 1 = the SELCS strap, bit 4
  (X-bus data buffer, read only) = the CFG1 strap. `sioc2` (index 0x22) resets to 0x00 to 0x03: bits 1:0 are the BADDR1,0
  straps (11 = index 0x2e, data 0x2f; 10 = 0x15c and 0x15d; 0x and 01 = Plug and Play ISA). `pmc2` (index 3 of the power
  management block) has bits 2:0 from the CFG3,2 straps (CFG2 sets bits 0 and 2, CFG3 sets bit 1) and bit 7 read only, set
  once the multiplier clock is stable; the datasheet prints no value table, so the values follow from its strap table
  (inferred): CFG3,2 = 00 (24 MHz on X1) reads 0x00, 10 (48 MHz on X1) reads 0x02, 11 (32.768 kHz into the multiplier) reads
  0x07 plus bit 7 when stable, 01 is reserved. The board uses motherboard mode at 0x2e (established), so its
  `sioc2` is 0x03; the other straps are unknown. A soft reset leaves `sioc1` and `sioc2` unchanged. Unknown: the board's
  SELCS, CFG1 and CFG3,2 levels, would be settled by a read of 0x21, 0x22 and the `pmc2` register on a real board (last-resort
  read, see below). An emulator must still pick a `pmc2` value; the QEMU model picks 0x87 (CFG3,2 = 11, multiplier stable) and `sioc1` 0x06, which are approximations for this board, not readings.
- **The second UART is used.** The PROM's second serial port is the device 5 UART at 0x2f8, IRQ 3 (established).
- **Identification split (`sid`).** Chip identification in bits 7:5 and revision in 4:0 holds for the PC87307 (Figure 2-1,
  p.34); for the PC97307 the whole byte, 0xcf, is the identification (Figure 2-2).
- **Printed values.** Table 2-12 prints the keyboard command base low byte as "64", read here as 0x64; the watchdog status text
  in Section 9.1.2 says bit 1 while the register description and bitmap say bit 0 (this unit uses bit 0); the function enable
  register 2 bit 7 description (Section 9.2.4, printed p. 174) marks the cleared state as the default, while the same section's lead sentence (p. 173), the bitmap (Figure 9-4) and the register table (p. 177) reset the whole register to 0xff (the
  sibling PC87317 datasheet resets the same bit to 1). This unit takes 0xff for the register, as the sentence, bitmap and table do; nothing depends on the choice, because the PROM and Linux both write bit 7 themselves (inferred for bit 7); the UART configuration register resets to 0x02 in Sections 2.8.1 and
  2.9.1 and to 0x00 in the bitmap summary on p.42 (this unit takes 0x02).

## Unknowns

- Unknown: PC87307 or PC97307 on the board; would be settled by a read of the identification register (index 0x20: `0xc0` for the PC87307, `0xcf` for the PC97307, datasheet pp.34 and 35), a last-resort read needing the owner's approval, or a package photograph.
- Unknown: the strap settings CFG0 (whether devices 0, 2 and 3 wake active), CFG1, CFG3 and CFG2, SELCS; would be settled by a read of 0x21, 0x22 and the `pmc2` register on a real board or the board schematic.
- Unknown: whether the part's clock keeps time and has a battery, and, as a separate question, whether its keyboard controller is the one the board uses (inferred yes, see [Clock and straps](#clock-and-straps)). The PROM and the HAL use the PIIX4's clock for the time; the clock question would be settled by a PROM `dumpcmos` capture over several power cycles on a real board and its schematic.
- Floppy registers software reads (established): the PROM's driver names the digital output (`0x3f2`), main status (`0x3f4`) and data rate (`0x3f7`) registers ([boot-path.md](../../software/firmware/visws/boot-path.md)), the order not traced, and an emulator run shows it also reading status register A (`0x3f0`, above). Linux 2.6.23's floppy driver reads the main status (`0x3f4`), the data FIFO (`0x3f5`) and the digital input register (`0x3f7`, bit 7 is the disk-change line), writes the digital output, data rate select and configuration control registers, and never reads status registers A and B (`0x3f0`, `0x3f1`; it claims `0x3f2` to `0x3f5` and `0x3f7`). It finds the drive types in the clock RAM byte `0x10` (high nibble drive 0), which on this board is the PIIX4's clock (inferred; the 307's own RAM is 64 bytes). Unknown: what drives the board's floppy connector carries; would be settled by a trace of the floppy driver on a real board, or the VisWS floppy cable's documentation.
- Unknown: what the board connects to the chip selects, the watchdog output and the multiplexed pins; would be settled by the board schematic.
- Unknown: the wiring of the GPIO pins that carry the board revision, and what the pull-up and output type bits are set to; would be settled by the board schematic or a read of the GPIO configuration registers on a real board.

## Reset values

- Reset values for each configuration register are the datasheet's, in `registers.md` in this directory (Tables 2-12 to 2-20, pp.30-34, and the bitmaps in 2.4 to 2.11). None was read from a board. Established as datasheet statements.
- On a hard reset the strap pins choose the wake state (pp.24-25): with the base address straps at 11 the part wakes in the Config state at index 0x2e, data 0x2f; FDC, KBC and RTC wake active or inactive by CFG0; the clock multiplier, when configured, wakes enabled; every other logical device wakes inactive. The soft reset (index 0x02 bit 0) restores the logical devices' configuration registers to their reset values, except the device-specific ones at 0xf0 and 0xf1 (inferred: Table 2-5, p.27, and the soft reset columns of Tables 2-12 to 2-20, pp.30-34, say so, while the prose on p.24 says it affects only the Activate registers). The function enable registers reset to 0xff (see the logical devices section).
- Strap-dependent values (`sioc1`, `sioc2`, `pmc2`) are in [the disagreements section](#where-sources-disagree-or-say-more-than-the-datasheet); the board's straps are unknown (see Unknowns).
- Established: the PROM writes each device's activate register explicitly and never reads a reset value, so no shipped software relies on one.

## Interrupts

- The part has 13 IRQ outputs (datasheet 12.1, p.181), IRQ 1, 3 to 12, 14 and 15 (pin list, printed p.18); IRQ 0, 2 and 13 cannot be driven. Per logical device, index 0x70 selects the level (1 to 15; 0 is none) and index 0x71 selects edge or level (bit 0) and polarity (bit 1); high polarity is push-pull, low is open drain with a brief strong pull-up (Table 2-8, p.29, and 12.1). Only the two UARTs may share a level (p.181). An IRQ output floats when no device is mapped, its device is inactive, or the device floats it (p.181). Established.
- The keyboard, mouse and parallel port inputs are not affected by the polarity bit (p.181).
- Board: the UARTs, floppy and parallel port reach the processors through the PIIX4's 8259 pair; the HAL's no-8259 route table instead steers IRQs 1, 3, 4, 6, 7 and 12 directly by writing the interrupt type register (see [What the firmware, the HAL and Linux do to it](#what-the-firmware-the-hal-and-linux-do-to-it) and [Board wiring](#board-wiring)). Established.
- The reset levels (UART1 IRQ 4, UART2 IRQ 3, parallel IRQ 7 and so on) are per-device reset values in registers.md.
- Unknown: which level each IRQ output is wired to on the board for devices software never reprograms; would be settled by the board schematic.

## DMA

- Four 8-bit DMA channels can be mapped by index 0x74 and 0x75 of a logical device; value 4 (the cascade channel) means none, and two devices must not share a channel pair (Table 2-9, p.29, and 12.2, p.181). The part supplies DRQ, DACK and terminal count; the transfer is performed by the ISA DMA controller outside the chip. The floppy controller, the ECP parallel port and the second UART (separate receive and transmit selects, reset value 4 meaning none, Table 2-17, p.33) can use it.
- There are no descriptors: the transfer is a single-address channel of the 8237 kind. The 8-bit address and count registers are the PIIX4's, not the Super I/O's ([PIIX4 page](../piix4/README.md)).
- Established: the PROM writes DMA select 3 for the parallel port (decoded writes above); no other DMA select write was found in held software.
- Unknown: whether the board connects DRQ and DACK of any logical device; would be settled by the board schematic.

## Error behaviour

- Generic part behaviour is in the datasheet and is not repeated: UART link status errors (parity, framing, overrun, break), which raise the highest-priority UART interrupt and clear on reading the line status register (Table 7-3, p.144); floppy result phase status registers, 5.6.2 and p.85; the keyboard controller status register, 3.5.3 and p.48; the parallel port EPP time-out status bit in the ECP status register (p.121). Reserved configuration bits are kept, so software uses read-modify-write (above).
- A logical device is reachable only while its activate bit and function enable bit are both set; a disabled device does not decode its ports (see the logical devices section). Whether an access to a disabled device returns all ones, a bus error or floats is not stated in the datasheet.
- Unknown: what a read of a disabled or unclaimed port returns on this board; would be settled by a PROM `ioread` of one on a real board (last resort, needs the owner's approval).

## Timing and ordering

- Established: the PROM programs a device's base, interrupt type, DMA select and configuration registers and sets the activate register last (decoded 26 writes in [Clock and straps](#clock-and-straps)), and enables GPIO through function enable register 2 after the power management block is placed.
- A logical device must be selected with index 0x07 before its registers at 0x30 to 0xff are indexed (above, established).
- The floppy controller's master reset must be at least 100 microseconds wide and returns its control outputs to inactive within 300 nanoseconds (Table 13-47, p.204). `pmc2` bit 7 reports a stable multiplier clock; the multiplier becomes stable at most 1.5 milliseconds after it is enabled (p.180), so software that uses it waits on that bit. Established.

## Revision differences

- The PC87307VUL and the PC97307VUL are described as functionally identical (p.1). They differ in the identification register (`0xc0` against `0xcf`) and the PC97307 has a stepping register (SRID, index 0x27, incremented on each tape-out; pp.34 to 36), so see [the sources-disagree section](#where-sources-disagree-or-say-more-than-the-datasheet).
- The datasheet is the preliminary March 1998 issue; the value tables in it contradict each other in four places, recorded in the same section. Which part and stepping the board carries is unknown (see Unknowns).

## Errata and driver workarounds

- No errata sheet is held (Library search for the part number finds the datasheet and its PC87317 sibling only). The datasheet's own inconsistencies are listed in [the sources-disagree section](#where-sources-disagree-or-say-more-than-the-datasheet).
- Driver workarounds (established): the Linux 2.2.0 and 2.4.0 kernels write the interrupt select of the first UART on a 320 revision 5 board (`traps.c`, `superio_init`; the 2.6.23 code drops it; see [questions/visws-open.md](../../questions/visws-open.md)); the HAL's no-8259 route table and 540 revision 0 table steer interrupts directly through the interrupt type register (above).
- Unknown: any Super I/O erratum known to National Semiconductor for this part; would be settled by a PC87307 product change notice or errata sheet.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [The nine logical devices](#the-nine-logical-devices) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Configuration protocol](#configuration-protocol-established-pp24-27) and [What the firmware, the HAL and Linux do to it](#what-the-firmware-the-hal-and-linux-do-to-it) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA](#dma) |
| byte order | Not applicable: an 8-bit ISA device; the only multi-byte quantities are base addresses held as separate most and least significant byte registers (indexes 0x60 and 0x61) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [What the firmware, the HAL and Linux do to it](#what-the-firmware-the-hal-and-linux-do-to-it) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Not applicable (algorithms, pixel formats and arithmetic): the part computes nothing visible to software beyond what its device chapters define; floppy CRC and UART parity checks are internal and reported only as the error bits above.

Checklist: complete

## Cold read

Last read at c00fd4a6e64b on 2026-12-24: 4 gaps fixed, 8 hardware-only, 7 model approximations listed below.

- The mouse controller is gated by the keyboard controller's FER1 bit; the datasheet names no bit for it.
- pmc2 resets to 0x87 (CFG3,2 = 11, multiplier stable); the straps are unknown.
- sioc1 resets to 0x06; the SELCS and CFG1 straps are unknown.
- Clock device activates at reset and is 128 bytes of plain RAM with no time registers or bank 1; the datasheet's part has a clock and 242 bytes of RAM (p.1), and CFG0 is unknown.
- Floppy device resets inactive; the page leaves CFG0 unknown.
- Status register A (0x3f0) reads zero in bits 6:0 and follows the interrupt in bit 7; the PC-AT board read is unknown.
- Chip select pins are not modelled; the board's use of them is unknown.
