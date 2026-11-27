# Indigo R4000 MC: what the MC page leaves open

Question. What does the MC memory controller of the Indigo R4000 (IP20) do where the held sources stop? The settled parts are on
[the MC page](../devices/mc/README.md) and the [address map](../platforms/ip20/address-map.md).

Status: **unknown** for everything below.

- **Which MC revision the Indigo carries.** `sysid` is never read by the Indigo PROM 4.0.5D; the kernel reads it. A and B read 0 and 1
  (specification); a "revision C" is at least 3 by the kernel's warning test. Route: a boot capture or `hinv`-style print of the revision
  from an Indigo, or the revision list the specification does not hold. Hardware residue: a read of `sysid` on a real board.
- **Reset values of `cpuctrl0` bit 18 and `gio64_arb` bit 0.** Both load from the serial EEPROM at reset (specification 2.9); the
  value that the Indigo's EEPROM holds is not in the PROM image. Route: a read of the EEPROM contents (public boot captures do not show it).
- **Reset values the specification gives for revision A and B only.** Whether revision C changed any reset value. Route: a revision C
  specification, or a read of an untouched register on a board with a rev C part (never-written registers only).
- **What is still open in the graphics DMA block.** The layout is settled from the public IRIX tree (see [the MC page](../devices/mc/README.md#graphics-dma-engine)); what remains:
  the meaning of the `dma_ctl` slave limit, TLB limit and cache line fields (positions and the values software writes are established); which
  registers `dma_memadrd` and `dma_memadrds` load defaults into (a default of one 12-byte line, zoom 1, stride 0, increment, host to graphics, with
  snoop on, is inferred from diagnostics, and whether the GIO address and `dma_count` are covered is unknown); the exact fields of `dma_count`
  (zoom count high and byte count low is inferred); whether the `dma_gio_mask`/`dma_gio_sub` replacement applies to every generated GIO address or
  to the start address; whether the engine requires the dirty bit on a host-to-graphics transfer (a diagnostic gets the `clean` cause on one; the
  kernel only demands it for graphics-to-host); the layout of an 8-byte page-table entry (shipped diagnostics select 8-byte entries but build their table at a four-byte pitch) and of 16 KiB pages; the zoom field width (ten bits
  inferred); read values of `dma_stdma`, `dma_gio_adrs` and the two defaults registers (the header lists three of them write-only, the
  specification read-write); reset values (no held code relies on one). Route: the Virtual DMA Programmer's Guide the specification names (not
  held); a read of the registers on a board (never-written registers only, with approval); the 6.5 Indigo kernel VDMA object (now read, as `vdma.o` in the IP20 `io.a`: it settles offsets, order and fault handling, tagged `[binary]` on the MC page, and touches none of the open items above). Settled and removed from this list: `dma_gio_mask`/`dma_gio_sub` role, `dma_cause` and `dma_run` bits, all `dma_ctl`
  field positions, `dma_tlb_*` layout, `dma_size`, `dma_stride`, `dma_mode` bits, start, stop and resume.
- **What a write to `cpu_err_addr`, `gio_err_addr`, `ref_ctr`, `dogc` read-only offsets does, and what a read of an unused MC offset returns.** The specification says the
  error status registers clear on any write; it does not say whether read-only registers ignore or bus-error writes.
- **Whether `sysid`, `cpuctrl1` and others have unlisted bits.** The specification lists bits 31:18 of `cpuctrl1` and the high bits
  of several registers as reserved; whether they read back as written is not stated.
- **Where the low alias of RAM ends** (also in [the PROM questions](ip20-prom-software.md)): the specification says 512 KiB; NT's use of 6 MiB
  is unexplained.
- **What an access to the EISA ranges returns on the Indigo**, and whether the second and third HPC1 windows (`0x1fb00000`, `0x1f980000`,
  `0x1f900000`) answer on a stock board.
- **4.0.5G was not re-read.** The 4.0.5G image (`070-8116-005`) is listed in the PROM catalogue but is not on the storage this reading used.
  Route: put the image where the reader can reach it, then confirm the clamp at the memory clear and the `rpss_divider` handling.
- **Whether a `wr_st` restart reloads `cpuctrl0.little` from the EEPROM.** The specification says only that `little` is set by the boot-time EEPROM and that `wr_st` restarts the R4000 without resetting "most of MC"; the flip routine, kernel and diagnostics fit both readings ([MC page](../devices/mc/README.md#cpuctrl0-byte-order-and-reset-bits)). Route: a capture of CPUCTRL0 after a flip toward little-endian, or a register-level MC description; neither is held.
- **`sysid` bit 4 on the Indy and the Indigo2.** The Indigo2 value is inferred from Linux's and OpenBSD's EISA attach, the Indy's from the IRIX 6.5 VINO driver's test; no read is held, and revisions 2 and 4 are not seen anywhere ([MC page](../devices/mc/README.md#sysid-on-the-indy-and-indigo2)). Route: a read of the read-only register on an Indy and an Indigo2 (physical test, proposal required), or a boot capture that prints it.
