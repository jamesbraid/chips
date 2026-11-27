<!-- generated from devices/bcm5701/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 b5e566b6764828de2a6a84d011da9ac203600b9408a51e1e3144d9e9bdc71c19 -->

# Broadcom BCM5701 gigabit Ethernet controller (PCI 14e4:1645), identity and the values IRIX's driver programs

Constants only. The BCM5701's register map is Broadcom's programmer's guide (57XX-PG105-R) and is not repeated here. This unit records the identity values, the PHY address and the values the shipped IRIX driver writes at reset and init on the IO9, each with the register it goes to in its doc text, so that a driver or model author can compare them with PG105's recommendations and with the public drivers. Grades say how each item was derived: established means the shipped object or PG105 states it; inferred means a reading of what a value does. The values are software expectations of one driver, not measurements of the chip.

Unit `bcm5701`, macro prefix `BCM5701`.
Default source: Broadcom BCM57XX Host Programmer Interface Specification 57XX-PG105-R (2008-01-29); IRIX 6.5 Origin 350 gigabit Ethernet driver object; Linux tg3; OpenBSD bge.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `CHIP_ID_A0` | 0x0 | established | Broadcom BCM57XX Host Programmer Interface Specification Table 2; Linux tg3; OpenBSD bge | Chip id (bits 31:16 of config 0x68) of the BCM5701 A0. |
| `CHIP_ID_B0` | 0x100 | established | Linux tg3; OpenBSD bge | Chip id of the BCM5701 B0. PG105 Table 2 does not list it. |
| `CHIP_ID_B2` | 0x102 | established | Linux tg3; OpenBSD bge | Chip id of the BCM5701 B2. PG105 Table 2 does not list it. |
| `CHIP_ID_B5` | 0x105 | established | Broadcom BCM57XX Host Programmer Interface Specification Table 2; OpenBSD boot capture of an Origin 350 | Chip id of the BCM5701 B5, the revision printed for the IO9 controller. The capture prints PCI revision 0x15 with it; PG105 Table 2 pairs B5 with PCI revision 0x25 and 0x15 with chip id 0x0003. The PCI revision byte of a B5 is unresolved. |
| `FIRMWARE_MAILBOX_DONE` | 0xb49a89ab | established | Broadcom BCM57XX Host Programmer Interface Specification (initialisation step 17); IRIX 6.5 Origin 350 gigabit Ethernet driver object | One's complement of the magic: the boot code writes it when it has finished. PG105 allows 1 s for flash parts and 10 s for serial EEPROM parts; IRIX waits 750 ms. |
| `FIRMWARE_MAILBOX_MAGIC` | 0x4b657654 | established | Broadcom BCM57XX Host Programmer Interface Specification (initialisation step 17); IRIX 6.5 Origin 350 gigabit Ethernet driver object; Linux tg3 | Value the driver writes to the firmware mailbox before reset. |
| `FIRMWARE_MAILBOX_NIC_ADDRESS` | 0xb50 | established | Broadcom BCM57XX Host Programmer Interface Specification (initialisation step 17); IRIX 6.5 Origin 350 gigabit Ethernet driver object | NIC SRAM address of the firmware handshake mailbox. The driver writes 0x4b657654 and waits for the boot code to replace it with the complement. |
| `IRIX_DMA_RW_CTRL_PCI` | 0x765b0480 | established | IRIX 6.5 Origin 350 gigabit Ethernet driver object | Config 0x6c value for conventional PCI mode on the BCM5701 (bit 2 of config 0x70 set). The value includes the memory-read-multiple bit (0x400000); the assert-all-byte-enables bit is clear. PG105 recommends 0x763f000f for the BCM5700 and BCM5701. |
| `IRIX_DMA_RW_CTRL_PCIX` | 0x764b0080 | established | IRIX 6.5 Origin 350 gigabit Ethernet driver object | Config 0x6c value for PCI-X mode on the BCM5701. The value includes the memory-read-multiple bit (0x400000). PG105 recommends 0x761b000f. |
| `IRIX_GRC_MODE_CLEAR` | 0x36 | established | IRIX 6.5 Origin 350 gigabit Ethernet driver object | Mode control (0x6800) bits cleared after reset: byte and word swap of non-frame data and of frame data. |
| `IRIX_GRC_MODE_SET` | 0x10030000 | established | IRIX 6.5 Origin 350 gigabit Ethernet driver object | Mode control (0x6800) bits set at init: host stack-up, host send BDs and the flow-control attention interrupt. The force-32-bit-PCI bit (0x8000) is not set. |
| `IRIX_HOSTCC_MODE` | 0x502 | established | IRIX 6.5 Origin 350 gigabit Ethernet driver object | Host coalescing mode (0x3c00): enable, clear ticks on send BD events, 32-byte status block. |
| `IRIX_MBUF_POOL_BASE` | 0x8000 | established | Broadcom BCM57XX Host Programmer Interface Specification Table 62; IRIX 6.5 Origin 350 gigabit Ethernet driver object | Mbuf pool base address (0x4408); PG105 recommends it for the BCM5701. |
| `IRIX_MBUF_POOL_LENGTH` | 0x18000 | established | Broadcom BCM57XX Host Programmer Interface Specification Table 62; IRIX 6.5 Origin 350 gigabit Ethernet driver object | Mbuf pool length (0x440c). |
| `IRIX_MISC_HOST_CTRL` | 0xba | established | IRIX 6.5 Origin 350 gigabit Ethernet driver object | Config 0x68 value IRIX keeps: indirect access, clock control and PCI state read-write, endian word swap, interrupt masked. Written as 0xbb (clear interrupt set) at the start of reset. |
| `IRIX_RECEIVE_MAX_FRAME` | 0x5ee | established | IRIX 6.5 Origin 350 gigabit Ethernet driver object | Maximum frame length in the standard receive ring control block (0x2450 word at +8, high half); 1518 bytes. |
| `IRIX_RETURN_RING_ENTRIES` | 0x800 | established | IRIX 6.5 Origin 350 gigabit Ethernet driver object | Entries in receive return ring 0, from the control block's length half (0x08000000). |
| `IRIX_RX_COAL_TICKS` | 0x384 | established | IRIX 6.5 Origin 350 gigabit Ethernet driver object | Receive coalescing ticks (0x3c08) at a standard MTU: the default of the record word that nothing in the object sets. An MTU above 1500 gives 336. |
| `IRIX_RX_MAX_FRAMES` | 0x82 | established | IRIX 6.5 Origin 350 gigabit Ethernet driver object | Receive max coalesced frames (0x3c10) at a standard MTU; 32 with an MTU above 1500. |
| `IRIX_SEND_RING_ENTRIES` | 0x200 | established | IRIX 6.5 Origin 350 gigabit Ethernet driver object | Entries in send ring 0, from the control block's length half (0x02000000). |
| `IRIX_SUBSYSTEM_DEVICE_A` | 0x8010 | established | IRIX 6.5 Origin 350 gigabit Ethernet driver object | First of three subsystem device ids the IRIX driver accepts for device 0x1645. Which one the IO9 carries is unknown. |
| `IRIX_SUBSYSTEM_DEVICE_B` | 0x8011 | established | IRIX 6.5 Origin 350 gigabit Ethernet driver object | Second accepted subsystem device id for device 0x1645. |
| `IRIX_SUBSYSTEM_DEVICE_C` | 0x8012 | established | IRIX 6.5 Origin 350 gigabit Ethernet driver object | Third accepted subsystem device id for device 0x1645. |
| `IRIX_SUBSYSTEM_VENDOR` | 0x10a9 | established | IRIX 6.5 Origin 350 gigabit Ethernet driver object | Subsystem vendor id the IRIX driver requires (SGI). A controller with another subsystem vendor is refused. |
| `IRIX_TX_COAL_TICKS` | 0x1194 | established | IRIX 6.5 Origin 350 gigabit Ethernet driver object | Send coalescing ticks (0x3c0c) at a standard MTU; 256 with an MTU above 1500. |
| `IRIX_TX_MAX_FRAMES` | 0x40 | established | IRIX 6.5 Origin 350 gigabit Ethernet driver object | Send max coalesced frames (0x3c14) at a standard MTU; 32 with an MTU above 1500. |
| `MAC_ADDRESS_0_OFFSET` | 0x410 | established | Broadcom BCM57XX Host Programmer Interface Specification (MAC address chapter); IRIX 6.5 Origin 350 gigabit Ethernet driver object | BAR offset of the first MAC address register pair (high word, low word). Boot code fills it from the EEPROM; IRIX reads it and writes the same address to all four slots. |
| `PCI_DEVICE_ID` | 0x1645 | established | IRIX 6.5 Origin 350 gigabit Ethernet driver object device table; Broadcom BCM57XX Host Programmer Interface Specification Table 2; OpenBSD boot capture of an Origin 350 | PCI device id of the BCM5701. |
| `PCI_VENDOR_ID` | 0x14e4 | established | Broadcom BCM57XX Host Programmer Interface Specification 57XX-PG105-R (2008-01-29); IRIX 6.5 Origin 350 gigabit Ethernet driver object; Linux tg3; OpenBSD bge | PCI vendor id: Broadcom. |
| `PHY_MII_ADDRESS` | 0x1 | established | Broadcom BCM57XX Host Programmer Interface Specification (PHY registers given as PHY_Addr 0x1); IRIX 6.5 Origin 350 gigabit Ethernet driver object MII command; OpenBSD boot capture of an Origin 350 | MII address of the integrated PHY. IRIX builds its MII read command as 0x28200000 (start, read, address 1) or'd with the register number in bits 20:16. |
