<!-- generated from devices/crime/registers.toml by defs-gen - do not edit, change the source -->
<!-- defs-gen 4 -->
<!-- input sha256 58b20eb998c78691e4eab2ce0342021f50e858481284c08a1e2cc5e0c10916d4 -->

# CRIME (O2 memory controller, CPU interface and interrupts)

Offsets are byte offsets from the CRIME register base, physical 0x14000000, and every register is 64 bits wide. The specification says the CPU interface and memory controller registers take doubleword accesses only. Grades: established means the CRIME 1.5 Specification states it, with the table cited on each item; inferred means a register or field that the census of the shipped binaries reaches and the specification does not list. The reset column is unknown for every register because the specification gives reset values per field, not per 64-bit register; those field resets are named in the register doc. Bits the specification does not name are not transcribed. The rendering engine (base 0x15000000) is not in this unit: the specification's rendering engine chapter is an empty stub in revision 0.3.

Unit `crime`, macro prefix `CRIME`.
Default source: CRIME 1.5 Specification, revision 0.3 (2 June 1997).

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| crime | byte | Byte offsets from the CRIME register base, physical 0x14000000. |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `crm_id` | 0x0 | r | 64 |  | crime | unknown | established | CRIME 1.5 Specification, Table 5-8, p. 5-26 |
| `crm_control` | 0x8 | rw | 64 |  | crime | unknown | established | CRIME 1.5 Specification, Table 5-9, pp. 5-26 to 5-27 |
| `crm_intstat` | 0x10 | r | 64 |  | crime | unknown | established | CRIME 1.5 Specification, Table 5-10, p. 5-28 |
| `crm_intmask` | 0x18 | rw | 64 |  | crime | unknown | established | CRIME 1.5 Specification, Table 5-11, p. 5-29 |
| `crm_softint` | 0x20 | rw | 64 |  | crime | unknown | established | CRIME 1.5 Specification, Table 5-12, p. 5-29 |
| `crm_hardint` | 0x28 | rw | 64 |  | crime | unknown | established | CRIME 1.5 Specification, Table 5-13, pp. 5-29 to 5-30 |
| `crm_watchdog` | 0x30 | rw | 64 |  | crime | unknown | established | CRIME 1.5 Specification, Table 5-14, p. 5-30 |
| `crm_timer` | 0x38 | rw | 64 |  | crime | unknown | established | CRIME 1.5 Specification, Table 5-15, p. 5-31 |
| `crm_cpu_error_addr` | 0x40 | r | 64 |  | crime | unknown | established | CRIME 1.5 Specification, Table 5-16, p. 5-32 |
| `crm_cpu_error_stat_1_1` | 0x48 | rw | 64 |  | crime | unknown | established | CRIME 1.5 Specification, Table 5-17, p. 5-32; the 1.1 location per the note on Table 5-7 |
| `cpu_error_enable` | 0x50 | w | 64 |  | crime | unknown | inferred | census: stored by the shipped kernel and PROM; the specification has no register here |
| `vice_error_addr` | 0x58 | r | 64 |  | crime | unknown | inferred | census: read by the shipped exception handlers and monitor; the specification has no register here |
| `mc_control` | 0x200 | rw | 64 |  | crime | unknown | established | CRIME 1.5 Specification, Table 6-13, p. 6-30 |
| `mc_bank_control` | 0x208 | rw | 64 | 8 | crime | unknown | established | CRIME 1.5 Specification, Table 6-14, p. 6-32 |
| `mc_refresh` | 0x248 | rw | 64 |  | crime | unknown | established | CRIME 1.5 Specification, Table 6-15, p. 6-32 |
| `mc_mem_error_stat` | 0x250 | rw | 64 |  | crime | unknown | established | CRIME 1.5 Specification, Table 6-16, pp. 6-32 to 6-33 |
| `mc_mem_error_addr` | 0x258 | r | 64 |  | crime | unknown | established | CRIME 1.5 Specification, Table 6-17, p. 6-34 |
| `mc_ecc_syndrome` | 0x260 | r | 64 |  | crime | unknown | established | CRIME 1.5 Specification, Table 6-18, p. 6-34 |
| `mc_ecc_check` | 0x268 | r | 64 |  | crime | unknown | established | CRIME 1.5 Specification, Table 6-19, p. 6-34 |
| `mc_ecc_replace` | 0x270 | rw | 64 |  | crime | unknown | established | CRIME 1.5 Specification, Table 6-20, p. 6-35 |
| `crm_cpu_error_stat` | 0x4048 | rw | 64 |  | crime | unknown | established | CRIME 1.5 Specification, Table 5-17, p. 5-32, and the note on Table 5-7 |

### Register `crm_id`

ID-Revision. The specification's reset values are ID value 0xB and revision 1, per field. Table 5-8 gives no reset for bits 63:8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:4 | `id_value` | established |  | CRIME 1.5 Specification, Table 5-8, p. 5-26 |  |
| 3:0 | `revision` | established |  | CRIME 1.5 Specification, Table 5-8, p. 5-26 |  |

### Register `crm_control`

CPU interface control. Bits 13, 12 and 10 are marked not used in CRIME 1.5. Juice mode resets to 001 and endianness is read-only with no reset. Bit 11 is set by software or the watchdog and cleared by hardware.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13 | `r5000_sysad_parity_gen` | established |  | CRIME 1.5 Specification, Table 5-9, pp. 5-26 to 5-27 |  |
| 12 | `crime_sysad_check` | established |  | CRIME 1.5 Specification, Table 5-9, pp. 5-26 to 5-27 |  |
| 11 | `cold_reset` | established |  | CRIME 1.5 Specification, Table 5-9, pp. 5-26 to 5-27 |  |
| 10 | `soft_reset` | established |  | CRIME 1.5 Specification, Table 5-9, pp. 5-26 to 5-27 |  |
| 9 | `watchdog_enable` | established |  | CRIME 1.5 Specification, Table 5-9, pp. 5-26 to 5-27 |  |
| 8 | `endianness` | established |  | CRIME 1.5 Specification, Table 5-9, pp. 5-26 to 5-27 |  |
| 7:5 | `juice_mode` | established |  | CRIME 1.5 Specification, Table 5-9, pp. 5-26 to 5-27 |  |

### Register `crm_intstat`

Interrupt status. Every field resets to 0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `vice` | established |  | CRIME 1.5 Specification, Table 5-10, p. 5-28 |  |
| 30 | `cpu_syscorerr` | established |  | CRIME 1.5 Specification, Table 5-10, p. 5-28 |  |
| 29:28 | `software` | established |  | CRIME 1.5 Specification, Table 5-10, p. 5-28 |  |
| 27 | `re_idle_level` | established |  | CRIME 1.5 Specification, Table 5-10, p. 5-28 |  |
| 26 | `re_fifo_full_level` | established |  | CRIME 1.5 Specification, Table 5-10, p. 5-28 |  |
| 25 | `re_fifo_empty_level` | established |  | CRIME 1.5 Specification, Table 5-10, p. 5-28 |  |
| 24 | `re_idle_edge` | established |  | CRIME 1.5 Specification, Table 5-10, p. 5-28 |  |
| 23 | `re_fifo_full_edge` | established |  | CRIME 1.5 Specification, Table 5-10, p. 5-28 |  |
| 22 | `re_fifo_empty_edge` | established |  | CRIME 1.5 Specification, Table 5-10, p. 5-28 |  |
| 21 | `memory_error` | established |  | CRIME 1.5 Specification, Table 5-10, p. 5-28 |  |
| 20 | `cpu_interface_error` | established |  | CRIME 1.5 Specification, Table 5-10, p. 5-28 |  |
| 19:16 | `gbe` | established |  | CRIME 1.5 Specification, Table 5-10, p. 5-28 |  |
| 15:0 | `mace` | established |  | CRIME 1.5 Specification, Table 5-10, p. 5-28 |  |

### Register `crm_intmask`

Interrupt enable, one bit per interrupt status bit: 1 enables it. Every bit resets to 0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `enable` | established |  | CRIME 1.5 Specification, Table 5-11, p. 5-29 |  |

### Register `crm_softint`

Software interrupt. The table also lists bits 31:30 with interrupt-style text and no function name; they are not transcribed.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29:28 | `software` | established |  | CRIME 1.5 Specification, Table 5-12, p. 5-29 |  |
| 24:0 | `interrupts` | established |  | CRIME 1.5 Specification, Table 5-12, p. 5-29 |  |

### Register `crm_hardint`

Hardware interrupt. The table gives access per field: 31, 27 to 25, 21, 20 and 15:0 are read-only; 30, 29:28, 24 to 22 and 19:16 are read/write. Every field resets to 0. The access letter here is the register's combined access.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `vice` | established |  | CRIME 1.5 Specification, Table 5-13, pp. 5-29 to 5-30 |  |
| 30 | `cpu_syscorerr_edge` | established |  | CRIME 1.5 Specification, Table 5-13, pp. 5-29 to 5-30 |  |
| 29:28 | `software` | established |  | CRIME 1.5 Specification, Table 5-13, pp. 5-29 to 5-30 |  |
| 27 | `re_idle_level` | established |  | CRIME 1.5 Specification, Table 5-13, pp. 5-29 to 5-30 |  |
| 26 | `re_fifo_full_level` | established |  | CRIME 1.5 Specification, Table 5-13, pp. 5-29 to 5-30 |  |
| 25 | `re_fifo_empty_level` | established |  | CRIME 1.5 Specification, Table 5-13, pp. 5-29 to 5-30 |  |
| 24 | `re_idle_edge` | established |  | CRIME 1.5 Specification, Table 5-13, pp. 5-29 to 5-30 |  |
| 23 | `re_fifo_full_edge` | established |  | CRIME 1.5 Specification, Table 5-13, pp. 5-29 to 5-30 |  |
| 22 | `re_fifo_empty_edge` | established |  | CRIME 1.5 Specification, Table 5-13, pp. 5-29 to 5-30 |  |
| 21 | `memory_error` | established |  | CRIME 1.5 Specification, Table 5-13, pp. 5-29 to 5-30 |  |
| 20 | `cpu_interface_error` | established |  | CRIME 1.5 Specification, Table 5-13, pp. 5-29 to 5-30 |  |
| 19:16 | `gbe_edge` | established |  | CRIME 1.5 Specification, Table 5-13, pp. 5-29 to 5-30 |  |
| 15:0 | `mace` | established |  | CRIME 1.5 Specification, Table 5-13, pp. 5-29 to 5-30 |  |

### Register `crm_watchdog`

Watchdog timer. For CRIME 1.5 the specification gives a hard reset at 1.0 second, with an internal flag at 0.5 seconds; the 0.5 second soft time-out is the CRIME 1.1 behavior. The counter ticks every 64 cycles of the 66.7 MHz clock. The timing text is a draft note in the specification, so only the field layout is transcribed here.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 20 | `soft_timeout` | established |  | CRIME 1.5 Specification, Table 5-14, p. 5-30 |  |
| 19:0 | `value` | established |  | CRIME 1.5 Specification, Table 5-14, p. 5-30 |  |

### Register `crm_timer`

Crime timer: a 32-bit value field that resets to 0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `value` | established |  | CRIME 1.5 Specification, Table 5-15, p. 5-31 |  |

### Register `crm_cpu_error_addr`

CPU error address. The field holds address bits 33:2 of a CPU programmed I/O error, which the specification says is set on a SysAD parity error or an invalid address. Resets to 0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `address` | established |  | CRIME 1.5 Specification, Table 5-16, p. 5-32 |  |

### Register `crm_cpu_error_stat_1_1`

CPU/VICE error status at the CRIME 1.1 location. The specification gives the CRIME 1.5 address as 0x4048 and says the CRIME 1.1 address is 0x48. Which chip revision the O2 carries is not settled by this unit. The field bits are the CRIME 1.5 table's; that table marks bits 8:3 new in 1.5, so the 1.1 layout is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8:3 | `pio_address_39_34` | unknown |  | CRIME 1.5 Specification, Table 5-17, p. 5-32; the 1.1 location per the note on Table 5-7 |  |
| 2 | `cpu_illegal_address` | unknown |  | CRIME 1.5 Specification, Table 5-17, p. 5-32; the 1.1 location per the note on Table 5-7 |  |
| 1 | `vice_write_parity` | unknown |  | CRIME 1.5 Specification, Table 5-17, p. 5-32; the 1.1 location per the note on Table 5-7 |  |
| 0 | `cpu_write_parity` | unknown |  | CRIME 1.5 Specification, Table 5-17, p. 5-32; the 1.1 location per the note on Table 5-7 |  |

### Register `cpu_error_enable`

Not in the CRIME 1.5 map. The shipped code writes it and no read is seen, so the access letter is write only. The name is a working label from the README and is unchecked; the field layout is unknown.

### Register `vice_error_addr`

Not in the CRIME 1.5 map. The shipped code reads it on a CPU bus error and nothing tests its bits. The name is a working label from the README and is unchecked; the field layout is unknown.

### Register `mc_control`

Memory controller status and control. Both bits reset to 0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `ecc_replacement_select` | established |  | CRIME 1.5 Specification, Table 6-13, p. 6-30 |  |
| 0 | `ecc_enable` | established |  | CRIME 1.5 Specification, Table 6-13, p. 6-30 |  |

### Register `mc_bank_control`

Bank 0 to bank 7 control, eight registers at a stride of 8 bytes. Bits 4:0 reset to the bank number, so bank n resets to n. A 16 Mbit SDRAM compares address bits 29:25 against bits 4:0, and a 64 Mbit SDRAM compares bits 29:27 against bits 4:2.

Array of 8 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8 | `sdram_size` | established |  | CRIME 1.5 Specification, Table 6-14, p. 6-32 |  |
| 4:0 | `bank_select` | established |  | CRIME 1.5 Specification, Table 6-14, p. 6-32 |  |

### Register `mc_refresh`

Refresh counter. The specification gives the reset as "count value" and no number, so the reset is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10:0 | `refresh_count` | established |  | CRIME 1.5 Specification, Table 6-15, p. 6-32 |  |

### Register `mc_mem_error_stat`

Memory error status. Set by hardware and cleared by software; a memory error also raises the memory error interrupt. All bits are active high and reset to 0. Bit 19 is reserved.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27 | `rmw_invalid_address` | established |  | CRIME 1.5 Specification, Table 6-16, pp. 6-32 to 6-33 |  |
| 26 | `write_invalid_address` | established |  | CRIME 1.5 Specification, Table 6-16, pp. 6-32 to 6-33 |  |
| 25 | `read_invalid_address` | established |  | CRIME 1.5 Specification, Table 6-16, pp. 6-32 to 6-33 |  |
| 24 | `rmw_ecc_read_error` | established |  | CRIME 1.5 Specification, Table 6-16, pp. 6-32 to 6-33 |  |
| 23 | `ecc_read_error` | established |  | CRIME 1.5 Specification, Table 6-16, pp. 6-32 to 6-33 |  |
| 22 | `multiple_hard_errors` | established |  | CRIME 1.5 Specification, Table 6-16, pp. 6-32 to 6-33 |  |
| 21 | `hard_error` | established |  | CRIME 1.5 Specification, Table 6-16, pp. 6-32 to 6-33 |  |
| 20 | `soft_error` | established |  | CRIME 1.5 Specification, Table 6-16, pp. 6-32 to 6-33 |  |
| 18 | `cpu_access` | established |  | CRIME 1.5 Specification, Table 6-16, pp. 6-32 to 6-33 |  |
| 17 | `vice_access` | established |  | CRIME 1.5 Specification, Table 6-16, pp. 6-32 to 6-33 |  |
| 16 | `gbe_access` | established |  | CRIME 1.5 Specification, Table 6-16, pp. 6-32 to 6-33 |  |
| 15 | `re_access` | established |  | CRIME 1.5 Specification, Table 6-16, pp. 6-32 to 6-33 |  |
| 14:8 | `re_source_id` | established |  | CRIME 1.5 Specification, Table 6-16, pp. 6-32 to 6-33 |  |
| 7 | `mace_access` | established |  | CRIME 1.5 Specification, Table 6-16, pp. 6-32 to 6-33 |  |
| 6:0 | `mace_source_id` | established |  | CRIME 1.5 Specification, Table 6-16, pp. 6-32 to 6-33 |  |

### Register `mc_mem_error_addr`

Memory error address. Resets to 0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29:0 | `address` | established |  | CRIME 1.5 Specification, Table 6-17, p. 6-34 |  |

### Register `mc_ecc_syndrome`

ECC syndrome bits for the 256-bit memory word, one byte per 64-bit slice. Resets to 0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `syndrome_255_192` | established |  | CRIME 1.5 Specification, Table 6-18, p. 6-34 |  |
| 23:16 | `syndrome_191_128` | established |  | CRIME 1.5 Specification, Table 6-18, p. 6-34 |  |
| 15:8 | `syndrome_127_64` | established |  | CRIME 1.5 Specification, Table 6-18, p. 6-34 |  |
| 7:0 | `syndrome_63_0` | established |  | CRIME 1.5 Specification, Table 6-18, p. 6-34 |  |

### Register `mc_ecc_check`

ECC check bits generated by the hardware for the 256-bit memory word, one byte per 64-bit slice. Resets to 0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `check_255_192` | established |  | CRIME 1.5 Specification, Table 6-19, p. 6-34 |  |
| 23:16 | `check_191_128` | established |  | CRIME 1.5 Specification, Table 6-19, p. 6-34 |  |
| 15:8 | `check_127_64` | established |  | CRIME 1.5 Specification, Table 6-19, p. 6-34 |  |
| 7:0 | `check_63_0` | established |  | CRIME 1.5 Specification, Table 6-19, p. 6-34 |  |

### Register `mc_ecc_replace`

ECC replacement check bits, used in place of the generated check bits when ecc_replacement_select is set. The one byte is replicated four times to make the 32 check bits. Resets to 0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `replacement_check` | established |  | CRIME 1.5 Specification, Table 6-20, p. 6-35 |  |

### Register `crm_cpu_error_stat`

CPU/VICE error status at the CRIME 1.5 location, moved to its own 16K page so that user programs can map it without the rest of the CPU interface. Set by hardware and cleared by software. The write-parity flags are no longer supported because SysADC is not used in CRIME 1.5. The address field is marked as new in 1.5 if it can be implemented, and its reset is XX.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8:3 | `pio_address_39_34` | established |  | CRIME 1.5 Specification, Table 5-17, p. 5-32, and the note on Table 5-7 |  |
| 2 | `cpu_illegal_address` | established |  | CRIME 1.5 Specification, Table 5-17, p. 5-32, and the note on Table 5-7 |  |
| 1 | `vice_write_parity` | established |  | CRIME 1.5 Specification, Table 5-17, p. 5-32, and the note on Table 5-7 |  |
| 0 | `cpu_write_parity` | established |  | CRIME 1.5 Specification, Table 5-17, p. 5-32, and the note on Table 5-7 |  |
