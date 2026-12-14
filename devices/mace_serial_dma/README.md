# mace_serial_dma

MACE serial DMA block for one serial port: the transmit and receive channel control, read and write pointers and depth. Offsets are from the port block base (constant BASE for port 1, PORT2_BASE for port 2; the two blocks use the same offsets). Index 0 of each register is the transmit channel and index 1 is the receive channel. The ring interrupt causes are in mace_isa, and the packet formats and ring placement are in devices/mace_serial_dma/mace-serial-dma.md.

Also known as: O2 serial DMA, MACE UART DMA, the serial ring buffers, `mh16550` and `sio_ti16550` (IRIX), `RID_SERIAL` rings, the O2 tty ports.

Source: published MACE 2.0 I/O ASIC specification: register tables (printed pages 122 and 127), serial ring buffer registers and ring placement (printed pages 127 and 128), packet formats (printed pages 129 and 130).

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).

## Pages

- [O2 MACE serial port DMA channels](mace-serial-dma.md)

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers), [Register placement](mace-serial-dma.md#register-placement) |
| reset values | [Reset values](mace-serial-dma.md#reset-values) |
| bring-up sequence | [Bring-up sequence](mace-serial-dma.md#bring-up-sequence) |
| interrupts | [Interrupt causes](mace-serial-dma.md#interrupt-causes) |
| DMA and descriptor formats | [Ring placement](mace-serial-dma.md#ring-placement), [Packet formats](mace-serial-dma.md#packet-formats) |
| byte order | [Byte order](mace-serial-dma.md#byte-order), [Packet formats](mace-serial-dma.md#packet-formats) |
| error behaviour | [Error behaviour](mace-serial-dma.md#error-behaviour) |
| timing and ordering | [Timing and ordering](mace-serial-dma.md#timing-and-ordering), [UART interaction](mace-serial-dma.md#uart-interaction) |
| revision differences | Unknown: whether serial DMA of MACE 1.0 differs from 2.0 (the 2.0 specification records none); would be settled by a MACE 1.0 specification (none held) or a first-revision O2 capture - see [Revision differences](mace-serial-dma.md#revision-differences) |
| software expectations (IRIX, PROM, Linux) | [Software expectations](mace-serial-dma.md#software-expectations) |
| pixel formats and arithmetic | Not applicable: the channels carry serial characters, not pixels |
| algorithms | Not applicable: the engine packs control and data bytes into pairs ([Packet formats](mace-serial-dma.md#packet-formats)) and computes nothing else |
| errata and driver workarounds | [Errata and driver workarounds](mace-serial-dma.md#errata-and-driver-workarounds) |
| board wiring | [Board wiring](mace-serial-dma.md#board-wiring) |

Checklist: complete
