# mace_ethernet

The MACE Fast-Ethernet block: MAC control, interrupt status, transmit and receive DMA control, the transmit ring, the receive cluster FIFO, the PHY bus and the station-address filter. Offsets are from the block base (constant BASE). The incoming message queue (`0x80`, `0x88`, and two more rows printed at `0x98`, one probably meant for `0x90`) and the transmit diagnostic words (`0xc0` to `0xf8`) have no entry: the specification marks them read-only, diagnostic or reserved.

Also known as: O2 Ethernet, MACE Ethernet, MAC110, `ec0`, `meth` (Linux), `mec` (OpenBSD and NetBSD), the O2 onboard 10/100 NIC.

Source: published MACE 2.0 I/O ASIC specification (printed pages 70 to 81, 173, 175, 179 and 181).

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).

## Pages

- [O2 MACE Ethernet: Fast-Ethernet block registers and DMA formats](mace-ethernet.md)

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md#registers) |
| reset values | [Reset](mace-ethernet.md#reset) |
| bring-up sequence | [Bring-up sequence](mace-ethernet.md#bring-up-sequence) |
| interrupts | [Interrupt status](mace-ethernet.md#interrupt-status), [Interrupt delay](mace-ethernet.md#interrupt-delay), [Diagnostic interrupt request](mace-ethernet.md#diagnostic-interrupt-request-and-transmit-status-vector) |
| DMA and descriptor formats | [Transmit ring](mace-ethernet.md#transmit-ring), [Transmit command and pointers](mace-ethernet.md#transmit-command-and-pointers), [Receive clusters and FIFO](mace-ethernet.md#receive-clusters-and-fifo), [Receive packets, buckets and status](mace-ethernet.md#receive-packets-buckets-and-status) |
| byte order | [Byte order](mace-ethernet.md#byte-order), [Address filter](mace-ethernet.md#address-filter) |
| error behaviour | [Error behaviour](mace-ethernet.md#error-behaviour) |
| timing and ordering | [Interrupt delay](mace-ethernet.md#interrupt-delay), [PHY bus](mace-ethernet.md#phy-bus), [Diagnostic interrupt request](mace-ethernet.md#diagnostic-interrupt-request-and-transmit-status-vector) (packet ordering rules) |
| revision differences | [Revision differences](mace-ethernet.md#revision-differences) |
| software expectations (IRIX, PROM, Linux) | [Software expectations](mace-ethernet.md#software-expectations), [Bring-up sequence](mace-ethernet.md#bring-up-sequence) |
| pixel formats and arithmetic | Not applicable: the block moves Ethernet frames and has no pixel or texel data |
| algorithms | [Address filter](mace-ethernet.md#address-filter) (multicast CRC hash rule, MACE 2.0 printed page 77), [Receive checksum](mace-ethernet.md#receive-checksum) |
| errata and driver workarounds | [Errata and driver workarounds](mace-ethernet.md#errata-and-driver-workarounds) |
| board wiring | [Board wiring](mace-ethernet.md#board-wiring) |

Checklist: complete
