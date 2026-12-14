# Indigo R4000 (IP20): how the Express (GR2) board uses the MC graphics DMA engine

All pixel transfers between the Express board and main memory go through the MC's graphics DMA master. The engine's registers, the
way it walks memory and its virtual-address translation are on the [MC page](../../devices/mc/README.md#graphics-dma-engine) and in
[registers.md](../../devices/mc/registers.md); this page says only what the GR2 driver asks of it. The board's side (the DMA port in
the HQ2 command processor, the status bits that report completion, the pixel formats) is in the Express host contract in the gr2
repository, branch `origami-re`: `platforms/express/host-contract.md` at e3bf634
(commit `e3bf634`). It is not repeated here.

Labels follow [AGENTS.md](../../AGENTS.md). Tags: `[binary]` read in a shipped object, `[source]` public IRIX tree only (a QEMU page must not cite it), `[public]` published specification. Everything in the two lists below that names an address is `[binary]` from `gr2_dma.o`; the stated reasons (why a chunk limit, why sync is always set, what the port does with address increments) are `[source]` or inferred. Sources: *IRIX source* is the public tree (MC and VDMA headers, kernel VDMA driver, the
IDE graphics diagnostics for Express); *driver object* is `gr2_dma.o` in the IRIX 6.5 `IP20boot/gr2.a` (addresses are offsets in the object's
`.text`); *host contract* is the document above.

## What the driver sets up (established, driver object and IRIX source)

- **GIO address.** `kvtophys` of the board's mapped base plus `0x6a068` (`lui 6; ori 0xa068` at `gr2_dma.o` `0xd70` to `0xd7c` in `Gr2MCPixDma` and `0x1208` to `0x121c` in `Gr2PixelDma`):
  the HQ2 DMA port, the same value the host contract names. Every pixel beat of both directions goes to or from that one GIO address.
  The engine's GIO transaction carries the start address and a byte count; the port does not use the address increments.
- **Mode.** `0x54` and `0x56` (`gr2_dma.o` `0xd90` for `0x54` when the request's low flag bit is set and `0xf04` for `0x56` when it is clear):
  long burst, address increments, sync set; the two differ only in bit 1. Reading bit 1 as graphics-to-host, so that `0x56` is board
  to host and `0x54` host to board, is inferred (see the MC page's bit meanings). The sync bit is always set for Express (the IRIX
  diagnostic's own comment); the
  board's sync input decides when the transfer starts: with the board's sync source set inactive it runs at once, with the source
  set to retrace it waits for vertical retrace. A model with no sync model should treat `gio_dmasync_n` as asserted.
- **Geometry.** One request describes a rectangle of 32-bit pixels. The driver converts it to `dma_size` (width in bytes in the low
  half, line count in the high half) and `dma_stride` (zoom 1, stride in bytes from the end of one line to the start of the next, zero when
  the image rows are contiguous). Bottom-to-top images use a negative stride starting at the last line (the routine's flag bit 2,
  `0xe74` to `0xe84` for a chunked request and `0xf7c` to `0xf88` for a single chunk, and the stride diagnostic whose stated purpose is Express bottom-to-top images). The driver splits the request
  into chunks of `0x2000` divided by the line size in bytes lines (`0xe8c` to `0xe94` in `Gr2MCPixDma`, `0x125c` to `0x1264` in `Gr2PixelDma`), so one transfer never covers more than 8 KiB of
  lines (the reason is inferred to be a TLB or table limit; the engine's limit fields are unknown).
- **Memory side.** User buffers: the driver checks the buffer (`useracc`), flushes the data cache (`cache_operation`) and calls the kernel's
  `vdma_set_tlb` with the virtual address and the total span (`0xdb0`), which programs the four TLB pairs, then `MCdma` with interrupts off
  (`0xb5c` to `0xb6c`: `MCIntClr`, then `MCdma(args, 0)`). The kernel's fault handler sets the valid bit on a present page and
  refuses a board-to-host fault whose entry is not dirty (see the MC page). On MC revision 0 (`vdma_rev` zero, tested at `0x1000` to `0x1008`) the driver instead builds page descriptors and runs them
  through the kernel's `fakePICdma` emulation (call at `0xa30`), which uses physical addresses and mode `0x54`, with bit 1 set for the other direction (taken from a bit in the descriptor).
- **Completion.** The driver does not use the interrupt: `MCdma` is called with interrupts off, so `vdma_wait` polls `dma_run` bit 6 (busy), sleeping one
  microsecond per poll; success also needs done (0x08) set, and a clear done goes to the fault path (MC page, driver flow); the board's own completion is read from the board's status register at base plus `0x6a040` bit 1 (`0xa5c` to `0xa88` on the
  descriptor path and `0xc60` to `0xc9c` on the MC path, limit 100000 polls, then a console error), which is the "HQ2 status bit" in the host contract. The interrupt
  path (`dma_ctl.ie`, INT2 local-0 bit 4) exists in the kernel for other users and for the IDE tests; the Express driver does not need it.

## What a model must provide for GR2 (inferred from the above)

1. `dma_run` bit 6 set while a transfer is in progress and clear afterwards, or the driver's poll never ends.
2. Writes to the GIO address window `0x1f000000 + 0x6a068` for host to board, and reads from it for board to host, in word beats with the byte
   count of the whole line (the board needs the count, as a GIO write burst).
3. Virtual-address translation through four TLB pairs with 4 KiB pages and 4-byte entries (the kernel's start-up control value selects both and its segments are 4 MiB) including
   the fault-and-resume path: `dma_cause` stop on a missing valid bit, then a write of 0 to `dma_cause` and 1 to `dma_stdma`.
4. Negative strides and a spare TLB entry for the segment after the last one (the kernel always supplies it).
5. The sync input honoured or always asserted.

## Review (2026-11-23)

Independent review of `5334beae` and `b701af68`, reading `gr2_dma.o` from the 6.5 IP20 `gr2.a` and the kernel VDMA object (`vdma.o` in `io.a`),
disassembled with capstone. Confirmed: the GIO address
(`kvtophys` of the board base plus `0x6a068`); mode `0x54` when the request's low flag bit is set, `0x56` when clear; geometry packed as width
in bytes and lines into `dma_size` and zoom 1 with a 16-bit stride into `dma_stride`; negative stride as minus the sum of line and frame width in
bytes; chunking as `0x2000` divided by the line size in bytes; `MCIntClr` then `MCdma(args, 0)`; the board status poll at base plus `0x6a040`
bit 1 with a 100000 limit and one microsecond steps; the `vdma_rev` branch to the descriptor path with `fakePICdma`. Wrong and fixed: every
offset the page gave for `Gr2MCPixDma`, `_Gr2MCDMAtrigger` and `_Gr2DMAtrigger` (only the `Gr2PixelDma` offsets `0x1208` to `0x121c` and the
`vdma_rev` test were right; the others were off by `0x28` to `0x50`); `fakePICdma` is called with `0x54` but sets bit 1 from the descriptor
direction, so it is not always `0x54`; the fault handler does not keep entries dirty, it sets valid and refuses a board-to-host fault on a clean
entry; the spare TLB entry is not specific to negative strides. `Gr2PixelDma` begins at `0xf9c`. Not re-checked: the second completion path in
`_Gr2MCDMAtrigger` taken when a driver flag is set (it polls up to a driver variable and writes zero to the DMA port register on timeout), the
host-contract claims in the gr2 repository, and `[source]` reasons.

## Open

[the MC open list](../../devices/mc/README.md#open): the limit fields in `dma_ctl`, the defaults registers, and whether the dirty bit is
required on host-to-board transfers (matters because user pages for a board-bound read are not written).
