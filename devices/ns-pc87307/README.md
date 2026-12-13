# National Semiconductor PC87307 Super I/O (marked NS87307, also PC97307, SIOC1, SIOC2, PMC2) as wired in the Visual Workstation 320 and 540

Mode: **spec-backed**. The datasheet is held (see [documents](../../platforms/visws/documents.md)): *PC87307/PC97307 Plug and
Play Compatible PC97 SuperI/O*, National Semiconductor, Preliminary, March 1998, 218 pages; page numbers below are printed
pages, which equal file pages. The two parts it covers differ in the identification register and a stepping register. The
board's documents call the chip the NS87307; reading that as the PC87307 is inferred from the shared number. Registers:
[registers.md](registers.md) (111 registers). The board is in [platforms/visws](../../platforms/visws/README.md).

**Grades** as on the [PIIX4 page](../piix4/README.md): *established* is a datasheet page or a shipped routine read in
full (the latter a **software expectation**, not a measurement); *inferred* is a reasoned reading; *unknown* is not settled.
Reset values are the datasheet's; none was read from a board.

## Configuration protocol (established, pp.24-27)

The part is configured through an index port and a data port. Two strap pins choose how it wakes. With the base address
straps at 11 it is in Plug and Play motherboard mode: index port 0x2e, data port 0x2f, both read/write, and it wakes in the
Config state, so no key sequence is needed. Other straps give 0x15c and 0x15d, or full Plug and Play ISA mode with the
write-only ports 0x279 and 0xa79. The PROM, the HAL and Linux write 0x2e and 0x2f directly, so the board uses the
motherboard mode (software expectation). A write selects a register by index, the data port then reads or writes it, a read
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
for devices 0 and 2 to 6, FER2 bit 7 for the GPIO ports); a hard reset sets both function enable registers to 0xff.

## What the firmware, the HAL and Linux do to it

Sources: [boot-path.md](../../software/visws/boot-path.md), [nt-hal.md](../../software/visws/nt-hal.md),
[boot-and-detection](../../platforms/visws/boot-and-detection.md).

- **Boot block, set-up step for the Super I/O.** Twenty-six index and data writes through 0x2e and 0x2f activate logical
  devices 0 to 8, put the GPIO block at 0xfc0 and the power management block at 0xfc8, and end by writing function enable
  register 2 with bit 7 set. The step's count is established; the individual values of the writes are not decoded. The self-test activates the UARTs again.
- **Linux.** Selects device 7, writes the base 0xfc0 to 0x60 and 0x61 and 1 to 0x30; selects device 8 the same way with
  0xfc8; writes `fer2` bit 7 (the comment says it enables the GPIO registers); reads the GPIO data byte and keeps seven
  bits as the board revision (below 6 is revision 4, below 12 revision 5, otherwise 6 on a 320; the 540 is always 2). The
  2.2 kernel also writes the interrupt select of device 6 on a 320 revision 5 board.
- **HAL.** `Ns307InitChip` reads the GPIO and power management bases back through devices 7 and 8, and the interrupt steering
  routine selects device 0, 5, 6, 3, 4 or 1 and writes bits 0 (level) and 1 (polarity) of the interrupt type register for
  IRQs 1, 3, 4, 6, 7 and 12. It does so only on the no-8259 route table and the 540 revision 0 table.
- **PROM, serial.** UART 1 is the PROM's console and UART 2 its second port, both 16550 compatible, initialised with line
  control 0x80, divisor (12 for 9600), line control 3, interrupt enable 0, modem control 3 and FIFO control 7.

## Board wiring

- **GPIO at 0xfc0.** The block's data byte `p1_data`. The low seven bits are the board revision per Linux and the PROM; the
  registry export of one 320 reports 0x11. That pins carry the revision is the software's reading; the wiring is unknown.
- **Power management at 0xfc8.** The firmware and Linux write only `fer2`; the watchdog and the clock controls are not
  touched by held software.
- **Legacy interrupts.** The UARTs, floppy and parallel port reach the processors through the PIIX4's 8259 pair and Cobalt
  entry 12 ([PIIX4 page](../piix4/README.md)), except where the HAL's no-8259 table steers an interrupt directly through
  the interrupt type register.

## Clock and straps

Read in PROM 1.1005 (boot block, self-test module and main module), `halborg.dll` 1.3 and the Linux trees 2.4.37.11, 2.6.23 and 2.6.39.

**The boot block's 26 writes, decoded** (step `0x10`, table of index and data bytes at `1.1005:flash+0x7c659`, loop at `flash+0x7c398`; the table is the same list that the earlier reading counted and did not decode). Established:

| Logical device | What the table writes | Notes |
|---|---|---|
| 0 keyboard, 1 mouse, 2 clock, 3 floppy | index `0x30` (activate) = 1 for each | no base, interrupt or DMA programmed: the reset values stand (datasheet Tables 2-12 to 2-15) |
| 4 parallel | base MSB `0x60` = `0x03`, interrupt type `0x71` = 2, DMA select `0x74` = 3, configuration `0xf0` = `0xe2`, activate | base becomes 0x378 with the reset LSB; `0xf0` is the reset `0xf2` with bit 4 (configuration registers accessible) cleared; the main module later rewrites `0xf0` to `0x02`, `0x22`, `0x62` or `0xe2` for the monitor's parallel-port mode (`1.1005@0x11027e9`) |
| 5 second UART, 6 first UART | activate = 1 | reset bases 0x2f8 and 0x3f8 |
| 7 GPIO | base MSB `0x60` = `0x0f`, base LSB `0x61` = `0xc0`, activate | base 0xfc0 |
| 8 power management | base MSB = `0x0f`, base LSB = `0xc8`, activate | base 0xfc8 |
| then, through the block just placed | port `0xfc8` = 1 (index), port `0xfc9` = `0x80` | function enable register 2 bit 7 (GPIO enable); function enable register 1 is never written, so it keeps its hard-reset value `0xff` and the clock function stays enabled |

**Clock function (V-122).** The PROM activates the clock logical device at its reset base `0x70` (datasheet p.31 Table 2-14), interrupt 8, and the PROM's own `dumpcmos` command labels the device behind ports `0x70` and `0x71` with the PIIX4's RTCCFG
bit 0 clear "307 64 byte CMOS" (`1.1005@0x1101860`, string at `0x1190b9c`) next to "PiiX4 256 byte CMOS" ([PIIX4 page](../piix4/README.md#the-boards-clocks-and-the-8254-which-chip-keeps-time)). Established: the board has the Super I/O's
clock logical device live on the ISA side and the PROM uses 64 bytes of its RAM (a 16-byte tag at bytes `0x30` to `0x3f` and a one-shot marker in bytes `0x2e` and `0x2f`). Neither the HAL (it selects logical devices 0, 5, 6, 3, 4 and 1 only, for interrupt steering) nor
Linux touches it. Whether it also keeps time, and what drives its clock input and battery: unknown. The keyboard and mouse
controllers are the part's own (device 0 and 1 are activated and the PIIX4's external keyboard chip select is turned off by the boot block's XBCS write): inferred; the PROM's first port `0x60`/`0x64` access is in the main module's keyboard routine (`1.1005@0x110953b`), after step `0x10`.

**Straps and configuration registers (V-126).** No held software reads the identification register (`0x20`), the two configuration registers (`0x21`, `0x22`) or anything else that would show the CFG0 to CFG3, SELCS or base-address strap levels: the PROM activates devices 0 to 8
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
  0x07 plus bit 7 when stable, 01 is reserved. The board uses motherboard mode at 0x2e (software expectation), so its
  `sioc2` is 0x03; the other straps are unknown. A soft reset leaves `sioc1` and `sioc2` unchanged. Unknown: the board's
  SELCS, CFG1 and CFG3,2 levels, would be settled by a read of 0x21, 0x22 and the `pmc2` register on a real board (last-resort
  read, see below).
- **The second UART is used.** The PROM's second serial port is the device 5 UART at 0x2f8, IRQ 3 (software expectation).
- **Identification split (`sid`).** Chip identification in bits 7:5 and revision in 4:0 holds for the PC87307 (Figure 2-1,
  p.34); for the PC97307 the whole byte, 0xcf, is the identification (Figure 2-2).
- **Printed values.** Table 2-12 prints the keyboard command base low byte as "64", read here as 0x64; the watchdog status text
  in Section 9.1.2 says bit 1 while the register description and bitmap say bit 0 (this unit uses bit 0); the function enable
  register 2 text marks the cleared state of bit 7 as the default while the register table and bitmap reset it to 1 (the
  sibling PC87317 datasheet resets the same bit to 1); the UART configuration register resets to 0x02 in Sections 2.8.1 and
  2.9.1 and to 0x00 in the bitmap summary on p.42 (this unit takes 0x02).

## Unknowns

- PC87307 or PC97307 on the board (the identification and stepping registers would say).
- The strap settings: CFG0 (whether devices 0, 2 and 3 wake active), CFG1, CFG3 and CFG2, SELCS.
- Whether the part's clock keeps time and has a battery, and whether its keyboard controller is the one the board uses (the PROM and the HAL use the PIIX4's clock for the time; see [Clock and straps](#clock-and-straps)).
- What the floppy controller's drives are, and which status registers software reads.
- What the board connects to the chip selects, the watchdog output and the multiplexed pins.
- The wiring of the GPIO pins that carry the board revision, and what the pull-up and output type bits are set to.
