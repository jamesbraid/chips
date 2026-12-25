<!-- generated from devices/tigon/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 2abdc7ac8338b9b9b070e384dc111fd58883636959a17c2d8f8cf1f3e35b04cd -->

# Alteon Tigon PCI/Gigabit Ethernet controller (SGI IRIS Gigabit Ethernet board)

Offsets are byte offsets in the chip's PCI memory window, as the manual's register tables give them. Fields are the bit positions the register descriptions name. Grades say how each item was derived: established means read in the Alteon Tigon/PCI Ethernet Controller manual, revision 1.04, or, where an item's from line says so, read in the IRIX eg driver (public IRIX source and the shipped driver object); inferred means a public driver's use or a reading the manual does not state. Reset values come only from the manual's reset statements. Nothing here was measured on a board. The prose and the sources the register rules rest on are in devices/tigon/README.md.

Unit `tigon`, macro prefix `TIGON`.
Default source: Alteon Networks, Tigon/PCI Ethernet Controller, revision 1.04, part 020016, August 1997.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `misc_host_ctl` | 0x40 | rw | 32 |  |  | unknown | established | Alteon manual, Table 20 (offset 0x040, printed p. 63) and Table 28, printed p. 73 |
| `misc_local_control` | 0x44 | rw | 32 |  |  | 0x0 (Alteon manual, section 9.5.2, printed p. 74: all bits are zero during reset) | established | Alteon manual, offset table (printed p. 63) and Table 29, printed p. 74; the serial EEPROM pin bits are the ones the IRIX eg driver bit-bangs to read the station address (IRIX source and shipped driver object, get_serial_byte) |
| `misc_config` | 0x50 | rw | 32 |  |  | unknown | established | Alteon manual, Table 30, printed p. 75 |
| `pci_state` | 0x5c | rw | 32 |  |  | 0x0 (Alteon manual, Table 20 (offset 0x05c, printed p. 63) and Table 31, printed p. 77) | established | Alteon manual, Table 20 (offset 0x05c, printed p. 63) and Table 31, printed p. 77 |
| `window_base` | 0x68 | rw | 32 |  |  | unknown | established | Alteon manual, offset table (printed p. 63) and section 9.5.10, printed p. 79; the parked value is from the IRIX eg driver (IRIX source and shipped driver object, eg_initialize) |
| `dma_write_host_addr_high` | 0x80 | rw | 32 |  |  | unknown | established | Alteon manual, Table 33, printed p. 81; section 9.6, pp. 81 to 87 |
| `dma_write_host_addr_low` | 0x84 | rw | 32 |  |  | unknown | established | Alteon manual, Table 33, printed p. 81; section 9.6, pp. 81 to 87 |
| `dma_read_host_addr_high` | 0x90 | rw | 32 |  |  | unknown | established | Alteon manual, Table 33, printed p. 81; section 9.6, pp. 81 to 87 |
| `dma_read_host_addr_low` | 0x94 | rw | 32 |  |  | unknown | established | Alteon manual, Table 33, printed p. 81; section 9.6, pp. 81 to 87 |
| `dma_read_length` | 0x9c | rw | 32 |  |  | unknown | established | Alteon manual, Table 33, printed p. 81; section 9.6, pp. 81 to 87 |
| `dma_write_state` | 0xa0 | rw | 32 |  |  | unknown | established | Alteon manual, Table 20 (offset 0x0a0, printed p. 63) and Table 35, printed p. 84; swap and reset text in section 9.6.4, printed p. 85 |
| `dma_write_local_addr` | 0xa4 | rw | 32 |  |  | unknown | established | Alteon manual, Table 33, printed p. 81; section 9.6, pp. 81 to 87 |
| `dma_write_checksum` | 0xa8 | rw | 32 |  |  | unknown | established | Alteon manual, Table 33, printed p. 81; section 9.6, pp. 81 to 87 |
| `dma_write_length` | 0xac | rw | 32 |  |  | unknown | established | Alteon manual, Table 33, printed p. 81; section 9.6, pp. 81 to 87 |
| `dma_read_state` | 0xb0 | rw | 32 |  |  | unknown | established | Alteon manual, Table 20 (offset 0x0b0, printed p. 64) and Table 34, printed p. 83; swap text in section 9.6.3, printed p. 82 |
| `dma_read_local_addr` | 0xb4 | rw | 32 |  |  | unknown | established | Alteon manual, Table 33, printed p. 81; section 9.6, pp. 81 to 87 |
| `dma_read_checksum` | 0xb8 | rw | 32 |  |  | unknown | established | Alteon manual, Table 33, printed p. 81; section 9.6, pp. 81 to 87 |
| `cpu_state` | 0x140 | rw | 32 |  |  | unknown | established | Alteon manual, offset table (printed p. 65) and Table 41, printed pp. 98 to 99; use by the IRIX eg driver (IRIX source and shipped driver object, eg_resetcard and eg_startFW) |
| `mailbox_0_low` | 0x504 | rw | 32 |  |  | unknown | inferred | Alteon manual, Table 19 (mailboxes at 0x500 to 0x5ff, printed p. 62), section 2.7 (printed p. 21) and section 9.12.3 (printed p. 111); public Linux Alteon driver v2.4.37 register layout (Mb0Hi at 0x500, Mb0Lo at 0x504; the producer-index registers CmdPrd, TxPrd, RxStdPrd are the odd words 0x50c, 0x514, 0x51c) |
| `mailbox_1_low` | 0x50c | rw | 32 |  |  | unknown | established | IRIX source, mailbox macros and eg_docmd; shipped driver object, eg_docmd and eg_init (clears it); Linux acenic.h v2.4.37 (CmdPrd at 0x50c) |
| `mailbox_2_low` | 0x514 | rw | 32 |  |  | unknown | established | IRIX source, mailbox macros and eg_transmit; shipped driver object, eg_transmit; Linux acenic.h v2.4.37 (TxPrd at 0x514) |
| `mailbox_3_low` | 0x51c | rw | 32 |  |  | unknown | established | IRIX source, mailbox macros; shipped driver object, eg_fill_std; Linux acenic.h v2.4.37 (RxStdPrd at 0x51c) |
| `mailbox_4_low` | 0x524 | rw | 32 |  |  | unknown | established | IRIX source, mailbox macros; shipped driver object, eg_fill_jmb; Linux acenic.h v2.4.37 (RxJumboPrd at 0x524) |
| `gencom_mac_addr_high` | 0x600 | rw | 32 |  |  | unknown | established | IRIX source, eg_setmacaddr and the general communication block definition; shipped driver object, eg_setmacaddr |
| `gencom_gen_info_ptr_high` | 0x608 | rw | 32 |  |  | unknown | established | IRIX source, general communication block definition and eg_initialize; shipped driver object, eg_initialize |
| `gencom_mode_status` | 0x618 | rw | 32 |  |  | unknown | established | IRIX source, general communication block definition and eg_initialize; shipped driver object, eg_initialize |
| `gencom_dma_read_config` | 0x61c | rw | 32 |  |  | unknown | established | IRIX source, general communication block definition and eg_initialize; shipped driver object, eg_initialize |
| `gencom_dma_write_config` | 0x620 | rw | 32 |  |  | unknown | established | IRIX source, general communication block definition and eg_initialize; shipped driver object, eg_initialize |
| `gencom_tx_buf_ratio` | 0x624 | rw | 32 |  |  | unknown | established | IRIX source, general communication block definition and eg_initialize; shipped driver object, eg_initialize |
| `gencom_event_cons_index` | 0x628 | rw | 32 |  |  | unknown | established | IRIX source, general communication block definition and eg_initialize; shipped driver object, eg_initialize |
| `gencom_command_cons_index` | 0x62c | rw | 32 |  |  | unknown | established | IRIX source, general communication block definition and eg_initialize; shipped driver object, eg_initialize |
| `gencom_recv_coal_ticks` | 0x630 | rw | 32 |  |  | unknown | established | IRIX source, general communication block definition and eg_initialize; shipped driver object, eg_initialize |
| `gencom_send_coal_ticks` | 0x634 | rw | 32 |  |  | unknown | established | IRIX source, general communication block definition and eg_initialize; shipped driver object, eg_initialize |
| `gencom_stat_ticks` | 0x638 | rw | 32 |  |  | unknown | established | IRIX source, general communication block definition and eg_initialize; shipped driver object, eg_initialize |
| `gencom_send_max_coalesced_bds` | 0x63c | rw | 32 |  |  | unknown | established | IRIX source, general communication block definition and eg_initialize; shipped driver object, eg_initialize |
| `gencom_recv_max_coalesced_bds` | 0x640 | rw | 32 |  |  | unknown | established | IRIX source, general communication block definition and eg_initialize; shipped driver object, eg_initialize |
| `gencom_link_negotiation` | 0x648 | rw | 32 |  |  | unknown | established | IRIX source, general communication block definition and eg_initialize; shipped driver object, eg_initialize |
| `gencom_if_index` | 0x65c | rw | 32 |  |  | unknown | established | IRIX source, general communication block definition and eg_initialize; shipped driver object, eg_initialize |
| `gencom_if_mtu` | 0x660 | rw | 32 |  |  | unknown | established | IRIX source, general communication block definition and eg_initialize; shipped driver object, eg_initialize |
| `gencom_mask_rupts` | 0x664 | rw | 32 |  |  | unknown | established | IRIX source, general communication block definition and eg_initialize; shipped driver object, eg_initialize |
| `gencom_link_state` | 0x668 | rw | 32 |  |  | unknown | established | IRIX source, general communication block definition and eg_linkstate |
| `gencom_recv_return_cons_index` | 0x680 | rw | 32 |  |  | unknown | established | IRIX source, general communication block definition and eg_initialize; shipped driver object, eg_initialize |

### Register `misc_host_ctl`

Miscellaneous Host Control. The read-write bits sit in the low byte, so a host that writes a byte-wide No Swap value can copy that byte into every lane. The manual gives no reset value for this register.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `gate_array_revision` | established |  | Alteon manual, Table 28, printed p. 73 | Read-only. Three for the Chip Express release, four for the LSI gate array release, five for the LSI standard cell release. The field names gate-array releases only; it does not number the Tigon revision. |
| 6 | `mask_pci_interrupt` | established |  | Alteon manual, Table 28, printed p. 73 | Masks the PCI interrupt output. Present from Tigon revision 5. Clear it and any pending interrupt is raised. |
| 5 | `endian_word_swap` | established |  | Alteon manual, Table 28, printed p. 73 | Enables endian word swapping for accesses through the target interface. |
| 4 | `endian_byte_swap` | established |  | Alteon manual, Table 28, printed p. 73 | Enables endian byte swapping for accesses through the target interface. |
| 3 | `hard_reset` | established |  | Alteon manual, Table 28, printed p. 73 | Forces a full hardware reset of everything except the PCI configuration registers (offsets 0x00 to 0x3f) and the PCI State register. |
| 1 | `clear_interrupt` | established |  | Alteon manual, Table 28, printed p. 73 | Write-only. Writing one clears the host PCI interrupt IntA. |
| 0 | `interrupt_state` | established |  | Alteon manual, Table 28, printed p. 73 | Read-only. Reflects the state of the PCI IntA pin. |

### Register `misc_local_control`

Miscellaneous Local Control. The IRIX eg driver sets the SRAM bank size field to 512 KB at start-up and uses the four serial EEPROM bits to clock the station address out of the card.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27 | `pci_interrupt_attn` | established |  | Alteon manual, Table 29, printed p. 74 | PCI IntA asserted interrupt, useful for detecting interrupts from external devices. Read-write; first implemented in Tigon revision 5. |
| 26 | `uart_rx_overrun` | established |  | Alteon manual, Table 29, printed p. 74 | UART receive FIFO (2 bytes) overran and the oldest byte was dropped. |
| 25 | `uart_rx_ready` | established |  | Alteon manual, Table 29, printed p. 74 | UART receive has a byte available. |
| 24 | `uart_tx_done` | established |  | Alteon manual, Table 29, printed p. 74 | UART transmit finished sending a byte and is ready for another. |
| 23 | `eeprom_data_in` | established |  | Alteon manual, Table 29, printed p. 74; IRIX source, get_serial_byte | Read-only. Level on the serial EEPROM data pin. The driver samples it in the middle of each high clock to read data bits and to see the EEPROM acknowledge (low). |
| 22 | `eeprom_data_out` | established |  | Alteon manual, Table 29, printed p. 74; IRIX source, get_serial_byte | Value driven on the serial EEPROM data pin while the output is enabled. |
| 21 | `eeprom_data_out_enable` | established |  | Alteon manual, Table 29, printed p. 74; IRIX source, get_serial_byte | When one, the chip drives the data pin with the data-out bit; when zero the pin is an input so the EEPROM can answer. |
| 20 | `eeprom_clock_out` | established |  | Alteon manual, Table 29, printed p. 74; IRIX source, get_serial_byte | Drives the serial EEPROM clock pin directly. |
| 19 | `mii_data_in` | established |  | Alteon manual, Table 29, printed p. 74 | Read-only. Input from the bidirectional MII management data pin. |
| 18 | `mii_data_out` | established |  | Alteon manual, Table 29, printed p. 74 | Value driven on the MII management data pin when the output is enabled. |
| 17 | `mii_data_out_enable` | established |  | Alteon manual, Table 29, printed p. 74 | When set, the chip drives the MII management data output. |
| 16 | `mii_clock_out` | established |  | Alteon manual, Table 29, printed p. 74 | Directly controls the MII management clock output pin. |
| 15:14 | `misc_pin_out` | established |  | Alteon manual, Table 29, printed p. 74 | Outputs for Misc. Pins 1 and 0, defined by board design. Tigon revision 4 called these outputs LAddr[22:21]. |
| 13:12 | `misc_pin_out_enable` | established |  | Alteon manual, Table 29, printed p. 74 | When set, the chip drives the Misc. Pin outputs. First implemented in Tigon revision 5. |
| 11:10 | `misc_pin_in` | established |  | Alteon manual, Table 29, printed p. 74 | Input from the bidirectional Misc. Pins. First implemented in Tigon revision 5. |
| 9:8 | `sram_bank_size` | established |  | Alteon manual, Table 29, printed p. 74; IRIX source, eg_initialize | Size of each SRAM bank: 0 disabled, 1 for 1 MB, 2 for 512 KB, 3 for 256 KB. The value 2 is first implemented in Tigon revision 5. The eg driver selects 2 and writes no other bit of this register at start-up. |
| 7 | `misc_out_2` | established |  | Alteon manual, Table 29, printed p. 74 | Misc_Out[2], defined by board design. Tigon revision 4 uses it for PHY loopback. |
| 6 | `traffic_led` | established |  | Alteon manual, Table 29, printed p. 74 | Controls the Traffic LED. |
| 5 | `link_led` | established |  | Alteon manual, Table 29, printed p. 74 | Controls the Link LED. |
| 4 | `enable_flash_writes` | established |  | Alteon manual, Table 29, printed p. 74 | Enables writing to the flash region. |
| 3 | `fast_flash` | established |  | Alteon manual, Table 29, printed p. 74 | Flash region uses fast one-cycle accesses. |
| 2 | `set_interrupt` | established |  | Alteon manual, Table 29, printed p. 74 | Write-only. Writing one sets the host PCI interrupt IntA. |
| 1 | `clear_interrupt` | established |  | Alteon manual, Table 29, printed p. 74 | Write-only. Writing one clears the host PCI interrupt IntA. |
| 0 | `interrupt_state` | established |  | Alteon manual, Table 29, printed p. 74 | Read-only. Reflects the state of the PCI IntA pin. |

### Register `misc_config`

Miscellaneous Configuration, an extension of Miscellaneous Local Control for the timer and UART. The only stated reset value is the receive clock select, 11 (the RClk1 pin must carry a clock). The IRIX eg driver writes only the synchronous SRAM timing bit, so its receive clock select is 00 (internal SERDES).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 28 | `tx_clock_output_enable` | established |  | Alteon manual, Table 30, printed p. 75 | Transmit clock output enable. |
| 27:26 | `tx_clock_select` | established |  | Alteon manual, Table 30, printed p. 75 | Transmit MAC clock source: 0 no external SERDES (TClk_in 62.5 MHz), 1 MII (RClk0 2.5 or 25 MHz), 2 external SERDES (125 MHz), 3 GMII (125 MHz). Set before resetting the MAC. |
| 25:24 | `rx_clock_select` | established |  | Alteon manual, Table 30, printed p. 75 | Receive MAC clock source: 0 internal SERDES, 1 GMII (RClk1 125 MHz), 2 external SERDES (62.5 MHz), 3 MII (2.5 or 25 MHz). Reset value 3. Set before resetting the MAC. |
| 20 | `sync_sram` | established |  | Alteon manual, Table 30, printed p. 75 | Enables synchronous SRAM timing. The IRIX eg driver sets it. |
| 19 | `split_mailbox_events` | established |  | Alteon manual, Table 30, printed p. 75 | Lower 16 mailbox events go to Mailbox Event A and upper 16 to Mailbox Event B. First implemented in Tigon revision 5. |
| 18 | `pci_interrupt_input_enable` | established |  | Alteon manual, Table 30, printed p. 75 | Enables the PCI interrupt input attention (Miscellaneous Local Control bit 27). First implemented in Tigon revision 5. |
| 17 | `uart_serial_input` | established |  | Alteon manual, Table 30, printed p. 75 | Read-only. Reflects the UART serial input pin. First implemented in Tigon revision 5. |
| 16 | `uart_local_clock` | established |  | Alteon manual, Table 30, printed p. 75 | Forces the UART to send and receive each bit for one local clock cycle. |
| 15:8 | `uart_half_bit_timer` | established |  | Alteon manual, Table 30, printed p. 75 | Timer advances per UART half bit: 0x34 for 9600 baud, 0x1d for 19200, 0x0d for 38400 at a one-microsecond timer. |
| 6:0 | `timer_prescaler` | established |  | Alteon manual, Table 30, printed p. 75 | Local clock frequency in MHz minus one for each advance of the Timer (47 for 48 MHz, 99 for 100 MHz). |

### Register `pci_state`

PCI State. All bits are zero at reset. The Miscellaneous Host Control reset does not change this register. Bit 20 and the bits under it are the ones the host-bus rules turn on.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `default_pci_write_command` | established |  | Alteon manual, Table 31, printed p. 77 | Command used for all PCI write transactions. The manual says it should normally be initialized to seven. |
| 27:24 | `default_pci_read_command` | established |  | Alteon manual, Table 31, printed p. 77 | Command used for PCI reads of fewer than three words. The manual says it should normally be initialized to six. |
| 23 | `assert_all_pbe_on_writes` | established |  | Alteon manual, Table 31, printed p. 77 | During DMA writes, drives all byte enables, which forces doubleword alignment without adjusting the channel addresses and lengths. Present from Tigon revision 5. |
| 22 | `pci_rom_retry` | established |  | Alteon manual, Table 31, printed p. 77 | Forces PCI retry for accesses to the ROM region when the region is enabled. Present from Tigon revision 5. |
| 21 | `pci_rom_desired` | established |  | Alteon manual, Table 31, printed p. 77 | Makes the PCI ROM Base Address register visible to the host. Present from Tigon revision 5. |
| 20 | `bus_32bit` | established |  | Alteon manual, Table 31, printed p. 77 | One when on a 32-bit PCI bus, zero for a 64-bit bus. From Tigon revision 5, a write of one forces true 32-bit operation even when the host offered 64-bit. Setting it on a real 64-bit bus causes PCI problems. |
| 19 | `pci_66mhz_bus` | established |  | Alteon manual, Table 31, printed p. 77 | Read-only. One when the bus runs between 33 and 66 MHz, zero for 33 MHz or less. Before Tigon revision 5 this bit behaved like bit 18, for the write DMA channel only. |
| 18 | `no_word_swap_dma` | established |  | Alteon manual, Table 31, printed p. 77 | Disables word swapping for all DMA transactions. Before Tigon revision 5 it affected only the read DMA channel. |
| 17 | `use_mem_read_multiple` | established |  | Alteon manual, Table 31, printed p. 77 | Uses the Memory Read Multiple PCI command in place of Memory Read Line for DMA reads. |
| 16 | `fifo_retry_enable` | established |  | Alteon manual, Table 31, printed p. 77 | Enables a PCI retry response to target accesses to the FIFO when the FIFO cannot complete the operation. Not used for normal operation. |
| 15:8 | `min_dma` | established |  | Alteon manual, Table 31, printed p. 77 | Minimum number of PCI words each DMA channel keeps the bus before the other channel may use it, instead of alternating per burst. |
| 7:5 | `dma_write_max` | established |  | Alteon manual, Table 31, printed p. 77 | Forces termination of PCI write operations at a byte boundary. Boundaries the manual lists: disable, 4 or 8 (one bus width), 16, 32, 64, 128, 256, 1k. The manual gives no numeric encodings; the public Linux Alteon driver (v2.4.37) defines the write limits as 0x01 through 0x07 shifted into bits 7 to 5, which puts 128 bytes at encoding five. |
| 4:2 | `dma_read_max` | established |  | Alteon manual, Table 31, printed p. 77 | Forces termination of PCI read operations at a byte boundary, with the same boundary list as the write field. The public Linux Alteon driver (v2.4.37) likewise puts 128 bytes at encoding five. |
| 1 | `provide_length` | established |  | Alteon manual, Table 31, printed p. 77 | Use the non-standard PCI command that provides a transfer length indication. |
| 0 | `force_reset` | established |  | Alteon manual, Table 31, printed p. 77 | Write-only and self-clearing. Forces an immediate reset of the PCI interface and loses its state. |

### Register `window_base`

Window Base Address, the card-local address that the 2 KB memory window shows; the low 11 bits are ignored for window use. The eg driver parks it at the send ring pointer address (hex 3800) after each firmware download or EEPROM read and moves it to load firmware text, rodata and data. The manual gives no reset value.

### Register `dma_write_host_addr_high`

DMA Write Host Address, bits 63 to 32. A plain register, not a counter; if zero only a single address cycle is used. The manual gives no reset value.

### Register `dma_write_host_addr_low`

DMA Write Host Address, bits 31 to 0: the counter pointing at the next host location to be written. Its low three bits and those of the local address decide whether byte alignment is needed. The manual gives no reset value.

### Register `dma_read_host_addr_high`

DMA Read Host Address, bits 63 to 32. A plain register, not a counter. The manual gives no reset value.

### Register `dma_read_host_addr_low`

DMA Read Host Address, bits 31 to 0: the counter pointing at the next host location to be read. The manual gives no reset value.

### Register `dma_read_length`

DMA Read Length: a 16-bit byte counter (upper 16 bits unused), at most 65535 bytes per DMA. Initialise it after both addresses and before activating the DMA; do not write it during an active DMA. The DMA ends when it reaches zero and the FIFO has drained. A zero length with the low three host address bits zero completes at once. The manual gives no reset value.

### Register `dma_write_state`

DMA Write State, the state of the write channel that moves data from the card to the host. The manual gives no reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `fifo_local_error` | established |  | Alteon manual, Table 35, printed p. 84 | Read-only. FIFO error on the local-memory side of the FIFO. |
| 30 | `fifo_underrun` | established |  | Alteon manual, Table 35, printed p. 84 | Read-only. FIFO underrun; bit 31 says which side saw it. |
| 29 | `fifo_overrun` | established |  | Alteon manual, Table 35, printed p. 84 | Read-only. FIFO overrun; bit 31 says which side saw it. |
| 27 | `host_address_overflow` | established |  | Alteon manual, Table 35, printed p. 84 | Read-only. The host address incremented across a 32-bit address boundary. |
| 26 | `pci_parity_error` | established |  | Alteon manual, Table 35, printed p. 84 | Read-only. PCI parity error during the host write. |
| 25 | `pci_master_abort` | established |  | Alteon manual, Table 35, printed p. 84 | Read-only. The channel generated a PCI master abort. |
| 24 | `pci_target_abort` | established |  | Alteon manual, Table 35, printed p. 84 | Read-only. The channel received a PCI target abort. |
| 23 | `dma_progress` | established |  | Alteon manual, Table 35, printed p. 84 | Set when the channel writes any words to local memory. To clear it: read the state register, clear bit 2, write the result back. |
| 21 | `set_interrupt` | established |  | Alteon manual, Table 35, printed p. 84 | Set the host interrupt when this DMA completes. First implemented in Tigon revision 5. |
| 20 | `no_pci_mastering` | established |  | Alteon manual, Table 35, printed p. 84 | Blocks the channel from performing any PCI bus master operation. |
| 19 | `update_receive_producer` | established |  | Alteon manual, Table 35, printed p. 84 | Before the DMA starts, update the receive buffer producer to the local address. |
| 18 | `byte_bucket` | established |  | Alteon manual, Table 35, printed p. 84 | Send all data to the byte bucket, not to the PCI interface. |
| 17 | `disable_producer_compare` | established |  | Alteon manual, Table 35, printed p. 84 | Disables the default pause when the local read pointer reaches the receive buffer producer. |
| 16:12 | `valid_words` | established |  | Alteon manual, Table 35, printed p. 84 | Read-only. Number of valid 64-bit FIFO entries, up to 31; the normal empty value is 0. |
| 11 | `save_checksum` | established |  | Alteon manual, Table 35, printed p. 84 | Save the checksum after the DMA completes, with Long-format descriptors. |
| 10 | `clear_checksum` | established |  | Alteon manual, Table 35, printed p. 84 | Write-only. Clears the checksum before the DMA starts. |
| 9 | `enable_checksum` | established |  | Alteon manual, Table 35, printed p. 84 | Enables checksum calculation on the data. |
| 8:4 | `threshold` | established |  | Alteon manual, Table 35, printed p. 84 | Number of valid 64-bit FIFO entries before the channel requests the PCI bus; once the last word is in the FIFO the bus is requested until it empties. Must be 1 to 31; Tigon revision 5 maps 0 to 32 entries. |
| 3 | `force_32bit_pci` | established |  | Alteon manual, Table 35, printed p. 84 | Forces PCI operation as if on a 32-bit bus. |
| 2 | `dma_active` | established |  | Alteon manual, Table 35, printed p. 84 | Starts the channel. The hardware clears the bit when the DMA finishes. |
| 1 | `dma_no_swap` | established |  | Alteon manual, Table 35, printed p. 84; section 9.6.4 text, printed p. 85 | Disables the endian byte swap on data sent to the PCI bus. The swap is normally applied in groups of four bytes. The table's field text says data 'from the PCI bus', which the section's text contradicts for the write channel; the section text is followed here. |
| 0 | `dma_reset` | established |  | Alteon manual, section 9.6.4 text, printed p. 85 (Table 35 says read FIFO and read DMA, a copy slip) | Write-only. Clears the write FIFO and the write DMA. |

### Register `dma_write_local_addr`

DMA Write Local Address: a 23-bit counter into the first 8 MB of local memory, where data is read from. Does not change the receive or transmit consumer indexes. The manual gives no reset value.

### Register `dma_write_checksum`

DMA Write TCP/IP Checksum: 16-bit checksum total of data entering the FIFO from local memory. Cleared by writing zero or by a clear bit in the state register. The manual gives no reset value.

### Register `dma_write_length`

DMA Write Length: a 16-bit byte counter, same rules as the read length. The manual gives no reset value.

### Register `dma_read_state`

DMA Read State, the state of the read channel that moves data from the host to the card. The manual gives no reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `fifo_local_error` | established |  | Alteon manual, Table 34, printed p. 83 | Read-only. FIFO error on the local-memory side of the FIFO. |
| 30 | `fifo_underrun` | established |  | Alteon manual, Table 34, printed p. 83 | Read-only. FIFO underrun; bit 31 says which side saw it. |
| 29 | `fifo_overrun` | established |  | Alteon manual, Table 34, printed p. 83 | Read-only. FIFO overrun; bit 31 says which side saw it. |
| 27 | `host_address_overflow` | established |  | Alteon manual, Table 34, printed p. 83 | Read-only. The host address incremented across a 32-bit address boundary. |
| 26 | `pci_parity_error` | established |  | Alteon manual, Table 34, printed p. 83 | Read-only. PCI parity error during the host read. |
| 25 | `pci_master_abort` | established |  | Alteon manual, Table 34, printed p. 83 | Read-only. The channel generated a PCI master abort. |
| 24 | `pci_target_abort` | established |  | Alteon manual, Table 34, printed p. 83 | Read-only. The channel received a PCI target abort. |
| 23 | `dma_progress` | established |  | Alteon manual, Table 34, printed p. 83 | Set when the channel writes any words to local memory. To clear it: read the state register, clear bit 2, write the result back. |
| 20 | `no_pci_mastering` | established |  | Alteon manual, Table 34, printed p. 83 | Blocks the channel from performing any PCI bus master operation. |
| 19 | `invert_checksum` | established |  | Alteon manual, Table 34, printed p. 83 | Invert the checksum on reads of the checksum register. First implemented in Tigon revision 5. |
| 18 | `byte_bucket` | established |  | Alteon manual, Table 34, printed p. 83 | Drop all data before writing to local memory. |
| 17 | `update_transmit_producer` | established |  | Alteon manual, Table 34, printed p. 83 | When the DMA completes, write the local address to the transmit buffer producer register. |
| 16:12 | `empty_words` | established |  | Alteon manual, Table 34, printed p. 83 | Read-only. Number of empty 64-bit FIFO entries, up to 31; the normal empty value is 0x1f. |
| 11 | `save_checksum` | established |  | Alteon manual, Table 34, printed p. 83 | Save the checksum after the DMA completes, with Mini-format descriptors not in use. |
| 10 | `clear_checksum` | established |  | Alteon manual, Table 34, printed p. 83 | Write-only. Clears the checksum before the DMA starts. |
| 9 | `enable_checksum` | established |  | Alteon manual, Table 34, printed p. 83 | Enables checksum calculation on the data. |
| 8:4 | `threshold` | established |  | Alteon manual, Table 34, printed p. 83 | Number of empty 64-bit FIFO entries before the channel requests the PCI bus. Must be 1 to 31; Tigon revision 5 maps 0 to 32 entries. |
| 3 | `force_32bit_pci` | established |  | Alteon manual, Table 34, printed p. 83 | Forces PCI operation as if on a 32-bit bus. |
| 2 | `dma_active` | established |  | Alteon manual, Table 34, printed p. 83 | Starts the channel. The hardware clears the bit when the DMA finishes. |
| 1 | `dma_no_swap` | established |  | Alteon manual, Table 34, printed p. 83 | Disables the endian byte swap on data received from the PCI bus. The swap is normally applied in groups of four bytes. |
| 0 | `dma_reset` | established |  | Alteon manual, Table 34, printed p. 83 | Write-only. Clears the read FIFO and the read DMA. |

### Register `dma_read_local_addr`

DMA Read Local Address: a 23-bit counter into the first 8 MB of local memory, where data is written. Does not change the receive or transmit producer indexes. The manual gives no reset value.

### Register `dma_read_checksum`

DMA Read TCP/IP Checksum: 16-bit checksum total of data entering local memory from the FIFO; reads inverted when the Invert Checksum bit of the read state register is set. The manual gives no reset value.

### Register `cpu_state`

CPU A State. The eg driver halts the processor before loading firmware, writes the start address to the CPU A program counter, clears halt to start it, and one second after a reset tests the ROM fail bit to decide whether the card passed its own start-up. The manual gives no reset value for the whole register; the ROM fail bit alone is stated to be set by reset.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 24 | `bad_memory_alignment` | established |  | Alteon manual, Table 41, printed pp. 98 to 99 | Read-only. A load or store ran with address bits 1:0 invalid for its width. |
| 23 | `invalid_instruction_fetch` | established |  | Alteon manual, Table 41, printed pp. 98 to 99 | Read-only. The program counter's upper two bits indicate flash or internal register access, or bits 29 to 24 are non-zero. |
| 22 | `invalid_data_fetch` | established |  | Alteon manual, Table 41, printed pp. 98 to 99 | Read-only. A data reference with bits 29 to 24 non-zero. |
| 21 | `page0_instruction_reference` | established |  | Alteon manual, Table 41, printed pp. 98 to 99 | Read-only. When enabled, the program counter is in the lower 128 bytes of SRAM. |
| 20 | `page0_data_reference` | established |  | Alteon manual, Table 41, printed pp. 98 to 99 | Read-only. When enabled, a data reference went to the lower 128 bytes of SRAM. |
| 19 | `invalid_instruction` | established |  | Alteon manual, Table 41, printed pp. 98 to 99 | Read-only. An invalid instruction was fetched. |
| 18 | `halt_instruction_executed` | established |  | Alteon manual, Table 41, printed pp. 98 to 99 | Read-only. The CPU halt instruction ran. |
| 17 | `hardware_breakpoint` | established |  | Alteon manual, Table 41, printed pp. 98 to 99 | Read-only. When enabled, the hardware breakpoint was reached. |
| 16 | `halt_cpu` | established |  | Alteon manual, Table 41, printed p. 99; IRIX source, eg_stopFW and eg_startFW | Set by the host to halt the processor. The eg driver sets it before touching card memory and clears it (with single step) to start firmware. |
| 15 | `flush_icache` | established |  | Alteon manual, Table 41, printed pp. 98 to 99 | Write-only, self-clearing; flushes the instruction cache. First implemented in Tigon revision 5. |
| 5 | `enable_watchdog` | established |  | Alteon manual, Table 41, printed pp. 98 to 99 | Enables the watchdog reset state machine, used with the Watchdog Clear register. Disabled after a reset. |
| 4 | `rom_fail` | established |  | Alteon manual, Table 41, printed p. 99, and section 3.12, printed p. 32 | Set by reset and cleared by the boot ROM after it has loaded code from the serial EEPROM or flash. The eg driver reads it one second after a reset and gives up on the card if it is still set. |
| 3 | `enable_dcache` | established |  | Alteon manual, Table 41, printed pp. 98 to 99 | Enables the data cache. |
| 2 | `enable_page0_halt` | established |  | Alteon manual, Table 41, printed pp. 98 to 99 | References to the first 128 bytes of SRAM force the CPU to halt. |
| 1 | `single_step` | established |  | Alteon manual, Table 41, printed p. 99 | Advances the program counter one cycle. |
| 0 | `reset_cpu` | established |  | Alteon manual, Table 41, printed p. 99 | Self-clearing. Resets the internal processor. |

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
| 30 | `fatal` | established |  | IRIX source, eg_initialize | Firmware reports fatal errors. The eg driver sets it. |
| 14 | `dont_rupt_recvs` | established |  | IRIX source, Tigon header definition of the mode word | Suppress the host interrupt for receives. The eg driver leaves it clear. |
| 13 | `dont_rupt_sends` | established |  | IRIX source, Tigon header definition of the mode word | Suppress the host interrupt for send completions. The eg driver leaves it clear. |
| 12 | `dont_rupt_events` | established |  | IRIX source, Tigon header definition of the mode word | Suppress the host interrupt for events. The eg driver leaves it clear. |
| 9 | `dont_frag_jumbos` | established |  | shipped driver object, eg_initialize | Do not fragment jumbo frames. The late driver build sets it; the earlier source does not. |
| 4 | `byte_swap_data` | established |  | IRIX source, Tigon header definition of the mode word | Byte swap of frame data. The eg driver leaves it clear. |
| 3 | `warn` | established |  | IRIX source, eg_initialize | Firmware reports warnings. The eg driver sets it. |
| 2 | `word_swap_bd` | established |  | IRIX source, eg_initialize; shipped driver object, eg_initialize | Word swap of buffer descriptors, as read from host memory. The eg driver sets it. |
| 1 | `byte_swap_bd` | established |  | IRIX source, Tigon header definition of the mode word | Byte swap of buffer descriptors. The eg driver leaves it clear. |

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
