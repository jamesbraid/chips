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

## Cold read

Last read at d24b4d56c5cb on 2026-12-24: 10 gaps fixed, 11 hardware-only, 9 model approximations listed below. Partial: whether the threshold output is inactive while DMA enable is clear, what a channel and its pointers do on an invalid DMA address, the effect of a write to an engine-owned pointer, the effect of a ring base change with a channel out of reset, how DMA resumes after a modem-status halt, what triggers a short receive block's publish and the internal FIFO size, the alias pattern inside the 16 KiB register page, what a narrower-than-64-bit access does, whether MACE 1.0 serial DMA differs from 2.0, whether CRIME revisions after 1.1 have the phantom-read bug, the line driver parts and modem-pin wiring.

- Software writes to an engine-owned pointer are ignored and logged.
- A software pointer write that passes ring capacity is ignored.
- Threshold output is held inactive while DMA enable is clear or after a channel fault.
- A receive address fault stops the channel with no serial status bit; a transmit fault sets the memory-error bit; pointers stay put.
- A ring base below 0x40000000 reaches RAM only with crime-profile=legacy-software (fixed on the o2 machine) and otherwise faults; the page infers hardware reaches RAM.
- A modem-status halt resumes when the UART modem interrupt clears.
- Ring base changes are refused while any serial channel is out of reset.
- Receive publishes a block as soon as it has read what the UART holds.
- Offsets past 0x3f are not aliased, and accesses narrower than 64 bits are rejected.
