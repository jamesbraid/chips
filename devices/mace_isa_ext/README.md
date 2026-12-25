# mace_isa_ext

The external ISA space of MACE: the Centronics/EPP parallel port at block offset 0x0, the ECP1284 registers at 0x8000, the two 16550-compatible serial ports at 0x10000 and 0x18000 (mace_uart) and the Dallas calendar clock at 0x20000 (specification table 68, printed page 133). Offsets are from the block base (constant BASE). Each 8-bit register occupies a 256-byte slice, one register per slice. The clock code and Linux address it at byte lane 7 of the slice, the IRIX parallel-port driver at lane 0 (devices/mace/README.md, Byte order). This unit lists the registers the shipped code reaches by constant address, with the access direction the code uses: the specification calls each range read/write and prints no per-register table. The calendar clock register names are the register numbers of the DS1685 header that Linux uses for the same device. Linux binds the part as a DS1685-class clock on a 0x100 step ([Software expectations](#software-expectations)), so the register number is the offset divided by 0x100.

Also known as: O2 external ISA bus, MACE Super I/O window, the O2 parallel port, ECP1284, the O2 calendar clock and NVRAM window (`0x1f3a0000`), `0xbf3a0000`.

Source: census: loads and stores in the shipped binaries (devices/mace/census/); MACE I/O ASIC Specification, chip revision 2.0, table 68.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).

In the sections below, [mace] is SGI, *MACE I/O ASIC Specification*, chip revision 2.0, July 16, 1996 (printed pages),
and [ti] is Texas Instruments, *TL16PIR552PH data sheet*, SLLS222A (December 1995, revised August 1996), the Super I/O
the specification describes as made by Texas Instruments ([mace] 126). Whether the O2 carries that exact part is not
established; the specification block diagram matches its function (two 16550 UARTs, an IEEE 1284 port, a 22 MHz clock),
and a photograph of the part's package marking on an O2 board would settle it.
Per-register behaviour of the parallel and serial ports is on [the TL16PIR552 page](../tl16pir552/README.md); the clock chip
is on [the DS1685 page](../ds1685/README.md). The specification names the clock a Dallas DS1687, a 12887-class core with
a century calendar, an alarm extended to one month and a silicon serial number, with 242 bytes to 4 KiB of battery-backed
RAM depending on the model fitted (established, [mace] 121).

## Which register each slice is

Parallel block (slices at `0x000`, `0x100`, `0x200`, `0x300`, `0x400`): the PC parallel-port register numbers, so data, status, control, EPP address and EPP data. The shipped `ecplp.o` touches exactly those slices, and the roles of `0x300` and `0x400` are by position only (inferred; detail on [the ECP parallel port page](../ecplp/README.md)). ECP block: only the extended control register at `0x8200` is reached by a constant address in shipped code, so the register table lists it alone. The FIFO and configuration slices at `0x8000` and `0x8100` follow the PC ECP layout and no shipped object accesses them (inferred; the census has no site on either). Register 14 (`0x20e00`, the first user RAM byte) has one row, `rtc`, from five census sites in three routines. Registers 15 to `0x3f` have no rows because the census, which does not cover the IP32 PROM, has no site on them; the PROM stores to registers `0x37` to `0x3e` and increments `0x3f`, all at 256-byte spacing (see [the MACE coverage page](../mace/coverage.md#calendar-clock-user-ram-base-register-and-size-established-the-stride-conflicts-with-the-specification)). The spacing the hardware decodes is the open question under Errata below.

## Reset values

- The external devices are held in reset while bit 0 of the ring-base register is set, and the register resets with
  that bit set (established, [mace] 123; see [mace_isa](../mace_isa/README.md#reset-values)).
- The TI part's master reset clears the UART and parallel-port internal registers; the data sheet does not give a value
  for each register ([ti] 25 and the TL16PIR552 page). Unknown: the reset value of the parallel and ECP registers
  listed above; would be settled by a read of each after reset on real hardware, since neither the specification nor
  the TI sheet prints them per register.
- The calendar clock keeps its time and RAM across MACE reset because it is battery backed (established for the part, see
  [the DS1685 page](../ds1685/README.md#non-volatile-ram)).
- Calendar clock power-up: the datasheet states a few bits (DV1 in register A and E32K in `4B` are set when power is
  applied) and leaves most undefined (established for the part, see
  [the DS1685 page](../ds1685/README.md#reset-values)). Unknown: the other power-up values, DV0 and the RAM bytes among
  them; would be settled by a measured power-up read on real hardware.

## Bring-up sequence

- Release the external reset by clearing ring-base bit 0 (see [mace_isa](../mace_isa/README.md#bring-up-sequence)).
- The serial ports are brought up as described in [mace_serial_dma](../mace_serial_dma/mace-serial-dma.md#bring-up-sequence).
- The calendar clock is initialised by the IRIX monitor by switching to register bank 1, changing two extended control
  registers and returning to bank 0; the kernel reads the time through BCD registers (established, see
  [the MACE page](../mace/README.md#calendar-clock-established-sequences-inferred-chip) and
  [the DS1685 page](../ds1685/README.md#year-base-and-century-as-irix-reads-them-ip30-ip32)).

## Interrupts

- Calendar clock alarm: peripheral status bit 8 into CRIME slot 5. Parallel device request: bit 16 (edge-triggered
  pulse from the Super I/O) into slot 4. Serial devices: bits 20 and 26 (established, [mace] 125; see
  [mace_isa](../mace_isa/README.md#interrupts)).
- IRIX wires the power button through the clock's alarm interrupt: the handler tests status bit 8 and bit 7 of clock
  register 12 (established, [the MACE page](../mace/README.md#interrupts-established-mace_intr-setmaceisavector-mace_mask_)).

## DMA and descriptor formats

- The parallel port has a two-context DMA engine in [mace_isa](../mace_isa/README.md#dma-and-descriptor-formats). The
  serial ports use [mace_serial_dma](../mace_serial_dma/README.md). The clock chip has no DMA (established, [mace] 133,
  section 5.4).

## Byte order

- Each 8-bit register occupies a 256-byte slice of the internal view (established, [mace] 133). The clock code (and
  Linux and OpenBSD, for the clock and the serial ports) reads a register at offset `n` at `n + 7`; the IRIX parallel-port
  driver reads at `n` itself (established, [the MACE page](../mace/README.md#byte-order)). Which lanes of a slice decode
  as the register is unknown; settled by reading lanes 0 to 7 of one slice on hardware.
- The bus is big-endian ([mace] 170).
- Every access found in this window is one byte wide (established for the listed sites): the census lists each address,
  direction and object for `ecplp.o` (parallel and ECP registers), the kernel, `symmon.IP32` and `ide.IP32` (clock), and
  the PROM image reaches the serial ports and the clock with `lbu`, `lb` and `sb`.

## Error behaviour

- The specification defines no bus error, alias rule or read value for an access to a slice in this space that has no
  register (unknown; would be settled by a hardware capture of such an access). Its general rule that registers repeat to
  fill their block (printed page 181) is stated for the MACE block map, not for this external space, where each device
  chip decodes its own range (inferred).
- Flash-ROM writes are one byte at a time and are discarded unless the write-enable bit in the miscellaneous control
  register is set (established, [mace] 124 and 133).

## Timing and ordering

- The calendar clock's update cycle and bank switching rules are in [the DS1685 page](../ds1685/README.md#banks-and-the-update-cycle).
- The Super I/O's DMA handshake and the parallel FIFO rules are the TI part's ([ti], and
  [the TL16PIR552 page](../tl16pir552/README.md#register-contract-established-with-gaps)).

## Revision differences

- The MACE 2.0 specification has no revision note for the external ISA space ([mace] 167 lists host-bridge bugs only).
- Unknown: whether the calendar clock's NVRAM size or the Super I/O differ between O2 board revisions (the
  specification gives 242 bytes to 4 KiB "depending on model", [mace] 121); would be settled by a board photograph
  series or a read of the clock identification registers on machines of different age.

## Software expectations

- IRIX reaches the clock through `cpu_rtcinit`, `powerintr`, `set_autopoweron`, `read_dallas_nvram`, `rtodc` and
  `wtodc`; the sequences are recorded on [the MACE page](../mace/README.md#calendar-clock-established-sequences-inferred-chip) and
  [the DS1685 page](../ds1685/README.md#year-base-and-century-as-irix-reads-them-ip30-ip32) (established).
- Linux binds the clock as a DS1685-class device at the MACE ISA base plus 0x20000 with a 0x100 register step and BCD mode
  (established, `ip32-platform.c`; see [the DS1685 page](../ds1685/README.md#driver-probe-linux-in-order)).

## Errata and driver workarounds

- The calendar clock NVRAM routine in IRIX reads one byte at a time with a one-byte step from base register `0x0e`,
  although every other register is 256 bytes apart: the two cannot both describe one chip. The IRIX clock structure
  pads each of the fourteen time and control registers to 256 bytes on this platform but declares the RAM that follows
  as plain consecutive bytes, while the same header scales its bank 1 register offsets by 256 (read from the IRIX 6.5.7
  `sys/ds17287.h` header); so the one-byte step is most likely an oversight in the unused NVRAM routine rather than a hardware decode (inferred; no held code calls
  it). Unknown which the hardware decodes. Settled by the read-back test in
  [the MACE coverage page](../mace/coverage.md#calendar-clock-user-ram-base-register-and-size-established-the-stride-conflicts-with-the-specification):
  write distinct bytes to user RAM registers 14 and 15 at the 256-byte spacing, then read the consecutive addresses.
- No workaround for the Super I/O is recorded here; the TI data sheet [ti] was not searched for an errata list (the
  TL16PIR552 page records none).

## Board wiring

- **Super I/O part.** The manufacturer is established: the specification says the Super I/O is made by Texas Instruments,
  with two 16C550-class serial ports and one IEEE 1284 port (printed page 126). No part number is printed there. The
  public Linux `parport_ip32.c` header names the part TL16PIR552PH and cites a TI product page. That is the driver's
  own statement, so the part number is **inferred**. The IRIX and PROM binaries carry only driver names (`mace_16c550.c`,
  `n16c550`) and no part number (established from strings in `ide.IP32` and the PROM image). The O2 hardware guide's
  parallel connector table (printed page 182) gives no part number; the rest of the guide was not searched. Which part a
  given board carries is **unknown**; a package marking on a photographed O2 system board would settle it.
- **Clock part.** The specification names an external Dallas DS1687 (established, printed page 121). Linux's IP32
  platform code binds it as a DS1685-family clock, NetBSD's `mcclock` driver for the O2 uses the DS1687 register header
  and OpenBSD's `dsrtc` driver reports it as a DS1687 (established as each driver's statement). The serial ports are
  driven as 16550-compatible parts by all three, and the parallel port as a PC-style port by Linux and NetBSD.
- The external space carries the TI Super I/O at offsets 0 to `0x1ffff` and the Dallas clock at `0x20000`; `0x30000`
  is marked for future expansion (established, [mace] 133, table 68). The clock has a decoded range of 256 registers
  ([mace] 133, section 5.4), so at 256 bytes each it spans `0x20000` to `0x2ffff`. The clock chip's alarm output
  connects to the power-on circuit and its interrupt to MACE ([mace] 121 and 133). Unknown: what an access from
  `0x28000` to `0x2ffff` returns, past the DS1685's 7-bit register space, and what one at `0x30000` returns; would be
  settled by reads on real hardware.
- Parallel connector pinout: IEEE 1284-C, see [mace_isa](../mace_isa/README.md#board-wiring). Serial connector pinout:
  [mace_serial_dma](../mace_serial_dma/mace-serial-dma.md#board-wiring).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) |
| reset values | Unknown: the reset values of the parallel and ECP registers, which neither the MACE 2.0 specification nor the TI sheet (SLLS222A p. 25, UART table only) prints, and the calendar clock power-up values the DS1685 page finds unstated; would be settled by a read of each after reset on a real machine. The external-reset bit and clock-chip retention are in [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA and descriptor formats](#dma-and-descriptor-formats) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | Unknown: whether the Super I/O or calendar clock part differs between O2 board revisions; would be settled by board photographs of several revisions or a clock identification read on machines of different age - see [Revision differences](#revision-differences) |
| software expectations (IRIX, PROM, Linux) | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: the space holds a parallel port, UARTs and a clock, with no pixel data |
| algorithms | Not applicable: the window forwards byte accesses to external parts and computes nothing |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at 3223e009a651 on 2026-12-24: 4 gaps fixed, 8 hardware-only, 6 model approximations listed below. Partial: the page changed after this read and needs a fresh one.

- The parallel block and the ECP register at `0x8200` are not modelled: reads return 0 and log as unimplemented. Partial: the reset value of each slice and what an access to it returns.
- Unmapped slices in `0x0` to `0x1ffff` also read 0 and log. Partial: the error behaviour of an unmapped slice.
- The clock window decodes register `offset >> 8` in every byte lane. Partial: which byte lane of a slice decodes as the register.
- The clock window is 32 KiB (`0x20000` to `0x27fff`), half the specification's range; `0x28000` to `0x2ffff` reads 0 and logs. Partial: what that range returns.
- The clock decodes one register per 256-byte slice, so the one-byte NVRAM walk from `0x0e` reads register 14 at every byte. Partial: which spacing the hardware decodes for registers 14 and up.
- Clock power-up values: the time and calendar registers come from the host clock, status D has VRT set, B selects 24-hour and BCD, and the model byte and 4A VRT2 are set. Partial: the power-up values the datasheet leaves unstated.
