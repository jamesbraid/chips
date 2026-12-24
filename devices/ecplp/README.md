# ECP parallel port (IRIX `ecplp` driver)

The IEEE 1284 parallel port on the SGI machines that have one: behind the IOC3's super-I/O window on the Octane, Fuel,
Origin 200 and Origin 300-class boards, and in MACE's external ISA space on the O2. IRIX drives it with the `ecplp`
object (routines `plpattach`, `plp_dma`, `plpintr` and others). Names askers use: parallel port, Centronics, EPP, ECP,
ECP FIFO, `plp`, `ecplp`, `ecpplp.o`, "plp1" (the IRIX device name on the IOC3 boards), `tpt`, Fuel parallel port.

There is no separate chip: the registers belong to the TL16PIR552 on IOC3 boards ([the part page](../tl16pir552/README.md)), reached
through the [IOC3](../ioc3/README.md), and to the ECP1284 block of the O2 ([MACE external ISA](../mace_isa_ext/README.md)). This page says
where each fact lives and holds the ECP FIFO ownership question, [ecp-fuel-public.md](ecp-fuel-public.md). The binary readings are in
[readings/IP32-ecplp.o.md](readings/IP32-ecplp.o.md).

Grades follow [AGENTS.md](../../AGENTS.md); prose also tags a fact **established** when it says what shipped software does rather than what a part does.

## Where the registers are

- **IOC3 boards.** Data `0x20150`, status `0x20151`, control `0x20152`, FIFO `0x20158`, configuration B `0x20159`, extended control
  `0x2015a` (IRIX numbering) and the DMA words at `0x80` to `0x98`: [IOC3 parallel status values](../ioc3/ports.md#parallel-port-status-values) and
  [IOC3 parallel DMA registers](../ioc3/coverage.md#parallel-port-dma-registers-0x80-to-0x98-roles-established-by-two-agreeing-sources).
  The bit layout of each byte register is the TL16PIR552's ([register contract](../tl16pir552/README.md#register-contract-established-with-gaps)), a
  published TI datasheet and so **established** for that part only. That a given board uses that part is inferred for the Fuel revision G and the Octane. Origin 200: a public IP29 board photograph shows the TL16PIR552PH marking (inferred for the port, the revision is not stated; [the part page](../tl16pir552/README.md#use-on-sgi-boards-inferred)). Origin 300-class boards: no marking or schematic is held, so the part there is unknown; a board photograph would settle it.
- **O2.** The Centronics/EPP block at offset 0 and the ECP1284 block at `0x8000` of the external ISA space, one 8-bit register per 256-byte
  slice: [MACE external ISA](../mace_isa_ext/README.md), with the DMA context registers in [MACE ISA control](../mace_isa/README.md).
  The slice number is the register number of the PC layout (inferred: the shipped `ecplp.o` touches exactly the slices a PC parallel port has, and the bit tests match the TL16 tables). Offset `0x0` is the data register (written), `0x100` the status register (read), `0x200` the control register, `0x300` the EPP address register and `0x400` the EPP data register (established; the roles of `0x300` and `0x400` are by position only). In the ECP block `0x8200` is the extended control register: `plpopen` (`0x3fc` to `0x6cc`) reads it, clears the mode field (bits 7:5) and stores the mode for the requested transfer type: `0x40` (FIFO mode) for 64, `0x60` (ECP, after a call to `plp_negotiate`) for 32 and 96, `0xc0` (test mode, bits 7:5 `110`) for 192 and `0x10` (mode `000` with bit 4 set) for 16, and `plpclose`, `plp_setup`, `plp_io`, `plp_tmout` and `plp_dmaxfr` read and write it again (established, read in IRIX 6.5.30 `ecplp.o` of the IP32 build). The FIFO and configuration registers at slices `0x8000` and `0x8100` are not touched by constant address, and no QEMU model of this block exists at `sgi-origami` d21ddde88792, so their roles rest on the PC layout alone (inferred).
  A second group in the same object, `plpfdc_cpp` (`0x2fd0`) and `plpfdc_open` (`0x3294`) to `plpfdc_dmatc` (`0x41a0`), drives the device slices directly: `plpfdc_cpp` touches the data, status and control slices, and `plpfdc_open` and several of the routines after it, up to `plpfdc_dmatc`, also use the EPP address and EPP data slices. `plpfdc_cpp` writes `0xfe`, `0xaa`, `0x55`, `0x00`, `0xff` to the data slice with 4 microsecond delays, reads the status slice, and continues with `0x87` and `0x78` (inferred from the call list in [the readings](readings/IP32-ecplp.o.md); the routines were not read in full). A model must let a peripheral answer those status reads for that path to proceed. Which peripheral it drives is unknown; the answers `plpfdc_open` accepts would settle it.
- **ECR and FIFO status bits (TL16PIR552 only; established for that part, SLLS222A p. 45).** ECR bits 7:5 select the mode (`000` standard, `001` bidirectional, `010` FIFO, `011` ECP, `100` EPP, `110` FIFO test, `111` configuration; `101` reserved), bit 4 is ERRINTREN (0 enables the FAULT interrupt in ECP mode), bit 3 DMAEN, bit 2 SERVICEINTR (1 disables DMA and service interrupts), bit 1 FULL and bit 0 EMPTY, both read-only.
- **Test-mode FIFO limits.** The part's test FIFO "does not stall when overwritten or underrun" and its address counters wrap, with FULL and EMPTY still tracking the state (SLLS222A pp. 41 and 45). So a write to a full FIFO is accepted and a read of an empty FIFO returns the byte at the wrapped read address, which is stale data; the datasheet does not say which stored byte the write replaces or what an empty read returns (the first is unknown, the second inferred from the wrap rule). Neither is observed on a Fuel or an O2; a test-mode overrun and read-back on a TL16PIR552 would settle both.

## Software expectations

- **IRIX on the IOC3** attaches the port only when the board's subdevice mask enables it (bit 6 of the mask,
  [IOC3 identification](../ioc3/README.md#what-identifies-the-chip-established)), probes the extended control register, programs it for the
  PC ECP layout and arms DMA by walking a chain of descriptors into the two DMA contexts: **established**, from `plp_dma` and `plpintr`
  as read on the IOC3 pages above. The descriptor chain is IRIX's own structure, not a hardware format.
- **Linux** registers no parallel child for the IOC3 on any board; **OpenBSD** attaches one on some boards: [IOC3 driver comparison](../ioc3/README.md#against-the-public-drivers-reported-after-the-reading-above).
- **Generic PC drivers** probe the ECP test-mode FIFO (NetBSD `atppc.c`, Linux `parport_pc.c`). NetBSD's probe requires bytes back in the order written; Linux's never compares them;
  their probes are read in [ecp-fuel-public.md](ecp-fuel-public.md#2-what-public-drivers-expect-of-an-ecp-test-mode-fifo). These are expectations of PC
  controllers, not measurements of an SGI board.

## DMA direction and the idle bus

Reverse (device to host) transfers use the same DMA context registers with the direction bit set ([IOC3 parallel DMA registers](../ioc3/coverage.md#parallel-port-dma-registers-0x80-to-0x98-roles-established-by-two-agreeing-sources); on the O2 the context control at `0x314010`). What a port does when an armed reverse transfer has no peripheral to supply data is not stated by the TI datasheet or any held source, so it is unknown (a reverse transfer on a real port with nothing attached would settle it). The driver does not depend on a particular answer: `plp_dmaxfr` (`0x1c04`) starts a timeout on `plp_tmout` (`0x11a0`), which on expiry stores the DMA control register at `0x314010` and the extended control register at `0x388200`, reads the residual count at `0x314018`, resets both DMA contexts and signals the waiting caller (established, read in IRIX 6.5.30 `ecplp.o` of the IP32 build). On the IOC3 boards the matching path is `plpwtimeout` (`0x2f4c` in the 6.5.30 IP27 `ecpplp.o`, where the symbol is confirmed): it stores error code 11 in the request record, clears bit 31 of the DMA control word at `+0x8c` (stop), reads the word back and, when bit 2 of the read-back is set, subtracts the low 17 bits of the context A count at `+0x88` from that context's length to get the bytes moved and takes them off the request's count (bit 5 does the same for context B, with `+0x98`); it then zeroes the driver's queue fields and calls two helper routines that were not followed (established, relocations and stores read). Bit 2 of the control word is the read-only context A busy indication in the IRIX header's definition ([IOC3 page](../ioc3/coverage.md#parallel-dma-register-bits-as-the-irix-header-defines-them)), so the subtraction reads as "context A was still busy when the port stopped" (inferred from that definition). In the IOC3 build the only branch on board state is `plpattach`'s subdevice-mask test; `plpopen` tests the kernel tunable `plpopmode`, and the graph root is read only to create and remove the device nodes (established, from the relocations). Leaving the transfer armed until that timeout is therefore consistent with the driver's expectation, and is the model's choice, not a measured behaviour (inferred).

## Interrupts

- **O2.** `plpstart` installs `plpintr` with `setmaceisavector` as vector 4 with mask `0xf0000` (established, IP32 `ecplp.o` `0x29c` to `0x2b4`). Vector 4 is CRIME bit 4, and ISA bits 16 to 31 feed it ([MACE interrupts](../mace/README.md#interrupts-established-mace_intr-setmaceisavector-mace_mask_), established). Of the four bits, 16 is the ECP1284 device request, 17 and 18 report DMA contexts A and B done and 19 a DMA memory error (established, [MACE ISA control registers](../mace_isa/registers.md), specification page 125). `plpintr` (`0xf80`) clears bit 16 in the ISA interrupt status, on bits 17 and 18 copies out received data for a reverse transfer, marks the context free and wakes the waiter, and on bit 19 resets the DMA contexts and fails the request (established, same object).
- **IOC3 boards.** The IOC3 side is [IOC3 interrupts](../ioc3/README.md#interrupts) (pass-through bit 18, context bits 19 and 20, PCI error 21), and the part's side is [the part's interrupts and DMA](../tl16pir552/README.md#interrupts-and-dma). Unknown: how the Fuel's parallel port reaches the IOC3 and the Bridge (the part's IRQ and DMA lines); would be settled by a Fuel board schematic or a traced interrupt on a real board.

## Reset values

For the TL16PIR552 itself (SLLS222A pp. 5, 42 to 45): DCR resets to `0xc0` (established, Table 17 default column), ECR resets to mode `000` (established, Table 14 default) and its DMAEN bit is clear (inferred: Table 20 has no reset column), CNFGA reads `0x1f` (implementation ID `0001`, low nibble ones) and CNFGB reads IRQ7 (bits 5:3 `001`), DMA channel 3 (bits 2:0 `011`), compression unsupported and bit 6 the sampled IRQ line; CNFGA and CNFGB are read-only. The QEMU model returns these as constants. Unknown: the parallel registers' power-on values on any SGI board, and the IRQ sample in CNFGB bit 6 (a board fact). The TI datasheet says the RESET input clears the part's registers; its DCR table gives defaults but its ECR table has no reset column, so ECR bits 4:0 are not stated ([the part page](../tl16pir552/README.md#register-contract-established-with-gaps)), and the IOC3's own default table omits the parallel byte registers ([IOC3 reset expectations](../ioc3/README.md#reset-expectations)); the values would be settled by a read of the parallel registers before the first write on a real board, which needs the repository owner's approval.

## Bring-up sequence

The IRIX sequence is on the IOC3 pages: the attach routine reads the extended control register, tests its low bits and then stores `0x34`
([IOC3 register inventory](../ioc3/README.md#register-inventory)); `plp_dma` clears the direction bit of control, then sets extended control bit 3 and
clears bit 2 before the DMA control write ([IOC3 parallel DMA registers](../ioc3/coverage.md#parallel-port-dma-registers-0x80-to-0x98-roles-established-by-two-agreeing-sources)).
Established. The O2's sequence is in the `ecplp.o` readings above and the [MACE page](../mace/README.md).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Where the registers are](#where-the-registers-are) |
| reset values | Unknown: the parallel registers' power-on values on any SGI board (the held TI TL16PIR552PH datasheet, SLLS222A, `library/cache/io-chip/ti-tl16pir552ph-datasheet.pdf`, says RESET clears them; its DCR table gives defaults, its ECR table has none beyond the default mode, and the SGI boards' values are not stated); would be settled by a read of the parallel registers before the first write on a real board, which needs the repository owner's approval. See [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [IOC3 parallel DMA registers](../ioc3/coverage.md#parallel-port-dma-registers-0x80-to-0x98-roles-established-by-two-agreeing-sources) and [IOC3 DMA formats](../ioc3/README.md#dma-and-descriptor-formats) |
| byte order | The IOC3's lane rule applies to the byte registers: [IOC3 byte order](../ioc3/README.md#byte-order) (IRIX offsets differ from Linux's by an exclusive-or with 3) |
| error behaviour | Unknown: what a write to a full test-mode FIFO does on the fitted part; would be settled by a bounded physical test on a Fuel (the held TI TL16PIR552PH datasheet, SLLS222A, Library `library/cache/io-chip/ti-tl16pir552ph-datasheet.pdf`, gives the 16-byte FIFO and test-mode wrap-around on pp. 40 to 41 and 45 but not which byte survives), which needs the repository owner's approval ([not settled](ecp-fuel-public.md#not-settled)). The error path IRIX uses is [IOC3 error behaviour](../ioc3/README.md#error-behaviour) (parallel PCI error bit 21: IRIX disables DMA, finds the busy context and recovers the residual) |
| timing and ordering | [IOC3 timing and ordering](../ioc3/README.md#timing-and-ordering) and the FIFO depth of 16 bytes in [the part page](../tl16pir552/README.md#register-contract-established-with-gaps) |
| revision differences | [the part page](../tl16pir552/README.md#use-on-sgi-boards-inferred): the part is established on Fuel revision B only; revision G is inferred ([ecp-fuel-public.md](ecp-fuel-public.md#1-who-owns-the-fifo)) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | Not applicable: a parallel port carries bytes, not pixel data |
| algorithms | Not applicable: no hash, filter or checksum; ECP run-length compression is reported unsupported by the part ([the part page](../tl16pir552/README.md#register-contract-established-with-gaps)) |
| errata and driver workarounds | Unknown: none documented for the port on any board; would be settled by the TI datasheet errata page (SLLS222A) and a read of the IRIX `plp` routines for board-conditional code |
| board wiring | Unknown: the Fuel's address decode, interrupt and DMA wiring for the parallel port; would be settled by a Fuel revision G board schematic or a marking and trace survey. What is known: [IOC3 board wiring](../ioc3/README.md#board-wiring) and [the part's Fuel wiring](../tl16pir552/README.md#fuel-wiring-unknown) |

Checklist: complete

## Cold read

Last read at 31e299e75343 on 2026-12-24: 8 gaps fixed, 8 hardware-only, 8 model approximations listed below.

- Empty test-FIFO read returns 0 and logs a guest error; the page infers the byte at the wrapped read address.
- A write to a full test FIFO drops the oldest byte; the page leaves the surviving byte unknown.
- A reverse transfer with no peripheral logs and leaves its context armed; the page calls that the model's choice.
- DMA control bit 2 (context A busy) is never set, so an armed transfer reads not busy.
- Power-on values of the data, DMA address and count, and DMA control registers are zero; the page leaves them unknown.
- ECR bits 4:0 reset to zero; the page does not state them.
- CNFGB bit 6 reads 0 (the IRQ sample); the page leaves it unknown.
- The service line asserts at terminal count and clears on an ECR write; the page leaves the Fuel's route to the IOC3 unknown.
