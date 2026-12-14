# TI TL16PIR552 parallel port (Fuel and Origin 200)

The TL16PIR552 is a dual UART and IEEE 1284 parallel-port controller with ECP and EPP support, with a
16-byte parallel FIFO. Names askers use: TL16PIR552, TL16PIR552PH, the `030-1707` Fuel parallel port, the Centronics/ECP/EPP chip,
the Fuel and Origin 200 parallel-port part (the IRIX driver's view is on [the `ecplp` page](../ecplp/README.md)). Public board photographs show its package marking on a Fuel system board,
`030-1707-005` revision B, and on an Origin 200 IP29 system board. The register facts the TI datasheet
states are in `devices/tl16pir552/registers.toml`, and the generated reference is `devices/tl16pir552/registers.md`. This
page holds what that unit does not carry.

Each fact carries one label. **Established** means the TI datasheet states it. **Inferred** means a
reasoned reading of the datasheet, such as the bit order of a list it gives. **Unknown** means the
sources do not settle it. No fact here was measured on a board.

## Sources

- **Texas Instruments, *TL16PIR552 Dual UART and IEEE 1284 Parallel Port*, SLLS222A**, December 1995,
  revised August 1996. Page numbers are the datasheet's printed pages, which equal the PDF pages: register tables
  on pp. 43 to 45, mode descriptions and the 16-byte FIFO on pp. 40 to 41, the reset pin on p. 5.
  Register offsets, bit positions and mode values were checked against these pages.
- **SGI, *Fuel Visual Workstation Hardware User's Guide*, 007-4480-001.** Describes a 25-pin ECP and EPP
  capable parallel connector on the IP34 board. It does not name the controller. The parallel port is described on printed p. 125 (IEEE 1284-A, EPP and ECP modes) and the 25-pin ECP port on p. 28; the L1 diagnostic port label is on p. 6 and the USB-B maintenance note on p. 130. Re-read for this verification.
- **Public board photographs.** A revision B Fuel system board (`030-1707-005`) and an Origin 200 IP29
  system board. Both show the TL16PIR552PH marking. The Origin 200 board revision is not established.

- The TI datasheet copy is the Library file `ti-tl16pir552ph-datasheet.pdf` ; the key pages are
  1, 5 and 40 to 45. The Fuel guide pages used are printed pp. 6, 28 to 29 and 124 to 130. Two board photographs are held.

## Use on SGI boards (inferred)

- **Fuel revision B.** The marking on the board photograph establishes the part on that revision only.
- **Fuel revisions G and H (`030-1707-003`).** Assigning the part here is an inference from board
  similarity. It is not established.
- **Origin 200 IP29.** The marking corroborates use of this part on another SGI board family. The
  revision is not stated.

## Register contract (established, with gaps)

The register table, the mode values of the ECR, the CNFGA and CNFGB fields, and the FIFO behaviour are in
the unit. These facts describe the TI part alone.

- The offsets assume a parallel-port base of 378h, with chip selects PPCS and ECPCS. Whether Fuel exposes
  this map unchanged is **unknown**. The chip-select groups are the TI document's, not established Fuel
  address ranges.
- Reset: the active-high RESET input clears the UART and parallel-port internal registers (p. 5); the per-register
  values are under [Reset values](#reset-values).
- The FIFO holds 16 bytes (p. 40). In FIFO test mode the FIFO does not stop accepting or sending data
  when full or empty, and its read and write address counters wrap (p. 41); test-mode reads return bytes
  in the order written (p. 45). The datasheet states no such overrun behaviour for the other modes, and
  does not define which byte remains after a write to a full FIFO.
- CNFGA reads `0x1f`: implementation ID `0001` in the top nibble, low nibble reserved and read as ones.
- CNFGB reports compression unsupported, samples the IRQ line, reports IRQ7 and DMA channel 3. The IRQ
  sample depends on the board, so its reset value is **unknown**.
- The DCR and DSR bit positions are established from Tables 17 and 16 (pp. 44 and 43). DCR INIT is
  active low.

- In configuration mode (ECR mode `111`) offsets 0 and 1 of the ECPCS select the read-only CNFGA and CNFGB, and offset 2 is
  still the ECR (TI p. 43). In the other modes offset 0 is the mode's own data register; offset 1 is CNFGB only in
  configuration mode.
- Standard mode resets the FIFO (p. 41). In the test FIFO mode a write while the FIFO is full overruns, and a read while it is
  empty underruns, without stalling; the FULL and EMPTY bits of the ECR keep reporting the FIFO state (p. 45).

## Reset values

Established for the TI part only (SLLS222A, pp. 1, 5, 43 to 45); never read on a board.

- After reset the UART registers match the TL16C450 set (p. 1). The active-high RESET input clears the UART and parallel-port
  registers; control outputs are open-drain in Centronics mode and push-pull otherwise (p. 5).
- DSR: bit 7 default per Table 16, bits 1 and 0 clear. DCR: bits 7 and 6 set, bits 5 to 0 clear, so `0xc0` (Table 17, p. 44).
- ECR: mode bits and DMAEN reset to 0 (Table 20, p. 45), which selects the standard mode.
- CNFGA reads `0x1f`. CNFGB reads bit 7 clear, bit 6 the sampled IRQ line, bits 5 to 3 `001` (IRQ7), bits 2 to 0 `011` (DMA 3)
  (p. 44). The IRQ-line sample depends on the board.
- Unknown: the value of every register on a Fuel or Origin 200 board at power-on, since RESET wiring is a board fact;
  would be settled by a board schematic, or a read before the first write on a real board, which needs the repository owner's approval.

## Bring-up sequence

- The datasheet's mode rule: the mode field of ECR changes only into or out of modes `000` and `001`, so software returns
  through standard or PS/2 mode before another mode (p. 42, Table 14). Established for the part.
- The IRIX sequence on the IOC3 boards (probe ECR, program it, arm the IOC3 DMA contexts) is read on [the `ecplp` page](../ecplp/README.md#bring-up-sequence);
  software expectation, not a measurement of this part.
- Unknown: the firmware's own initialisation of this part on Fuel or Origin 200; would be settled by a read of the PROM
  image for the parallel-port base and mode writes, not yet done.

## Interrupts and DMA

- The datasheet describes DCR bit 4 (interrupt on a rising ACK), the ECR bit 4 falling-FAULT interrupt in
  ECP mode, and ECR service-interrupt and DMA behaviour. These are TI facts.
- CNFGB reports IRQ7 and DMA channel 3. That is the part's own report of its selection. It does not
  establish which IOC3 input or DMA channel Fuel connects.
- The Fuel IOC3 input, the board IRQ routing and the assertion path through any bridge are **unknown**.
- Whether the part's DMA request and acknowledge lines reach the board, and how IOC3 would carry a
  transfer, are **unknown**. No Fuel DMA address, descriptor, translation or byte-swap rule is established.

## Byte order

Not applicable to the part: the registers are single bytes. How IOC3 swaps the DMA words it carries for the port is IOC3's
([IOC3](../ioc3/README.md)).

## Error behaviour

- The DSR timeout bit sets after 10 microseconds in EPP mode and clears on a write to the DSR (p. 43, Table 16). The PRINT
  status bit clears on a rising ACK and sets on a read of DSR (p. 43).
- ECR bit 4 enables the falling-FAULT interrupt in ECP mode; the FULL and EMPTY bits (bits 1 and 0) report FIFO state (p. 45).
- Changing out of the parallel FIFO or ECP mode while a transfer is queued aborts the transfer and the queued data is lost (p. 42).
- Test mode: the FIFO does not stop when full or empty and its counters wrap (p. 41); which byte survives a write to a full FIFO
  is unstated.
- Unknown: which byte survives, and the bus response to a read of an unimplemented offset; would be settled by a bounded test on a Fuel
  or by a TI errata or application note, neither held in the Library.

## Timing and ordering

- The 10 microsecond EPP timeout is the only timing the register contract states (p. 43).
- Mode switching is constrained as in [Bring-up sequence](#bring-up-sequence).
- Unknown: reset-to-first-access delay and the EPP and ECP strobe timing beyond the TI figures; would be settled by the datasheet's electrical
  tables, not carried onto this page, or a logic-analyser capture on a board.

## Revision differences

- The datasheet is SLLS222A, December 1995 revised August 1996. No silicon revision or earlier datasheet is held.
- Unknown: whether another stepping of the part exists and which one each SGI board fitted; would be settled by TI product
  history or board markings (the photographs show only the `PH` package marking).

## Algorithms

- **RLE decompression.** In ECP reverse mode the part decompresses run-length data: a count byte whose low seven bits give the
  run length less one (0 is one byte, 127 is 128), then the repeated byte; compression is not supported (p. 42). Established for the part.

## Errata and driver workarounds

- Unknown: any TI errata for SLLS222A; would be settled by a TI errata sheet, none held in the Library.
- No SGI driver workaround for this part is known; the IRIX `ecplp` readings are on [the `ecplp` page](../ecplp/README.md#software-expectations).

## Fuel wiring (unknown)

- The TI datasheet does not establish the Fuel address decode, the IOC3 connection, the interrupt wiring or
  the DMA wiring. These are **unknown**.
- The Fuel guide's rear-panel description calls one port an "L1 diagnostic port" (printed p. 6) and
  another a USB-B maintenance port (printed p. 130). It does not say whether these are one connector or
  two. Which of them carries this part is **unknown**.
- Route: a Fuel board schematic, or a revision-specific measurement with its provenance recorded.

## Revision G and the ECP FIFO owner

Unknown: the part fitted to a Fuel revision G board (only revision B is photographed); would be settled by a revision G schematic or chip
marking. Unknown: the full-FIFO behaviour of the fitted part, its status bits and mode-change effect on queued bytes
beyond the datasheet statements above; would be settled by a bounded test on a Fuel after the physical-test proposal rule in
[AGENTS.md](../../AGENTS.md). The public drivers never write to a full FIFO ([ecp-fuel-public.md](../ecplp/ecp-fuel-public.md)), so they
do not settle it. The FIFO is an IOC3 SuperIO-aperture byte register and the parallel DMA words are separate IOC3 registers.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register contract](#register-contract-established-with-gaps) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts and DMA](#interrupts-and-dma) |
| DMA and descriptor formats | [Interrupts and DMA](#interrupts-and-dma) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [the `ecplp` software expectations](../ecplp/README.md#software-expectations) |
| pixel formats and arithmetic | Not applicable: the part is a UART and a parallel port and carries no pixel data |
| algorithms | [Algorithms](#algorithms) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | Unknown: the Fuel's address decode, IOC3 connection, interrupt and DMA wiring for the part; would be settled by a Fuel board schematic or a revision-specific measurement with its provenance recorded. See [Fuel wiring (unknown)](#fuel-wiring-unknown) |

Checklist: complete

## Out of scope

- The two UART channels and their register contract.
- EPP timing and the full IEEE 1284 electrical behaviour beyond the cited register effects.
- Use of the part on revisions G and H of the Fuel board, except as the inference above.
