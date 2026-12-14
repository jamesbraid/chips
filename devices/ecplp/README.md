# ECP parallel port (IRIX `ecplp` driver)

The IEEE 1284 parallel port on the SGI machines that have one: behind the IOC3's super-I/O window on the Octane, Fuel,
Origin 200 and Origin 300-class boards, and in MACE's external ISA space on the O2. IRIX drives it with the `ecplp`
object (routines `plpattach`, `plp_dma`, `plpintr` and others). Names askers use: parallel port, Centronics, EPP, ECP,
ECP FIFO, `plp`, `ecplp`, `ecpplp.o`, "plp1" (the IRIX device name on the IOC3 boards), `tpt`, Fuel parallel port.

There is no separate chip: the registers belong to the TL16PIR552 on IOC3 boards ([the part page](../tl16pir552/README.md)), reached
through the [IOC3](../ioc3/README.md), and to the ECP1284 block of the O2 ([MACE external ISA](../mace_isa_ext/README.md)). This page says
where each fact lives and holds the ECP FIFO ownership question, [ecp-fuel-public.md](ecp-fuel-public.md). The binary readings are in
[readings/IP32-ecplp.o.md](readings/IP32-ecplp.o.md).

Grades follow [AGENTS.md](../../AGENTS.md).

## Where the registers are

- **IOC3 boards.** Data `0x20150`, status `0x20151`, control `0x20152`, FIFO `0x20158`, configuration B `0x20159`, extended control
  `0x2015a` (IRIX numbering) and the DMA words at `0x80` to `0x98`: [IOC3 parallel status values](../ioc3/ports.md#parallel-port-status-values) and
  [IOC3 parallel DMA registers](../ioc3/coverage.md#parallel-port-dma-registers-0x80-to-0x98-roles-established-by-two-agreeing-sources).
  The bit layout of each byte register is the TL16PIR552's ([register contract](../tl16pir552/README.md#register-contract-established-with-gaps)), a
  published TI datasheet and so **established** for that part only. That a given board uses that part is inferred for the Fuel revision G and the Octane.
- **O2.** The Centronics/EPP block at offset 0 and the ECP1284 block at `0x8000` of the external ISA space, one 8-bit register per 256-byte
  slice: [MACE external ISA](../mace_isa_ext/README.md), with the DMA context registers in [MACE ISA control](../mace_isa/README.md).

## Software expectations

- **IRIX on the IOC3** attaches the port only when the board's subdevice mask enables it (bit 6 of the mask,
  [IOC3 identification](../ioc3/README.md#what-identifies-the-chip-established)), probes the extended control register, programs it for the
  PC ECP layout and arms DMA by walking a chain of descriptors into the two DMA contexts: **software expectation**, from `plp_dma` and `plpintr`
  as read on the IOC3 pages above. The descriptor chain is IRIX's own structure, not a hardware format.
- **Linux** registers no parallel child for the IOC3 on any board; **OpenBSD** attaches one on some boards: [IOC3 driver comparison](../ioc3/README.md#against-the-public-drivers-reported-after-the-reading-above).
- **Generic PC drivers** (NetBSD `atppc.c`, Linux `parport_pc.c`) expect an ECP test-mode FIFO that returns bytes in the order written;
  their probes are read in [ecp-fuel-public.md](ecp-fuel-public.md#2-what-public-drivers-expect-of-an-ecp-test-mode-fifo). These are expectations of PC
  controllers, not measurements of an SGI board.

## Reset values

Unknown: the parallel registers' power-on values on any SGI board. The TI datasheet says the RESET input clears the part's registers but gives no
per-register values ([the part page](../tl16pir552/README.md#register-contract-established-with-gaps)), and the IOC3 diagnostic reset table is
for the chip's own registers; would be settled by a read of the parallel registers before the first write on a real board, which needs the repository owner's approval.

## Bring-up sequence

The IRIX sequence is on the IOC3 pages: the attach routine reads the extended control register, tests its low bits and then stores `0x34`
([IOC3 register inventory](../ioc3/README.md#register-inventory)); `plp_dma` clears the direction bit of control, then sets extended control bit 3 and
clears bit 2 before the DMA control write ([IOC3 parallel DMA registers](../ioc3/coverage.md#parallel-port-dma-registers-0x80-to-0x98-roles-established-by-two-agreeing-sources)).
Software expectation. The O2's sequence is in the `ecplp.o` readings above and the [MACE page](../mace/README.md).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Where the registers are](#where-the-registers-are) |
| reset values | Unknown: the parallel registers' power-on values on any SGI board (the held TI TL16PIR552PH datasheet, SLLS222A, `library/cache/io-chip/ti-tl16pir552ph-datasheet.pdf`, says RESET clears them but gives no per-register values); would be settled by a read of the parallel registers before the first write on a real board, which needs the repository owner's approval. See [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | Unknown: how the Fuel's parallel port reaches the IOC3 and the Bridge (the part's IRQ and DMA lines); would be settled by a Fuel board schematic or a traced interrupt on a real board. The IOC3 side is [IOC3 interrupts](../ioc3/README.md#interrupts) (pass-through bit 18, context bits 19 and 20, PCI error 21) and the part's side is [the part's interrupts and DMA](../tl16pir552/README.md#interrupts-and-dma) |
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
