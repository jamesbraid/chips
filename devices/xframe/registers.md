<!-- generated from devices/xframe/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 a01e9e338822f729011daeeb677b3ea260de5b12fad2106d6d9a590292a71676 -->

# Neterion Xframe 10-Gigabit Ethernet controller (SGI 10-Gigabit Ethernet card), the offsets, bits and layouts the held sources establish

The Neterion (formerly S2io) Xframe 10-gigabit Ethernet controller on the SGI 10-Gigabit Ethernet card. Grades say how each item was derived: established means the IRIX xg driver object states it on disassembly, or the card manual gives it; inferred means a software expectation taken from a public Linux or OpenBSD driver, from the IRIX driver's behaviour, or from a card manual value the manual does not put in a register table; unknown means no held source settles the value. The offsets here are the register names the public drivers use, so they are software expectations of the card, not measured silicon behaviour. Reset values are not held anywhere in these sources, so each register's reset is unknown. The prose page holds the interrupt chain, link state, receive path and open questions.

Unit `xframe`, macro prefix `XFRAME`.
Default source: Linux s2io driver.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `ADAPTER_STATUS_RMAC_LOCAL_FAULT` | 0x100000000000000 | inferred | OpenBSD xge driver (RMAC_LOCAL_FAULT); Linux s2io driver (s2BIT(7)) | Local-fault bit of the adapter status word, bit 56. The link is up when this bit and the remote-fault bit are both clear. |
| `ADAPTER_STATUS_RMAC_REMOTE_FAULT` | 0x200000000000000 | inferred | OpenBSD xge driver (RMAC_REMOTE_FAULT); Linux s2io driver (s2BIT(6)) | Remote-fault bit of the adapter status word, bit 57. The link is up when this bit and the local-fault bit are both clear. |
| `DESCRIPTOR_PAGE_BYTES` | 0x1000 | inferred | Linux s2io driver (descriptor pages) | Size of one descriptor page. Pages chain to the next page by a physical pointer. |
| `DMA_CHANNELS` | 0x10 | established |  | Total DMA channels the guide gives: 16, eight for reading and eight for writing. The guide says reading and writing, not transmit and receive, so how the channels map onto the card's transmit and receive paths is unknown. |
| `DTX_CONTROL_OFFSET` | 0x9e8 | established | IRIX xg driver object (card initialisation, disassembly); Linux s2io driver | DTX control, written in the fixed XAUI transmit-lane setup sequence at every card start. |
| `GENERAL_INT_MASK_ENABLE` | 0x0 | inferred | Linux s2io driver (general interrupt mask enable value) | Value that enables a GENERAL interrupt mask word. The public driver writes zero to enable. The offset of the general mask is not in the held sources. |
| `GENERAL_INT_MASK_OFFSET` | 0x8 | established | IRIX xg driver object (interrupt routine, disassembly); Linux s2io driver | Offset of the general interrupt mask. The IRIX driver writes all ones on interrupt entry and zero at exit. |
| `GENERAL_INT_STATUS_OFFSET` | 0x0 | established | IRIX xg driver object (interrupt routine, disassembly); Linux s2io driver | Offset of the general interrupt status. The IRIX interrupt routine reads it first and treats zero as not this card's interrupt. |
| `GPIO_CONTROL_OFFSET` | 0x9f8 | established | IRIX xg driver object (card initialisation, disassembly); Linux s2io driver | GPIO control, written at every card start (0x600000, 0x606000, 0x406000, 0x6000) with 1 ms waits. |
| `MAC_LINK_UTIL_OFFSET` | 0x2170 | established | IRIX xg driver object (card initialisation and utilisation setup, disassembly) | MAC link-utilisation control. The IRIX driver writes 0xa00000 at card initialisation and the receive and transmit sample-period codes later. The meaning of the period codes is unknown. |
| `MAC_RMAC_ERR_REG_OFFSET` | 0x2028 | inferred | OpenBSD xge driver (MAC error register and its acknowledgement) | Offset of the MAC-block error register. Bit 32 is the link-state-change latch. |
| `MAC_RMAC_LINK_STATE_CHANGE` | 0x100000000 | inferred | OpenBSD xge driver (MAC error register and its acknowledgement) | Link-state-change latch, bit 32 of the MAC error register. The OpenBSD driver acknowledges it by writing one to the bit. |
| `MDIO_CONTROL_OFFSET` | 0x9e0 | established | IRIX xg driver object (card initialisation, disassembly); Linux s2io driver | MDIO control, written in the fixed start-up sequence ending in 0xc0010100, and used for the PMA loopback request. |
| `PIC_INT_MASK_OFFSET` | 0x808 | inferred | Linux s2io driver; IRIX xg driver object (disassembly) | Offset of the PIC interrupt mask. Clearing the TXPIC roll-up bit unmasks the scheduled-interrupt source. |
| `PIC_INT_TX` | 0x8000000000000000 | inferred | Linux s2io driver (PIC_INT_TX) | TXPIC roll-up bit in the PIC interrupt status and mask words, bit 63 (s2BIT(0)). The offset of the status word is not in the held sources. |
| `RING_MODE_1` | 0x0 | inferred | Linux s2io driver (ring mode values) | Ring-mode field value for one-buffer receive descriptors in the receive ring control register. |
| `RING_MODE_3` | 0x1 | inferred | Linux s2io driver (ring mode values) | Ring-mode field value for the three-buffer receive descriptor form. The IRIX driver does not select it for jumbo frames. |
| `RING_MODE_5` | 0x2 | inferred | Linux s2io driver (ring mode values) | Ring-mode field value for five-buffer receive descriptors. The IRIX driver selects it when the MTU is set to jumbo size. |
| `RTI_COMMAND_MEM_OFFSET` | 0x19b8 | established | IRIX xg driver object (receive coalescing table load, disassembly) | Command register of the receive traffic interrupt table. The IRIX driver writes the value 0x1010000 to the upper word of the command register after loading the data registers, then polls strobe bit 0x10000 until it clears. |
| `RTI_DATA1_MEM_OFFSET` | 0x19c0 | established | IRIX xg driver object (receive coalescing table load, disassembly) | Data 1 of the receive traffic interrupt table: timer value in bits 60:32, range enable bit 25, utilisation-based enable bit 24, ranges A, B and C at bit shifts 16, 8 and 0. |
| `RTI_DATA2_MEM_OFFSET` | 0x19c8 | established | IRIX xg driver object (receive coalescing table load, disassembly) | Data 2 of the receive traffic interrupt table: four 16-bit frame counts, A in bits 63:48, B in 47:32, C in 31:16, D in 15:0. |
| `RXD_FIVE_BUFFER_BYTES` | 0x40 | inferred | Linux s2io driver (receive descriptor layout) | Size in bytes of a five-buffer receive descriptor. |
| `RXD_FIVE_BUFFER_CONTROL_WORDS` | 0x3 | inferred | Linux s2io driver (receive descriptor layout) | Control words in a five-buffer receive descriptor. |
| `RXD_FIVE_BUFFER_POINTERS` | 0x5 | inferred | Linux s2io driver (receive descriptor layout) | Buffer pointers in a five-buffer receive descriptor. |
| `RX_COALESCE_COUNT_A_MAX` | 0x10 | established | IRIX xg driver object (interrupt routine, disassembly) | Largest value the driver's adaptive frame count A reaches; it steps by one per sample period, down to 1 when fewer than 36 interrupts were taken and up otherwise. |
| `RX_COALESCE_RANGE_A_DEFAULT` | 0x1 | established | IRIX xg driver object (parameter table in the data section) | Default receive utilisation range A, in percent. Ranges B and C default to 5 and 10, and the configured frame counts A, B, C and D default to 1, 32, 64 and 128, though the driver recomputes B, C and D. |
| `RX_COALESCE_TIMER_DEFAULT` | 0x14a | established | IRIX xg driver object (parameter table in the data section) | Default receive coalescing timer setting. The driver scales it by 0x2038, 0x30d8 or 0x40f0 over 1000 depending on the PCI bus speed class. |
| `RX_TRAFFIC_INT_OFFSET` | 0x8f0 | established | IRIX xg driver object (interrupt routine, disassembly) | Receive traffic interrupt status. The IRIX driver acknowledges by writing ones back. |
| `SCHEDULED_INT_CTRL_OFFSET` | 0x918 | inferred | Linux s2io driver (scheduled_int_ctrl); IRIX xg driver object (disassembly) | Offset of the scheduled-interrupt timer control. The IRIX driver arms it during card initialization, and the public driver names it the same way. |
| `SCHED_INT_CTRL_TIMER_EN` | 0x8000000000000000 | inferred | Linux s2io driver (SCHED_INT_CTRL_TIMER_EN) | Timer enable. Bit 63, which the public header writes as s2BIT(0). The header's own s2BIT numbering puts bit n at 1 << (63 - n), which the OpenBSD fault-bit values below confirm. |
| `SWAPPER_CTRL_HIGH_OFFSET` | 0x90c | established | IRIX xg driver object (disassembly) | Offset of the high word of the byte-swapper control that the IRIX driver writes at bring-up. |
| `SWAPPER_CTRL_HIGH_VALUE` | 0xffffeaff | established | IRIX xg driver object (disassembly) | Value the IRIX driver writes to the high word of the byte-swapper control. |
| `SWAPPER_CTRL_LOW_OFFSET` | 0x908 | established | IRIX xg driver object (disassembly) | Offset of the low word of the byte-swapper control that the IRIX driver writes at bring-up. The held sources do not say whether this offset is relative to the card's register base or absolute. |
| `SWAPPER_CTRL_LOW_VALUE` | 0xabffbfff | established | IRIX xg driver object (disassembly) | Value the IRIX driver writes to the low word of the byte-swapper control after first writing all ones to both halves. |
| `TXD_CTRL1_BUFFER0_SIZE_MASK` | 0xffff | inferred | Linux s2io driver (TXD_BUFFER0_SIZE, a 16-bit field at bits 48 to 63 of the header numbering, v6.12) | Buffer 0 length, the low 16 bits of transmit control word 1. |
| `TXD_CTRL1_GATHER_FIRST` | 0x20000000000 | inferred | Linux s2io driver (TXD_GATHER_CODE_FIRST, bit 22 of the header numbering, v6.12); a captured IRIX control word | First-of-gather-list flag of transmit control word 1, bit 41. |
| `TXD_CTRL1_GATHER_LAST` | 0x10000000000 | inferred | Linux s2io driver (TXD_GATHER_CODE_LAST, bit 23 of the header numbering, v6.12); a captured IRIX control word | Last-of-gather-list flag of transmit control word 1, bit 40. A single-segment frame carries both flags. |
| `TXD_CTRL1_OWN_BIT` | 0x100000000000000 | inferred | Linux s2io driver (TXD_LIST_OWN_XENA, bit 7 of the header numbering, v6.12); a captured control word written by the IRIX xg driver | Ownership bit of transmit control word 1, bit 56 (the public header numbers bits from the most significant end, so its bit n is 1 << (63 - n)). The driver sets it to hand the descriptor to the card; the Linux driver sets it once on the first descriptor of a gather list, not on each one. |
| `TXD_WORDS` | 0x4 | inferred | Linux s2io driver (transmit descriptor layout) | 64-bit words in a transmit descriptor: control word 1 (which holds the ownership bit), control word 2, the buffer address, and the host control word. |
| `TXPIC_INT_MASK_OFFSET` | 0x818 | inferred | Linux s2io driver; IRIX xg driver object (disassembly) | Offset of the TXPIC leaf mask. The IRIX driver clears it at bring-up to unmask the scheduled-interrupt source. |
| `TXPIC_INT_REG_OFFSET` | 0x810 | inferred | Linux s2io driver; OpenBSD xge driver; IRIX xg driver object (disassembly) | Offset of the TXPIC leaf status. The scheduled-interrupt source is reported here. The public drivers read it to acknowledge the source, and the IRIX driver writes it instead. The device's own acknowledgement rule is open; see the prose page. |
| `TX_TRAFFIC_INT_OFFSET` | 0x8e0 | established | IRIX xg driver object (interrupt routine, disassembly) | Transmit traffic interrupt status. The IRIX driver acknowledges by writing ones back. |
| `WATCHDOG_CHECK_SECONDS` | 0x1 | inferred | IRIX xg driver object (disassembly) | Interval at which the IRIX driver's watchdog checks the idle count. |
| `WATCHDOG_RESET_COUNT` | 0xf | inferred | IRIX xg driver object (disassembly) | Idle count at which the IRIX driver resets the card. The driver clears the count on every interrupt entry, so the reset fires after about fifteen seconds with no interrupt of any kind. |
