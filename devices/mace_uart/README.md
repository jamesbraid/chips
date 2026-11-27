# mace_uart

One external serial port of the MACE chip, a 16550-compatible UART. Offsets are from each port's base (the SERIAL_A_BASE and SERIAL_B_BASE constants here). Only the modem control and scratch registers are defined here; the rest of the register set is in platforms/ip32/mace-base.md.

Source: TI TL16PIR552PH data sheet, SLLS222A (December 1995, revised August 1996).

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).
