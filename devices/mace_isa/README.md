# mace_isa

MACE ISA control block (peripheral controller sub-block 001): the ring base with the external reset, the miscellaneous control, the interrupt status and mask, the DP-RAM and the parallel port DMA channel. Offsets are from the block base (constant BASE). The serial port DMA pages of the same block are in mace_serial_dma.

Source: published MACE 2.0 I/O ASIC specification (printed pages 123, 125 and 147), public Linux O2 interrupt code, and OpenBSD and NetBSD O2 MACE drivers.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).
