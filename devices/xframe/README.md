# Neterion Xframe 10-Gigabit Ethernet controller

The Neterion Xframe (the Xframe I, formerly S2io) is a 10-gigabit Ethernet controller on PCI and PCI-X add-in cards. SGI sold one such card as its 10-Gigabit Ethernet Network Adapter, and its IRIX driver is called xg (the driver object is named `if_xg`, built on Neterion's hardware layer). Its register and layout constants are in [devices/xframe/registers.md](registers.md), generated from [devices/xframe/registers.toml](registers.toml). Each item there carries its grade and its source.

This page holds what the constants table cannot: the product boundary, the interrupt chain, link state, the receive path, the byte-order rules, the watchdog the IRIX driver runs, and what is still unknown.

## What the contract rests on

- **Public Linux and OpenBSD drivers** for the register names, the descriptor layout, the interrupt masks and the link-state test. Anything taken only from these is a software expectation, graded inferred. The drivers show what software expects of the card. They do not prove what the silicon does.
- **The IRIX 6.5.30 xg driver object**, read by disassembly. It is the only Xframe driver in the IRIX 6.5.29 and 6.5.30 software sets examined here. Its install rule restricts it to the IP35 board class, and the IP27 kernel builds examined carry no Xframe driver. Its writes and its bring-up sequence are software expectations. The watchdog and the interrupt acknowledgement it implies are graded inferred, because the held analysis describes them as behaviour rather than as a read of the whole code path.
- **The SGI 10-Gigabit Ethernet Network Adapter User's Guide**, 007-4669-003. Printed page 1 lists the supported systems and printed page 2 gives the feature list, including the DMA channel count. Its register layout is not held. The Neterion programming manual is not held either.

A software expectation is not a measurement. Where the held sources disagree, or stop short, this page says so and leaves the item unknown.

## Product and PCI

- The card is a PCI and PCI-X add-in card. The public drivers match it by device ID alone, with no platform check (inferred).
- The card is universal-voltage and PCI 2.3 compatible, so it can sit in a 5 V slot and negotiate conventional PCI (established for the universal 3.3 V and 5 V signalling and PCI 2.3 compliance by the guide, printed p. 2; the PCI-X negotiation is inferred from the drivers).
- The guide (007-4669-003, printed p. 1) lists these supported systems: Altix XE, Altix 4700, 450, 3000 and 350, Prism, Origin 350, Onyx 4 and 350, Origin 3000 with an IX or PX brick, Onyx 3000 and Tezro (established). Origin 200 and Origin 2000 are not on the list (established as an absence from that list).
- The SGI card's subsystem device ID is not established by any held source (unknown).
- The PCI vendor and device IDs are not carried by this import. The constants table has no entry for them.

## Interrupts

**Delivery.** The OpenBSD driver uses legacy PCI INTx, one line at attach (inferred). The Linux driver supports INTA, MSI and MSI-X and defaults to MSI-X. The `XMSI_ADDRESS` register and its swap-enable bits carry the MSI setup (inferred). Whether MSI reaches the CPU through the Bridge is unknown.

**Level or pulse, and the clear rule.** Whether the card's INTx pin is a level that the card itself drops, or a pulse, is unknown, and the held sources do not measure it. The IRIX driver gives the guest-side sequence (software expectation, from the whole interrupt routine of the 6.5.30 xg object):

1. On entry it takes its lock. If the interface is running it writes all ones to the general interrupt mask at offset `0x8` (masks every source).
2. It reads the general interrupt status at offset `0x0`. A zero value means the interrupt is not this card's, and it goes straight to step 5.
3. It acknowledges receive and transmit traffic by writing ones back to the two traffic status words (`0x8f0` receive, `0x8e0` transmit). It checks the top bit of the general status for the ECC source. A fatal error leaves the card masked.
4. It services the transmit and receive rings, at most two passes.
5. It writes zero to the general interrupt mask, which unmasks every source.

So a guest sees the pin go high, then (if the card drops the pin when its mask is set) low at step 1, and high again at step 5 if a cause is still pending. Whether the card does deassert on a mask write, and whether a status bit stays latched while masked, is a software expectation only (inferred). Nothing here shows the pin dropping on the traffic-status write alone. **Unknown**; it would be settled by a logic-analyser
or scope capture of the card's INTx# pin on a real card (or of the bridge's interrupt-pending bit) while software, with a cause
already latched in the general status, writes all ones to the general mask at `0x8`: the pin either drops within the write's
own bus cycle or stays asserted until the status bits are acknowledged. A second capture across the final write of zero to the
mask shows whether it re-asserts.

**The chain for the scheduled interrupt.** The IRIX driver arms a periodic timer, `SCHEDULED_INT_CTRL`, with its enable bit set. The timer raises an interrupt with no traffic and no link change. That interrupt reaches the processor through this chain (inferred):

1. The timer latches the source in the TXPIC leaf, `TXPIC_INT_REG`.
2. The TXPIC roll-up bit, `PIC_INT_TX`, reports it in the PIC interrupt status.
3. The general interrupt status bit `GEN_INTR_TXPIC` reports it to the host.

The driver unmasks the source by clearing the PIC mask and the TXPIC leaf mask. The public drivers enable a general mask word by writing zero to it, and the IRIX driver does the same at the end of every interrupt (see above). The general interrupt status is at offset `0x0` and the general mask at `0x8` (software expectation, from the IRIX driver's accesses; the public Linux register header agrees). The offset of the PIC status word is not in the held sources (unknown).

The scheduled source does not touch the GPIO link source or the MAC link latch (inferred, from the IRIX driver's behaviour). It therefore keeps the watchdog fed without a carrier change.

**The period.** The IRIX driver computes the timer period at run time from the PCI bus speed. The public header marks the period as to-be-determined. The held sources do not give a value (unknown). The driver needs only an interrupt more often than its watchdog interval (inferred).

**Acknowledgement.** The public drivers read `TXPIC_INT_REG` to acknowledge the scheduled source. The IRIX driver reads `GENERAL_INT_STATUS`, then writes `TXPIC_INT_REG` without a read of that register in between (inferred, from the IRIX driver's behaviour). Whether the latch clears on a read, on a write, or on both is the device's contract, and it is unknown from these sources.

## Watchdog in the IRIX driver

The IRIX driver keeps a software idle counter. Each interrupt entry clears it. A watchdog that re-arms every second adds to it, and when it reaches 15 the driver resets the card (inferred). An interface that is up but idle therefore needs an interrupt about every fifteen seconds, from any source. The driver does not unmask the TX and RX traffic interrupt sources, `TX_TRAFFIC_MASK` and `RX_TRAFFIC_MASK`, and their reset is all ones (inferred). The timer, not traffic, is the source that keeps the counter cleared.

## Link state

**The link-up test.** The link is up when the two adapter-status fault bits are both clear: remote fault, bit 57, and local fault, bit 56 (inferred). The OpenBSD driver marks the media active on this test. Its link-state interrupt re-enables the adapter only when the link is restored, on the same test. The Linux `LINK_IS_UP` macro is the same mask (inferred). The offset of the adapter-status word is not in the held sources.

**The GPIO link source.** The public Linux driver has link-up and link-down bits in the GPIO interrupt status. It writes that status when it sees both bits set (inferred). Whether a write clears those bits is not established. Which source carries link indication to the IRIX driver is not identified (unknown). The raw latch behaviour, whether status is kept while masked, and the GPIO acknowledgement rule are open (unknown).

**The MAC latch.** Bit 32 of the MAC error register, `MAC_RMAC_ERR_REG`, latches a link-state change. The OpenBSD driver acknowledges it by writing one to the bit. When that interrupt source is unmasked, the driver's read is non-destructive (inferred).

**Re-writing the enable.** The IRIX driver may write `ADAPTER_EN` again while it is already set. It also reads the link latches during its periodic service (inferred, from the IRIX driver's behaviour). Neither action changes the link state by itself.

## Receive path

**Interrupt coalescing.** The card holds receive coalescing in the receive traffic interrupt (RTI) memory, a small indexed table written through three registers: command at `0x19b8`, data 1 at `0x19c0`, data 2 at `0x19c8`. The IRIX driver writes data 1 and data 2, then writes the command value `0x1010000` (strobe bit `0x10000`, table index in the low bits) to the upper word of the command register, and polls the strobe bit until it clears (software expectation, from the driver's table-load routine).

- **Fields.** Data 1 holds the timer value in bits 60:32, the utilisation-range enable bit 25 (always set by the IRIX driver), the utilisation-based enable bit 24, and three utilisation ranges A, B and C at shifts 16, 8 and 0. Data 2 holds four 16-bit frame counts A, B, C and D, A in bits 63:48 down to D in bits 15:0 (software expectation, from the table-load routine's field packing).
- **What a band means.** The card measures link utilisation, as a percentage of line rate, over a sample period and picks the band whose range holds the measurement: band A below range A, B below range B, C below range C, D above (inferred from the driver's field names and the Linux driver's use of the same table; the card's comparison is not read from a manual). The band's frame count is the number of received frames after which the card raises a receive interrupt without waiting for the timer. A larger count means fewer interrupts. A count of zero turns the count trigger off for that band and leaves only the timer (the shipped `xgcmd.options` file says a range is active when its count is non-zero; software expectation for that documented behaviour, inferred for the silicon). The count is therefore a ceiling on interrupt delay by frames, as the timer is a ceiling by time. Neither imposes a minimum delay (inferred).
- **What "link utilisation" is.** It is the figure the card's MAC keeps in its link-utilisation register (offset `0x2170`, with the receive and transmit sample periods coded in 4-bit fields programmed by the driver from its `tmac_utils_period` and `rmac_utils_period` settings; the driver also writes `0xa00000` to it at card initialisation). The driver never reads the figure back. It only converts the configured percentage into frame counts. What the period codes mean in microseconds, and how the card rounds the percentage, is unknown.
- **Driver defaults** (software expectation, from the parameter table in the driver's data section): receive ranges 1, 5 and 10 percent; receive frame counts 1, 32, 64 and 128; utilisation-based enable 0; receive timer 330; transmit ranges 8, 12 and 16 with counts 16, 32, 64 and 128 and timer 990; receive utilisation period 2 and transmit period 5; scheduled-interrupt timer 500000.
- **What the driver actually programs.** At card start and on every MTU change the driver recomputes the counts (software expectation). The timer value is `rx_utilz_timer_val * K / 1000`, where K is `0x2038`, `0x30d8` or `0x40f0` for the three PCI bus speed classes; 330 gives 5485 for the third class. Count A is the configured A, which the driver then adapts: after each sample period of at least two system ticks, if fewer than 36 interrupts were taken it lowers count A by one (not below 1), otherwise it raises it by one (not above 16), and reloads the table. Counts B, C and D are computed from the period, not copied from the configuration: B is `T * rangeB * 1000 / (MTU * 10)`, C is `T * rangeC * 2000 / (MTU * 10)` and D is `T * P * 3000 / (MTU * 10)`, each at least 1, where T is `{6, 25, 102, 409, 819, 1600, 6600, 13100, 26600, 52400, 104900, 209700, 419400, 839900, 1700000}` indexed by the receive utilisation period, and P is 15 (30 for jumbo frames). At the default period 2 (T = 102) and MTU 1500 this gives counts 1, 34, 136 and 306 for ranges 1, 5 and 10 percent. For jumbo frames the driver doubles ranges B and C (an MTU 9000 case gives ranges 1, 10 and 20 and counts 1, 11, 45 and 102; arithmetic by hand, not a captured run).

**Ring refill.** Both public drivers refill a live receive ring by setting the descriptor's ownership bit in host memory. Neither writes a register to do it. Both acknowledge the receive traffic interrupt before the refill (inferred). How the card notices a refilled descriptor is not described in the held sources (unknown).

**Descriptors.** A transmit descriptor is four 64-bit words: control word 1, which holds the ownership bit, control word 2, the buffer address, and the host control word (inferred, from the public driver's layout). The Linux driver sets the ownership bit once on the first descriptor of a gather list, not on each one (inferred). A receive descriptor comes in one-, three- and five-buffer forms. Descriptor pages are 4 KB and chain to the next page by a physical pointer (inferred).

**DMA channels.** The guide says the card has 16 DMA channels, 8 for reading and 8 for writing (established, 007-4669-003 printed p. 2). The held sources do not say how reading and writing map onto the transmit and receive paths (unknown).

**Jumbo frames and the ring.** There is no separate jumbo ring. The IRIX driver keeps one receive ring by default (`rx_ring_num` default 1, up to 8) and, when the MTU is above 1500, switches that ring to the five-buffer form by setting ring mode 2 (`RING_MODE_5`) in the receive ring control register. For MTU 1500 or less it uses the one-buffer form (software expectation, from the driver's configuration routine). A jumbo buffer is about 9746 bytes (an MTU of 9000 plus the buffers' fixed extras), taken from a 16 KB cluster.

**Five-buffer mode and header split.** A five-buffer descriptor is 64 bytes: the control word holding the buffer 3 and 4 sizes and the host index comes first, then the control words with the buffer 0, 1 and 2 sizes, then five buffer pointers (inferred, from the OpenBSD and Linux layouts; the IRIX driver builds the same words). The IRIX driver posts a jumbo receive buffer as follows (software expectation, from the driver's buffer-posting routine):

| Buffer | Size | Where it points |
|---|---|---|
| 0 | 14 bytes | start of the first mbuf (the Ethernet header) |
| 1 | 128 bytes | the same mbuf, 14 bytes in (room for IP and TCP or UDP headers) |
| 2 | payload mbuf length minus 8 | the second mbuf |
| 3 | 4 bytes | end of the payload mbuf |
| 4 | 4 bytes | end of the payload mbuf, after buffer 3 |

The card splits by protocol layer: link header into buffer 0, the network and transport headers into buffer 1, and the rest of the frame into buffer 2 and, if it overflows, buffers 3 and 4 (inferred; the IRIX posting matches this, and the Linux driver reassembles a frame as buffer 0 followed by buffer 2 with buffer 1 left unused in its three-buffer mode). The host decides which frame it has by reading the classification bits in the receive descriptor's first control word: `0x80` VLAN-tagged, `0x10` IPv4, `0x08` IPv6, `0x04` IP fragment, `0x02` TCP, `0x01` UDP, and the transfer code in bits 15:12 (software expectation for the IRIX reads; inferred for the card's use of them). The two checksum fields hold `0xffff` for a good checksum.

How the IRIX driver treats a received frame (software expectation, from its completion and mbuf-building routines):

- **TCP or UDP over IPv4.** The driver reads the IP header, including the fragment field and the UDP checksum field, from the first mbuf, so the headers must be in buffers 0 and 1. It marks the frame checksum-good only when both checksum fields read `0xffff`. A TCP or UDP frame that is not marked good is passed up with an error status and is then dropped by the Ethernet input code unless a packet filter is listening. That is what makes every TCP segment disappear when a model leaves the checksum fields at a value other than `0xffff`.
- **Non-IP frames, such as ARP.** The driver does not look for headers in buffer 1. It pulls up to 144 bytes from the payload mbuf into the first mbuf, and frees the payload mbuf if that empties it. It accepts a payload length of zero. The length of the first mbuf is the sum of the buffer 0 and 1 sizes, and the payload mbuf's length is the sum of the sizes of buffers 2, 3 and 4 (inferred from the length arithmetic). IRIX does not show whether the card puts such a frame's body after the 14-byte header into buffer 1 or into buffer 2, and either lands correctly because of the pull-up, so the real placement is unknown.
- **What the real card reports in five-buffer mode** for the checksum fields and the classification bits of a frame that is split by layer is unknown. Only a capture from the card would settle it.

Ring mode 0 is the one-buffer form. Ring mode 1 is the three-buffer form, which the IRIX driver does not select (inferred).

One placement is still unknown: where a VLAN-tagged frame's header goes. The IRIX driver tests the VLAN bit but the held sources do not say whether the card's layer split moves an 18-byte header into the 14-byte first buffer (unknown).

## Bring-up: PHY and SerDes

Card start-up runs the same fixed sequence whatever the media, speed or MTU (software expectation, from the whole start-up routine of the 6.5.30 xg object):

1. Software reset through the reset register at `0x100`, then a 0.5 s busy-wait.
2. The byte-swapper writes described below.
3. An EEPROM-device fix-up through the GPIO control register at `0x9f8`: a series of writes (`0x600000`, `0x606000`, `0x406000`, then `0x6000`) with 1 ms waits.
4. A XAUI transmit-lane sync through the DTX control register at `0x9e8` and the MDIO control register at `0x9e0`: the same list of lane address and data writes as the Linux driver's DTX setup table (address words `0x8000` to `0x8005` with `0x0515` in the low half, data `0xD93500E4`, `0x001E00E4`, `0xF21000E4`, `0xB20000E4`, `0xF20000E4` with `0xE0` between), then a short MDIO sequence ending in `0xc0010100`, each write followed by a 100 microsecond wait.
5. Link start: the driver sets the adapter-enable bit and polls the adapter status fault bits (mask `0x3000000` on the low word) in 1 ms steps for a bounded count, waits 0.75 s on success, then enables interrupts (mask `0x7ff`).

Steps 3 and 4 are not conditional on the interface state, link state or configuration. The only state-dependent MDIO use is a PMA loopback request, made when the loopback flag is set. The driver polls and busy-waits throughout; the xg object contains no sleep that waits for an interrupt, so a guest that hangs at `ifconfig up` is not waiting for a completion interrupt in this driver. What the card does internally during steps 3 and 4, and whether the fixed 100 microsecond waits are long enough on silicon, is unknown.

## Multicast

For a receive match entry, a mask bit that is clear means the bit must match, and a bit that is set means the bit is not checked (inferred). The public Linux driver uses this reading. It writes mask zero for an exact-match entry and a group-bit mask for all-multicast.

The OpenBSD driver writes masks the other way around. Under the polarity above, its exact-match masks (all ones) match every frame, and its all-multicast sentinels do not reduce to "any multicast" under either polarity. Which driver is right is not settled by the held sources. The vendor programming manual would settle it, and it is not held (unknown). This import records the disagreement and does not pick a side.

## Byte order and DMA

**What the IRIX driver asks for.** It makes one DMA mapping with byte-stream, 64-bit, data and fixed flags, and takes every ring, descriptor, statistics and frame address from it (software expectation, from the driver object's disassembly). Descriptors and frames both ask for byte-stream order. On a PIC or XBridge the byte-stream flag is bit 55 of the 64-bit address. On a Bridge it is bit 19 of the slot (software expectation, from the same disassembly). The Bridge's own per-device swap control is in [the DMA windows section of the bridge family page](../bridge/family.md#dma-windows).

The driver writes receive and transmit descriptors as big-endian 64-bit words (software expectation, from the same disassembly).

**Byte-swapper control.** The driver writes all ones to both halves of the byte-swapper control. It then writes `0xabffbfff` to the low word at offset `0x908` and `0xffffeaff` to the high word at offset `0x90c` (software expectation, from disassembly). It checks the byte-swapper diagnostic against `0x0123456789abcdef` (software expectation, from disassembly).

Read as one 64-bit value, the written words give `0xffffeaff_abffbfff` (inferred, from the driver's convention). With the OpenBSD driver's bit names (a cross-check, not IRIX evidence), every flip-enable bit is set, and the swap-enable bits `PIF_R_SE`, `PIF_W_SE`, `TxP_SE` and `XMSI_SE` are set. The swap-enable bits `TxD_R_SE`, `TxD_W_SE`, `TxF_R_SE`, `RxD_R_SE`, `RxD_W_SE`, `RxF_W_SE` and `STATS_SE` are clear (inferred).

Under the IRIX value the card's descriptor and frame swap enables are clear, and the Bridge supplies a byte stream. Which 32-bit cycle the card treats as the high half is unknown. The card's own placement of bytes under this value is unknown too. The public Linux driver says the card reads descriptors as big-endian by default, and that is the basis for the statement that it reads big-endian descriptors and byte-ordered frames (inferred). No held hardware document confirms it.

**Statistics.** The statistics block layout and its byte order are not in the held sources. The Neterion programming manual would settle them, and it is not held (unknown).

## What the IRIX driver waits on during `ifconfig up`

Asked after a model run in which `ifconfig up` never returned following PHY, SerDes and steering-memory register traffic. Read
from the IRIX 6.5.30 IP35 kernel image, where the driver's routines are linked in (the standalone driver object is identical
for the routines compared); **software expectation** for what each routine does, **unknown** for the cause of the hang.

- The bring-up call chain is `xframe_xinit` (takes a mutex), `xframe_init`, then `xframe_init_card`. The last calls `halInitMem`,
  `halInitNic`, the MAC link-utilisation and flow-control setters, `halStartNic`, then unmasks and arms the scheduled interrupt
  (clears the leaf masks at `0x818` and `0x808`, writes the timer word at `0x918`) and returns. The only waits in these routines are
  fixed microsecond delays (`us_delay`, 1000 each between the MAC register writes in `halStartNic`, one in `halInitNic`). No
  routine in the chain sleeps for an interrupt and none polls a done or ready bit that was found. `halStartNic` ends by reading and
  reporting the link state, which it does once and does not wait on.
- The writes to the MDIO, SerDes (`0x9e0`, `0x9e8`) and GPIO (`0x9f8`) registers and to the steering memory are plain stores
  and loads in `halInitNic`; the comparisons against those offsets that fill the routine are address checks that decide whether
  to flush the bus after a store, not waits.
- So a hang after those writes is not explained by a done bit in this chain. No interface state (media, speed, MTU or link
  state) selects a longer PHY or SerDes path: the EEPROM-device and XAUI lane routines are called straight after the
  byte-swapper check and after the steering writes, with no branch in `halInitNic` skipping them (**software expectation**, whole-routine
  read of `halInitNic`, `_hal_fix_eeprom_device_init` and `_hal_fix_xaui_tx_lanes_sync` in the 6.5.30 xg object). The branches
  inside those routines compare the register address against the flush-after-store list or test loop counters; none reads
  media, speed, MTU or link state. Only `halStartNic` has a state-dependent branch near this traffic, one flag test around the
  PMA loopback pair. Its own GPIO (`0x9f8`) accesses were not traced for gating. The model's busy loop that writes the general
  interrupt mask and reads it back (offset `0x008`) was not matched to a routine in the chain. **Unknown**; it would be settled
  by a stack sample of the stuck CPU in the live guest, which names the loop's routine, then reading that routine's exit test.

## Reset values

Unknown for every register except what the drivers write first: software reset is a write to the reset register at `0x100` followed by a 0.5 s wait ([Bring-up: PHY and SerDes](#bring-up-phy-and-serdes)), and the general interrupt mask is written zero at the end of each interrupt ([Interrupts](#interrupts)). Would be settled by the Neterion programming manual (not held; the Library has the SGI user's guide and the PCI specifications only) or a read of the registers on a card before the driver writes them.

## Error behaviour

- The general interrupt status carries an ECC source in its top bit; the IRIX handler leaves the card masked on a fatal error ([Interrupts](#interrupts)). Software expectation, from the IRIX object.
- A transmit descriptor completes with a transfer code, and the receive descriptor's status carries checksum and classification bits; no shipped capture shows a non-zero transfer code, and what the silicon reports for each failure is unknown ([Receive path](#receive-path)).
- The watchdog resets the card after about fifteen seconds without any interrupt ([Watchdog in the IRIX driver](#watchdog-in-the-irix-driver)).
- Unknown: the layout of error and drop counters in the statistics block. The programming manual would settle it.

## Algorithms

- Transmit checksum insertion and transmit segmentation are requested by IRIX: the interface flags carry the large-send flag, the driver passes a segment size and a checksum request in the descriptor, and an unmodelled device leaves TCP segments with checksums the receiver rejects. These are driver expectations observed against a device model, not silicon measurements; the field-by-field layout of the offload request is in the descriptor words ([Receive path](#receive-path) for the receive side). Software expectation.
- Receive checksum: the IRIX driver marks a TCP or UDP frame good only when both checksum fields in the first mbuf read `0xffff`, so the card reports its checksum verdict by leaving a checksum-result value in those fields. What a real card writes when it splits a frame by layer is unknown ([Five-buffer mode and header split](#receive-path)).
- Multicast filter: a mask-and-match table, not a hash. Polarity is unresolved because OpenBSD and Linux disagree ([Multicast](#multicast)).
- The unit has no hash or CRC algorithm visible to software beyond the Ethernet FCS.

## Revision differences

OpenBSD distinguishes the Xframe I ("Xena", PCI device `0x5831`) from the Xframe II ("Herc", the second product id in its table) at attach, with different PCI size constants, and programs a fixed XGXS transceiver setup table for the Xframe II only. The SGI card is an Xframe I; the Xframe II needs no support here. The PCI vendor and device ids of the SGI card are not carried by this import ([Product and PCI](#product-and-pci)). Unknown: the chip revision on the SGI adapter. A configuration dump would settle it.

## Errata and driver workarounds

- OpenBSD, taking it from Linux, writes a fixed sequence of GPIO control values (`0x0060000000000000` and following) to repair an unreadable MAC address on the Xframe I. The IRIX driver does the same EEPROM-device fix-up through `0x9f8` at every card start ([Bring-up: PHY and SerDes](#bring-up-phy-and-serdes)). Software expectation; why a card needs it is not stated.
- The IRIX driver writes the XAUI transmit-lane sync table at every start, with no state gating. Software expectation.
- No vendor errata sheet is held. Would be settled by Neterion's errata for the Xframe I (not held).

## Board wiring

The card is a PCI and PCI-X add-in card with no board-specific wiring in a host. Its interrupt is INTA on the slot it sits in; the SGI card's subsystem id and whether it carries an EEPROM that the IRIX driver relies on are unknown ([Product and PCI](#product-and-pci)). On the Origin 3000 and Origin 350 the card sits behind an XBridge or PIC with the byte-stream flag ([Byte order and DMA](#byte-order-and-dma)). The Origin 200 is not on the guide's supported list.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up: PHY and SerDes](#bring-up-phy-and-serdes) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [Receive path](#receive-path) |
| byte order | [Byte order and DMA](#byte-order-and-dma) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [What the IRIX driver waits on during `ifconfig up`](#what-the-irix-driver-waits-on-during-ifconfig-up) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Watchdog in the IRIX driver](#watchdog-in-the-irix-driver) and [What the contract rests on](#what-the-contract-rests-on) |
| pixel formats and arithmetic | Not applicable: a network controller moves frames and carries no pixel data |
| algorithms | [Algorithms](#algorithms) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## What is unknown

- The subsystem device ID of the SGI card.
- The level or pulse behaviour of each interrupt status in the silicon, and the clear rule for each.
- The offset of the PIC status word, and the bit number of `GEN_INTR_TXPIC`.
- Whether the INTx pin drops when the general mask is written, and whether status stays latched while masked. Settled by a pin capture across a mask write with a cause pending (see Interrupts).
- The meaning in time of the link-utilisation sample-period codes.
- The card's checksum and classification reporting and its placement of non-IP frame bodies in five-buffer mode.
- The scheduled-timer period.
- Whether the latch that drives the scheduled source clears on a read, a write, or both.
- The GPIO latch behaviour, its acknowledgement rule, and which source carries link indication to the IRIX driver.
- Whether MSI reaches the CPU through the Bridge.
- The split of the 16 DMA channels between transmit and receive.
- First-fragment classification and VLAN-tagged frame placement in five-buffer mode.
- How the card notices a refilled receive descriptor.
- The multicast mask polarity, given that the OpenBSD and Linux drivers disagree.
- The statistics block layout and byte order.
- The card's own placement of bytes under the IRIX byte-swapper value.
