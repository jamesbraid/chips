<!-- generated from devices/router_nl3/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 81241f6d08d31b4ac3508bfd5a9b96050c077b5e460a44d343a96c885be37c94 -->

# NUMAlink 3 router: chip-wide and per-port registers, as the SHub 1 PROM's table names them

Register numbers, names and bit ranges come from the register description table for the NUMAlink 3 router in the SHub 1 PROM image (names with the prefix RR_, here without it). The table gives each register's number in the router's own register space, its name and its fields with bit positions and a small flags value. It states no reset values and no semantics, so every reset is unknown and roles are inferred from the names. Access is inferred: r where every field has flags 0 or 0x11, and for status_rev_id; rw otherwise. Width 64 is inferred: every number is a multiple of 8 and the SHub's own vector accesses are doublewords. Registers in the port space are offsets from a port block base, ((L+1) & 0xe) << 15 | ((L+1) & 1) << 11 for link L = 1 to 8; the table lists all eight copies with identical fields. 'established' means the name, number and bit range are read from that PROM table, not measured and not from a router document. The prose is in devices/router_nl3/README.md.

Unit `router_nl3`, macro prefix `ROUTER_NL3`.
Default source: SHub 1 PROM image 10.54: NUMAlink 3 router register description table.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| port | byte | Offsets from the base of one port's register block. |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `status_rev_id` | 0x0 | r | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `port_reset` | 0x8 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `protection_config` | 0x10 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `global_port_def` | 0x18 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `global_parms0` | 0x20 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `global_parms1` | 0x28 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `diag_parms` | 0x30 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `debug_addr` | 0x38 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `lb_to_l2` | 0x40 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `l2_to_lb` | 0x48 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `jbus_control` | 0x50 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `scratch_reg0` | 0x100 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `scratch_reg1` | 0x108 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `scratch_reg2` | 0x110 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `scratch_reg3` | 0x118 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `scratch_reg4` | 0x120 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `jbus0_0` | 0x200 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `jbus0_1` | 0x208 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `jbus0_2` | 0x210 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `jbus0_3` | 0x218 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `jbus0_4` | 0x220 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `jbus0_5` | 0x228 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `jbus0_6` | 0x230 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `jbus0_7` | 0x238 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `jbus1_0` | 0x240 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `jbus1_1` | 0x248 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `jbus1_2` | 0x250 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `jbus1_3` | 0x258 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `jbus1_4` | 0x260 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `jbus1_5` | 0x268 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `jbus1_6` | 0x270 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `jbus1_7` | 0x278 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `scratch_reg0_wz` | 0x500 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `scratch_reg1_wz` | 0x508 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `scratch_reg2_wz` | 0x510 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `scratch_reg3_sz` | 0x518 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `scratch_reg4_sz` | 0x520 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `vector_hw_bar` | 0x8000 | rw | 64 |  |  | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `port_parms` | 0x0 | rw | 64 |  | port | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `status_error` | 0x8 | rw | 64 |  | port | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `channel_test` | 0x10 | rw | 64 |  | port | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `reset_mask` | 0x18 | rw | 64 |  | port | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `histogram0` | 0x20 | rw | 64 |  | port | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `histogram1` | 0x28 | rw | 64 |  | port | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `histogram0_rc` | 0x30 | rw | 64 |  | port | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `histogram1_rc` | 0x38 | rw | 64 |  | port | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `error_clear` | 0x88 | rw | 64 |  | port | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `global_table` | 0x100 | rw | 64 | 16 | port | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |
| `local_table` | 0x200 | rw | 64 | 128 | port | unknown | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table |

### Register `status_rev_id`

PROM register RR_STATUS_REV_ID. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 55:52 | `in_port` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 51 | `p8_link_working` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 50 | `p8_reset_failed` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 49 | `p7_link_working` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 48 | `p7_reset_failed` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 47 | `p6_link_working` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 46 | `p6_reset_failed` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 45 | `p5_link_working` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 44 | `p5_reset_failed` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 43 | `p4_link_working` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 42 | `p4_reset_failed` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 41 | `p3_link_working` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 40 | `p3_reset_failed` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 39 | `p2_link_working` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 38 | `p2_reset_failed` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 37 | `p1_link_working` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 36 | `p1_reset_failed` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 35 | `local_sideband_error` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xc. |
| 34 | `local_stuck_error` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xc. |
| 33 | `local_bad_direction` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xc. |
| 32 | `local_tail_error` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xc. |
| 31:28 | `chip_rev` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 27:12 | `chip_id` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 11:1 | `mfg_id` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 0 | `force1` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x11. |

### Register `port_reset`

PROM register RR_PORT_RESET. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 9 | `port_warm_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x6. |
| 8 | `p8_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x6. |
| 7 | `p7_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x6. |
| 6 | `p6_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x6. |
| 5 | `p5_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x6. |
| 4 | `p4_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x6. |
| 3 | `p3_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x6. |
| 2 | `p2_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x6. |
| 1 | `p1_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x6. |
| 0 | `local_block_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x6. |

### Register `protection_config`

PROM register RR_PROTECTION_CONFIG. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13 | `dir_cmp_dis` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 12 | `force_local_lut` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 11:8 | `glob_id` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 7 | `p8_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 6 | `p7_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 5 | `p6_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 4 | `p5_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 3 | `p4_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 2 | `p3_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 1 | `p2_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 0 | `p1_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `global_port_def`

PROM register RR_GLOBAL_PORT_DEF. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:12 | `mglbl_nhbr_id` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 11 | `mglbl_nhbr_vld` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 10:8 | `mglbl_nhbr_port` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 7:4 | `pglbl_nhbr_id` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 3 | `pglbl_nhbr_vld` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 2:0 | `pglbl_hhbr_port` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `global_parms0`

PROM register RR_GLOBAL_PARMS0. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 56:54 | `arb_value` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 53 | `rotate_arb` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 52 | `fairness_en` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 51:40 | `local_grant_timeout` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 39 | `reserved` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 38 | `dateline` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 37:28 | `max_retry` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 27:20 | `urgent_wrap` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 19:16 | `deadlock_to_val` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 15:12 | `age_urgent_val` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 11 | `vch_sel_en` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 10:9 | `local_urgent_to` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 8:5 | `tail_to_val` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 4:1 | `global_clock_sel` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 0 | `bypass_enable` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `global_parms1`

PROM register RR_GLOBAL_PARMS1. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:12 | `tail_to_wrap` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 11:8 | `age_rate` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 7:0 | `jtag_swstat` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `diag_parms`

PROM register RR_DIAG_PARMS. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21:19 | `priority_counter_data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 18 | `force_priority_counter` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 17 | `absolute_hist_mode` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 16 | `port_reset_on_deadlock` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 15:8 | `port_disable` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 7:0 | `send_data_error` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xe. |

### Register `debug_addr`

PROM register RR_DEBUG_ADDR. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 25:10 | `debug_data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 9:0 | `debug_address` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `lb_to_l2`

PROM register RR_LB_TO_L2. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 32 | `lb_data_valid` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 31:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `l2_to_lb`

PROM register RR_L2_TO_LB. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 33 | `l2_data_valid` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xe. |
| 32 | `sw_parity` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xe. |
| 31:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xe. |

### Register `jbus_control`

PROM register RR_JBUS_CONTROL. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:20 | `pos_bits` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 19:16 | `rd_data_strobe` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 15:8 | `we_oe_hold` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 7:0 | `addr_setup_hold` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `scratch_reg0`

PROM register RR_SCRATCH_REG0. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `scratch` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `scratch_reg1`

PROM register RR_SCRATCH_REG1. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `scratch` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `scratch_reg2`

PROM register RR_SCRATCH_REG2. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `scratch` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `scratch_reg3`

PROM register RR_SCRATCH_REG3. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `scratch` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `scratch_reg4`

PROM register RR_SCRATCH_REG4. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `scratch` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `jbus0_0`

PROM register RR_JBUS0_0. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `jbus0_1`

PROM register RR_JBUS0_1. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `jbus0_2`

PROM register RR_JBUS0_2. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `jbus0_3`

PROM register RR_JBUS0_3. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `jbus0_4`

PROM register RR_JBUS0_4. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `jbus0_5`

PROM register RR_JBUS0_5. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `jbus0_6`

PROM register RR_JBUS0_6. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `jbus0_7`

PROM register RR_JBUS0_7. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `jbus1_0`

PROM register RR_JBUS1_0. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `jbus1_1`

PROM register RR_JBUS1_1. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `jbus1_2`

PROM register RR_JBUS1_2. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `jbus1_3`

PROM register RR_JBUS1_3. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `jbus1_4`

PROM register RR_JBUS1_4. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `jbus1_5`

PROM register RR_JBUS1_5. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `jbus1_6`

PROM register RR_JBUS1_6. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `jbus1_7`

PROM register RR_JBUS1_7. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `scratch_reg0_wz`

PROM register RR_SCRATCH_REG0_WZ. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `scratch` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xe. |

### Register `scratch_reg1_wz`

PROM register RR_SCRATCH_REG1_WZ. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `scratch` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xe. |

### Register `scratch_reg2_wz`

PROM register RR_SCRATCH_REG2_WZ. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `scratch` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xe. |

### Register `scratch_reg3_sz`

PROM register RR_SCRATCH_REG3_SZ. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `scratch` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xe. |

### Register `scratch_reg4_sz`

PROM register RR_SCRATCH_REG4_SZ. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `scratch` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xe. |

### Register `vector_hw_bar`

PROM register RR_VECTOR_HW_BAR. Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27 | `transmit` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 26 | `valid_config` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 25:24 | `sequence` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 23:18 | `leaf_state` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 17:14 | `parent` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 13:6 | `child_sel` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 5:0 | `leaf_count` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `port_parms`

PROM register RR_PORT_PARMS (one entry per port in the table). Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29 | `mip_reset_enable` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 28 | `user_bar_req_enable` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 27:24 | `out_port_deadlock_to` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 23:21 | `port_mate` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 20 | `hist_enable` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 19:18 | `hist_sel` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 17:16 | `damq_hist_vc_sel` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 15:10 | `null_timeout` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 9:0 | `max_burst` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `status_error`

PROM register RR_STATUS_ERROR (one entry per port in the table). Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 38 | `power_not_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xc. |
| 37 | `port_deadlock` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xc. |
| 36 | `rcv_warm_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xc. |
| 35 | `rcv_link_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xc. |
| 34 | `retry_timeout` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xc. |
| 33 | `fifo_overflow` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xc. |
| 32 | `illegal_port` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xc. |
| 31:28 | `deadlock_timeout` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xc. |
| 27:24 | `receiver_tail_timeout` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xc. |
| 23:16 | `retry_count` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xc. |
| 15:8 | `cb_error_count` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xc. |
| 7:0 | `sn_error_count` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xc. |

### Register `channel_test`

PROM register RR_CHANNEL_TEST (one entry per port in the table). Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 54 | `test_err_capture` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 53 | `test_clear` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xe. |
| 52:50 | `test_flit` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 49 | `test_cb_err` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 48 | `test_valid` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 47:28 | `test_data` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x0. |
| 27:20 | `test_mask` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 19:0 | `test_seed` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `reset_mask`

PROM register RR_RESET_MASK (one entry per port in the table). Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `p8_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 6 | `p7_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 5 | `p6_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 4 | `p5_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 3 | `p4_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 2 | `p3_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 1 | `p2_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 0 | `p1_reset_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `histogram0`

PROM register RR_HISTOGRAM0 (one entry per port in the table). Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `bucket3` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xc. |
| 31:0 | `bucket2` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xc. |

### Register `histogram1`

PROM register RR_HISTOGRAM1 (one entry per port in the table). Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `bucket1` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xc. |
| 31:0 | `bucket0` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xc. |

### Register `histogram0_rc`

PROM register RR_HISTOGRAM0_RC (one entry per port in the table). Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `bucket3` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xe. |
| 31:0 | `bucket2` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xe. |

### Register `histogram1_rc`

PROM register RR_HISTOGRAM1_RC (one entry per port in the table). Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `bucket3` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xe. |
| 31:0 | `bucket2` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xe. |

### Register `error_clear`

PROM register RR_ERROR_CLEAR (one entry per port in the table). Offset and field positions read from the table; role inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 38 | `power_ok` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xc. |
| 37 | `port_deadlock` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x2. |
| 36 | `rcv_warm_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x2. |
| 35 | `rcv_link_reset` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x2. |
| 34 | `retry_timeout` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x2. |
| 33 | `fifo_overflow` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x2. |
| 32 | `illegal_port` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x2. |
| 31:28 | `deadlock_timeout` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x2. |
| 27:24 | `receiver_tail_timeout` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x2. |
| 23:16 | `retry_count` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x2. |
| 15:8 | `cb_error_count` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x2. |
| 7:0 | `sn_error_count` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0x2. |

### Register `global_table`

PROM register RR_GLOBAL_TABLE (one entry per port in the table). Offset and field positions read from the table; role inferred from the names.

Array of 16 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3 | `global_port_vch_lsb` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 2:0 | `global_port_select` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

### Register `local_table`

PROM register RR_LOCAL_TABLE (one entry per port in the table). Offset and field positions read from the table; role inferred from the names.

Array of 128 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11 | `minus_global_port_vch_lsb` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 10:8 | `minus_global_port_select` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 7 | `plus_global_port_vch_lsb` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 6:4 | `plus_global_port_select` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 3 | `local_port_vch_lsb` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |
| 2:0 | `local_port_select` | established |  | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Flags 0xb. |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `GLOBAL_ENTRIES` | 0x10 | established | Linux v2.4 ia64 SN router header and the PROM's table writer | Entries in one port's global routing table. The register table names only entry 0. |
| `LOCAL_ENTRIES` | 0x80 | established | Linux v2.4 ia64 SN router header and the PROM's table writer | Entries in one port's local routing table. The register table names only entry 0. |
| `MAX_PORTS` | 0x8 | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | The table lists every per-port register for links 1 to 8. |
| `PART_NUMBER` | 0x3017 | established | SHub 1 PROM image 10.54: NUMAlink 3 router register description table | Register 0 bits 27:12, the value the PROM names NL3router. |
