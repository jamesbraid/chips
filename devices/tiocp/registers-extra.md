<!-- generated from devices/tiocp/registers-extra.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 4f41af20f3d1ab3adc3d31c23db723e5e5be9b697da0f9811b454881c0e8f2d6 -->

# TIOCP registers and constants outside the census

SGI's Linux Altix platform code (v5.3) defines the TIOCP register block as struct tiocp. The census unit holds the offsets the shipped IRIX accessors reach; this unit holds what the header defines beyond them and the constants of the provider. Names, offsets and layouts are software definitions.

Unit `tiocp_extra`, macro prefix `TIOCP`.
Default source: SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tiocp.h, pcibr_provider.h, arch/ia64/sn/pci/pcibr/.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `stat` | 0x8 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `err_upper` | 0x10 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `intr_upper` | 0x30 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `tst_pin_ctrl` | 0x70 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `pci_err_upper` | 0xd0 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `buf_addr_match_upper` | 0x300 | rw | 64 | 16 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `buf_addr_match_lower` | 0x308 | rw | 64 | 16 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `buf_count_flush_w_touch` | 0x400 | rw | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `buf_count_flush_wo_touch` | 0x408 | rw | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `buf_count_inflight` | 0x410 | rw | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `buf_count_prefetch` | 0x418 | rw | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `buf_count_total_pci_retry` | 0x420 | rw | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `buf_count_max_pci_retry` | 0x428 | rw | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `buf_count_max_latency` | 0x430 | rw | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `buf_count_clear_all` | 0x438 | rw | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `pcix_timeout` | 0x638 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `ct_debug_ctl` | 0x700 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `br_debug_ctl` | 0x708 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `mux3_debug_ctl` | 0x710 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `mux4_debug_ctl` | 0x718 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `mux5_debug_ctl` | 0x720 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `mux6_debug_ctl` | 0x728 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `mux7_debug_ctl` | 0x730 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `pcix_read_buf_64_cp_buf_addr` | 0xa00 | rw | 64 | 16 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `pcix_read_buf_64_cp_buf_attr` | 0xa08 | rw | 64 | 16 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `pcix_write_buf_64_cp_buf_addr` | 0xb00 | rw | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `pcix_write_buf_64_cp_buf_attr` | 0xb08 | rw | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `pcix_write_buf_64_cp_buf_valid` | 0xb10 | rw | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `int_ate_mp` | 0x14000 | rw | 64 | 1024 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `wr_req_lower` | 0x18000 | rw | 64 | 256 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `wr_req_upper` | 0x18800 | rw | 64 | 256 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `wr_req_parity` | 0x19000 | rw | 64 | 256 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `rd_resp_lower` | 0x1c000 | rw | 64 | 512 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `rd_resp_upper` | 0x1d000 | rw | 64 | 512 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |
| `rd_resp_parity` | 0x1e000 | rw | 64 | 512 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (struct tiocp) |

### Register `stat`

Widget status (`cp_stat`), second word of the standard widget block. Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 43:40 | `tx_req_credit_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39:36 | `tx_rsp_credit_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:34 | `pci_x_speed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `pci_x_active` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:12 | `rx_req_credit_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `err_upper`

Widget error address, upper word (`cp_err_upper`); the lower word is the census register `bus_err`. Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21:0 | `upp_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `intr_upper`

Widget interrupt destination, upper word (`cp_intr_upper`); the lower word is the census register `intr_dst_target_id`. Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21:0 | `upp_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `tst_pin_ctrl`

Test pin control (`cp_tst_pin_ctrl`). Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:14 | `nib7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:12 | `nib6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:10 | `nib5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:8 | `nib4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:6 | `nib3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:4 | `nib2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:2 | `nib1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1:0 | `nib0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `pci_err_upper`

PCI error address, upper word (`cp_pci_err_upper`); the lower word is the census register `pci_bus_addr`. Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `pci_cmd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `pci_dac` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `pci_dev_master` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25:24 | `pci_vdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:22 | `pci_dev_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:0 | `pci_uaddr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `buf_addr_match_upper`

Buffer address match registers: sixteen pairs, upper word then lower word. Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

Array of 16 registers, stride 16.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `filled` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `armed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `flush` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `xerr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `pkterr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `timeout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `prefetch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `precise` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:0 | `upp_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `buf_addr_match_lower`

Buffer address match, lower words (second word of each pair). Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

Array of 16 registers, stride 16.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `filled` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `armed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `flush` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `xerr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59 | `pkterr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `timeout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57 | `prefetch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 56 | `precise` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:32 | `upp_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:0 | `low_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `buf_count_flush_w_touch`

Performance monitor word `flush_w_touch` of block n; eight blocks, 0x40 bytes apart. Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

Array of 8 registers, stride 64.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `touch_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `buf_count_flush_wo_touch`

Performance monitor word `flush_wo_touch` of block n; eight blocks, 0x40 bytes apart. Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

Array of 8 registers, stride 64.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `notouch_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `buf_count_inflight`

Performance monitor word `inflight` of block n; eight blocks, 0x40 bytes apart. Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

Array of 8 registers, stride 64.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `inflight_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `buf_count_prefetch`

Performance monitor word `prefetch` of block n; eight blocks, 0x40 bytes apart. Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

Array of 8 registers, stride 64.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `prefetch_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `buf_count_total_pci_retry`

Performance monitor word `total_pci_retry` of block n; eight blocks, 0x40 bytes apart. Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

Array of 8 registers, stride 64.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `retry_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `buf_count_max_pci_retry`

Performance monitor word `max_pci_retry` of block n; eight blocks, 0x40 bytes apart. Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

Array of 8 registers, stride 64.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `max_retry_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `buf_count_max_latency`

Performance monitor word `max_latency` of block n; eight blocks, 0x40 bytes apart. Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

Array of 8 registers, stride 64.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `max_latency_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `buf_count_clear_all`

Performance monitor word `clear_all` of block n; eight blocks, 0x40 bytes apart. Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

Array of 8 registers, stride 64.

### Register `pcix_timeout`

PCI-X timeout (`cp_pcix_timeout`), eighth word of the PCI-X block. Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:0 | `time_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ct_debug_ctl`

Coretalk debug control (`cp_ct_debug_ctl`). The debug registers exist on the TIOCP only; the PIC leaves this range as padding. Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `nib7_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `nib7_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `nib6_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `nib6_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `nib5_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `nib5_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `nib4_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `nib4_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `nib3_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `nib3_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `nib2_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `nib2_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `nib1_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `nib1_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `nib0_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `nib0_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `br_debug_ctl`

Bridge debug control (`cp_br_debug_ctl`). Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30:28 | `nib7_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `nib6_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `nib5_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `nib4_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `nib3_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `nib2_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `nib1_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `nib0_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `mux3_debug_ctl`

Debug mux control (`cp_mux3_debug_ctl`). Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `nib7_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `nib7_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `nib6_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `nib6_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `nib5_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `nib5_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `nib4_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `nib4_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `nib3_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `nib3_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `nib2_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `nib2_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `nib1_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `nib1_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `nib0_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `nib0_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `mux4_debug_ctl`

Debug mux control (`cp_mux4_debug_ctl`). Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `nib7_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `nib7_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `nib6_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `nib6_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `nib5_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `nib5_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `nib4_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `nib4_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `nib3_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `nib3_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `nib2_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `nib2_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `nib1_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `nib1_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `nib0_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `nib0_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `mux5_debug_ctl`

Debug mux control (`cp_mux5_debug_ctl`). Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `nib7_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `nib7_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `nib6_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `nib6_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `nib5_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `nib5_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `nib4_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `nib4_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `nib3_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `nib3_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `nib2_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `nib2_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `nib1_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `nib1_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `nib0_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `nib0_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `mux6_debug_ctl`

Debug mux control (`cp_mux6_debug_ctl`). Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `nib7_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `nib7_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `nib6_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `nib6_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `nib5_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `nib5_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `nib4_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `nib4_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `nib3_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `nib3_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `nib2_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `nib2_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `nib1_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `nib1_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `nib0_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `nib0_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `mux7_debug_ctl`

Debug mux control (`cp_mux7_debug_ctl`). Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `nib7_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `nib7_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `nib6_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `nib6_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `nib5_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `nib5_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `nib4_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `nib4_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `nib3_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `nib3_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `nib2_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `nib2_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `nib1_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `nib1_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `nib0_nib_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `nib0_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `pcix_read_buf_64_cp_buf_addr`

PCI-X read buffer n, address word. Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

Array of 16 registers, stride 16.

### Register `pcix_read_buf_64_cp_buf_attr`

PCI-X read buffer n, attribute word. Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

Array of 16 registers, stride 16.

### Register `pcix_write_buf_64_cp_buf_addr`

PCI-X write buffer n, address word. Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

Array of 8 registers, stride 32.

### Register `pcix_write_buf_64_cp_buf_attr`

PCI-X write buffer n, attribute word. Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

Array of 8 registers, stride 32.

### Register `pcix_write_buf_64_cp_buf_valid`

PCI-X write buffer n, valid word. Offset, width and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

Array of 8 registers, stride 32.

### Register `int_ate_mp`

Internal translation entries with manual parity generation (`cp_int_ate_ram_mp`); the automatic-parity copy is the census register `int_ate`. No IRIX routine reaches it. Offset and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

Array of 1024 registers, stride 8.

### Register `wr_req_lower`

Write request RAM, lower data bank (`cp_wr_req_lower`). Offset and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

Array of 256 registers, stride 8.

### Register `wr_req_upper`

Write request RAM, upper data bank (`cp_wr_req_upper`). Offset and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

Array of 256 registers, stride 8.

### Register `wr_req_parity`

Write request RAM, parity bank (`cp_wr_req_parity`). Offset and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

Array of 256 registers, stride 8.

### Register `rd_resp_lower`

Read response RAM, lower data bank (`cp_rd_resp_lower`). The PIC has no read response RAM. Offset and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

Array of 512 registers, stride 8.

### Register `rd_resp_upper`

Read response RAM, upper data bank. Offset and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

Array of 512 registers, stride 8.

### Register `rd_resp_parity`

Read response RAM, parity bank. Offset and name are the header definition. Access direction is not stated; no code read reaches it, so its behaviour is unknown.

Array of 512 registers, stride 8.

## Words

| Word | Width | Grade | Source |
|---|---|---|---|
| `ARBITRATION_PRIORITY` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `ATE` | 64 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pcibr_provider.h (PCI32_ATE_*), arch/ia64/sn/pci/pcibr/pcibr_dma.c |
| `BUS_ERROR_ADDR_LOWER` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `BUS_SIDE_ERROR_ADDR_LOWER` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `BUS_SIDE_ERROR_CMD_WRD` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `CONTROL_BITS` | 64 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pcibr_provider.h (PCIBR_CTRL_PAGE_SIZE), arch/ia64/sn/pci/pcibr/pcibr_provider.c (pcibr_bus_fixup) |
| `DEVICE_BITS` | 64 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pcibr_provider.h (PCIBR_DEV_SWAP_DIR), pcibr_dma.c (pcibr_dmamap_ate32) |
| `DMA_ERROR_ATTRIBUTE` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `ERROR_INTERRUPT_VIEW` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `EVEN_READ_RSP_BUFFER` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `HOST_ERROR_INTERRUPT` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `ID` | 32 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/sn/include/xtalk/xwidgetdev.h (WIDGET_*), arch/ia64/include/asm/sn/pcibr_provider.h |
| `INTERNAL_RAM_PARITY_ERROR` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `INTERRUPT_DEVICE` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `INTERRUPT_MODE` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `INT_ADDR` | 64 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (TIOCP_HOST_INTR_ADDR), arch/ia64/sn/pci/pcibr/pcibr_reg.c (pcireg_intr_addr_addr_set) |
| `INT_PIN_BITS` | 64 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/sn/pci/pcibr/pcibr_provider.c (pcibr_target_interrupt, pcibr_force_interrupt), pcibr_reg.c |
| `INT_STATUS` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `LINK_SIDE_ERROR_CMD_WRD` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `MULTIPLE_INTERRUPT` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `ODD_READ_RSP_BUFFER` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `PAGE_MAP_FAULT_ADD` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `PCI32_MAPPED_ADDR` | 32 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pcibr_provider.h (PCI32_MAPPED_BASE, ATE_SWAPSHIFT), pcibr_dma.c (pcibr_dmamap_ate32) |
| `PCI64_DMA_ADDR` | 64 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pcibr_provider.h (PCI64_ATTR_*), tiocp.h, arch/ia64/sn/pci/pcibr/pcibr_dma.c (pcibr_dmatrans_direct64) |
| `PCI_BUS_ERROR_ATTRIBUTE` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `PCI_DIRECT_MAPPING` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `READ_RSP_BUFFER_CLEAR` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `READ_RSP_BUFFER_STATUS` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `REQUEST_TIMEOUT` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `RESET_INTERRUPT` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `RSP_BUFFER_LOWER` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `RSP_BUFFER_UPPER` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `SPLIT_REQUEST_ADDRESS` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `SPLIT_REQUEST_ATTRIBUTE` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `TIMEOUT` | 64 | established | hwr2perl register table tio_01_mmrs.pm |
| `TYPE1_CONFIGURATION` | 64 | established | hwr2perl register table tio_01_mmrs.pm |

### Word `ARBITRATION_PRIORITY`

Field layout of register `arbitration`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 28 | `bus_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `dev_broke_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:20 | `dev_broke` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17:16 | `req_wait_tick` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `req_wait_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `freeze_gnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:3 | `en_bridge_hi` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1:0 | `en_bridge_lo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `ATE`

Low flag bits of an internal address translation entry, the 64-bit word the provider stores at the translation RAM (the internal translation RAM). The page address is the physical page number placed at bit 12 (PCI32_ATE_ADDR_SHFT is 12; the kernel ORs the page-aligned address in directly). The top of the address field and any other bits are not defined by the code (unknown). Bit 1 is a different property on the PIC (coherent).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `bar` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pcibr_provider.h (PCI32_ATE_*), arch/ia64/sn/pci/pcibr/pcibr_dma.c | BAR attribute, set for consistent mappings; the code does not expand the name. |
| 3 | `pref` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pcibr_provider.h (PCI32_ATE_*), arch/ia64/sn/pci/pcibr/pcibr_dma.c | Prefetch. The kernel clears it in PCI-X mode. |
| 2 | `msi` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pcibr_provider.h (PCI32_ATE_*), arch/ia64/sn/pci/pcibr/pcibr_dma.c | Mapping is for a message-signalled interrupt. |
| 1 | `pio` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pcibr_provider.h (PCI32_ATE_*), arch/ia64/sn/pci/pcibr/pcibr_dma.c | TIOCP only: programmed I/O. Set together with msi when the mapping is for a message-signalled interrupt. |
| 0 | `valid` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pcibr_provider.h (PCI32_ATE_*), arch/ia64/sn/pci/pcibr/pcibr_dma.c | Entry valid. |

### Word `BUS_ERROR_ADDR_LOWER`

Field layout of register `pci_bus_addr_addr`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:60 | `pci_cmd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59 | `pci_dac` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `pci_dev_master` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `pci_vdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:54 | `pci_dev_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:32 | `pci_uaddr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:0 | `pci_laddr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `BUS_SIDE_ERROR_ADDR_LOWER`

Field layout of registers `bus_err`, `intr_dst_target_id`, `linkside_err_addr`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 53:32 | `upp_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:3 | `low_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `BUS_SIDE_ERROR_CMD_WRD`

Field layout of register `cmdword_err`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `cw_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `pio_op` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33:32 | `rd_parm` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:16 | `dw_data_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:6 | `data_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `pactyp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `CONTROL_BITS`

The one bit of the control register (census register at 0x20, `cp_control`) that the Linux provider sets by name; no other control field is defined by code read for this page.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `ns` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `ro` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `bus_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:43 | `dev_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `fun_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `parity_en_ate` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `parity_en_resp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `parity_en_req` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:24 | `rst_pin_n` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `mem_swap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `page_size` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pcibr_provider.h (PCIBR_CTRL_PAGE_SIZE), arch/ia64/sn/pci/pcibr/pcibr_provider.c (pcibr_bus_fixup) | I/O page size: the provider clears it for kernel pages below 16 KiB (4 KiB I/O pages) and sets it otherwise (16 KiB). |
| 13:12 | `cred_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `sys_end` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:4 | `pci_x_speed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1:0 | `corelet_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `DEVICE_BITS`

The one bit of a device register (`cp_device[n]`) the Linux provider tests. It tests a copy the firmware supplied, not a read of the register.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29 | `pio_op` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `en_error_lock` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `en_page_chk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `force_pci_par` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `en_virtual` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `dir_wrt_gen` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `dev_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `real_time` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `swap_dir` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pcibr_provider.h (PCIBR_DEV_SWAP_DIR), pcibr_dma.c (pcibr_dmamap_ate32) | Direct-mapped swap: when set the provider sets the swap bit in the 32-bit mapped address it hands out. |
| 18 | `prefetch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `precise` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `barrier` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `ctalk_arb` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `dev_swap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `dev_io_mem` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:0 | `dev_off` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `DMA_ERROR_ATTRIBUTE`

Field layout of register `pcix_req_err_attr`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 52:49 | `xdma_err_evt_code` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48:45 | `xdma_err_op_index` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44:39 | `xdma_err_cl_index` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `xdma_err_ns` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37:36 | `xdma_err_dev_num_l` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `xdma_err_d64` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `xdma_err_rd_is_dw` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33:22 | `xdma_err_byte_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `xdma_err_ro` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20:16 | `xdma_err_tag` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `xdma_err_bus_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:3 | `xdma_err_dev_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `xdma_err_fun_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `ERROR_INTERRUPT_VIEW`

Field layout of register `intr_view`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 47 | `cwrt_req_tout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `ctalk_prot_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `pci_x_split_mes_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `pci_x_split_emess` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `pci_x_split_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `pci_x_unex_comp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `int_ram_perr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `pci_x_arb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `pci_x_req_tout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `pci_x_tabort` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `pci_x_perr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `pci_x_serr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `pci_x_mretry` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `pci_x_mtout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `pci_x_da_parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `pci_x_ad_parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `pmu_page_fault` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `unexpected_resp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `bad_cresp_packet` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `bad_creq_packet` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `resp_ctalk_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `req_ctalk_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `invalid_access` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `unsupported_xop` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `creq_fifo_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `pci_abort` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `pci_parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `pci_serr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `pci_perr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `pci_master_tout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `pci_retry_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `cread_req_tout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `EVEN_READ_RSP_BUFFER`

Field layout of register `rrb`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `buff_14_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:29 | `buff_14_vdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `buff_14_pdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `buff_12_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:25 | `buff_12_vdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `buff_12_pdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `buff_10_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:21 | `buff_10_vdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `buff_10_pdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `buff_8_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:17 | `buff_8_vdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `buff_8_pdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `buff_6_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:13 | `buff_6_vdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `buff_6_pdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `buff_4_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:9 | `buff_4_vdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `buff_4_pdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `buff_2_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:5 | `buff_2_vdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `buff_2_pdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `buff_0_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:1 | `buff_0_vdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `buff_0_pdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `HOST_ERROR_INTERRUPT`

Field layout of register `intr_host_err`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `bridge_err_fld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `ID`

Widget identification word as the Linux code splits every Crosstalk-style widget id: the same layout the PIC page records. The TIOCP's own part number is not named by the v5.3 code (unknown here; the IRIX accessors accept two, see the chip page). Bit 0 and the layout of the upper half of the 64-bit register are not defined by the code.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `rev` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/sn/include/xtalk/xwidgetdev.h (WIDGET_*), arch/ia64/include/asm/sn/pcibr_provider.h | Revision. The flush workaround is keyed by the revision of the TIO, not of this widget. |
| 27:12 | `part` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/sn/include/xtalk/xwidgetdev.h (WIDGET_*), arch/ia64/include/asm/sn/pcibr_provider.h |  |
| 11:1 | `mfg` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/sn/include/xtalk/xwidgetdev.h (WIDGET_*), arch/ia64/include/asm/sn/pcibr_provider.h |  |
| 0 | `read_one` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `INTERNAL_RAM_PARITY_ERROR`

Field layout of register `parity_err`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 57:48 | `addr_ate` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40:32 | `addr_resp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:24 | `addr_req` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `wrt_err_ate` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `wrt_err_resp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `wrt_err_req` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `dbe_req` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `INTERRUPT_DEVICE`

Field layout of register `intr_device`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 22:21 | `int7_dev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:18 | `int6_dev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16:15 | `int5_dev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:12 | `int4_dev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:9 | `int3_dev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:6 | `int2_dev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:3 | `int1_dev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1:0 | `int0_dev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `INTERRUPT_MODE`

Field layout of register `intr_mode`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:8 | `int_trans_time_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `en_clr_pkt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `INT_ADDR`

Per-pin interrupt address register (`cp_int_addr[n]`). The provider clears the destination field, then ORs in the Crosstalk address the pin's interrupt write goes to, masked to the field. Other bits are preserved and not defined by the code.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:56 | `int_fld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `addr` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (TIOCP_HOST_INTR_ADDR), arch/ia64/sn/pci/pcibr/pcibr_reg.c (pcireg_intr_addr_addr_set) | Destination address of the interrupt write; 48 bits on the PIC. |

### Word `INT_PIN_BITS`

Layout of the interrupt enable register: one bit per bridge interrupt pin (the status register is likely to use the same pin bits, inferred; no code read tests it), numbered as the pin's per-pin address register (`cp_int_addr[n]`) and force register (`cp_force_pin[n]`). The provider sets and clears bit n of the enable register with the pin number from the firmware-supplied interrupt record. Upper bits (error interrupts) are not named by the code (unknown).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 47 | `en_cwrt_req_tout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `en_ctalk_prot_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `en_pci_x_split_mes_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `en_pci_x_split_emess` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `en_pci_x_split_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `en_pci_x_unex_comp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `en_int_ram_perr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `en_pci_x_arb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `en_pci_x_req_tout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `en_pci_x_tabort` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `en_pci_x_perr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `en_pci_x_serr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `en_pci_x_mretry` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `en_pci_x_mtout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `en_pci_x_da_parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `en_pci_x_ad_parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `en_pmu_page_fault` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `en_unexpected_resp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `en_bad_cresp_packet` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `en_bad_creq_packet` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `en_resp_ctalk_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `en_req_ctalk_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `en_invalid_access` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `en_unsupported_xop` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `en_creq_fifo_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `en_pci_abort` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `en_pci_parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `en_pci_serr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `en_pci_perr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `en_pci_master_tout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `en_pci_retry_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `en_cread_req_tout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `pin` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/sn/pci/pcibr/pcibr_provider.c (pcibr_target_interrupt, pcibr_force_interrupt), pcibr_reg.c | Pin n at bit n, n from 0 to 7 (the arrays have eight entries). |

### Word `INT_STATUS`

Field layout of register `intr_status`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 47 | `cwrt_req_tout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `ctalk_prot_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `pci_x_split_mes_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `pci_x_split_emess` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `pci_x_split_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `pci_x_unex_comp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `int_ram_perr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `pci_x_arb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `pci_x_req_tout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `pci_x_tabort` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `pci_x_perr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `pci_x_serr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `pci_x_mretry` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `pci_x_mtout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `pci_x_da_parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `pci_x_ad_parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `pmu_page_fault` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `unexpected_resp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `bad_cresp_packet` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `bad_creq_packet` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `resp_ctalk_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `req_ctalk_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `invalid_access` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `unsupported_cop` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `creq_fifo_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `pci_abort` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `pci_parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `pci_serr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `pci_perr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `pci_master_tout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `pci_retry_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `cread_req_tout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `int_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `LINK_SIDE_ERROR_CMD_WRD`

Field layout of register `linkside_err`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `data_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `hdr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `cw_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `pio_op` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33:32 | `rd_parm` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:16 | `dw_data_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:6 | `data_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `pactyp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `MULTIPLE_INTERRUPT`

Field layout of register `intr_multiple`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 47 | `pci_ctalk_write_timeout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `ctalk_prot_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `pci_x_split_mes_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `pci_x_split_emess` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `pci_x_split_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `pci_x_unex_comp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `int_ram_perr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `pci_x_arb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `pci_x_req_tout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `pci_x_tabort` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `pci_x_perr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `pci_x_serr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `pci_x_mretry` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `pci_x_mtout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `pci_x_da_parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `pci_x_ad_parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `pmu_page_fault` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `unexpected_resp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `bad_cresp_packet` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `bad_creq_packet` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `resp_ctalk_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `req_ctalk_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `invalid_access` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `unsupported_xop` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `creq_fifo_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `pci_abort` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `pci_parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `pci_serr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `pci_perr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `pci_master_tout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `pci_retry_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `cread_req_tout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `ODD_READ_RSP_BUFFER`

Field layout of register `rrb`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `buff_15_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:29 | `buff_15_vdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `buff_15_pdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `buff_13_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:25 | `buff_13_vdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `buff_13_pdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `buff_11_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:21 | `buff_11_vdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `buff_11_pdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `buff_9_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:17 | `buff_9_vdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `buff_9_pdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `buff_7_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:13 | `buff_7_vdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `buff_7_pdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `buff_5_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:9 | `buff_5_vdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `buff_5_pdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `buff_3_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:5 | `buff_3_vdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `buff_3_pdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `buff_1_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:1 | `buff_1_vdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `buff_1_pdev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `PAGE_MAP_FAULT_ADD`

Field layout of register `ssram_parity`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21:4 | `pci_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `pci_dev_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `PCI32_MAPPED_ADDR`

A 32-bit bus address the provider hands out for a translation-entry mapping: 0x40000000 plus the offset in the page plus the I/O page size times the entry index, with bit 29 set when the device's endian swap is on. Addresses from 0x80000000 are the 2 GiB direct window (PCI32_DIRECT_BASE) instead. The kernel refuses the 2 GiB direct window in PCI-X mode on either chip and refuses entry mappings in PCI-X mode on the PIC only, so the TIOCP maps 32-bit addresses through entries there.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29 | `swap` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pcibr_provider.h (PCI32_MAPPED_BASE, ATE_SWAPSHIFT), pcibr_dma.c (pcibr_dmamap_ate32) | Swap on: set by the provider when the device register has its direction-swap bit. |

### Word `PCI64_DMA_ADDR`

The 64-bit direct DMA address a device is given: the DMA view of the memory address with attribute bits ORed in. On the PIC bits 63:60 name the target widget instead of the command type. Memory address width and the meaning of bits 63:62 are not defined by the code (unknown).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61:60 | `cmdtype` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pcibr_provider.h (PCI64_ATTR_*), tiocp.h, arch/ia64/sn/pci/pcibr/pcibr_dma.c (pcibr_dmatrans_direct64) | Command type: 1 memory, 3 message-signalled interrupt (constants PCI64_CMDTYPE_MEM and _MSI). |
| 59 | `pref` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pcibr_provider.h (PCI64_ATTR_*), tiocp.h, arch/ia64/sn/pci/pcibr/pcibr_dma.c (pcibr_dmatrans_direct64) | Prefetch. The kernel clears it in PCI-X mode. |
| 58 | `prec` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pcibr_provider.h (PCI64_ATTR_*), tiocp.h, arch/ia64/sn/pci/pcibr/pcibr_dma.c (pcibr_dmatrans_direct64) | PREC attribute. Declared; no code read sets it. |
| 57 | `virtual` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pcibr_provider.h (PCI64_ATTR_*), tiocp.h, arch/ia64/sn/pci/pcibr/pcibr_dma.c (pcibr_dmatrans_direct64) | Virtual channel 1. The kernel sets it in conventional PCI mode for functions other than zero. |
| 56 | `bar` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pcibr_provider.h (PCI64_ATTR_*), tiocp.h, arch/ia64/sn/pci/pcibr/pcibr_dma.c (pcibr_dmatrans_direct64) | BAR attribute, set for consistent mappings; the code does not expand the name. |
| 55 | `swap` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pcibr_provider.h (PCI64_ATTR_*), tiocp.h, arch/ia64/sn/pci/pcibr/pcibr_dma.c (pcibr_dmatrans_direct64) | Byte swap. Declared; no code read sets it. |
| 54 | `virtual1` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pcibr_provider.h (PCI64_ATTR_*), tiocp.h, arch/ia64/sn/pci/pcibr/pcibr_dma.c (pcibr_dmatrans_direct64) | Second virtual-channel bit. Declared; no code read sets it. |

### Word `PCI_BUS_ERROR_ATTRIBUTE`

Field layout of register `pcix_bus_err_attr`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 48 | `dac` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:44 | `bus_cmd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43:32 | `byte_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `ns` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `ro` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28:24 | `tag` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:16 | `bus_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:11 | `dev_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `fun_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `l_byte_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `PCI_DIRECT_MAPPING`

Field layout of register `dirmap_diroff`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 25:20 | `dir_off_up` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `dir_add512` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16:0 | `dir_off` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `READ_RSP_BUFFER_CLEAR`

Field layout of register `rrb_clear`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `rrb_clear` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `READ_RSP_BUFFER_STATUS`

Field layout of register `rrb_status`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `rrb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `rrb_inuse` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `REQUEST_TIMEOUT`

Field layout of register `req_timeout`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:0 | `time_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `RESET_INTERRUPT`

Field layout of register `intr_reset`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 47 | `logv_cwrt_req_tout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `logv_ctalk_prot_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `logv_pci_x_split_mes_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `logv_pci_x_split_emess` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `logv_pci_x_split_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `logv_pci_x_unex_comp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `logv_int_ram_perr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `logv_pci_x_arb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `logv_pci_x_req_tout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `logv_pci_x_tabort` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `logv_pci_x_perr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `logv_pci_x_serr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `logv_pci_x_mretry` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `logv_pci_x_mtout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `logv_pci_x_da_parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `logv_pci_x_ad_parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `logv_pmu_page_fault` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `logv_unexpected_resp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `logv_bad_cresp_packet` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `logv_bad_creq_packet` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `logv_resp_ctalk_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `logv_req_ctalk_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `logv_invalid_access` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `logv_unsupported_xop` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `logv_creq_fifo_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `logv_pci_abort` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `logv_pci_parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `logv_pci_serr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `logv_pci_perr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `logv_pci_master_tout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `logv_pci_retry_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `logv_cread_req_tout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `multi_clr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `crp_grp_clr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `resp_buf_grp_clr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `req_dsp_grp_clr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `pmu_page_fault` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `pci_grp_clr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `RSP_BUFFER_LOWER`

Field layout of register `resp_err_addr`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61:60 | `dev_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:56 | `buff_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:32 | `upp_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:0 | `low_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `RSP_BUFFER_UPPER`

Field layout of register `resp_err_buf`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29:28 | `dev_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:24 | `buff_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:0 | `upp_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `SPLIT_REQUEST_ADDRESS`

Field layout of register `pcix_pio_split_addr`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `pcix_err_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `SPLIT_REQUEST_ATTRIBUTE`

Field layout of register `pcix_pio_split_attr`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 35:32 | `buscmd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `ns` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `ro` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28:24 | `tag` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:16 | `bus_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:11 | `dev_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `fun_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `lower_byte_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `TIMEOUT`

Field layout of register `timeout`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 20:16 | `pci_retry_hld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:0 | `pci_retry_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Word `TYPE1_CONFIGURATION`

Field layout of register `type1_cntr`.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `bus_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:11 | `dev_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `ATE_MSI` | 0x4 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pcibr_provider.h (PCI32_ATE_MSI) | Bit 2 of a translation entry: message-signalled interrupt. |
| `ATE_PIO` | 0x2 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pcibr_provider.h (PCI32_ATE_PIO, comment TIOCP ASIC ONLY) | Bit 1 of a translation entry on the TIOCP: programmed I/O. The kernel sets it together with the MSI bit when mapping for a message-signalled interrupt. The same bit is "coherent" on the PIC. |
| `CFG_TYPE0_BASE` | 0x21000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (cp_type0_cfg_dev[7]) | Base of seven type-0 configuration windows of 0x1000 bytes (eight functions of 0x100 each); the 0x1000 bytes just below it are the host device window, marked not used. The PIC has eight windows from the lower base. |
| `CFG_TYPE1_BASE` | 0x28000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (cp_type1_cfg) | Base of the 0x1000-byte type-1 configuration window. |
| `CORELET_STRIDE` | 0x10000000 | established | hwr2perl register table tio_01_mmrs.pm | Distance from the first bridge instance to the second in the TIO node offset space: the table lists the same register block twice. |
| `DEVIO_BASE` | 0x200000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (cp_devio_raw[6], cp_devio(n)) | Six device I/O spaces of 1 MiB from here to 0x7fffff. Device n uses raw window 2n for n below 2 and n + 2 otherwise, so devices 0 to 3 are windows 0, 2, 4, 5. |
| `DEVIO_FLUSH_BASE` | 0xa00000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (cp_devio_raw_flush[6], cp_devio_flush(n)) | The same six spaces again with flush, 1 MiB each from here to 0xbfffff, same window numbering. |
| `HOST_INTR_ADDR_MASK` | 0x3fffffffffffff | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (TIOCP_HOST_INTR_ADDR) | Mask of the destination address field of a per-pin interrupt address register: 54 bits on the TIOCP, 48 on the PIC. |
| `PCI64_CMDTYPE_MEM` | 0x1000000000000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (TIOCP_PCI64_CMDTYPE_MEM) | Command type 1, memory, in bits 61:60 of a 64-bit direct address. Instead of the PIC's target widget field. |
| `PCI64_CMDTYPE_MSI` | 0x3000000000000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (TIOCP_PCI64_CMDTYPE_MSI) | Command type 3, message-signalled interrupt, in bits 61:60. |
| `PCIX_SPECIAL_CYCLE_BASE` | 0x40000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (cp_pcix_cycle) | Eight-byte PCI-X special cycle window. |
| `PCI_IACK_BASE` | 0x30000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tiocp.h (cp_pci_iack) | Eight-byte PCI interrupt acknowledge window. |
| `WAR_PV907516` | 0x2 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/pcibr_provider.h (PV907516) | Workaround mask keyed by the TIO's revision number (one bit per revision): on revision 1 the kernel must not read the per-device write-request flush register (cp_wr_req_buf) for read-ordering. On other revisions that read is the ordering primitive. |
