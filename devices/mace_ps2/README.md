# mace_ps2

MACE PS/2 keyboard and mouse ports: one serial port per device, each with a transmit buffer, a receive buffer, a control register and a status register. Offsets are from the port's bank base (constants KEYBOARD_BASE and MOUSE_BASE).

Also known as: O2 keyboard and mouse controller, MACE PS/2 ports, `pckm` and `mhpckm` (IRIX), `macekbc` (NetBSD), `maceps2` (Linux), the i8042-like keyboard controller on the O2.

Source: published MACE 2.0 I/O ASIC specification (printed pages 139 to 146 and 181).

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the port bank base (keyboard `0x0`, mouse `0x20`); the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).

## Pages

- [O2 MACE PS/2 keyboard and mouse ports](mace-ps2.md)

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) |
| reset values | [Reset](mace-ps2.md#reset) |
| bring-up sequence | [Bring-up sequence](mace-ps2.md#bring-up-sequence), [Send and reply sequence](mace-ps2.md#send-and-reply-sequence-in-the-irix-and-netbsd-drivers) |
| interrupts | [Interrupt requests](mace-ps2.md#interrupt-requests) |
| DMA and descriptor formats | [DMA](mace-ps2.md#dma) (no DMA, programmed I/O only) |
| byte order | [Data format and byte order](mace-ps2.md#data-format-and-byte-order) |
| error behaviour | [Error behaviour](mace-ps2.md#error-behaviour) |
| timing and ordering | [Timing and ordering](mace-ps2.md#timing-and-ordering), [Receive, transmit and flow control](mace-ps2.md#receive-transmit-and-flow-control) |
| revision differences | Unknown: what the IRIX revision-flag branch distinguishes and which MACE revisions take each path (the 2.0 specification's PS/2 chapter has no revision notes); would be settled by a PS/2 capture from a first-revision O2 or a MACE 1.0 specification (none held) - see [Revision differences](mace-ps2.md#revision-differences) |
| software expectations (IRIX, PROM, Linux) | [Software expectations](mace-ps2.md#software-expectations), [Send and reply sequence](mace-ps2.md#send-and-reply-sequence-in-the-irix-and-netbsd-drivers) |
| pixel formats and arithmetic | Not applicable: the ports carry keyboard and mouse bytes, no pixels |
| algorithms | [Address map and serial frame](mace-ps2.md#address-map-and-serial-frame) (odd parity over the eight data bits, the only computation) |
| errata and driver workarounds | [Errata and driver workarounds](mace-ps2.md#errata-and-driver-workarounds) |
| board wiring | [Board wiring](mace-ps2.md#board-wiring) |

Checklist: complete
