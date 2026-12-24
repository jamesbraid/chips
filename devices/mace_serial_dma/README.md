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

Last read at 31e299e75343 on 2026-12-24: 5 gaps fixed, 16 hardware-only, 12 model approximations listed below. Partial: depth and equal-pointer rule (printed pages 127 and 128 conflict), pointer width (pages 122 and 127), threshold output with DMA enable clear, pair-request write and second-setting merge, receive DMA address fault, modem-status resume, low ring base decode, alias inside the 16 KiB page, narrower-than-64-bit access, partial receive publish, writes to an engine-owned pointer, invalid DMA address, writes while running and ring base change while enabled, MACE 1.0 revision, CRIME revision errata, UART FIFO almost-full levels (whether an O2 fits the TI part whose datasheet gives them).

- Equal pointers: the model takes depth 0 as empty and 127 as full on both channels; page 128 says equal pointers stop input as full.
- Software writes to an engine-owned pointer are ignored and logged; page 128 calls it read-only, the register tables read/write, and neither gives the effect of a write.
- A software pointer write that passes ring capacity is ignored; the page gives no limit.
- Threshold output is held inactive while DMA enable is clear or after a channel fault; the page does not say.
- The pair-request bit merges repeated settings and clears on a zero write to the status register.
- A receive address fault stops the channel with no status bit; a transmit fault sets the memory-error bit; pointers stay put.
- A ring base below 0x40000000 faults by default; crime-profile=legacy-software adds 0x40000000, which has no source.
- Modem-status halt resumes when the UART modem interrupt clears; the resume rule is not given.
- Ring base changes are refused while any serial channel is out of reset; the page says nothing about this.
- Receive publishes whatever it has read as soon as it is read, with trailing pairs invalid; the publish rule is not given.
- No alias inside the 16 KiB page: offsets past 0x3f are not decoded by the serial block and read zero with an unimplemented-access log.
- Accesses narrower than 64 bits are rejected by the memory layer; the page does not say what happens.
