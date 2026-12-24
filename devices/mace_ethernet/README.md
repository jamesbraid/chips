# mace_ethernet

The MACE Fast-Ethernet block: MAC control, interrupt status, transmit and receive DMA control, the transmit ring, the receive cluster FIFO, the PHY bus and the station-address filter. Offsets are from the block base (constant BASE). The incoming message queue (`0x80`, `0x88`, and two more rows printed at `0x98`, one probably meant for `0x90`) has no entry, and the transmit diagnostic words (`0xc0` to `0xf8`) have one array entry of unknown meaning: the specification marks them read-only, diagnostic or reserved.

Also known as: O2 Ethernet, MACE Ethernet, MAC110, `ec0`, `meth` (Linux), `mec` (OpenBSD and NetBSD), the O2 onboard 10/100 NIC.

Source: published MACE 2.0 I/O ASIC specification (printed pages 70 to 81, 173, 175, 179 and 181).

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md). Offsets are from the block base; the block is one device of the MACE I/O ASIC, described on [the MACE chip page](../mace/README.md).

## Pages

- [O2 MACE Ethernet: Fast-Ethernet block registers and DMA formats](mace-ethernet.md)
- [What drivers and diagnostics settle](driver-questions.md)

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

Last read at eae4dce72f20 on 2026-12-24: 2 gaps fixed, 14 hardware-only, 35 model approximations listed below.

- Bit 0 (ring empty) also needs the MAC out of reset and the link up; the page gives only the ring condition.
- DMA bit 1 clear masks neither user request (gated by DMA bit 0 instead) nor link failure (not gated), though the page infers it masks both. Partial: whether masking stops the flag from setting.
- Transmit-empty stays latched after its enable is cleared, which the IRIX handler loop says hardware does not do.
- Receive interrupt status bit 7 (DMA FIFO overflow) is never raised.
- On the O2 machine a frame that arrives with no cluster queued is held back and flag 6 (cluster FIFO underflow) is not raised.
- A write to 0x58 with upper bits set is logged and ignored. Partial: the effect of the upper 32 bits.
- Interrupt status bit 30 is never set, though the page says it latches the hash select while receive DMA is off.
- Multicast hash is not computed: in filter mode 1 every multicast frame is dropped and the mask is only stored.
- Station address is compared in driver order, first octet at bits 47:40. Partial: which byte order the chip compares.
- The secondary station address is stored but never used for filtering.
- Station address, secondary address and ring base are masked to their named bits, so the 64-bit read-back the software diagnostic needs fails.
- The transmit diagnostic words 0xc0 to 0xf8 are absent: reads return 0 and writes are logged, though the page gives them 64-bit storage.
- Station address, secondary address and multicast mask start at zero and survive a device reset, and the ring base resets to zero; the page gives none of these. Partial: their reset values.
- MAC core reset clears DMA control, interrupt status, the delay, transmit pointers, FIFO indices, generations and sequence; the page leaves the reset domains unknown. Partial: which of these a bare core-reset pulse clears.
- Cluster FIFO contents survive reset, while table 46 prints zero. Partial: whether reset clears address bits 31:12.
- A push into a full cluster FIFO is ignored and logged, and a FIFO read with receive DMA on returns zero and is logged. The page states neither result.
- The receive interrupt event waits until the delay has expired and no gather is pending. Partial: whether each packet restarts the count-down.
- A cluster stays open for the next frame only when gathering is on, the delay is non-zero, four or more clusters are queued, the frame just stored fits one 256-byte bucket and a full-size frame would still fit. Partial: the packing and close rules.
- Only the broadcast and physical-match status flags are set; multicast, carrier, CRC and other receive flags never are.
- Receive length counts the four-byte FCS, which the page infers from the drivers. Partial: whether the length includes the FCS.
- The checksum pairs bytes from the frame start, first byte in the high half, and includes the FCS. Partial: byte pairing into 16-bit words.
- Stored check-sequence bytes are the little-endian complemented CRC-32. Partial: byte order of the stored check sequence, inferred to be wire order.
- Frames under 60 bytes before the FCS are dropped unless runts are enabled, and frames over 1514 bytes are dropped; the page gives a 64-byte runt limit and no upper limit. Partial: whether the runt limit counts the FCS.
- A failed receive write stops receive DMA, clears its enable and raises no flag or interrupt. Partial: whether a failed receive write sets a flag or stops DMA.
- After a receive fault, an enable write alone is ignored until a MAC reset pulse and the receive reinit sequence run. Partial: what restarts DMA after a fatal stop.
- Transmit restarts after a fatal stop only through transmit disable, MAC reset pulse, new ring base and transmit enable. Partial: what restarts transmit after a fatal stop.
- Invalid descriptors (reserved command bits, length over 2048 bytes, bad start offset, pointers not summing to the length) set abort and stop transmit whatever bit 23 says. Partial: whether bit 23 changes the stop.
- A descriptor or payload failure leaves the read-back status vector unchanged; a failed status-word write still updates it. Partial: whether failures before the MAC runs change the vector.
- The transmit read pointer wraps at the selected ring's entry count, and a write pointer past the ring is refused. Partial: whether the pointers wrap at the ring size.
- Transmit is held off while the link is down or no PHY is attached; the page states no such gate.
- Collision, deferral and late-collision status bits are never set, and the backoff seed is logged and ignored.
- Changing the ring size while either DMA engine runs is ignored and logged; the page does not say.
- The O2 machine fits an ICS1890 at MII address 8 in place of the DP83840A that the page says the boards carry; the MAC device on its own has no PHY, so MDIO reads return 0xffff and the link stays down.
- MDIO operations take 1 microsecond of virtual time, a timing the page does not give.
- Narrow accesses are accepted only where shipped software makes them (32-bit at offset plus 4, the transmit pointer halfwords, one FIFO byte), and other narrow accesses are logged. Partial: the lane rule for each width.
