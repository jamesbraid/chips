# mace_uart

One external serial port of the MACE chip, a 16550-compatible UART. Offsets are from each port's base (the SERIAL_A_BASE and SERIAL_B_BASE constants here). Only the modem control and scratch registers are defined here; the rest of the register set is on [the TL16PIR552 page](../tl16pir552/README.md).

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

- Master reset (established for the TI part, inferred for the O2's fitted part) clears the modem control register to zero (bits 6 and 7 permanently zero), and leaves the scratch,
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
- The infrared select is bit 7 of the scratch position with DLAB set and bit 6 is reserved ([mace] 126, table 55, which
  types every field of that register read-only although the prescaler must be written); [ti] 33 says only "the seventh
  bit", and its register figure numbers the scratch bits 0 to 7, so bit 6 or 7 are both possible readings (unknown;
  would be settled by reading the position with DLAB set after a reset, where the select resets to 1 on UART 0 and 0
  on UART 1).
- What a register access does while MACE holds the part in reset (ring-base bit 0 set) is not stated by either
  document; [ti] gives the pin's pulse width only (unknown; would be settled by reading a UART register on an O2 with
  that bit set).

## Bring-up sequence

- Before any register access, clear bit 0 of the ring-base register. It holds the external controller in reset from
  power-on, and software releases it by writing zero ([mace] 123; see [the MACE ISA page](../mace_isa/README.md#bring-up-sequence)).
- IRIX sets the FIFO-enable bit of the FIFO control register and reads the interrupt-identification, line-status and
  modem-status registers once to clear stale causes; the PROM console is polled and writes IER 0, MCR 3 and FCR 7
  (established, [the MACE page](../mace/README.md#serial-port-interrupts-and-clock-ip32-sio_ti16550o-mace-specification-public-linux)).
- The baud clock is set through the prescaler in the scratch position while DLAB is set: the PROM stores `0x18`
  (divide by 12 of 22 MHz), and IRIX picks the prescaler 6 to 29 that gives the smallest baud error (established, see the same section).

## Interrupts

- Each UART's interrupt request is peripheral status bit 20 or 26, level, read-only, into CRIME slot 4
  ([mace] 125; see [mace_isa](../mace_isa/README.md#interrupts)).
- MCR bit 3 (OUT2 on a standard 16550) enables the external serial interrupt output on the TI part ([ti] 30, registers
  page above). Whether the O2 gates the MACE input with it is unknown; settled by a serial interrupt test on a part with MCR bit 3 clear and then set (a pending transmit-empty cause and the ISA status bit read in each state), or by an O2 schematic showing which output pin of the part feeds the MACE input. IRIX never sets it and Linux's 8250 core does
  ([the MACE page](../mace/README.md#serial-port-interrupts-and-clock-ip32-sio_ti16550o-mace-specification-public-linux)).
- Established ([ti] 28, Table 4): the part's four interrupt sources clear by software action: receiver line status by reading the line-status register, received data and character time-out by reading the receiver buffer, modem status by reading the modem-status register, and transmitter-holding-register empty by reading the interrupt-identification register (only when that interrupt is the one identified) or writing the transmitter holding register. A read of the identification register can therefore acknowledge a transmitter-empty interrupt. Whether the MACE-side status bit follows the part's output directly is as above.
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
- Each UART's transmit and receive FIFOs hold 16 bytes (established: [mace] section 1.1, "16 byte FIFOs"; the [ti] feature
  list and description).

## Revision differences

- The MACE specification has no UART revision notes and its bug list is host-bridge only ([mace] 167). The TI part's
  revision history is the data sheet's own (A, August 1996).
- Unknown: whether an O2 board revision changes the Super I/O part; would be settled by board photographs of several
  revisions.

## Software expectations

- IRIX attaches ports 1 and 2 at CRIME vector 4 with the DMA-aware driver, using three masks per port; Linux uses a
  PIO 8250 driver with level interrupts; the PROM console polls (established, [the MACE page](../mace/README.md#serial-port-interrupts-and-clock-ip32-sio_ti16550o-mace-specification-public-linux)).

## Algorithms

- Parity: LCR bit 3 enables it, bit 4 selects even (1) or odd (0) parity over the data and parity bits, and bit 5 makes
  it stick: with bits 3, 4 and 5 all set the parity bit is sent and checked as 0, with bits 3 and 5 set and bit 4 clear
  as 1. The parity bit sits between the last data bit and the first stop bit ([ti] 30). Established for the TI part;
  inferred for the O2, whose fitted part is not established (see above).
- Baud rate: the baud generator divides its clock by a 16-bit divisor latch, `divisor = clock / (16 x baud)` ([ti] 34).
  On MACE the generator's clock is the prescaler output: the 22 MHz input ([mace] 126) divided by the six-bit
  prescaler value in the scratch position with DLAB set, read as value/2: 0 stops the clock, 1 to 3 divide by 1, 4 to
  63 divide by 2 to 31.5 ([ti] 34, table 10; [mace] 126, table 55). The specification's examples are divisor 3
  (register value 6) giving 7.33 MHz and divisor 5.5 (register value 11) giving 4.00 MHz for MIDI ([mace] 126). The TI sheet's own example uses 22.118 MHz ([ti] 33,
  table 9), so a driver should take 22 MHz from the MACE page, not the sheet.
- Encoding, one table for the three statements above. Register value `r` is bits 5:0 of the scratch position with DLAB set:

  | `r` (bits 5:0) | divisor of the 22 MHz input | UART clock |
  |---|---|---|
  | 0 | none, clock held high | stopped |
  | 1 to 3 | 1 | 22 MHz |
  | 4 to 63 (`0x04` to `0x3f`) | `r / 2`, 2 to 31.5 in half steps | 11 MHz down to 0.70 MHz |

  The specification's "divisor 3" for 7.33 MHz is `r = 6`, its 5.5 for 4.00 MHz is `r = 11`, and the PROM's `0x18` is `r = 24`, divisor 12 (established for the table, [ti] 34 table 10; the 7.33 MHz and 4.00 MHz figures are [mace] 126).
- Worked case: prescaler register `0x18` (divide by 12) gives 1.8333 MHz, so divisor 12 gives 9548 baud, 0.5 per cent
  below 9600 (arithmetic from the formulas above).
- What drivers do: the PROM stores `0x18`; IRIX tries prescalers 6 to 29 and keeps the one with the smallest baud
  error; Linux assumes 1.8432 MHz and never writes the prescaler (established, see the MACE page). With the PROM's `0x18` the
  clock is 1.8333 MHz, so Linux's divisor 12 for 9600 baud gives 9548 baud, the same 0.5 per cent low (arithmetic from
  the formulas above).
- Both are the TI part's arithmetic; MACE adds no computation to the port.

## Errata and driver workarounds

- The one possible workaround is the OUT2 gating above. Linux sets MCR bit 3, as the 8250 core does (established); whether
  an O2 driver must do the same is unknown (see Interrupts).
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
| revision differences | Unknown: whether an O2 board revision changes the Super I/O part or the MACE UART wiring; would be settled by board photographs of several O2 revisions or an O2 schematic (the 2.0 specification has no UART revision notes) - see [Revision differences](#revision-differences) |
| software expectations (IRIX, PROM, Linux) | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: a UART carries serial characters, not pixels |
| algorithms | [Algorithms](#algorithms) (parity generation and checking, baud divisor and prescaler formula) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Cold read

Last read at 31e299e75343 on 2026-12-24: 3 gaps fixed, 6 hardware-only, 7 model approximations listed below.

- Master reset: the model sets the modem control register to OUT2 (0x08) on reset; the page says master reset clears every bit.
- Scratch: the model clears the scratch register on device reset; the page says master reset has no effect on it.
- Divisor latch: the model resets it to 0x0C; the page says master reset has no effect on it.
- Receiver buffer: the model clears it on device reset; the page says master reset has no effect on it.
- Prescaler and infrared position (scratch with DLAB set): the model reads 0 and drops writes; the baud clock is fixed at a 115200 base, not the 22 MHz prescaler.
- Partial: reads and writes while ring-base bit 0 is set return 0 and drop writes with a log line; the page leaves this unknown, and only an O2 read settles it.
- Partial: MCR bit 3 does not gate the model's UART interrupt output; the page leaves the O2 gating unknown, settled only by a serial test or an O2 schematic.
