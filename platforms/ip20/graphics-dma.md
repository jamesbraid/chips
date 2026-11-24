# Indigo R4000 (IP20): how the Express (GR2) board uses the MC graphics DMA engine

All pixel transfers between the Express board and main memory go through the MC's graphics DMA master. The engine's registers, the
way it walks memory and its virtual-address translation are on the [MC page](../../devices/mc/README.md#graphics-dma-engine) and in
[registers.md](../../devices/mc/registers.md); this page says only what the GR2 driver asks of it. The board's side (the DMA port in
the HQ2 command processor, the status bits that report completion, the pixel formats) is in the Express host contract in the gr2
repository, branch `origami-re`: `platforms/express/host-contract.md` at e3bf634
(commit `e3bf634`). It is not repeated here.

Labels follow [AGENTS.md](../../AGENTS.md). Sources: *IRIX source* is the public tree (MC and VDMA headers, kernel VDMA driver, the
IDE graphics diagnostics for Express); *driver object* is `gr2_dma.o` in the IRIX 6.5 `IP20boot/gr2.a` (addresses are offsets in the object's
`.text`); *host contract* is the document above.

## What the driver sets up (established, driver object and IRIX source)

- **GIO address.** `kvtophys` of the board's mapped base plus `0x6a068` (`lui 6; ori 0xa068` at `gr2_dma.o` `0xda4` to `0xdbc` and `0x1210` to `0x121c`):
  the HQ2 DMA port, the same value the host contract names. Every pixel beat of both directions goes to or from that one GIO address.
  The engine's GIO transaction carries the start address and a byte count; the port does not use the address increments.
- **Mode.** `0x54` for host to board, `0x56` for board to host (`gr2_dma.o` `0xdc8` to `0xde4`, selected by the low flag bit of the request): long burst,
  address increments, sync set, plus graphics-to-host for `0x56`. The sync bit is always set for Express (the IRIX diagnostic's own comment); the
  board's sync input decides when the transfer starts: with the board's sync source set inactive it runs at once, with the source
  set to retrace it waits for vertical retrace. A model with no sync model should treat `gio_dmasync_n` as asserted.
- **Geometry.** One request describes a rectangle of 32-bit pixels. The driver converts it to `dma_size` (width in bytes in the low
  half, line count in the high half) and `dma_stride` (zoom 1, stride in bytes from the end of one line to the start of the next, zero when
  the image rows are contiguous). Bottom-to-top images use a negative stride starting at the last line (the routine's flag bit 2,
  `0xe28` to `0xe44`, and the stride diagnostic whose stated purpose is Express bottom-to-top images). The driver splits the request
  into chunks of `0x2000` divided by the line size in bytes lines (`0xe5c` to `0xe68`), so one transfer never covers more than 8 KiB of
  lines (the reason is inferred to be a TLB or table limit; the engine's limit fields are unknown).
- **Memory side.** User buffers: the driver checks the buffer (`useracc`), flushes the data cache (`cache_operation`) and calls the kernel's
  `vdma_set_tlb` with the virtual address and the total span (`0xe00`), which programs the four TLB pairs, then `MCdma` with interrupts off
  (`0xba0` to `0xbb0`: `MCIntClr`, then `MCdma(args, 0)`). Page-table entries are kept valid and dirty by the kernel's fault handler
  (see the MC page). On MC revision 0 (`vdma_rev` zero, tested at `0x100c`) the driver instead builds page descriptors and runs them
  through the kernel's `fakePICdma` emulation (`0xa6c`), which uses physical addresses and mode `0x54`.
- **Completion.** The driver does not use the interrupt: `MCdma` is called with interrupts off, so it polls `dma_run` bit 6 with a delay of one
  microsecond per poll; the board's own completion is read from the board's status register at base plus `0x6a040` bit 1 (`0xa84` to `0xaa4` and
  `0xcb4` to `0xccc`, limit about 100000 polls, then a console error), which is the "HQ2 status bit" in the host contract. The interrupt
  path (`dma_ctl.ie`, INT2 local-0 bit 4) exists in the kernel for other users and for the IDE tests; the Express driver does not need it.

## What a model must provide for GR2 (inferred from the above)

1. `dma_run` bit 6 set while a transfer is in progress and clear afterwards, or the driver's poll never ends.
2. Writes to the GIO address window `0x1f000000 + 0x6a068` for host to board, and reads from it for board to host, in word beats with the byte
   count of the whole line (the board needs the count, as a GIO write burst).
3. Virtual-address translation through four TLB pairs with 4 KiB pages and 4-byte entries (inferred: IRIX 6.5 on IP20 is built for 4 KiB pages) including
   the fault-and-resume path: `dma_cause` stop on a missing valid bit, then a write of 0 to `dma_cause` and 1 to `dma_stdma`.
4. Negative strides and a spare TLB entry for the segment after the first line.
5. The sync input honoured or always asserted.

## Open

[questions/ip20-mc.md](../../questions/ip20-mc.md): the limit fields in `dma_ctl`, the defaults registers, and whether the dirty bit is
required on host-to-board transfers (matters because user pages for a board-bound read are not written).
