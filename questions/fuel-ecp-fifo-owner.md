# Fuel revision G: which part owns the parallel-port ECP FIFO, and what a full test-mode FIFO does

Open: the part, wiring and ECP FIFO behaviour of a Fuel revision G board.

What is known: the FIFO is a byte register in the IOC3's SuperIO aperture and the parallel DMA words are separate IOC3 registers
(Linux and IRIX layouts, [the ECP page](../devices/ecplp/ecp-fuel-public.md)); public photographs of a revision B board show a TL16PIR552
([the part page](../devices/tl16pir552/README.md)).

What is unknown:

1. **Revision G's part.** The photographs are of revision B. Revisions G and H are only inferred to use the same part. A readable
   schematic or a chip marking of a revision G board would settle it.
2. **The fitted part's FIFO depth, reset effect of a mode change on queued bytes, status bits and the effect of a write to a
   full test-mode FIFO.** The TI datasheet for the TL16PIR552 gives wrap-around in test mode and a 16-byte FIFO but not which
   byte survives. The NetBSD and Linux probes never write to a full FIFO, so they do not settle it. A physical test is the last
   resort and needs the repository owner's approval.
3. **The Fuel's DMA and interrupt wiring of the parallel port**, which are unknown on the part page too.

Routes: revision G board schematic or marking; TI datasheet SLLS222A re-read for the full-FIFO test-mode sentence; a bounded
physical test on a Fuel only after the proposal rule in AGENTS.md is met.
