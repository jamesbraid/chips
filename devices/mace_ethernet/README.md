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

## Cold read

Last read at 31e299e75343 on 2026-12-24: 1 gaps fixed, 7 hardware-only, 23 model approximations listed below. Partial: the receive threshold comparison polarity (printed page 73 conflicts with itself) and whether the status bit stays latched when the count returns to the threshold; the inter-packet gap unit (printed page 71 says twice the transmit clock period but gives 40 ns and 400 ns, which are one period of the MII clock); which PHY the O2 boards carry (the QEMU manual cites DP83840 captures that the library search did not return).

- Interrupt flags 2, 3, 4, 6 and 7 raise the output without an enable; bits 0, 1 and 5 are gated by interrupt enables in DMA control, and bit 0 also needs link up.
- Interrupt status bit 30 is never set, though the page says it latches the hash-select output while receive DMA is off.
- Receive interrupt status bit 7 (DMA FIFO overflow) is never raised.
- Receive threshold uses the inequality, gates the event on the delay counter, and an O2 variant clears on equality.
- Receive length includes the four-byte FCS, which the page infers from driver code only.
- Frames over 1514 bytes before FCS are dropped, a limit the page does not give.
- Only the broadcast and physical-match status flags are set; multicast, carrier, CRC and other receive flags never are.
- Multicast hash is not modelled: in filter mode 1 all multicast except broadcast is dropped and the mask is only stored.
- The secondary station address is not used, although the page states two physical station addresses.
- Station address is compared in driver order (first octet at bits 47:40), a choice the page leaves unknown.
- The ring base resets to zero, and the station address, secondary address and multicast mask start at zero and survive a device reset; the page gives no reset for any of them.
- MAC core reset clears DMA control, interrupt status, the delay, transmit pointers and FIFO indices, which the page leaves unknown.
- A transmit restart after a disable, reset pulse, new ring base and enable stands in for the unknown DMA reset.
- A transmit pointer past the active ring is refused, though the page leaves wrap behaviour unknown.
- An invalid descriptor sets the abort bit and stops transmit; the page leaves vector behaviour on failures unknown.
- Transmit lengths over 2048 bytes are rejected, a limit the page does not give.
- Collision, deferral and abort status bits in the transmit vector are never set.
- Receive cluster FIFO contents are not reset, a point on which the specification's text and table conflict.
- A push into a full cluster FIFO is ignored, and a FIFO read with receive DMA on returns zero; the page states neither result.
- Only the narrow accesses shipped software makes are accepted (32-bit at offset plus 4, the transmit pointer halfwords and one FIFO byte); the page leaves the lane rule unknown.
- The checksum byte pairing and the gather packing rules are model choices the page leaves unmeasured or unknown; a write to 0x58 with upper bits set is logged and ignored.
- MDIO operations take 1 microsecond of virtual time, a timing the page does not give.
- Transmit is held off while the link is down, a gate the page does not state.
