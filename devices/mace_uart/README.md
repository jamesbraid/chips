# mace_uart

One external serial port of the MACE chip, a 16550-compatible UART. Offsets are from each port's base (the SERIAL_A_BASE and SERIAL_B_BASE constants here). Only the modem control and scratch registers are defined here; the rest of the register set is in platforms/ip32/mace-base.md.

Also known as: O2 serial ports, MACE COM1 and COM2, `ttyS0` and `ttyS1`, the 16550 behind the MACE ISA window (`0x1f390000`, `0x1f398000`), `tty/1` and `tty/2` (IRIX), the O2 UART scratch and prescaler register.

Source: TI TL16PIR552PH data sheet, SLLS222A (December 1995, revised August 1996).

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).

In the sections below, [mace] is SGI, *MACE I/O ASIC Specification*, chip revision 2.0 (printed pages), and [ti] is
Texas Instruments, *TL16PIR552PH data sheet*, SLLS222A (December 1995, revised August 1996). The specification calls the
Super I/O a Texas Instruments part with two 16C550C UARTs and an IEEE 1284 port ([mace] 121 and 126). Which exact TI
part the O2 fits is not established by a held document; [ti] is the nearest published description and is used here
for what the part does, not as proof of the fitted part. The complete 16550 register set and the part's other registers
are on [the TL16PIR552 page](../tl16pir552/README.md); the MACE-side wiring, interrupt and baud-clock facts are in
[the MACE page](../mace/README.md#serial-port-interrupts-and-clock-ip32-sio_ti16550o-mace-specification-public-linux).

## Reset values

- Master reset clears the modem control register to zero (bits 6 and 7 permanently zero), and leaves the scratch,
  divisor-latch, receiver-buffer and transmitter-holding registers unchanged. The line status register resets with
  the transmitter-empty bits (5 and 6) set; the interrupt enable and line control registers reset to zero ([ti] 25,
  table 2). The reset input is active high ([ti] 5) and its pulse must last at least 1 microsecond (system timing table, the
  `tw3` row, in the electrical section of [ti]).
- MACE drives that reset from bit 0 of the ring-base register, which resets to 1 ([mace] 123); that the output
  reaches the UART's master reset pin is inferred (the specification calls it the reset of the external
  serial and parallel chips, [mace] 123).
- After reset, UART 0 is in infrared mode and UART 1 is in ordinary UART mode ([ti] 33). Which UART of the part is
  O2 serial port 1 is not established (unknown; would be settled by an O2 schematic or a read of the infrared select
  bit before any write).

## Bring-up sequence

- IRIX sets the FIFO-enable bit of the FIFO control register and reads the interrupt-identification, line-status and
  modem-status registers once to clear stale causes; the PROM console is polled and writes IER 0, MCR 3 and FCR 7
  (software expectation, [the MACE page](../mace/README.md#serial-port-interrupts-and-clock-ip32-sio_ti16550o-mace-specification-public-linux)).
- The baud clock is set through the prescaler in the scratch position while DLAB is set: the PROM stores `0x18`
  (divide by 12 of 22 MHz), and IRIX picks the prescaler 6 to 29 that gives the smallest baud error (software
  expectation, see the same section).

## Interrupts

- Each UART's interrupt request is peripheral status bit 20 or 26, level, read-only, into CRIME slot 4
  ([mace] 125; see [mace_isa](../mace_isa/README.md#interrupts)).
- MCR bit 3 (OUT2 on a standard 16550) enables the external serial interrupt output on the TI part ([ti] 30, registers
  page above). Whether the O2 gates the MACE input with it is unknown; IRIX never sets it and Linux's 8250 core does
  ([the MACE page](../mace/README.md#serial-port-interrupts-and-clock-ip32-sio_ti16550o-mace-specification-public-linux)).
- With DMA enabled only the modem-status interrupt may be enabled ([mace] 129; see
  [mace_serial_dma](../mace_serial_dma/mace-serial-dma.md#uart-interaction)).

## DMA and descriptor formats

- The UART has no DMA of its own; MACE's serial DMA drives its transmit holding and modem control registers and reads
  its receive buffer ([mace_serial_dma](../mace_serial_dma/mace-serial-dma.md#packet-formats)).

## Byte order

- Each register is 8 bits in a 256-byte slice, in byte lane 7 of its 64-bit slot (see
  [mace_isa_ext](../mace_isa_ext/README.md#byte-order)). The serial frame is least significant bit first with
  start, data, optional parity and stop bits ([ti] pages on the line control register).

## Error behaviour

- Line status flags (overrun, parity, framing, break) set and clear as in a standard 16550, cleared by reading the
  line status register ([ti] 31 to 32, line status register). In DMA mode they travel
  in the receive pair's control byte instead (see [mace_serial_dma](../mace_serial_dma/mace-serial-dma.md#receive-pairs-engine-to-memory)).

## Timing and ordering

- The UART clock is the 22 MHz input divided by the prescaler value (0 to 31.5 in half steps); the baud rate is that
  clock divided by 16 times the divisor latch ([ti] 33, prescaler description and table 9). The divisor and prescaler loading rules and the FIFO timeout are on [the TL16PIR552 page](../tl16pir552/README.md).

## Revision differences

- The MACE specification has no UART revision notes and its bug list is host-bridge only ([mace] 167). The TI part's
  revision history is the data sheet's own (A, August 1996).
- Unknown: whether an O2 board revision changes the Super I/O part; would be settled by board photographs of several
  revisions.

## Software expectations

- IRIX attaches ports 1 and 2 at CRIME vector 4 with the DMA-aware driver, using three masks per port; Linux uses a
  PIO 8250 driver with level interrupts; the PROM console polls (software expectation, [the MACE page](../mace/README.md#serial-port-interrupts-and-clock-ip32-sio_ti16550o-mace-specification-public-linux)).

## Errata and driver workarounds

- The one workaround is the OUT2 gating question above: a driver that wants interrupts should set MCR bit 3, as Linux
  does (software expectation).
- Linux never writes the prescaler and so depends on the PROM's value; a driver that sets it must use 22 MHz (see the
  MACE page).

## Board wiring

- Port 1 is at `0x1f390000` and port 2 at `0x1f398000`; interrupts are status bits 20 and 26 (established, [mace] 125
  and 133).
- Connector: nine-pin serial, pin 1 DCD, 2 RD, 3 TD, 4 DTR, 5 signal ground, 6 DSR, 7 RTS, 8 CTS, 9 RI (established,
  SGI *O2 Workstation Hardware Reference Guide*, 007-3275-002, appendix A, table A-1, page 182). The IR link of each
  UART has no connector on the O2 in any held document (unknown).
- Which UART of the part drives which O2 port is not given by the specification (see Reset values).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers), [TL16PIR552 registers](../tl16pir552/registers.md#registers) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA and descriptor formats](#dma-and-descriptor-formats) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations (IRIX, PROM, Linux) | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: a UART carries serial characters, not pixels |
| algorithms | Not applicable: the serial frame's parity bit and the baud divider are the only computations ([Timing and ordering](#timing-and-ordering)) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete
