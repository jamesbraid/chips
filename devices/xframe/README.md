# Neterion Xframe 10-Gigabit Ethernet controller

The Neterion Xframe (the Xframe I, formerly S2io) is a 10-gigabit Ethernet controller on PCI and PCI-X add-in cards. SGI sold one such card as its 10-Gigabit Ethernet Network Adapter, and its IRIX driver is called xg (the driver object is named `if_xg`, built on Neterion's hardware layer). Its register and layout constants are in [devices/xframe/registers.md](registers.md), generated from [devices/xframe/registers.toml](registers.toml). Each item there carries its grade and its source.

This page holds what the constants table cannot: the product boundary, the interrupt chain, link state, the receive path, the byte-order rules, the watchdog the IRIX driver runs, and what is still unknown.

## What the contract rests on

- **Public Linux and OpenBSD drivers** for the register names, the descriptor layout, the interrupt masks and the link-state test. Anything taken only from these is graded inferred, not established. The drivers show what software expects of the card. They do not prove what the silicon does.
- **The IRIX 6.5.30 xg driver object**, read by disassembly. It is the only Xframe driver in the IRIX 6.5.29 and 6.5.30 software sets examined here. Its install rule restricts it to the IP35 board class, and the IP27 kernel builds examined carry no Xframe driver. Its writes and its bring-up sequence are software expectations. The watchdog and the interrupt acknowledgement it implies are graded inferred, because the held analysis describes them as behaviour rather than as a read of the whole code path.
- **The SGI 10-Gigabit Ethernet Network Adapter User's Guide**, 007-4669-003. Printed page 1 lists the supported systems and printed page 2 gives the feature list, including the DMA channel count. Its register layout is not held. The Neterion programming manual is not held either.

Established is not a measurement. Where the held sources disagree, or stop short, this page says so and leaves the item unknown.

## Product and PCI

- The card is a PCI and PCI-X add-in card. The public drivers match it by device ID alone, with no platform check (inferred).
- The card is universal-voltage and PCI 2.3 compatible, so it can sit in a 5 V slot and negotiate conventional PCI (established for the universal 3.3 V and 5 V signalling and PCI 2.3 compliance by the guide, printed p. 2; the PCI-X negotiation is inferred from the drivers).
- The guide (007-4669-003, printed p. 1) lists these supported systems: Altix XE, Altix 4700, 450, 3000 and 350, Prism, Origin 350, Onyx 4 and 350, Origin 3000 with an IX or PX brick, Onyx 3000 and Tezro (established). Origin 200 and Origin 2000 are not on the list (established as an absence from that list).
- No IRIX source for the xg driver is held. The IRIX source trees held (6.5.5 and 6.5.7, 1999 and 2000) predate the card by years (the guide's first revision is dated May 2004, by the record of revision in 007-4669-003), and a name search finds no xg, Xframe or Neterion driver in them. So the contract cannot rest on IRIX source; it rests on the public drivers, the guide, and the driver object (established, from the object's disassembly).
- The IRIX xg driver object's probe table has two entries, each with vendor `0x17d5` and the subsystem pair `0x10a9`, `0x8020` stored after the device ID: device `0x5731` and device `0x5831` (established, from the table at the start of the object's data section). That pair is the subsystem IDs the driver expects. The routine that registers the driver reads only the vendor and device words (established). What the SGI card actually reports as its subsystem IDs is unknown; no held source shows a read of the card (see the bullet below and [What is unknown](#what-is-unknown)).
- PCI identity (inferred, from the public drivers; the constants table lists the vendor and the two device IDs as `PCI_VENDOR_NETERION`, `PCI_DEVICE_XFRAME_I` and `PCI_DEVICE_XFRAME_II`). Vendor `0x17d5`, Neterion (formerly S2io). Device `0x5831` is the Xframe I in its single-function form (Linux `PCI_DEVICE_ID_S2IO_UNI`, OpenBSD `PCI_PRODUCT_NETERION_XFRAME`); Linux also matches `0x5731` for the Xframe I's alternate (`WIN`) form. The Xframe II is `0x5832` (`0x5732` alternate). The SGI card's own device ID is not held, so `0x5831` is the expectation for an SGI Xframe I, not a read of one.
- Subsystem vendor `0x10a9` is SGI's public PCI vendor ID (Linux `PCI_VENDOR_ID_SGI`). That the SGI card reports it as its subsystem vendor, rather than a Neterion ID, is not established by any held source (unknown). A configuration-space dump of the card would settle it.

## Interrupts

**Delivery.** The OpenBSD driver uses legacy PCI INTx, one line at attach (inferred). The Linux driver supports INTA, MSI and MSI-X and defaults to MSI-X. The `XMSI_ADDRESS` register and its swap-enable bits carry the MSI setup (inferred). Whether MSI reaches the CPU through the Bridge is unknown: the IRIX driver is not seen to program `XMSI_ADDRESS` for delivery, so a guest run of the card with a Linux kernel that enables MSI on an Origin 350 or Onyx 350, or the Bridge or PIC specification's text on inbound PCI writes, would settle it.

**Level or pulse, and the clear rule.** Whether the card's INTx pin is a level that the card itself drops, or a pulse, is unknown, and the held sources do not measure it. The IRIX driver gives the guest-side sequence (established, from the whole interrupt routine of the 6.5.30 xg object):

1. On entry it takes its lock. If the interface is running it writes all ones to the general interrupt mask at offset `0x8` (masks every source).
2. It reads the general interrupt status at offset `0x0`. A zero value means the interrupt is not this card's, and it goes straight to step 5.
3. It acknowledges receive and transmit traffic by writing ones back to the two traffic status words (`0x8f0` receive, `0x8e0` transmit). If bit 30 of the general status is set (the public Linux header's `GEN_INTR_RXDMA`; established, the test at text offset `0x1ae24` of the 6.5.30 IP35 `if_xg.o`), it reads and writes back the error words at `0x1828` (the header's ring-controller errors, ECC among them) and `0x1840` (its PCI-X errors for the ring controller). A fatal error there leaves the card masked. The separate test of bit 63 (`GEN_INTR_TXPIC`, see below) leads to `TXPIC_INT_REG`.
4. It services the transmit and receive rings, at most two passes.
5. It writes zero to the general interrupt mask, which unmasks every source.

So a guest sees the pin go high, then (if the card drops the pin when its mask is set) low at step 1, and high again at step 5 if a cause is still pending. Whether the card does deassert on a mask write, and whether a status bit stays latched while masked, is established only (inferred). Nothing here shows the pin dropping on the traffic-status write alone. **Unknown**; it would be settled by a logic-analyser
or scope capture of the card's INTx# pin on a real card (or of the bridge's interrupt-pending bit) while software, with a cause
already latched in the general status, writes all ones to the general mask at `0x8`: the pin either drops within the write's
own bus cycle or stays asserted until the status bits are acknowledged. A second capture across the final write of zero to the
mask shows whether it re-asserts.

**The chain for the scheduled interrupt.** The IRIX driver arms a periodic timer, `SCHEDULED_INT_CTRL`, with its enable bit set. The timer raises an interrupt with no traffic and no link change. That interrupt reaches the processor through this chain (inferred):

1. The timer latches the source in the TXPIC leaf, `TXPIC_INT_REG`.
2. The TXPIC roll-up bit, `PIC_INT_TX`, reports it in the PIC interrupt status.
3. The general interrupt status bit `GEN_INTR_TXPIC` reports it to the host.

The driver unmasks the source by clearing the PIC mask and the TXPIC leaf mask. The public drivers enable a general mask word by writing zero to it, and the IRIX driver does the same at the end of every interrupt (see above). The general interrupt status is at offset `0x0` and the general mask at `0x8` (established, from the IRIX driver's accesses; the public Linux register header agrees). The PIC status word is at `0x800` and the PIC mask at `0x808` (inferred: the public Linux register block puts the status word 8 bytes before the mask, and the OpenBSD driver's PIC status offset matches; the IRIX driver is seen to access the mask, not the status word).

The public Linux header gives the general-status roll-up bit for the TXPIC leaf as `GEN_INTR_TXPIC` = s2BIT(0), which is bit 63, the same position as `PIC_INT_TX` in the PIC status word (inferred: public header only, not read from the IRIX driver). The GPIO sub-source rolls up into the same PIC status and mask words at bit 59 (`PIC_INT_GPIO`, s2BIT(4)), the TXPIC bit at 63 (inferred, Linux header).

The scheduled source does not touch the GPIO link source or the MAC link latch (inferred, from the IRIX driver's behaviour). It therefore keeps the watchdog fed without a carrier change.

**The period.** The IRIX driver computes the timer period at run time from the PCI bus speed. The public header marks the period as to-be-determined. The held sources do not give a value (unknown). The driver's parameter default is 500000 (see Driver defaults); the routine that writes the period (`xframe_enable_scheduled_interrupt` in the xg object, which writes the 64-bit control at `0x918` as two words with per-variant paths) takes it as an argument, and how that argument becomes the register field was not read. Reading that routine and its caller would settle it without hardware. The driver needs only an interrupt more often than its watchdog interval (inferred).

**Acknowledgement.** The public drivers read `TXPIC_INT_REG` to acknowledge the scheduled source. The IRIX driver reads `GENERAL_INT_STATUS`, then writes `TXPIC_INT_REG` without a read of that register in between (inferred, from the IRIX driver's behaviour). The value is `0x00000000_00200000`: a one in bit 21, the low word at `0x810` and zero at `0x814` (established, from the interrupt routine of the 6.5.30 IP35 kernel, taken when the general status reports the PIC block). A second routine, the driver's alarm and link service, reads `TXPIC_INT_REG` first and, when bit 21 is set, writes the value it read back to `0x810`, then checks the link state.

**Which TXPIC bit is the scheduled source (inferred).** No public header names it. The Linux header defines only PCI-X error bits in this leaf, and bit 21 of the low word (s2BIT(42)) is not among them. Bit 21 is the one bit of this leaf that either IRIX routine tests or acknowledges, and it is the driver that arms the scheduled timer, so bit 21 is the best reading of the scheduled source. Both IRIX acknowledgements write a one, so write-one-to-clear is the software expectation; whether a read also clears it is the device's contract, and it is unknown from these sources. A read of `TXPIC_INT_REG` on a card with the timer armed would settle both the bit and the clear rule.

## Watchdog in the IRIX driver

The IRIX driver keeps a software idle counter. Each interrupt entry clears it. A watchdog that re-arms every second adds to it, and when it reaches 15 the driver resets the card (inferred). An interface that is up but idle therefore needs an interrupt about every fifteen seconds, from any source. The driver does not unmask the TX and RX traffic interrupt sources, `TX_TRAFFIC_MASK` and `RX_TRAFFIC_MASK`, and their reset is all ones (inferred). The timer, not traffic, is the source that keeps the counter cleared.

## The IRIX driver's transmit gate and drop counters

From a behavioural reading of the shipped IRIX 6.5.x xg driver's transmit path (established; the reading carried no code and no symbol names):

- The transmit entry point gates every outbound frame on a readiness flag the driver keeps for itself, checked before the frame reaches the card's send queue or DMA rings. While the flag is not yet set, the driver logs one message, counts one output error, discards the whole pending output queue in one action, and returns without touching the device.
- Each bring-up trips this gate at most once: it guards the network stack's first chance to transmit, and address configuration typically fires an automatic first frame (for example a duplicate-address probe) before any user traffic exists. Every later transmit either clears the gate or never reaches it. So one output error at bring-up is expected IRIX behaviour that no device state causes (inferred, from the reading above; the reader did not trace the exact condition that sets the flag).
- Separately the driver keeps drop counters for an untrained link, for a full send queue and for a watchdog timeout. Each needs the gate to have passed already, or elapsed time, or accumulated traffic, so none of them can produce one synchronous drop at bring-up.
- Inferred: the readiness flag reflects the driver's own initialisation order completing, not a live read of a card register.

Unknown: whether the bring-up drop counter is the one `netstat -i` reports as the interface's output-error figure; which of the three counters, if any, feeds that figure during traffic; and the exact software condition that sets the flag. Would be settled by a read of the driver's counter bookkeeping, or by guest-side tracing of the transmit path. Neither `netstat -i` nor `netstat -m` surfaces any of the three counters.

## Link state

**The link-up test.** The link is up when the two adapter-status fault bits are both clear: remote fault, bit 57, and local fault, bit 56 (inferred). The OpenBSD driver marks the media active on this test. Its link-state interrupt re-enables the adapter only when the link is restored, on the same test. The Linux `LINK_IS_UP` macro is the same mask (inferred). The adapter-status word is at `0x108` (inferred: the public Linux register block and OpenBSD both put it there, and the IRIX start and stop routines read the pair of 32-bit words at `0x108` and `0x10c`). The fault bits sit in the upper half, the word at `0x10c`, where the IRIX link-start poll tests them.

**The GPIO link source.** The public Linux driver has link-up and link-down bits in the GPIO interrupt status. It writes that status when it sees both bits set (inferred). Whether a write clears those bits is not established. Which source carries link indication to the IRIX driver is not identified (unknown). The raw latch behaviour, whether status is kept while masked, and the GPIO acknowledgement rule are open (unknown).

The GPIO leaf layout comes from the public Linux header (inferred): the GPIO interrupt status is at `0x890` and its mask at `0x898`; link-down is bit 62 (s2BIT(1)) and link-up bit 61 (s2BIT(2)) in both, and the leaf rolls up into the PIC status word at bit 59. A link-up event thus travels GPIO status bit 61, PIC status bit 59, general status bit 63. No IRIX access to the GPIO status or mask words was found, so the layout is not checked against the IRIX driver.

**What the IRIX driver does with the GPIO leaf (established, from guest traces of the IRIX 6.5.30 driver).** A retained trace shows the interrupt routine reading the GPIO interrupt status, seeing link-up, and not writing the status back. That does not distinguish read-to-clear, automatic clearing or another acknowledgement. Linux writes the status when both link-up and link-down are set, which does not establish write-one-to-clear either. Separately, the driver writes the GPIO interrupt mask either as all ones or with only the top bit (the public header's s2BIT(0), named as the data-path error source) clear; it never clears the link-up or link-down mask bits, yet the driver reaches link-up. So the link indication it acts on need not arrive through a GPIO interrupt; the receive-MAC link source and the scheduled interrupt are the candidates, and which one carries it is not identified (unknown). In the first 64 register accesses of a cold bring-up the driver does only alternating 32-bit zero writes to the general interrupt mask at `+0` and `+4`; the driver does not read or write a GPIO leaf status register in that window. Zero is the enabling value the public drivers use, so the trace agrees with the public general-mask contract. It says nothing about whether the GPIO mask is effective in silicon, which the trace cannot test.

**The MAC latch.** Bit 32 of the MAC error register, `MAC_RMAC_ERR_REG`, latches a link-state change. The OpenBSD driver acknowledges it by writing one to the bit. When that interrupt source is unmasked, the driver's read is non-destructive (inferred).

**Re-writing the enable.** The IRIX driver may write `ADAPTER_EN` again while it is already set. It also reads the link latches during its periodic service (inferred, from the IRIX driver's behaviour). Neither action changes the link state by itself.

## Receive path

**Interrupt coalescing.** The card holds receive coalescing in the receive traffic interrupt (RTI) memory, a small indexed table written through three registers: command at `0x19b8`, data 1 at `0x19c0`, data 2 at `0x19c8`. The IRIX driver writes data 1 and data 2, then writes the command value `0x1010000` (strobe bit `0x10000`, table index in the low bits) to the upper word of the command register, and polls the strobe bit until it clears (established, from the driver's table-load routine).

- **Fields.** Data 1 holds the timer value in bits 60:32, bit 25 (always set by the IRIX driver) and bit 24, which the public Linux header names the timer auto-cancel enable (`RX_TIMER_AC_EN`) and the continuous-interrupt enable (`RX_TIMER_CI_EN`); the "range enable" and "utilisation-based enable" names are the IRIX driver's own parameter names and their match to the header's bits is not established (unknown; the table-load routine's per-bit use would settle it), and three utilisation ranges A, B and C at shifts 16, 8 and 0. Data 2 holds four 16-bit frame counts A, B, C and D, A in bits 63:48 down to D in bits 15:0 (established, from the table-load routine's field packing).
- **What a band means.** The card measures link utilisation, as a percentage of line rate, over a sample period and picks the band whose range holds the measurement: band A below range A, B below range B, C below range C, D above (inferred from the driver's field names and the Linux driver's use of the same table; the card's comparison is not read from a manual). The band's frame count is the number of received frames after which the card raises a receive interrupt without waiting for the timer. A larger count means fewer interrupts. A count of zero turns the count trigger off for that band and leaves only the timer (the shipped `xgcmd.options` file says a range is active when its count is non-zero; established for that documented behaviour, inferred for the silicon). The count is therefore a ceiling on interrupt delay by frames, as the timer is a ceiling by time. Neither imposes a minimum delay (inferred).
- **What "link utilisation" is.** It is the figure the card's MAC keeps in its link-utilisation register (offset `0x2170`, with the receive and transmit sample periods coded in 4-bit fields programmed by the driver from its `tmac_utils_period` and `rmac_utils_period` settings; the driver also writes `0xa00000` to it at card initialisation). The driver never reads the figure back. It only converts the configured percentage into frame counts. What the period codes mean in microseconds, and how the card rounds the percentage, is unknown.
- **Driver defaults** (established, from the parameter table in the driver's data section): receive ranges 1, 5 and 10 percent; receive frame counts 1, 32, 64 and 128; utilisation-based enable 0; receive timer 330; transmit ranges 8, 12 and 16 with counts 16, 32, 64 and 128 and timer 990; receive utilisation period 2 and transmit period 5; scheduled-interrupt timer 500000.
- **What the driver actually programs.** At card start and on every MTU change the driver recomputes the counts (established). The timer value is `rx_utilz_timer_val * K / 1000`, where K is `0x2038`, `0x30d8` or `0x40f0` for the three PCI bus speed classes; 330 gives 5485 for the third class. Count A is the configured A, which the driver then adapts: after each sample period of at least two system ticks, if fewer than 36 interrupts were taken it lowers count A by one (not below 1), otherwise it raises it by one (not above 16), and reloads the table. Counts B, C and D are computed from the period, not copied from the configuration: B is `T * rangeB * 1000 / (MTU * 10)`, C is `T * rangeC * 2000 / (MTU * 10)` and D is `T * P * 3000 / (MTU * 10)`, each at least 1, where T is `{6, 25, 102, 409, 819, 1600, 6600, 13100, 26600, 52400, 104900, 209700, 419400, 839900, 1700000}` indexed by the receive utilisation period, and P is 15 (30 for jumbo frames). At the default period 2 (T = 102) and MTU 1500 this gives counts 1, 34, 136 and 306 for ranges 1, 5 and 10 percent. For jumbo frames the driver doubles ranges B and C (an MTU 9000 case gives ranges 1, 10 and 20 and counts 1, 11, 45 and 102; arithmetic by hand, not a captured run).

**Ring refill.** Both public drivers refill a live receive ring by setting the descriptor's ownership bit in host memory. Neither writes a register to do it. Both acknowledge the receive traffic interrupt before the refill (inferred). How the card notices a refilled descriptor is not described in the held sources (unknown).

**Descriptors.** A transmit descriptor is four 64-bit words: control word 1, which holds the ownership bit, control word 2, the buffer address, and the host control word (inferred, from the public driver's layout). The Linux driver sets the ownership bit once on the first descriptor of a gather list, not on each one (inferred). A receive descriptor comes in one-, three- and five-buffer forms. Descriptor pages are 4 KB and chain to the next page by a physical pointer (inferred).

**A captured transmit control word.** The IRIX xg driver's transmit control word 1 for a single-segment 66-byte frame was the eight bytes `01 00 03 00 00 00 00 42`, which read as one big-endian 64-bit word is `0x0100030000000042`: ownership (bit 56) set, first-of-list and last-of-list (bits 41 and 40) set, buffer length 66 in the low 16 bits. The buffer-pointer word of the same descriptor decoded the same way is a valid XKPHYS address (`0xa8000000034e9c36`). Read little-endian the same bytes give ownership clear and a one-byte length, so the descriptor words are big-endian, consistent with the byte-swapper value in [Byte order and DMA](#byte-order-and-dma). Seen in a guest memory capture taken while the IRIX 6.5.30 driver transmitted; the bit positions are the public Linux header's. Rated established for the encoding of that one word, inferred for the positions as the card's contract. Roughly half of the later descriptors in a multi-descriptor list read back with their own ownership bit already clear: that matches the Linux driver's convention of setting ownership once on the first descriptor of a gather list (and nothing else is implied).

**DMA channels.** The guide says the card has 16 DMA channels, 8 for reading and 8 for writing (established, 007-4669-003 printed p. 2). The held sources do not say how reading and writing map onto the transmit and receive paths (unknown).

**Jumbo frames and the ring.** There is no separate jumbo ring. The IRIX driver keeps one receive ring by default (`rx_ring_num` default 1, up to 8) and, when the MTU is above 1500, switches that ring to the five-buffer form by setting ring mode 2 (`RING_MODE_5`) in the receive ring control register. For MTU 1500 or less it uses the one-buffer form (established, from the driver's configuration routine). A jumbo buffer is about 9746 bytes (an MTU of 9000 plus the buffers' fixed extras), taken from a 16 KB cluster.

**Five-buffer mode and header split.** A five-buffer descriptor is 64 bytes: the control word holding the buffer 3 and 4 sizes and the host index comes first, then the ownership and status word, then one control word with all three of the buffer 0, 1 and 2 sizes (OpenBSD gives them bits 63:48, 47:32 and 31:16; Linux's three-buffer macros give buffer 0 only bits 55:48), then five buffer pointers (inferred, from the OpenBSD and Linux layouts; the IRIX driver builds the same words). The IRIX driver posts a jumbo receive buffer as follows (established, from the driver's buffer-posting routine):

| Buffer | Size | Where it points |
|---|---|---|
| 0 | 14 bytes | start of the first mbuf (the Ethernet header) |
| 1 | 128 bytes | the same mbuf, 14 bytes in (room for IP and TCP or UDP headers) |
| 2 | payload mbuf length minus 8 | the second mbuf |
| 3 | 4 bytes | end of the payload mbuf |
| 4 | 4 bytes | end of the payload mbuf, after buffer 3 |

The card splits by protocol layer: link header into buffer 0, the network and transport headers into buffer 1, and the rest of the frame into buffer 2 and, if it overflows, buffers 3 and 4 (inferred; the IRIX posting matches this, and the Linux driver reassembles a frame as buffer 0 followed by buffer 2 with buffer 1 left unused in its three-buffer mode). The host decides which frame it has by reading the classification bits in the receive descriptor's first control word, an eight-bit field in bits 39:32 of that word: `0x80` VLAN-tagged, `0x10` IPv4, `0x08` IPv6, `0x04` IP fragment, `0x02` TCP, `0x01` UDP, and the transfer code in bits 51:48 (the public Linux header's `s2BIT(12)` to `s2BIT(15)`; the layer-3 and layer-4 checksum fields are bits 31:16 and 15:0). The IRIX reads are established; the bit positions are inferred from the public header and the card's use of them is inferred. The two checksum fields hold `0xffff` for a good checksum.

How the IRIX driver treats a received frame (established, from its completion and mbuf-building routines):

- **TCP or UDP over IPv4.** The driver reads the IP header, including the fragment field and the UDP checksum field, from the first mbuf, so the headers must be in buffers 0 and 1. It marks the frame checksum-good only when both checksum fields read `0xffff`. A TCP or UDP frame that is not marked good is passed up with an error status and is then dropped by the Ethernet input code unless a packet filter is listening. That is what makes every TCP segment disappear when a model leaves the checksum fields at a value other than `0xffff`.
- **Non-IP frames, such as ARP.** The driver does not look for headers in buffer 1. It pulls up to 144 bytes from the payload mbuf into the first mbuf, and frees the payload mbuf if that empties it. It accepts a payload length of zero. The length of the first mbuf is the sum of the buffer 0 and 1 sizes, and the payload mbuf's length is the sum of the sizes of buffers 2, 3 and 4 (inferred from the length arithmetic). IRIX does not show whether the card puts such a frame's body after the 14-byte header into buffer 1 or into buffer 2, and either lands correctly because of the pull-up, so the real placement is unknown.
- **Any frame the card classifies as IPv4, not only TCP or UDP (established).** The IRIX 6.5.30 driver expects the IP header (options included) in buffer 1 for every frame whose classification says IPv4, and a recognised TCP or UDP header after it. A guest was seen to drop every ICMP echo reply before IP input when the IPv4 classification and the L3 checksum verdict were reported with buffer 1 empty. What a real card puts in buffer 1 for an ICMP frame is inferred from the layer-split design, not seen.
- **Fragments and short frames (inferred; no guest run or manual covers them).** An IPv4 fragment carries its IP header in buffer 1 and the fragment payload in buffer 2, with no TCP or UDP bit and no L4 checksum verdict. A first fragment does hold a complete transport header, and the public driver trusts a transport classification only when the fragment bit is clear, which suggests the chip may classify one; what the chip reports and places for a first fragment is unknown. A TCP or UDP frame too short for its transport header: IP header only, no TCP or UDP bit (inferred from the same rule). A VLAN-tagged frame: the public driver's VLAN bit shows the chip recognises a tag, but where an 18-byte header goes against IRIX's 14-byte buffer 0 is unknown.
- **Completion counts of the overflow buffers (inferred).** Buffers 3 and 4 are posted with sizes in the low two 16-bit fields of the descriptor's first control word, beneath a driver bookkeeping value in the upper half. The IRIX driver computes the frame length by adding the delivered byte counts of buffers 0 to 4, so the card must write each overflow buffer's delivered count back into the field its posted size occupied (zero when unused) and leave the driver's upper half alone: an unchanged posted size would add up to a frame longer than the wire frame, which the driver rejects as an input error. Inferred from the posted layout and the driver's length arithmetic; no document states it. Would be settled by the Neterion programming manual or a capture of a completed five-buffer descriptor from a real card.
- **What the real card reports in five-buffer mode** for the checksum fields and the classification bits of a frame that is split by layer is unknown. Only a capture from the card would settle it.

Ring mode 0 is the one-buffer form. Ring mode 1 is the three-buffer form, which the IRIX driver does not select (inferred).

One placement is still unknown: where a VLAN-tagged frame's header goes. The IRIX driver tests the VLAN bit but the held sources do not say whether the card's layer split moves an 18-byte header into the 14-byte first buffer (unknown).

## Bring-up: PHY and SerDes

Card start-up runs the same fixed sequence whatever the media, speed or MTU (established, from the whole start-up routine of the 6.5.30 xg object):

1. Software reset through the reset register at `0x100`, then a 0.5 s busy-wait.
2. The byte-swapper writes described below.
3. An EEPROM-device fix-up through the GPIO control register at `0x9f8`: a series of writes (`0x600000`, `0x606000`, `0x406000`, then `0x6000`) with 1 ms waits.
4. A XAUI transmit-lane sync through the DTX control register at `0x9e8` and the MDIO control register at `0x9e0`: the same list of lane address and data writes as the Linux driver's DTX setup table (address words `0x8000` to `0x8005` with `0x0515` in the low half, data `0xD93500E4`, `0x001E00E4`, `0xF21000E4`, `0xB20000E4`, `0xF20000E4` with `0xE0` between), then a short MDIO sequence ending in `0xc0010100`, each write followed by a 100 microsecond wait.
5. Link start: the driver sets the adapter-enable bit and polls the adapter status fault bits (mask `0x3000000` on the word at `0x10c`, the upper half of the status register) in 1 ms steps for a bounded count, waits 0.75 s on success, then calls its interrupt-enable routine with `0x7ff`. Which register that value reaches was not recorded (the general mask enables with zero, so it is not a plain write of `0x7ff` there); reading that routine would settle it.

Word order on this page: a 64-bit register is two 32-bit words, the low half (bits 31:0) at the register's offset and the high half (bits 63:32) at offset plus 4, the order the IRIX driver uses for its byte-swapper stores at `0x908` and `0x90c`. So the word at `0x10c` holds bits 63:32 of the status at `0x108`, and mask `0x3000000` on it is bits 57 and 56, the two fault bits. Whether the card itself presents the halves in that order is unknown (see Byte order and DMA); a read of `0x108` and `0x10c` with the link up and down would show which word changes.

Steps 3 and 4 are not conditional on the interface state, link state or configuration. The only state-dependent MDIO use is a PMA loopback request, made when the loopback flag is set. The driver polls and busy-waits throughout; the xg object contains no sleep that waits for an interrupt, so a guest that hangs at `ifconfig up` is not waiting for a completion interrupt in this driver. What the card does internally during steps 3 and 4, and whether the fixed 100 microsecond waits are long enough on silicon, is unknown.

## Multicast

The receive MAC-address match table has 64 entries on the Xframe I and 256 on the Xframe II (inferred: the public Linux header's `S2IO_XENA_MAX_MC_ADDRESSES` and `S2IO_HERC_MAX_MC_ADDRESSES`; the OpenBSD driver stops at `MAX_MCAST_ADDR`). On the Xframe I the Linux driver uses entries 0 to 15 for unicast addresses, entry 0 being the card's own address, and entries 16 to 63 for multicast, with all-multicast placed in the last entry. The vendor programming manual would give the count for the silicon; it is not held.

This page reads the mask the way the public Linux `s2io` driver uses it: a clear mask bit means the address bit must match, and a set bit means it is not checked (inferred; the manual is not held). Linux is the vendor's own driver (its file header names Neterion and, after the acquisition, Exar). It writes mask 0 for each exact-match entry, which with that polarity means every bit must match, and for all-multicast it writes the match address `0x010203040506` with mask `0xfeffffffffff`, which checks only the group bit (bit 40 of the address) and so matches any multicast frame. Under the opposite polarity, mask 0 would make every exact entry match every frame and the all-multicast pair would match one specific address.

The OpenBSD driver writes masks that fit the other polarity: an all-ones mask for an exact join and for the broadcast fill of unused entries (`0xffffffffffff0000` with an all-ones mask), which is exact match only if a set bit means "must match". Its all-multicast pair (address `0x8000...`, mask `0xf000...`) fits neither polarity. So the two public drivers disagree, and this page follows Linux. Treat the polarity as unknown, with Linux as the working reading. A frame-match test would settle it: program one entry with mask 0 and another with all-ones mask, then send a frame that differs from the address.

For a driver that follows OpenBSD's masks, the Linux polarity makes every OpenBSD entry match every frame, so such a guest would receive all traffic and filter in software.

## Byte order and DMA

**What the IRIX driver asks for.** It makes one DMA mapping with byte-stream, 64-bit, data and fixed flags, and takes every ring, descriptor, statistics and frame address from it (established, from the driver object's disassembly). Descriptors and frames both ask for byte-stream order. On a PIC or XBridge the byte-stream flag is bit 55 of the 64-bit address. On a Bridge it is bit 19 of the slot (established, from the same disassembly). The Bridge's own per-device swap control is in [the DMA windows section of the bridge family page](../bridge/family.md#dma-windows).

The driver writes receive and transmit descriptors as big-endian 64-bit words (established, from the same disassembly).

**Byte-swapper control.** The driver writes all ones to both halves of the byte-swapper control. It then writes `0xabffbfff` to the low word at offset `0x908` and `0xffffeaff` to the high word at offset `0x90c` (established, from disassembly). It checks the byte-swapper diagnostic against `0x0123456789abcdef` (established, from disassembly).

The same routine also checks the swapper's scratch: it reads back the byte-swapper diagnostic and the `XMSI_ADDRESS` scratch against `0x0123456789abcdef`, comparing the low half at the register's offset and the high half at the offset plus 4 (established, from disassembly). Which 32-bit cycle the card takes as its high half is a property of the Bridge's PIO path and was not traced.

Read as one 64-bit value, the written words give `0xffffeaff_abffbfff` (inferred, from the driver's convention). With the OpenBSD driver's bit names (a cross-check, not IRIX evidence), every flip-enable bit is set, and the swap-enable bits `PIF_R_SE`, `PIF_W_SE`, `TxP_SE` and `XMSI_SE` are set. The swap-enable bits `TxD_R_SE`, `TxD_W_SE`, `TxF_R_SE`, `RxD_R_SE`, `RxD_W_SE`, `RxF_W_SE` and `STATS_SE` are clear (inferred).

Under the IRIX value the card's descriptor and frame swap enables are clear, and the Bridge supplies a byte stream. Which 32-bit cycle the card treats as the high half is unknown. The card's own placement of bytes under this value is unknown too. The public Linux driver says the card reads descriptors as big-endian by default, and that is the basis for the statement that it reads big-endian descriptors and byte-ordered frames (inferred). No held hardware document confirms it.

**Statistics.** The block's full layout and byte order are not in the held sources (the Neterion programming manual would settle them; not held). What the IRIX diagnostic tool shows (established): `xgcmd get_all_stats` prints 104 MAC counters in the public driver's struct order with the fields inside each 64-bit word shown reversed, reads the transmit frame count from the first word (offset `0x000`) and the receive valid-frame count from offset `0x060`, and finds frame counts in the first 32-bit halves of those words, not in the octet fields the public struct declares beside them (inferred: only that arrangement made the tool's labels agree with the driver's own interface counts in a guest run). At bring-up the transmit ring's send and completion indices are equal, and the send index equals the driver's successful-transmit count and the block's transmit frame count. The overflow words at `0x218` and `0x260` need over 4 GiB of counted traffic, so their half order is unknown.

**Statistics DMA.** The card writes the statistics block to host memory on its own. The registers are `STAT_ADDR` at `0x9d8`, the block's 64-bit bus address, and `STAT_CFG` at `0x9d0` (inferred from the public Linux header, whose register block puts them there). In `STAT_CFG` bit 63 enables updates, bit 62 makes the update a single pass, and the low 32 bits are the update period in clicks, `0x208d5` clicks per `PER_SEC` in the header; what a click is in time is unknown (the header's own name suggests a second, which does not fit a count of about 133 thousand, so the unit is not trusted). The IRIX driver stores the block address, low word at `0x9d8` and high word at `0x9dc`, at card initialisation, then writes `STAT_CFG` as the enable bit plus a configured period, or zero when its periodic-statistics parameter is off. For a one-time refresh it writes `0xc000000000000001`: enable, single pass, period 1 (established, from the IP35 6.5.30 kernel's statistics refresh routines). The Linux driver does the same with a period of 10 clicks.

The block has its own swap controls in the byte-swapper register, `STATS_FE` at bit 15 and `STATS_SE` at bit 14 (inferred; Linux and OpenBSD agree). The IRIX value `0xffffeaff_abffbfff` sets `STATS_FE` and leaves `STATS_SE` clear (read from the stores in the IRIX attach routine, the low word at `0x908`). The Linux driver sets both on every host. So with the IRIX value the block is expected in the descriptor byte order, big-endian per 64-bit word; what flip-enable alone does to the block, with swap-enable clear, is unknown. A counted frame written by a real card and read back in host memory would settle it.

## What the IRIX driver waits on during `ifconfig up`

Asked after a model run in which `ifconfig up` never returned following PHY, SerDes and steering-memory register traffic. Read
from the IRIX 6.5.30 IP35 kernel image, where the driver's routines are linked in (the standalone driver object is identical
for the routines compared); **established** for what each routine does, **unknown** for the cause of the hang.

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
  byte-swapper check and after the steering writes, with no branch in `halInitNic` skipping them (**established**, whole-routine
  read of `halInitNic`, `_hal_fix_eeprom_device_init` and `_hal_fix_xaui_tx_lanes_sync` in the 6.5.30 xg object). The branches
  inside those routines compare the register address against the flush-after-store list or test loop counters; none reads
  media, speed, MTU or link state. Only `halStartNic` has a state-dependent branch near this traffic, one flag test around the
  PMA loopback pair. Its own GPIO (`0x9f8`) accesses were not traced for gating. The model's busy loop that writes the general
  interrupt mask and reads it back (offset `0x008`) was not matched to a routine in the chain. **Unknown**; it would be settled
  by a stack sample of the stuck CPU in the live guest, which names the loop's routine, then reading that routine's exit test.

A one-processor guest was seen to stall in `ifconfig up` with the link-up interrupt pending and never acknowledged afterwards. **Inferred**, not traced to a stack sample: the driver's base-level bring-up spin keeps the only processor from running the interrupt thread it waits on, which is a scheduling property of the driver and not a device defect. A stack sample of the stuck processor naming the spin routine would settle it.

## Reset values

Unknown for every register except what the drivers write first. Two public hints are not reset values. The Linux driver comments that the device is big-endian by default and reads the byte-swapper feedback register first, writing swapper values only when the read is wrong (inferred: the swapper resets to a value that lets a big-endian host read the feedback pattern correctly, not necessarily to zero). The Linux header's `RMAC_MAX_PYLD_LEN_DEF` of 1500 is the driver's default payload limit, not a documented reset. The rest: software reset is a write to the reset register at `0x100` followed by a 0.5 s wait ([Bring-up: PHY and SerDes](#bring-up-phy-and-serdes)), and the general interrupt mask is written zero at the end of each interrupt ([Interrupts](#interrupts)). Would be settled by the Neterion programming manual (not held; the Library has the SGI user's guide and the PCI specifications only) or a read of the registers on a card before the driver writes them.

## Error behaviour

- On general-status bit 30 the IRIX handler reads the receive ring controller's error words, ECC errors among them, and leaves the card masked on a fatal one ([Interrupts](#interrupts)). Established, from the IRIX object; the error-bit names are the public Linux header's (inferred).
- A transmit descriptor completes with a transfer code, and the receive descriptor's status carries checksum and classification bits; no shipped capture shows a non-zero transfer code, and what the silicon reports for each failure is unknown ([Receive path](#receive-path)).
- The watchdog resets the card after about fifteen seconds without any interrupt ([Watchdog in the IRIX driver](#watchdog-in-the-irix-driver)).
- Unknown: the layout of error and drop counters in the statistics block. The programming manual would settle it.

## Algorithms

- What IRIX leaves to the card, and what it does not (established). IRIX computes the ICMP and ARP checksums in software, so ping, address resolution and even fragmented pings work on a card that offloads nothing. Only TCP segments rely on the card's checksum insertion. A zero UDP checksum is legal and means none, so UDP can pass without insertion working at all. At start-up the interface flags carry the large-send flag (`L2TCPSEG`). With an MTU of 1500, a capture of the transmit path showed IRIX handing the card TCP data as 2920-byte aggregates, two maximum segments under one set of headers, with checksums computed over that aggregate length. What is observed is that IRIX sets the large-send bit and passes a segment size and buffer sizes, and that segmenting to them makes a transfer complete; the per-segment header rewriting is the standard reading of the field, not something seen in silicon.
- Transmit checksum insertion and transmit segmentation are requested by IRIX: the interface flags carry the large-send flag, the driver passes a segment size and a checksum request in the descriptor, and an unmodelled device leaves TCP segments with checksums the receiver rejects. These are driver expectations observed against a device model, not silicon measurements; the field-by-field layout of the offload request is in the descriptor words ([Receive path](#receive-path) for the receive side). Established.
- Receive checksum: the IRIX driver marks a TCP or UDP frame good only when both checksum fields in the first mbuf read `0xffff`, so the card reports its checksum verdict by leaving a checksum-result value in those fields. What a real card writes when it splits a frame by layer is unknown ([Five-buffer mode and header split](#receive-path)).
- Multicast filter: a mask-and-match table, not a hash. Polarity is inferred from the vendor-written Linux driver, and OpenBSD disagrees ([Multicast](#multicast)).
- The unit has no hash or CRC algorithm visible to software beyond the Ethernet FCS.

## Revision differences

OpenBSD distinguishes the Xframe I ("Xena", PCI device `0x5831`) from the Xframe II ("Herc", the second product id in its table) at attach, with different PCI size constants, and programs a fixed XGXS transceiver setup table for the Xframe II only. The SGI card is an Xframe I; the Xframe II needs no support here. The SGI card's own device ID is not held; the IRIX probe table names `0x5731` and `0x5831` ([Product and PCI](#product-and-pci)). Unknown: the chip revision on the SGI adapter. A configuration dump would settle it.

## Errata and driver workarounds

- OpenBSD, taking it from Linux, writes a fixed sequence of GPIO control values (`0x0060000000000000` and following) to repair an unreadable MAC address on the Xframe I. The IRIX driver does the same EEPROM-device fix-up through `0x9f8` at every card start ([Bring-up: PHY and SerDes](#bring-up-phy-and-serdes)). Established; why a card needs it is not stated.
- The IRIX driver writes the XAUI transmit-lane sync table at every start, with no state gating. Established.
- No vendor errata sheet is held. Would be settled by Neterion's errata for the Xframe I (not held).

## Public-driver symbol citations

Names the public drivers use for facts stated elsewhere on this page (established, public OpenBSD `if_xgereg.h` and `if_xge.c`, Linux `s2io` and `s2io-regs.h`).

- **Link-up test.** OpenBSD `xge_ifmedia_status` marks the media `IFM_ACTIVE` exactly when `(reg & (RMAC_REMOTE_FAULT|RMAC_LOCAL_FAULT)) == 0`. `RMAC_REMOTE_FAULT` is `1ULL<<57` and `RMAC_LOCAL_FAULT` is `1ULL<<56` in `if_xgereg.h` (Linux `s2io-regs.h` `s2BIT(6)` and `s2BIT(7)`). `xge_intr` re-enables the adapter on a link-state-change interrupt only if the link is restored, on the same test. Linux `LINK_IS_UP` is the identical mask.
- **Scheduled interrupt chain.** The roll-up runs through the TXPIC leaf (`TXPIC_INT_REG`, `0x810`) and `PIC_INT_STATUS`'s `PIC_INT_TX` (`s2BIT(0)`) into `GENERAL_INT_STATUS`'s `GEN_INTR_TXPIC`. `SCHEDULED_INT_CTRL`'s `SCHED_INT_CTRL_TIMER_EN` is `s2BIT(0)`. `s2io-regs.h` marks `SCHED_INT_PERIOD` as TBD, so the period field is not defined by a public header.
- **Interrupt delivery.** OpenBSD uses legacy INTx through `pci_intr_map` and `pci_intr_establish`, one line in `xge_attach`. Linux `s2io` supports INTA, MSI and MSI-X, MSI-X by default, with `XMSI_ADDRESS` and the `XMSI` swap-enable bits as the MSI plumbing.
- **Multicast masks.** The citations behind the mask reading are `RMAC_ADDR_DATA1_MEM` and `IFF_ALLMULTI` in Linux, and OpenBSD's `0x8000...` and `0xF000...` all-multicast sentinels.
- **Five-buffer receive.** Ring-mode value 2 in `PRC_CTRL` is `RING_MODE_5` (`RING_MODE_1`, `RING_MODE_3` and `RING_MODE_5` encode 0, 1 and 2); the two-buffer split is `RXD_MODE_3B`; the classification bits are `PROTO_IPV4`, `PROTO_IP_FRAG`, `RXD_FRAME_IP_FRAG` and `RXD_FRAME_VLAN_TAG`.

## Board wiring

The card is a PCI and PCI-X add-in card with no board-specific wiring in a host. Its interrupt is INTA on the slot it sits in; the SGI card's subsystem id and whether it carries an EEPROM that the IRIX driver relies on are unknown ([Product and PCI](#product-and-pci)). On the Origin 3000 and Origin 350 the card sits behind an XBridge or PIC with the byte-stream flag ([Byte order and DMA](#byte-order-and-dma)). The Origin 200 is not on the guide's supported list.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers](registers.md) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up: PHY and SerDes](#bring-up-phy-and-serdes) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [Receive path](#receive-path), including the captured transmit control word and the overflow-buffer completion counts |
| byte order | [Byte order and DMA](#byte-order-and-dma) |
| error behaviour | [Error behaviour](#error-behaviour) and [the IRIX driver's transmit gate and drop counters](#the-irix-drivers-transmit-gate-and-drop-counters) |
| timing and ordering | [What the IRIX driver waits on during `ifconfig up`](#what-the-irix-driver-waits-on-during-ifconfig-up) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Watchdog in the IRIX driver](#watchdog-in-the-irix-driver), [the transmit gate](#the-irix-drivers-transmit-gate-and-drop-counters) and [What the contract rests on](#what-the-contract-rests-on) |
| pixel formats and arithmetic | Not applicable: a network controller moves frames and carries no pixel data |
| algorithms | [Algorithms](#algorithms) |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## What is unknown

- The subsystem device ID of the SGI card as the card reports it: `0x8020` is only the driver table's value (see Product and PCI). A configuration-space dump of the card would settle it.
- The level or pulse behaviour of each interrupt status in the silicon, and the clear rule for each.
- The scheduled source's bit in `TXPIC_INT_REG` (bit 21 is the best reading, from the IRIX acknowledgement) and whether a read clears it.
- Which of the IRIX driver's three transmit drop counters feeds the output-error figure, what sets the driver's readiness flag, and the half order of the statistics overflow words at `0x218` and `0x260`.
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
- The multicast mask polarity (Linux's reading is used; OpenBSD's masks fit the opposite one). Settled by the frame-match test under Multicast.
- The statistics block's unit of the update period, and what flip-enable without swap-enable does to it.
- Whether the SGI card reports `0x10a9` as its subsystem vendor.
- The statistics block layout and byte order.
- The card's own placement of bytes under the IRIX byte-swapper value.

## Cold read

Last read at c00fd4a6e64b on 2026-12-24: 5 gaps fixed, 6 hardware-only, 18 model approximations listed below.

- Scheduled-timer source is TXPIC bit 59; the page's best reading is bit 21.
- Scheduled period fixed at 2 s; the page leaves the period unknown.
- INTx line is level-sensitive and drops on a GENERAL mask write; the page leaves both unknown.
- TXPIC latch clears on read and on write; the page leaves the clear rule unknown.
- Reset values set masks to all ones and RMAC_MAX_PYLD_LEN to 1500; the page leaves every reset unknown.
- Link-up sets GPIO bit 61 and the MAC latch (link-down sets bit 62); the page does not know which source carries link.
- A read of the MAC latch clears it while its mask is set; the page is silent on masked reads.
- Multicast mask polarity follows Linux; the page leaves polarity unknown.
- Statistics period takes `0x208d5` clicks as one second and clamps the periodic refresh to 100 ms to 10 s; the page leaves the unit unknown.
- Setting only one of the flip and swap bits 15 and 14 (as the IRIX value does) logs unimplemented and the swap bit alone picks the byte order; the page leaves flip-without-swap unknown.
- Frames are byte-stream unless the frame swap bits are set; the page leaves the card's byte placement unknown.
- Coalescing timer tick is 481 ns; the page gives no timer unit.
- Five-buffer receive puts every IPv4 header in buffer 1, and tagged or unparsed frames in buffers 0 and 2; the page calls both inferred or unknown.
- First fragments get no transport bit or verdict, and a zero UDP checksum gets no verdict; the page leaves both unknown.
- Transmit completions never report failure, and failed receives use transfer codes 2 and 7; the page leaves failure reporting unknown.
- Segmentation rewrites each segment's headers and checksums; the page leaves the silicon's rewrite unknown.
- Receive refill is found by polling every 5 ms; the page leaves the refill notice unknown.
- XGXS, MDIO, GPIO control and DTX registers read zero and drop writes; the page leaves their internal effect unknown.

Hardware-only items (6): INTx pin behaviour across a mask write; scheduled-source read-clear; the card's subsystem ID and revision from a configuration dump; the five-buffer checksum and classification a real card reports; the statistics block's byte order as the card writes it; reset values read before the driver writes.
