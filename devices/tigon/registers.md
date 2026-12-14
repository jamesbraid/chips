<!-- generated from devices/tigon/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 5ff5ec6069d90fee3ba50bd2a7115512161496b4511c99c0c562dee13adde267 -->

# Alteon Tigon PCI/Gigabit Ethernet controller (SGI IRIS Gigabit Ethernet board)

Offsets are byte offsets in the chip's PCI memory window, as the manual's register tables give them. Fields are the bit positions the register descriptions name. Grades say how each item was derived: established means read in the Alteon Tigon/PCI Ethernet Controller manual, revision 1.04, or, where an item's from line says so, read in the IRIX eg driver (public IRIX source and the shipped driver object); inferred means a public driver's use or a reading the manual does not state. Reset values come only from the manual's reset statements. Nothing here was measured on a board. The prose and the sources the register rules rest on are in devices/tigon/README.md.

Unit `tigon`, macro prefix `TIGON`.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `misc_host_ctl` | 0x40 | rw | 32 |  |  | unknown | established |  |
| `misc_local_control` | 0x44 | rw | 32 |  |  | 0x0 | established |  |
| `pci_state` | 0x5c | rw | 32 |  |  | 0x0 | established |  |
| `window_base` | 0x68 | rw | 32 |  |  | unknown | established |  |
| `dma_write_state` | 0xa0 | rw | 32 |  |  | unknown | established |  |
| `dma_read_state` | 0xb0 | rw | 32 |  |  | unknown | established |  |
| `cpu_state` | 0x140 | rw | 32 |  |  | unknown | established |  |
| `mailbox_0_low` | 0x504 | rw | 32 |  |  | unknown | inferred |  |
| `mailbox_1_low` | 0x50c | rw | 32 |  |  | unknown | established |  |
| `mailbox_2_low` | 0x514 | rw | 32 |  |  | unknown | established |  |
| `mailbox_3_low` | 0x51c | rw | 32 |  |  | unknown | established |  |
| `mailbox_4_low` | 0x524 | rw | 32 |  |  | unknown | established |  |
| `gencom_mac_addr_high` | 0x600 | rw | 32 |  |  | unknown | established |  |
| `gencom_gen_info_ptr_high` | 0x608 | rw | 32 |  |  | unknown | established |  |
| `gencom_mode_status` | 0x618 | rw | 32 |  |  | unknown | established |  |
| `gencom_dma_read_config` | 0x61c | rw | 32 |  |  | unknown | established |  |
| `gencom_dma_write_config` | 0x620 | rw | 32 |  |  | unknown | established |  |
| `gencom_tx_buf_ratio` | 0x624 | rw | 32 |  |  | unknown | established |  |
| `gencom_event_cons_index` | 0x628 | rw | 32 |  |  | unknown | established |  |
| `gencom_command_cons_index` | 0x62c | rw | 32 |  |  | unknown | established |  |
| `gencom_recv_coal_ticks` | 0x630 | rw | 32 |  |  | unknown | established |  |
| `gencom_send_coal_ticks` | 0x634 | rw | 32 |  |  | unknown | established |  |
| `gencom_stat_ticks` | 0x638 | rw | 32 |  |  | unknown | established |  |
| `gencom_send_max_coalesced_bds` | 0x63c | rw | 32 |  |  | unknown | established |  |
| `gencom_recv_max_coalesced_bds` | 0x640 | rw | 32 |  |  | unknown | established |  |
| `gencom_link_negotiation` | 0x648 | rw | 32 |  |  | unknown | established |  |
| `gencom_if_index` | 0x65c | rw | 32 |  |  | unknown | established |  |
| `gencom_if_mtu` | 0x660 | rw | 32 |  |  | unknown | established |  |
| `gencom_mask_rupts` | 0x664 | rw | 32 |  |  | unknown | established |  |
| `gencom_link_state` | 0x668 | rw | 32 |  |  | unknown | established |  |
| `gencom_recv_return_cons_index` | 0x680 | rw | 32 |  |  | unknown | established |  |

### Register `misc_host_ctl`

Miscellaneous Host Control. The read-write bits sit in the low byte, so a host that writes a byte-wide No Swap value can copy that byte into every lane. The manual gives no reset value for this register.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `gate_array_revision` | established |  |  | Read-only. Three for the Chip Express release, four for the LSI gate array release, five for the LSI standard cell release. The field names gate-array releases only; it does not number the Tigon revision. |
| 6 | `mask_pci_interrupt` | established |  |  | Masks the PCI interrupt output. Present from Tigon revision 5. Clear it and any pending interrupt is raised. |
| 5 | `endian_word_swap` | established |  |  | Enables endian word swapping for accesses through the target interface. |
| 4 | `endian_byte_swap` | established |  |  | Enables endian byte swapping for accesses through the target interface. |
| 3 | `hard_reset` | established |  |  | Forces a full hardware reset of everything except the PCI configuration registers (offsets 0x00 to 0x3f) and the PCI State register. |
| 1 | `clear_interrupt` | established |  |  | Write-only. Writing one clears the host PCI interrupt IntA. |
| 0 | `interrupt_state` | established |  |  | Read-only. Reflects the state of the PCI IntA pin. |

### Register `misc_local_control`

Miscellaneous Local Control. The IRIX eg driver sets the SRAM bank size field to 512 KB at start-up and uses the four serial EEPROM bits to clock the station address out of the card.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23 | `eeprom_data_in` | established |  |  | Read-only. Level on the serial EEPROM data pin. The driver samples it in the middle of each high clock to read data bits and to see the EEPROM acknowledge (low). |
| 22 | `eeprom_data_out` | established |  |  | Value driven on the serial EEPROM data pin while the output is enabled. |
| 21 | `eeprom_data_out_enable` | established |  |  | When one, the chip drives the data pin with the data-out bit; when zero the pin is an input so the EEPROM can answer. |
| 20 | `eeprom_clock_out` | established |  |  | Drives the serial EEPROM clock pin directly. |
| 9:8 | `sram_bank_size` | established |  |  | Size of each SRAM bank: 0 disabled, 1 for 1 MB, 2 for 512 KB, 3 for 256 KB. The value 2 is first implemented in Tigon revision 5. The eg driver selects 2 and writes no other bit of this register at start-up. |
| 2 | `set_interrupt` | established |  |  | Write-only. Writing one sets the host PCI interrupt IntA. |
| 1 | `clear_interrupt` | established |  |  | Write-only. Writing one clears the host PCI interrupt IntA. |
| 0 | `interrupt_state` | established |  |  | Read-only. Reflects the state of the PCI IntA pin. |

### Register `pci_state`

PCI State. All bits are zero at reset. The Miscellaneous Host Control reset does not change this register. Bit 20 and the bits under it are the ones the host-bus rules turn on.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `default_pci_write_command` | established |  |  | Command used for all PCI write transactions. The manual says it should normally be initialized to seven. |
| 27:24 | `default_pci_read_command` | established |  |  | Command used for PCI reads of fewer than three words. The manual says it should normally be initialized to six. |
| 23 | `assert_all_pbe_on_writes` | established |  |  | During DMA writes, drives all byte enables, which forces doubleword alignment without adjusting the channel addresses and lengths. Present from Tigon revision 5. |
| 22 | `pci_rom_retry` | established |  |  | Forces PCI retry for accesses to the ROM region when the region is enabled. Present from Tigon revision 5. |
| 21 | `pci_rom_desired` | established |  |  | Makes the PCI ROM Base Address register visible to the host. Present from Tigon revision 5. |
| 20 | `bus_32bit` | established |  |  | One when on a 32-bit PCI bus, zero for a 64-bit bus. From Tigon revision 5, a write of one forces true 32-bit operation even when the host offered 64-bit. Setting it on a real 64-bit bus causes PCI problems. |
| 19 | `pci_66mhz_bus` | established |  |  | Read-only. One when the bus runs between 33 and 66 MHz, zero for 33 MHz or less. Before Tigon revision 5 this bit behaved like bit 18, for the write DMA channel only. |
| 18 | `no_word_swap_dma` | established |  |  | Disables word swapping for all DMA transactions. Before Tigon revision 5 it affected only the read DMA channel. |
| 17 | `use_mem_read_multiple` | established |  |  | Uses the Memory Read Multiple PCI command in place of Memory Read Line for DMA reads. |
| 7:5 | `dma_write_max` | established |  |  | Forces termination of PCI write operations at a byte boundary. Boundaries the manual lists: disable, 4 or 8 (one bus width), 16, 32, 64, 128, 256, 1k. The manual gives no numeric encodings; the public Linux Alteon driver (v2.4.37) defines the write limits as 0x01 through 0x07 shifted into bits 7 to 5, which puts 128 bytes at encoding five. |
| 4:2 | `dma_read_max` | established |  |  | Forces termination of PCI read operations at a byte boundary, with the same boundary list as the write field. The public Linux Alteon driver (v2.4.37) likewise puts 128 bytes at encoding five. |
| 0 | `force_reset` | established |  |  | Write-only and self-clearing. Forces an immediate reset of the PCI interface and loses its state. |

### Register `window_base`

Window Base Address, the card-local address that the 2 KB memory window shows; the low 11 bits are ignored for window use. The eg driver parks it at the send ring pointer address (hex 3800) after each firmware download or EEPROM read and moves it to load firmware text, rodata and data. The manual gives no reset value.

### Register `dma_write_state`

DMA Write State, the state of the write channel that moves data from the card to the host. The manual gives no reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3 | `force_32bit_pci` | established |  |  | Forces PCI operation as if on a 32-bit bus. |
| 2 | `dma_active` | established |  |  | Starts the channel. The hardware clears the bit when the DMA finishes. |
| 1 | `dma_no_swap` | established |  |  | Disables the endian byte swap on data sent to the PCI bus. The swap is normally applied in groups of four bytes. The table's field text says data 'from the PCI bus', which the section's text contradicts for the write channel; the section text is followed here. |
| 0 | `dma_reset` | established |  |  | Write-only. Clears the write FIFO and the write DMA. |

### Register `dma_read_state`

DMA Read State, the state of the read channel that moves data from the host to the card. The manual gives no reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3 | `force_32bit_pci` | established |  |  | Forces PCI operation as if on a 32-bit bus. |
| 2 | `dma_active` | established |  |  | Starts the channel. The hardware clears the bit when the DMA finishes. |
| 1 | `dma_no_swap` | established |  |  | Disables the endian byte swap on data received from the PCI bus. The swap is normally applied in groups of four bytes. |
| 0 | `dma_reset` | established |  |  | Write-only. Clears the read FIFO and the read DMA. |

### Register `cpu_state`

CPU A State. The eg driver halts the processor before loading firmware, writes the start address to the CPU A program counter, clears halt to start it, and one second after a reset tests the ROM fail bit to decide whether the card passed its own start-up. The manual gives no reset value for the whole register; the ROM fail bit alone is stated to be set by reset.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16 | `halt_cpu` | established |  |  | Set by the host to halt the processor. The eg driver sets it before touching card memory and clears it (with single step) to start firmware. |
| 4 | `rom_fail` | established |  |  | Set by reset and cleared by the boot ROM after it has loaded code from the serial EEPROM or flash. The eg driver reads it one second after a reset and gives up on the card if it is still set. |
| 1 | `single_step` | established |  |  | Advances the program counter one cycle. |
| 0 | `reset_cpu` | established |  |  | Self-clearing. Resets the internal processor. |

### Register `mailbox_0_low`

Word of mailbox 0 that raises the mailbox event, read as the least significant word at the higher address. Inferred: the manual contradicts itself. Section 2.7 says a write to the upper half of one of the 32 eight-byte locations raises the event, and section 9.12.3 says a write to the least significant word does and a write to the most significant word does not. The Linux driver writes its producer indexes to the words at offset 4 of each location, which matches 9.12.3 if the least significant word sits at the higher address. Writing mailbox 0 also deasserts the PCI interrupt pin at once, so a host can clear the interrupt and pass a message in one write. The manual says a mailbox may be read back as often as needed. The same word of mailbox n is eight bytes after that of mailbox n minus one.

### Register `mailbox_1_low`

Word the eg driver writes with its command ring producer index after queuing a command. The command ring has 64 entries.

### Register `mailbox_2_low`

Word the eg driver writes with its send ring producer index after posting transmit descriptors. The send ring is in host memory, 512 entries of 16 bytes in the late driver build.

### Register `mailbox_3_low`

Word the eg driver writes with its standard receive ring producer index after posting buffers. The late driver build writes it directly; the earlier source sends a set-producer-index command instead.

### Register `mailbox_4_low`

Word the eg driver writes with its jumbo receive ring producer index after posting buffers. The late driver build writes it directly; the earlier source sends a set-jumbo-producer-index command instead.

### Register `gencom_mac_addr_high`

General communication block, station address, first word: two zero pad bytes then the first two address bytes in the byte order the host stores them (big-endian host). The eg driver writes it from the serial EEPROM value after any override, before starting firmware. The second word follows at the next word offset and holds the last four address bytes.

### Register `gencom_gen_info_ptr_high`

General communication block, 64-bit bus address of the host general information block (high word first). The firmware reads the ring control blocks and the host-memory pointers (event producer, receive return producer, send consumer) from that block.

### Register `gencom_mode_status`

General communication block, firmware mode word. The eg driver sets fatal-error reporting, warning reporting and descriptor word swap, and in the late build the do-not-fragment-jumbo bit. It leaves the data byte swap bit and the three suppress-interrupt bits clear.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30 | `fatal` | established |  |  | Firmware reports fatal errors. The eg driver sets it. |
| 14 | `dont_rupt_recvs` | established |  |  | Suppress the host interrupt for receives. The eg driver leaves it clear. |
| 13 | `dont_rupt_sends` | established |  |  | Suppress the host interrupt for send completions. The eg driver leaves it clear. |
| 12 | `dont_rupt_events` | established |  |  | Suppress the host interrupt for events. The eg driver leaves it clear. |
| 9 | `dont_frag_jumbos` | established |  |  | Do not fragment jumbo frames. The late driver build sets it; the earlier source does not. |
| 4 | `byte_swap_data` | established |  |  | Byte swap of frame data. The eg driver leaves it clear. |
| 3 | `warn` | established |  |  | Firmware reports warnings. The eg driver sets it. |
| 2 | `word_swap_bd` | established |  |  | Word swap of buffer descriptors, as read from host memory. The eg driver sets it. |
| 1 | `byte_swap_bd` | established |  |  | Byte swap of buffer descriptors. The eg driver leaves it clear. |

### Register `gencom_dma_read_config`

General communication block, host DMA read configuration (a DMA state register image). The eg driver writes the 16-word threshold value (hex 100).

### Register `gencom_dma_write_config`

General communication block, host DMA write configuration. The eg driver writes the same 16-word threshold value as for reads.

### Register `gencom_tx_buf_ratio`

General communication block, transmit share of card buffer memory in 64ths. The eg driver writes 16, a quarter.

### Register `gencom_event_cons_index`

General communication block, event consumer index: the host tells the firmware how far it has read the event ring (256 entries). The eg driver writes 0 at initialization. While it waits for the firmware-operational event it writes the index of the event it just consumed, not the next one, so the register holds 0 after the first event; the interrupt handler writes the next index after each batch of events.

### Register `gencom_command_cons_index`

General communication block, command consumer index, which the firmware advances as it takes commands from the 64-entry command ring. The eg driver never reads it by name.

### Register `gencom_recv_coal_ticks`

General communication block, receive interrupt coalescing time in microseconds: how long the firmware waits after a receive completes before interrupting. Default 900 for 1500-byte frames and 350 for 9000-byte frames in the late driver build, 72 in the earlier source (tunable per unit).

### Register `gencom_send_coal_ticks`

General communication block, send interrupt coalescing time in microseconds. Default 4608 (72 times 64).

### Register `gencom_stat_ticks`

General communication block, interval between statistics block updates in microseconds. The firmware tick is one microsecond, and the eg driver writes five million, so five seconds. A stale comment in the driver source assumes a coarser tick. Both public drivers (NetBSD and Linux) set it to two seconds; IRIX writes five million (five seconds).

### Register `gencom_send_max_coalesced_bds`

General communication block, send coalescing threshold in descriptors. Default 64.

### Register `gencom_recv_max_coalesced_bds`

General communication block, receive coalescing threshold in descriptors. Default 130 for 1500-byte frames and 60 for 9000-byte frames in the late driver build, 6 in the earlier source (tunable per unit).

### Register `gencom_link_negotiation`

General communication block, link negotiation request word the driver builds from its link preference (enable, full duplex, 1000 Mb, flow control, and negotiate when the user has not forced a speed). The bit values come from a firmware header the sources do not include.

### Register `gencom_if_index`

General communication block, interface unit number, written for the firmware's statistics. IRIX writes zero (the statistics block's ifIndex then reads zero); NetBSD writes it in ti_init2 and follows it with the general-communication update command; Linux writes it once. It is the host's value handed to the card, not measured by it.

### Register `gencom_if_mtu`

General communication block, interface MTU plus 18 bytes of Ethernet framing (so 1518 or 9018).

### Register `gencom_mask_rupts`

General communication block, interrupt mask word. The eg driver writes zero once during initialization and never changes it, so firmware interrupts are not masked during bring-up.

### Register `gencom_link_state`

General communication block, link state word the firmware keeps. The eg driver tests its full-duplex, 1000 Mb and 100 Mb flags when a link-up event arrives. The bit values come from a firmware header the sources do not include.

### Register `gencom_recv_return_cons_index`

General communication block, receive return ring consumer index: the host tells the firmware how many return descriptors it has taken. The eg driver writes zero to it at initialization and its current index after processing returns.
