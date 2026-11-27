# mace_timer

MACE timer block: the 32-bit counter, the three 32-bit compare registers that set level interrupts, and the audio and video UST/MSC pairs. Offsets are from the block base (constant BASE). The compare registers are numbered 1 to 3, as the register table, Linux and NetBSD number them, while the status bits and latches count from 0: compare1 sets latch 0 (status bit 13), compare2 latch 1 and compare3 latch 2 (questions/mace-register-conflicts.md).

Source: published MACE 2.0 I/O ASIC specification (printed pages 63, 147 and 148) and the public Linux mace_timers layout.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).
