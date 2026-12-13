# mace_pci

MACE PCI control block: error capture, interrupt and error enables, read-buffer revision, and the configuration address and data ports. Offsets are from the block base (constant BASE). Only these six registers exist in the block, and they are not repeated across it (established, printed pages 161 and 181). A read of any other offset in the block returns 0xff in each byte position it covers, and a write to one is discarded (established, printed pages 161 and 162).

Source: published MACE 2.0 I/O ASIC specification (printed pages 161 to 165), public Linux MACE PCI accessor, and OpenBSD and NetBSD O2 MACE drivers.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).

## PCI control (`0x1f080008`): reset value and what firmware leaves in it

Also searched as: MACE PCI control reset, `PCI_CONTROL`, interrupt enable bits left set after reset, aic78xx selection-timeout interrupt lost.

- **Hardware reset: 0.** Every bit of the register resets to zero (established, MACE 2.0 specification Table 85, printed pages 164 and 165), so
  bits 0 to 7, which let PCI inputs 0 to 7 reach CRIME bits 8 to 15, are all off after reset. No held source says real hardware
  leaves any bit set.
- **The O2 PROM does not turn the PCI inputs on.** The standalone library's PCI set-up writes the whole register with
  `0xff000500` (error enables 31:24, parity response bit 10, SERR bit 8; bits 0 to 7 clear) after clearing the error flags; the
  Adaptec diagnostic writes `0xff000503` and reads it back. So a guest that starts from the PROM finds bits 31:24, 10 and 8 set and
  every PCI input enable (bits 7:0) clear (established, IRIX source `init_pci` in the standalone library and the PROM diagnostics).
- **The IRIX kernel writes `0xfe0085ff`** in its machine-level reset (`mlreset`): all eight input enables (bits 7:0), SERR and parity
  bits 8 and 10, arbiter parking bit 15 and error enables 31:25, plus bit 11 when read-multiple prefetch is allowed (`0xfe008dff`)
  (established, IRIX source `mlreset`; see [the MACE page](../mace/README.md#pci-error-path-established-mace_pci_error-pci_error_intr-badaddr-vec_dbe-mlreset)).
  A guest that never writes bits 7:0 therefore gets no PCI interrupt through MACE: the input enables are the guest's job.
