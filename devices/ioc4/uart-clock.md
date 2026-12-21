# IOC4 UART input clock: 33.33 or 66.67 MHz, and what tells software

Question. The IOC4's four 16550 UARTs run from a clock derived from the PCI clock. How does software on an Origin 350,
Onyx 350 or Tezro learn which of 33.33 MHz and 66.67 MHz it has, and do `+0x24` bits 3:0 or the PIC's speed field tell it?
Ratings follow [AGENTS.md](../../AGENTS.md): **software expectation**, **inferred**, **unknown** (established is kept for a hardware specification page, a capture or a measurement; none held for the IOC4 chip). **Observed** and **approximation** are as in [AGENTS.md](../../AGENTS.md).

## Short answer

| Software | Where the clock comes from | Rating |
|---|---|---|
| IRIX 6.5.30 IP35 kernel | The bus speed value from the PIC's bus record (itself built from the PIC Control speed field, bits 5:4). Value 1 gives 33,333,333 Hz; every other value, 66,666,667 Hz. Never reads `+0x24` | software expectation |
| IP35 PROM 6.210 console set-up | Bits 5:4 of the low word at `+0x24` of the widget register block the IOC4 sits behind (the PIC Control speed field). Zero gives 33,333,333 Hz, non-zero 66,666,667 Hz. Never reads the IOC4's `+0x24` | software expectation as code; that the word is the PIC Control register inferred |
| IP35 PROM 6.210 early serial set-up | A fixed divisor of 429 (`0x1ad`) with no read. That is 9600 baud from a nominal 66.0 MHz | software expectation as code; the 9600 baud meaning inferred |
| OpenBSD | Bit 0 of the IOC4's `+0x24`: set means 66,666,667 Hz, clear 33,333,333 Hz | software expectation (driver) |
| SGI Linux v5.3 | Measures the PCI clock against the host clock through the external interrupt output; under 20 ns per PCI clock gives 66.67 MHz, else 33.33 MHz | software expectation (driver) |

So the PIC speed field decides in both SGI-shipped programs. IOC4 `+0x24` bits 3:0 do not: IRIX and the PROM only
write them (below), OpenBSD alone reads them.

For the three machines: the IO9 is a 66 MHz PCI card (Origin 350 guide 007-4566-001 printed p.76, "factory-installed IO9 PCI 66
MHz card", with the slot sharing its bus limited to 66 MHz or slower). The Tezro guide 007-4564-001 (p.38) puts the IO9 alone on bus 1.
Neither guide reads a speed field. The speed field value of an IO9's bus is **unknown** (no capture of the Control register is held), but
if the bus runs at 66 MHz every nonzero speed code gives 66.67 MHz under the IRIX rule. That makes **66.67 MHz inferred** for the
Origin 350, Onyx 350 and Tezro. Any board with an IOC4 on a bus whose speed field is 0 gets 33.33 MHz instead; no such machine is
documented here. The PIC's code meanings other than "0 is the 33 MHz setting" are unstated in every source read (request RE-5).

What the NT HAL should do: read Control bits 5:4 of the PIC the IOC4 sits behind, give 33,333,333 Hz for 0 and 66,666,667 Hz
otherwise, and compute the divisor as IRIX does (below). Fall back to 66,666,667 Hz when the PIC cannot be read. Do not read
`+0x24`. On the model the divisor changes nothing a guest can see; it matters on silicon.

## IRIX 6.5.30 IP35 kernel

- `ioc4_serial_attach` (`sio_ioc4.o` in `sduart.a`, `0xbdc`; archive sha256 `e68b526b...`) calls `pciio_businfo_get` and
  `pciio_businfo_bus_speed_get` (`0xcbc`, `0xcc4`), keeps the result, loads 33,333,333 (`0x1fca055`) and 66,666,667
  (`0x3f940ab`), and keeps the first only when the speed value equals 1 (`xor`, `sltiu`, `movz` at `0xdcc` to `0xde4`). It stores
  the choice at port record `+160` (`0x1228`). Software expectation (read in full).
- The speed value is built from the PIC. `pic_attach2` stores a halfword from the Control mode (bit 0) and speed field
  (shifted into bits 2:1), and `pcibr_businfo_get` maps it: halfword 0 (PCI, field 0) gives value 1; halfwords 2 and 3 (field 1) give 2;
  5 (PCI-X, field 2) gives 3; 7 (field 3) gives 4; halfwords 1, 4 and 6 give no value, which the record keeps as 0. See
  [the `+0x24` section of the chip page](README.md#control-gpio-and-the-unnamed-0x24). Value 0 is also not 1, so it gets 66.67 MHz.
- `set_baud_ti` (`0x83c`) takes the divisor as (clock plus 8 times the baud rate) divided by (16 times the baud rate), truncated to 16
  bits, and refuses it (returns 1, writes nothing) when the resulting rate, clock divided by 16 and by the divisor, differs from the request by more than
  1 percent of that resulting rate. It sets the divisor latch bit in line control, stores the low byte at UART `+0` and the high byte at `+1`, and
  restores line control. Software expectation.

| Baud | Divisor at 33,333,333 Hz | at 66,666,667 Hz |
|---|---|---|
| 9600 | 217 (`0xd9`) | 434 (`0x1b2`) |
| 19200 | 109 (`0x6d`) | 217 (`0xd9`) |
| 38400 | 54 (`0x36`) | 109 (`0x6d`) |
| 57600 | 36 (`0x24`) | 72 (`0x48`) |
| 115200 | 18 (`0x12`) | 36 (`0x24`) |

All are within half a percent of the request.

## IP35 PROM 6.210

- Console set-up, `0x1fc29c88` (called from `0x1fc66894`). It takes the baud rate from the console descriptor (halfword at `+0x18`, 9600 when
  the value is not a supported one), reads the word at `+0x24` of the pointer at descriptor `+0x30`, masks `0x30`, and picks
  33,333,333 when the result is zero and 66,666,667 otherwise (`0x1fc29cbc` to `0x1fc29ce0`). It then computes the divisor with the same
  formula as IRIX and programs it (`0x1fc29d44` to `0x1fc29dc4`). Software expectation as code.
  The descriptor builder (`0x1fc2c39c`) stores its first argument at `+0x30`. It takes the widget number from bits 31:24 and the node
  from bits 39:33 (seven bits) of that argument, and builds the IOC4's configuration address from the same value as `+0x20000` (`+0x820000` for the second bus)
  plus `0x1000` per device (`0x1fc2c488` to `0x1fc2c4e4`). So the argument is the widget's register-space base, the PIC's. That the word at
  `+0x24` is the low half of the 64-bit Control register at `+0x20`, whose bits 5:4 IRIX reads as the speed field, is inferred from that and
  from the matching IRIX rule.
- The IOC4 `+0x24` clear, in the same builder (`0x1fc2c4ac` to `0x1fc2c554`): for the IOC4 identification word the revision byte is
  compared with `0x4f` (79); at 79 or more, if the same speed field bits are zero, bits 3:0 of the IOC4's `+0x24` are cleared by a read, mask
  and write. This is the condition IRIX's `ioc4_attach` uses (see the chip page). Software expectation as code; it closes the open question there about
  what the PROM does: it does the same clear.
- Early serial set-up, `0x1fc45624`, run for each of the four UARTs from `0x1fc4757c`: it writes 0 to `+6`, `0x80` to line control, 1 to divisor
  high and `0xad` to low (a divisor of 429), 6 to `+7`, 7 to line control, 0 to enable, 3 to modem control and 7 to FIFO control, waits, writes 1 to
  FIFO control, then reads `+5`, `+0`, `+5` and `+6` once and discards the values. The divisor does not depend on a read.
  A divisor of 429 is 9600 baud from 65.9 MHz; the nearest round clock is 66.0 MHz (the value SGI's 2.4 Linux header calls the UART
  clock, `IOC4_SER_XIN_CLK 66000000`), which gives 9615 baud (66,666,667 Hz gives 9712). At 33.33 MHz it would give 4856 baud. Where the PROM prints its first
  banner this way, a readable 9600 baud banner on a real IO9 implies a 66 MHz clock. **Inferred**: I did not trace which of the two
  paths prints first.

## `+0x24` bits 3:0

- The IRIX 6.5.30 development header `usr/include/sys/PCI/ioc4.h` names `+0x24` the miscellaneous control register and bits 3:0 the PCI
  bus speed, 0 for 33 MHz and 1 for 66 MHz. SGI's Linux header leaves the word unnamed (`unused1`).
- IRIX and the PROM clear bits 3:0 on a revision 79 or later chip when the PIC speed field is 0. Neither reads the field to pick a clock.
  The shipped Origin 350 IOC4 reports revision `0x53` (83) in a published OpenBSD boot capture, so on that board the clear runs
  whenever the speed field is 0 (see [the IO9 wiring question](../../questions/ip35-io9-pci-wiring.md)).
- OpenBSD reads bit 0 for the clock, in `iof.c` (lines 132 and 193) and, for the early console before autoconfiguration, in
  `sys/arch/sgi/sgi/ip27_machdep.c` (lines 284 to 289). That works on a real IO9 if the chip starts with the field at the bus speed
  and the firmware's clear only changes it on a 33 MHz bus. It would equally work if the field starts at 0 and something sets it on a 66 MHz
  bus. The sources do not say which; OpenBSD's reading is evidence only that bit 0 is 1 on the boards it was run on.
- **Unknown**: the reset value of `+0x24`, whether bit 0 follows the bus clock by itself, what values 2 to 15 mean, and why the clear needs
  revision 79. A read of `+0x24` after reset on a 33 MHz and a 66 MHz bus would settle the first two; hardware reads are not planned.
  Software that follows IRIX and the PROM does not need them.

## Unknown

- The speed field value of the IO9's bus on each machine, and which speed codes the PIC accepts (request RE-5).
- Whether the 66.0 MHz of the early PROM path and the Linux 2.4 header is a nominal figure or a different clock; the divisor tables
  above use 66,666,667 Hz as the IRIX header does.
- PROM 6.211: not read.

## Sources

- IRIX 6.5.30 IP35 objects `sduart.a` (`sio_ioc4.o`), `ioc4.o`, `pcibr.o`, `pic.o`; PROM `ip35prom.img` 6.210 (sha256 `d74b4b7e...`); the
  development header `usr/include/sys/PCI/ioc4.h` (sha256 `23f3366a...`).
- OpenBSD sgi sources at `7011342f6a72`: `sys/arch/sgi/pci/iof.c`, `iofreg.h`, `sys/arch/sgi/sgi/ip27_machdep.c`, `sys/arch/sgi/dev/com_iof.c`.
- SGI Linux v5.3 (`4d856f72c10e`): `drivers/misc/ioc4.c` (`ioc4_clock_calibrate`, lines 130 to 220), `drivers/tty/serial/ioc4_serial.c` (lines 1097 to 1104);
  2.4 SN2 `include/asm-ia64/sn/ioc4.h` (line 719).
- Guides 007-4566-001 p.76 and 007-4564-001 p.38.
