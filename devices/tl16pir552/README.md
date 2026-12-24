# TI TL16PIR552 parallel port (Fuel and Origin 200)

The TL16PIR552 is a dual UART and IEEE 1284 parallel-port controller with ECP and EPP support, with a
16-byte parallel FIFO. Names askers use: TL16PIR552, TL16PIR552PH, the `030-1707` Fuel parallel port, the Centronics/ECP/EPP chip,
the Fuel and Origin 200 parallel-port part (the IRIX driver's view is on [the `ecplp` page](../ecplp/README.md)). Public board photographs show its package marking on a Fuel system board,
`030-1707-005` revision B, and on an Origin 200 IP29 system board. The register facts the TI datasheet
states are in `devices/tl16pir552/registers.toml`, and the generated reference is `devices/tl16pir552/registers.md`. This
page holds what that unit does not carry.

Each fact carries one label. **Established** means the TI datasheet states it. **Inferred** means a
reasoned reading of the datasheet, such as the bit order of a list it gives. **Unknown** means the
sources do not settle it. Where a fact rests on a photograph it is marked **established**, on a reading of an IRIX
object **established**, and on the QEMU model's choice **inferred**. No register value here was
measured on a board.

## Sources

- **Texas Instruments, *TL16PIR552 Dual UART and IEEE 1284 Parallel Port*, SLLS222A**, December 1995,
  revised August 1996. Page numbers are the datasheet's printed pages, which equal the PDF pages: register tables
  on pp. 43 to 45, mode descriptions and the 16-byte FIFO on pp. 40 to 41, the reset pin on p. 5.
  Register offsets, bit positions and mode values were checked against these pages.
- **SGI, *Fuel Visual Workstation Hardware User's Guide*, 007-4480-001.** Describes a 25-pin ECP and EPP
  capable parallel connector on the IP34 board. It does not name the controller. The parallel port is described on printed p. 125 (IEEE 1284-A, EPP and ECP modes) and the 25-pin ECP port on p. 28; the L1 diagnostic port label is on p. 6 and the USB-B maintenance note on p. 130. Re-read for this verification.
- **Public board photographs.** A revision B Fuel system board (`030-1707-005`) and an Origin 200 IP29
  system board. Both show the TL16PIR552PH marking. The Origin 200 board revision is not established.

- The TI datasheet copy is the Library file `ti-tl16pir552ph-datasheet.pdf`; the key pages are
  1, 5 and 40 to 47. The Fuel guide pages used are printed pp. 6, 28 to 29 and 124 to 130. Two board photographs are held.

## Use on SGI boards (inferred)

- **Fuel revision B.** The marking on the board photograph establishes the part on that revision only.
- **Fuel revisions G and H (`030-1707-003`).** Assigning the part here is an inference from board
  similarity. It is not established.
- **Origin 200 IP29.** The marking corroborates use of this part on another SGI board family. The
  revision is not stated.
- **Octane IP30.** Photographs of a revision D board of the `030-1467-` family and of an older `030-0887-003` revision F board show the marking
  (established; see [the IP30 system board page](../../platforms/ip30/system-board.md) for the board
  revisions). The part on other Octane revisions, including the owner's, is inferred. The QEMU model
  fits the part on the Octane and Fuel and keeps a generic port on the Origin 200.

## Register contract (established, with gaps)

The register table, the mode values of the ECR, the CNFGA and CNFGB fields, and the FIFO behaviour are in
the unit. These facts describe the TI part alone.

- The offsets assume a parallel-port base of 378h, with chip selects PPCS and ECPCS. Whether Fuel exposes
  this map unchanged is **unknown**; the offsets IRIX uses inside the IOC3 window are under
  [Fuel wiring](#fuel-wiring-unknown). The chip-select groups are the TI document's, not established Fuel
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
  configuration mode. Table 15 lists no register at ECPCS offset 1 in the other modes, so what that offset reads or accepts there is **unknown**; would be settled by a bounded test on a board.
- Standard mode resets the FIFO (p. 41). The datasheet calls bidirectional mode the same as standard except for the direction
  bit (p. 41), so it also resets the FIFO (inferred; the QEMU model empties its test FIFO on every ECR write that leaves the part in mode 000 or 001). In the test FIFO mode a write while the FIFO is full overruns, and a read while it is
  empty underruns, without stalling; the FULL and EMPTY bits of the ECR keep reporting the FIFO state (p. 45).

## Reset values

Established for the TI part only (SLLS222A, pp. 1, 5, 43 to 45); never read on a board.

- After reset the UART registers match the TL16C450 set (p. 1). The active-high RESET input clears the UART and parallel-port
  registers; control outputs are open-drain in Centronics mode and push-pull otherwise (p. 5).
- DSR: Table 16 (p. 43) gives bits 1 and 0 a default of 0; the bit 7 cell reads "Default" without a value and bits 6 to 3 show no default (they follow the input pins), so the register's
  reset value is not fully stated. DCR: bits 7 and 6 set, bits 5 to 0 clear, so `0xc0` (Table 17, p. 44, default column); INIT is active low, so this reset value
  leaves the INIT output active.
- ECR: Table 20 (p. 45) has no reset column. The mode summary (Table 14, p. 42) names mode `000`, standard Centronics, as the default, which fixes bits 7 to 5; the other bits' reset values
  (DMAEN, SERVICEINTR, FULL, EMPTY) are not stated. Inferred: DMAEN clear, since DMA is off in the default mode.
  The datasheet says the FIFO is disabled after a reset (p. 47), so FIFO empty set is a reasonable reading but is inferred, and
  SERVICEINTR is unknown; a read of ECR before the first write on a board would settle both.
- CNFGA reads `0x1f`. CNFGB reads bit 7 clear, bit 6 the sampled IRQ line, bits 5 to 3 `001` (IRQ7), bits 2 to 0 `011` (DMA 3)
  (p. 44). The IRQ-line sample depends on the board.
- Unknown: the value of every register on a Fuel or Origin 200 board at power-on, since RESET wiring is a board fact;
  would be settled by a board schematic, or a read before the first write on a real board, which needs the repository owner's approval.

## Bring-up sequence

- The datasheet's mode rule: the mode field of ECR changes only into or out of modes `000` and `001`, so software returns
  through standard or PS/2 mode before another mode (p. 42, Table 14). Established for the part.
- The IRIX sequence on the IOC3 boards (probe ECR, program it, arm the IOC3 DMA contexts) is read on [the `ecplp` page](../ecplp/README.md#bring-up-sequence);
  established, not a measurement of this part.
- What the IRIX attach routine does (established, `ecpplp.o` of the IP35 kernel objects, `plpattach` and `plpopen`, read with the
  [IOC3 pages](../ioc3/coverage.md#parallel-port-dma-registers-0x80-to-0x98-roles-established-by-two-agreeing-sources)): it asks whether the board's IOC3 enables subdevice 6, maps the first `0x20180` bytes of the IOC3 window, reads ECR and requires FIFO empty set and FIFO full clear, writes
  ECR `0x34` (bidirectional mode `001`, the fault and service interrupts disabled) and checks that FIFO empty still reads 1, then writes ECR `0x54` (parallel FIFO mode `010`, still no DMA, fault and service interrupts disabled) and connects its handler to the IOC3
  interrupt sources in mask `0x3c0000`. It never selects ECP mode (`011`). DMA is only ever armed toward the peripheral: before it IRIX clears DCR bit 5 (forward direction) and
  the IOC3 DMA direction bit. The object also has two IEEE 1284 handshake routines, both read in the IP35 `ecpplp.o`. `plp_negotiate(request)` writes the request byte to the data port (window offset `0x20150`), sets DCR bit 1 (AUTOFD) and clears bit 3 (SELECT), then polls DSR (`0x20151`) until bits 5 to 3 (PERROR, SELECT, FAULT) all read 1 (up to 3500 tries, 10 microseconds apart); it pulses DCR bit 0 (STROBE) for one microsecond, clears DCR bits 1 and 0, and for the ECP request value `0x10` checks that DSR bits 7, 5 and 4 read `1001` (mask `0xb0`, value `0x90`) and waits for DSR bit 6 (ACK); it then sets DCR bit 1 and waits for DSR bit 5, clears DCR bit 1 and records state 5. `plp_revtofwd` (reverse to forward turnaround) sets DCR bit 2, tests DSR bit 6, waits one microsecond and tests DSR bit 5; on success it records state 5. Neither routine reads the data port or FIFO, so IRIX issues no reverse-direction data read in these routines. Established (disassembly).
- Reverse transfers (the part, established; the model, inferred): in ECP reverse mode the peripheral's bytes enter the 16-byte FIFO, with run-length expansion (p. 42), and the host reads them out by FIFO access or DMA.
  The QEMU model has no peripheral behind the port, so a reverse transfer stays armed and nothing arrives. No held software exercises it.
- Unknown: the firmware's own initialisation of this part on Fuel or Origin 200. A string search of the IP35 PROM image (`ip35prom.img`; whether it is the Fuel's build was not checked) finds no parallel-port or printer text, which does not show that the PROM leaves the port alone. A scan of the CPU PROM segment and the nested decompressed I/O PROM image (both disassembled as big-endian MIPS) for a `lui 0x2` followed within a few instructions by a displacement or immediate of `0x140` to `0x170` found none, but the scan has no positive control for other ways to build that address, so it does not show absence; would be settled by tracing the PROM's IOC3 access helpers for window offsets `0x20150` to `0x2015a`.

## Interrupts and DMA

- The datasheet describes DCR bit 4 (interrupt on a rising ACK), the ECR bit 4 falling-FAULT interrupt in
  ECP mode, and ECR service-interrupt and DMA behaviour. These are TI facts.
- CNFGB reports IRQ7 and DMA channel 3. That is the part's own report of its selection. It does not
  establish which IOC3 input or DMA channel Fuel connects.
- Interrupt rules (established for the part, pp. 45 to 47). ECR bit 2 (SERVICEINTR) set disables DMA and every service interrupt;
  clearing it enables the selected condition and raises the interrupt at once if that condition already holds. The conditions are:
  DMA terminal count received with DMAEN set; in programmed I/O, 12 or more free FIFO bytes (forward) or 12 or more queued bytes
  (reverse); FAULT falling with ERRINTREN clear, or ERRINTREN cleared while FAULT is asserted (p. 47); and ACK rising with DCR bit 4
  set (Table 17 calls the bit INT2EN and p. 47 calls the enable ACKINTEN; inferred to be one bit, since both enable the rising-ACK interrupt). At terminal count the part sets SERVICEINTR itself, which stops the DMA. DMA starts only when DMAEN is 1
  and SERVICEINTR is 0. PINTR is a 3-state output that pulses low and then returns to high impedance so lines can be shared (p. 46; pin
  description p. 5; pulse width 80 to 100 ns in ECP mode, p. 11).
- What the IRIX driver arms (established, IP35 `ecpplp.o`; see the [IOC3 interrupt table](../ioc3/interrupts.md) for the bit ratings): it connects `plpintr` to IOC3 shared-interrupt-status bits 18 to 21, which are the parallel pass-through (18), DMA context A done (19), context B done (20) and a PCI error on the port's DMA (21), and calls the IOC3 interrupt-register write routine for the pass-through bit (the IOC3 interrupt notes have the sequence). That the pass-through bit follows the part's service interrupt, which ECR bit 2 gates, is inferred. The DMA is not a channel of the part or an ISA channel: IRIX fills the two IOC3 parallel DMA contexts at `0x80` to `0x98` and starts them with bit 31 of the control word at `0x8c`, setting ECR bit 3 (DMA enable) and clearing ECR bit 2 on the part ([IOC3 parallel DMA registers](../ioc3/coverage.md#parallel-port-dma-registers-0x80-to-0x98-roles-established-by-two-agreeing-sources)). CNFGB's "DMA 3" and "IRQ7" are the part's report and no held software acts on them.
- The IOC3's interrupt polarity for this path: the driver writes no polarity control. It only clears the status bits by writing the IOC3 status register `0x1c`. The part's own output is a low pulse (above), so how the IOC3 and the board turn it into the level or latch behind the pass-through bit is **unknown**; would be settled by the IOC3 specification or a Fuel schematic. The QEMU model holds a service level from terminal count of a context marked last until the next ECR write, does not set ECR bit 2 at terminal count although the datasheet says the part does, and starts DMA only when ECR bit 3 is set and bit 2 is clear, as the datasheet requires. No measurement backs the level (inferred).
- The Fuel IOC3 input to the Bridge, the board IRQ routing beyond the IOC3 and the assertion path through any bridge are **unknown** (the IOC3's PCI interrupt pin per board is on the [IOC3 board table](../ioc3/README.md#board-wiring)).
- Whether the part's DMA request and acknowledge lines reach the IOC3 is **unknown**; the IRIX transfer path does not need them if the IOC3 contexts feed the FIFO through the super-I/O bus (inferred). No Fuel DMA address, descriptor, translation or byte-swap rule is established beyond the IOC3 page.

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
- The datasheet's electrical tables state: RESET pulse at least 1 microsecond (tw3, p. 10); PINTR delay from FAULT or ACK 20 ns and pulse width 80 to 100 ns (td26, td27, tw4, p. 11); an EPP write or read cycle that times out between 10 and 12 microseconds after IOW or IOR falls without BUSY rising (td32, td45, p. 12). Established for the part.
- Unknown: a reset-to-first-access delay (the datasheet gives none) and the board's reset wiring; would be settled by a logic-analyser capture on a board.

## Revision differences

- The datasheet is SLLS222A, December 1995 revised August 1996. No silicon revision or earlier datasheet is held.
- Unknown: whether another stepping of the part exists and which one each SGI board fitted; would be settled by TI product
  history or board markings (the photographs show only the `PH` package marking).

## Algorithms

- **RLE decompression.** In ECP reverse mode the part decompresses run-length data: a count byte whose low seven bits give the
  run length less one (0 is one byte, 127 is 128), then the repeated byte; hardware compression is not supported (p. 42). Decompression applies in ECP DMA mode in the reverse direction only (p. 46); in a command byte
  bit 7 is zero for a run-length count and one for a channel address (p. 46, Table 21). To send compressed data, software writes the count
  to ECPAFIFO and the data byte to ECPDFIFO (p. 42). Established for the part.

## Errata and driver workarounds

- Unknown: any TI errata for SLLS222A; a Library search for errata or an application note for the part found none; would be settled by a TI errata sheet.
- No SGI driver workaround for this part is known; the IRIX `ecplp` readings are on [the `ecplp` page](../ecplp/README.md#software-expectations).

## Fuel wiring (unknown)

- The TI datasheet does not establish the Fuel address decode, the IOC3 connection, the interrupt wiring or
  the DMA wiring. These are **unknown**.
- Port base: IRIX does not use a PC I/O base such as 378h. It reaches the part inside the IOC3's window at data `0x20150`, status `0x20151`, control `0x20152`, FIFO `0x20158`, CNFGB `0x20159` and ECR `0x2015a` (IRIX numbering; the IOC3 pages give the byte-order rule), so the datasheet's PPCS offsets 0 to 2 are at `0x20150` to `0x20152` and its ECPCS offsets 0 to 2 at `0x20158` to `0x2015a` (established, IP35 `ecpplp.o`). The EPP registers (PPCS offsets 3 to 7) would follow at `0x20153` to `0x20157` (inferred from the layout); the routines read above never touch them and the QEMU model logs them as unimplemented. The PROM's use of the port is unknown (above).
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

## Cold read

Last read at 31e299e75343 on 2026-12-24: 6 gaps fixed, 9 hardware-only, 16 model approximations listed below.

- ECR SERVICEINTR resets to 0; the page leaves it unknown.
- CNFGB bit 6 reads 0; the page leaves the IRQ-line sample unknown.
- DSR reads 0x78 with no backend and 0xd8 with one; board pull-ups are unknown.
- DSR PRINT and TIMEOUT never set; a DSR write is logged, not a TIMEOUT clear.
- Outside test mode ECR FULL reads 0 and EMPTY reads 1.
- ECP address FIFO at PPCS offset 0 in ECP mode is not modeled; the write lands in the data latch.
- Forward CFIFO and ECP writes go straight to the backend; a mode change cannot discard queued bytes.
- DCR bits 5 to 0 are stored only: no line is driven, no tristate, no ACK interrupt.
- DCR reserved bits 7 and 6 read back what was written.
- A DMA context completes within the write that satisfies its last start condition; terminal count of a context marked last sets the service line, not ECR bit 2.
- Context-done and error sources pulse; service is a held level cleared by any ECR write.
- EPP registers at PPCS offsets 3 to 7 are not modeled: reads 0, writes dropped.
- Every Fuel board gets the part; the page establishes it on revision B only.
- Test-FIFO underrun reads return 0; the datasheet gives no value. Partial: the byte a test-mode read returns from an empty FIFO.
- Test-FIFO overrun drops the oldest byte. Partial: which byte survives a write to a full FIFO.
- ECPCS offset 1 outside configuration mode is writable CNFGB storage. Partial: what offset 1 reads and accepts outside configuration mode, since Table 15 lists nothing there.
