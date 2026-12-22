<!-- generated from devices/bedrock/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 73b9ed9aa8abcb421078976fc4c3d73c6e7d00c57f5fcdea732c47c6b91ffe71 -->

# Bedrock (node controller), Origin 3000 family

Offsets and widths are established: a load or store in the cited routine reaches that offset with that width. Names are inferred from the accessor routine names the shipped objects carry. Constants are masks and values the code applies; their meaning is not read. Reset values are unknown unless a register entry cites the source that states one. Bedrock offsets: bits 23:0 of the window address the code forms; the window literals sit 0x1000000 above them, so add 0x1000000 for the offset the kernel uses. The code reaches some registers through the node-indexed alias (node number << 33, bit 23 set); those census offsets are folded onto the local alias, offset - 0x800000, where the same register is [I]. Example: the network-interface error word the code forms as 0xe80100 is 0x680100, where it reads its neighbours (0x680108 to 0x680120) directly.

Unit `bedrock`, macro prefix `BEDROCK`.
Default source: census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names).

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| bedrock_boot_space | byte | Registers reached through the boot-space window. |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `intr_dumpvec` | 0x0 | rw | 64 |  |  | unknown | established | census: 19 sites, 16 routines |
| `part_init_node` | 0x10 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `handle_cac_buserr` | 0x18 | rw | 64 |  |  | 0xffffffffffffffff (established) | established | census: 1 sites, 1 routines (r); census: 8 sites, 5 routines (rw, indexed) |
| `sub_1bcf0` | 0x20 | rw | 64 |  |  | 0x0 (established) | established | census: 115 sites, 24 routines (rw); census: 1 sites, 1 routines (r, indexed) |
| `memory_iscalias` | 0x28 | rw | 64 |  |  | unknown | established | census: 3 sites, 3 routines (rw); census: 2 sites, 2 routines (rw, indexed) |
| `per_hub_init` | 0x38 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `reg_000040` | 0x40 | r | 64 |  |  | 0x0 (established) | established | census: 2 sites, 1 routines (r); census: 1 sites, 1 routines (r); census: 2 sites, 1 routines (r, indexed) |
| `reg_000048` | 0x48 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines (r); census: 2 sites, 1 routines (r, indexed) |
| `hub_error_init` | 0x50 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hub_error_init_58` | 0x58 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `sub_20ee0` | 0x90 | w | 64 |  |  | unknown | established | census: 9 sites, 7 routines (w); census: 9 sites, 8 routines (w, indexed) |
| `sub_200f0` | 0x98 | r | 64 |  |  | 0x0 (established) | established | census: 12 sites, 7 routines (r); census: 3 sites, 2 routines (r, indexed) |
| `sub_20250` | 0xa0 | r | 64 |  |  | 0x0 (established) | established | census: 5 sites, 3 routines (r); census: 2 sites, 2 routines (r, indexed) |
| `intr_clear_all` | 0xa8 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `intr_clear_all_b0` | 0xb0 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `intr_clear_all_b8` | 0xb8 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `do_intr_block_bit` | 0xc0 | rw | 64 |  |  | unknown | established | census: 5 sites, 2 routines |
| `part_activate` | 0xc8 | w | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `part_activate_d0` | 0xd0 | w | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `part_init_node_e8` | 0xe8 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hub_error_init_f0` | 0xf0 | rw | 64 |  |  | unknown | established | census: 2 sites, 1 routines |
| `set_timer_intr` | 0x108 | w | 64 |  |  | 0x0 (established) | established | census: 24 sites, 2 routines (w, indexed); census: 3 sites, 3 routines (w, indexed) |
| `set_timer_intr_110` | 0x110 | w | 64 |  |  | unknown | established | census: 3 sites, 3 routines |
| `startkgclock` | 0x118 | w | 64 |  |  | 0x0 (established) | established | census: 2 sites, 2 routines |
| `acktmoclock` | 0x120 | w | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines |
| `acktmoclock_128` | 0x128 | w | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines |
| `ackkgclock` | 0x130 | w | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines |
| `ackkgclock_138` | 0x138 | w | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines |
| `hub_rtc_init` | 0x140 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hub_rtc_init_148` | 0x148 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `startkgclock_150` | 0x150 | w | 64 |  |  | 0x0 (established) | established | census: 2 sites, 2 routines (w); census: 1 sites, 1 routines (w, indexed) |
| `startkgclock_158` | 0x158 | w | 64 |  |  | 0x0 (established) | established | census: 2 sites, 2 routines (w); census: 1 sites, 1 routines (w, indexed) |
| `hubpi_eint_handler` | 0x400 | rw | 64 |  |  | unknown | established | census: 14 sites, 4 routines (rw); census: 3 sites, 2 routines (rw, indexed) |
| `err_int_block_mask` | 0x408 | rw | 64 |  |  | 0x0 (established) | established | census: 10 sites, 6 routines (rw); census: 5 sites, 1 routines (rw, indexed) |
| `err_int_block_mask_410` | 0x410 | rw | 64 |  |  | 0x0 (established) | established | census: 10 sites, 6 routines (rw); census: 5 sites, 1 routines (rw, indexed) |
| `hubpi_spool_get_next` | 0x418 | r | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines (r); census: 1 sites, 1 routines (r, indexed) |
| `hubpi_spool_get_next_420` | 0x420 | r | 64 |  |  | 0x0 (established) | established | census: 2 sites, 2 routines (r); census: 1 sites, 1 routines (r, indexed) |
| `show_hub_pi_err` | 0x428 | r | 64 |  |  | unknown | established | census: 6 sites, 3 routines |
| `hubpi_spool_get_next_430` | 0x430 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hub_error_clear` | 0x438 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hubpi_spool_get_next_440` | 0x440 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hubpi_spool_get_next_448` | 0x448 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines (w); census: 1 sites, 1 routines (w, indexed) |
| `hubpi_spool_get_next_450` | 0x450 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hub_error_clear_458` | 0x458 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hubpi_spool_get_next_460` | 0x460 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hubpi_spool_get_next_468` | 0x468 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines (w); census: 1 sites, 1 routines (w, indexed) |
| `hubpi_eint_handler_4c8` | 0x4c8 | rw | 64 |  |  | unknown | established | census: 2 sites, 1 routines (rw); census: 1 sites, 1 routines (w, indexed) |
| `hubpi_eint_handler_4d0` | 0x4d0 | rw | 64 |  |  | unknown | established | census: 2 sites, 1 routines (rw); census: 1 sites, 1 routines (w, indexed) |
| `restore_hub_err` | 0x30100 | rw | 64 |  |  | 0x0 (established) | established | census: 103 sites, 56 routines |
| `part_init_node_200000` | 0x200000 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `part_init_node_200010` | 0x200010 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `mlreset` | 0x200018 | w | 64 |  |  | unknown | established | census: 5 sites, 5 routines |
| `mlreset_200028` | 0x200028 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `per_hub_init_200038` | 0x200038 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hub_error_init_200040` | 0x200040 | r | 64 |  |  | unknown | established | census: 2 sites, 1 routines |
| `hub_error_init_200048` | 0x200048 | r | 64 |  |  | unknown | established | census: 2 sites, 1 routines |
| `hub_error_init_200050` | 0x200050 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hub_error_init_200058` | 0x200058 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `sub_1bcf0_200090` | 0x200090 | w | 64 |  |  | unknown | established | census: 7 sites, 6 routines |
| `intr_connect_level` | 0x200098 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `intr_clear_all_2000a8` | 0x2000a8 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `intr_clear_all_2000b0` | 0x2000b0 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `intr_clear_all_2000b8` | 0x2000b8 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `do_intr_block_bit_2000c0` | 0x2000c0 | rw | 64 |  |  | unknown | established | census: 5 sites, 2 routines |
| `part_init_node_2000e8` | 0x2000e8 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hub_error_init_2000f0` | 0x2000f0 | rw | 64 |  |  | unknown | established | census: 2 sites, 1 routines |
| `set_timer_intr_200108` | 0x200108 | w | 64 |  |  | unknown | established | census: 3 sites, 3 routines |
| `set_timer_intr_200110` | 0x200110 | w | 64 |  |  | unknown | established | census: 3 sites, 3 routines |
| `hub_rtc_init_200140` | 0x200140 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hub_rtc_init_200148` | 0x200148 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hub_rtc_init_200150` | 0x200150 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hub_rtc_init_200158` | 0x200158 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `sub_3ec6c` | 0x200400 | rw | 64 |  |  | unknown | established | census: 3 sites, 2 routines |
| `hub_error_init_200408` | 0x200408 | rw | 64 |  |  | unknown | established | census: 5 sites, 1 routines |
| `hub_error_init_200410` | 0x200410 | rw | 64 |  |  | unknown | established | census: 5 sites, 1 routines |
| `hub_error_init_200418` | 0x200418 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hub_error_init_200420` | 0x200420 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `show_hub_pi_err_200428` | 0x200428 | r | 64 |  |  | unknown | established | census: 4 sites, 2 routines |
| `hub_error_clear_200438` | 0x200438 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hub_error_init_200448` | 0x200448 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hub_error_clear_200458` | 0x200458 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hub_error_init_200468` | 0x200468 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hub_error_clear_2004c8` | 0x2004c8 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hub_error_clear_2004d0` | 0x2004d0 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `md_perf_start_count` | 0x210000 | w | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `hubii_check_widget_disabled` | 0x400008 | r | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `hub_widget_id` | 0x400020 | r | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `reg_400110` | 0x400110 | rw | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines (w); census: 6 sites, 3 routines (rw, indexed) |
| `hub_device_inquiry` | 0x400118 | r | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `hub_widgetdev_enable` | 0x400120 | rw | 64 |  |  | unknown | established | census: 5 sites, 3 routines |
| `reg_400128` | 0x400128 | rw | 64 |  |  | 0x3fc03ff040a (established) | established | census: 3 sites, 1 routines (rw); census: 6 sites, 5 routines (rw, indexed) |
| `ii_llp_error_monitor` | 0x400130 | rw | 64 |  |  | 0x0 (established) | established | census: 2 sites, 1 routines (rw); census: 3 sites, 2 routines (rw, indexed) |
| `hub_error_clear_400138` | 0x400138 | rw | 64 |  |  | unknown | established | census: 7 sites, 4 routines |
| `hub_piomap_alloc` | 0x400160 | rw | 64 |  |  | unknown | established | census: 5 sites, 4 routines |
| `mlreset_400190` | 0x400190 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hub_error_clear_400198` | 0x400198 | rw | 64 |  |  | unknown | established | census: 7 sites, 4 routines |
| `bte_error_handler` | 0x4001e8 | rw | 64 |  |  | unknown | established | census: 4 sites, 3 routines |
| `sub_3d1d8` | 0x4001f8 | rw | 64 |  |  | 0x0 (established) | established | census: 4 sites, 2 routines (w); census: 5 sites, 4 routines (rw, indexed) |
| `sub_3dbbc` | 0x400200 | rw | 64 |  |  | unknown | established | census: 5 sites, 3 routines |
| `bte_error_handler_400220` | 0x400220 | rw | 64 |  |  | unknown | established | census: 2 sites, 1 routines |
| `bte_error_handler_400228` | 0x400228 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hub_error_devenable` | 0x4002c8 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hub_widget_reset` | 0x400308 | rw | 64 |  |  | unknown | established | census: 2 sites, 1 routines |
| `hub_widget_reset_400388` | 0x400388 | rw | 64 |  |  | unknown | established | census: 3 sites, 2 routines |
| `hubiio_crb_free` | 0x400390 | rw | 64 |  |  | unknown | established | census: 3 sites, 1 routines |
| `per_hub_init_4003a8` | 0x4003a8 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `bte_crb_error_handler` | 0x4003b0 | rw | 64 |  |  | unknown | established | census: 7 sites, 1 routines |
| `per_hub_init_4003b8` | 0x4003b8 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `per_hub_init_4003c0` | 0x4003c0 | w | 64 |  |  | unknown | established | census: 2 sites, 1 routines |
| `hubiio_crb_free_400400` | 0x400400 | rw | 64 |  |  | unknown | established | census: 8 sites, 6 routines |
| `hubiio_crb_error_handler` | 0x400408 | r | 64 |  |  | unknown | established | census: 3 sites, 3 routines |
| `hubiio_crb_error_handler_400410` | 0x400410 | r | 64 |  |  | unknown | established | census: 3 sites, 3 routines |
| `dump_crb` | 0x400418 | r | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `io_perf_start_count` | 0x430000 | rw | 64 |  |  | unknown | established | census: 4 sites, 2 routines |
| `io_perf_start_count_430008` | 0x430008 | r | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `sub_1bcf0_600000` | 0x600000 | r | 64 |  |  | 0x23012049 (established) | established | census: 16 sites, 13 routines (r); census: 1 sites, 1 routines (r, indexed) |
| `part_init_node_604000` | 0x604000 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `part_init_node_604010` | 0x604010 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `sub_1bcf0_604020` | 0x604020 | rw | 64 |  |  | 0xfffffffffffffff (established) | established | census: 1 sites, 1 routines (r); census: 4 sites, 4 routines (w, indexed) |
| `sub_1bcf0_604028` | 0x604028 | r | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines |
| `nic_access_hub` | 0x604030 | rw | 64 |  |  | unknown | established | census: 6 sites, 1 routines |
| `bte_error_handler_604040` | 0x604040 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hub_error_clear_604048` | 0x604048 | w | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `hub_error_clear_604050` | 0x604050 | w | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `bte_error_handler_604058` | 0x604058 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `bte_error_handler_604060` | 0x604060 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `sub_28e3c` | 0x604200 | rw | 64 |  |  | 0x100000640 (established) | established | census: 67 sites, 36 routines |
| `reg_608000` | 0x608000 | w | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines |
| `reg_608008` | 0x608008 | rw | 64 |  |  | 0x0 (established) | established | census: 17 sites, 5 routines |
| `reg_608010` | 0x608010 | rw | 64 |  |  | 0x0 (established) | established | census: 3 sites, 1 routines (rw); census: 2 sites, 1 routines (w, indexed) |
| `vector_write_node` | 0x60c000 | rw | 64 |  |  | unknown | established | census: 6 sites, 2 routines |
| `vector_write_node_60c008` | 0x60c008 | w | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `vector_write_node_60c010` | 0x60c010 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `vector_write_node_60c020` | 0x60c020 | r | 64 |  |  | unknown | established | census: 4 sites, 2 routines |
| `vector_read_node` | 0x60c030 | rw | 64 |  |  | unknown | established | census: 2 sites, 1 routines |
| `vector_write_node_60c038` | 0x60c038 | r | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `sub_11984` | 0x680000 | r | 64 |  |  | 0x0 (established) | established | census: 2 sites, 2 routines (r); census: 4 sites, 3 routines (r, indexed) |
| `sub_10c0` | 0x680008 | w | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `sub_10c0_680010` | 0x680010 | rw | 64 |  |  | 0x0 (established) | established | census: 2 sites, 2 routines (w); census: 3 sites, 2 routines (r, indexed) |
| `sub_18a24` | 0x680100 | rw | 64 |  |  | unknown | established | census: 8 sites, 4 routines |
| `sub_18a24_680108` | 0x680108 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `sub_18a24_680110` | 0x680110 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `sub_18a24_680118` | 0x680118 | r | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines |
| `ni_llp_error_monitor` | 0x680120 | r | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines (r); census: 13 sites, 6 routines (r, indexed) |
| `part_discovery` | 0x681000 | r | 64 |  |  | 0x0 (established) | established | census: 2 sites, 1 routines (r); census: 3 sites, 1 routines (r, indexed) |
| `part_discovery_681008` | 0x681008 | r | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines |
| `part_discovery_681010` | 0x681010 | r | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines |
| `part_discovery_681018` | 0x681018 | r | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines |
| `part_discovery_682000` | 0x682000 | r | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines (r); census: 2 sites, 1 routines (r, indexed) |
| `part_discovery_682008` | 0x682008 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hub_error_clear_700120` | 0x700120 | w | 64 |  |  | unknown | established | census: 2 sites, 1 routines |
| `sub_1bcf0_780000` | 0x780000 | rw | 64 |  |  | 0xffffffffffffffff (established) | established | census: 1 sites, 1 routines (r); census: 3 sites, 3 routines (rw, indexed) |
| `mdir_xlate_addr_mem` | 0x780008 | rw | 64 |  |  | unknown | established | census: 3 sites, 3 routines (r); census: 4 sites, 3 routines (rw, indexed) |
| `fetchop_flush` | 0x780020 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `fetchop_flush_780028` | 0x780028 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `log_md_errors` | 0x780040 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `hub_error_clear_780058` | 0x780058 | r | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `reg_790010` | 0x790010 | w | 64 |  |  | 0x0 (established) | established | census: 2 sites, 2 routines |
| `reg_7a0000` | 0x7a0000 | r | 64 |  |  | 0x800 (established) | established | census: 1 sites, 1 routines |
| `reg_7a0008` | 0x7a0008 | rw | 64 |  |  | 0xffffffffffff (established) | established | census: 2 sites, 1 routines (rw); census: 2 sites, 1 routines (rw, indexed) |
| `doacvec` | 0x7a0038 | rw | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines (r); census: 2 sites, 2 routines (w, indexed) |
| `show_dir_state` | 0x7c0000 | r | 64 |  |  | unknown | established | census: 30 sites, 18 routines |
| `memerror_sbe_intr` | 0x7c0010 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `reg_7c0018` | 0x7c0018 | r | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines (r); census: 4 sites, 3 routines (r, indexed) |
| `hub_error_clear_7c0028` | 0x7c0028 | r | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `migr_effthreshold_diff` | 0x7c0040 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `sub_1242c` | 0x7c0050 | rw | 64 |  |  | unknown | established | census: 2 sites, 1 routines |
| `memerror_sbe_intr_7e0010` | 0x7e0010 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `reg_7e0018` | 0x7e0018 | r | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines (r); census: 5 sites, 3 routines (r, indexed) |
| `boot_space_off_000064` | 0x64 | r | 32 |  | bedrock_boot_space | unknown | established | census: 2 sites, 1 routines |
| `boot_space_nic_get_phase_bits` | 0x78 | r | 64 |  | bedrock_boot_space | unknown | established | census: 2 sites, 2 routines |
| `boot_space_off_000080` | 0x80 | r | 64 |  | bedrock_boot_space | unknown | established | census: 1 sites, 1 routines |
| `boot_space_off_00008c` | 0x8c | r | 32 |  | bedrock_boot_space | unknown | established | census: 1 sites, 1 routines |
| `boot_space_off_00009c` | 0x9c | r | 32 |  | bedrock_boot_space | unknown | established | census: 1 sites, 1 routines |
| `boot_space_cpuprom_detailed_inventory_info_add` | 0xa0 | r | 32 |  | bedrock_boot_space | unknown | established | census: 2 sites, 2 routines |
| `boot_space_cpuprom_detailed_inventory_info_add_a4` | 0xa4 | r | 32 |  | bedrock_boot_space | unknown | established | census: 2 sites, 2 routines |

### Register `intr_dumpvec`

### Register `part_init_node`

### Register `handle_cac_buserr`

### Register `sub_1bcf0`

### Register `memory_iscalias`

### Register `per_hub_init`

### Register `reg_000040`

### Register `reg_000048`

### Register `hub_error_init`

### Register `hub_error_init_58`

### Register `sub_20ee0`

### Register `sub_200f0`

### Register `sub_20250`

### Register `intr_clear_all`

### Register `intr_clear_all_b0`

### Register `intr_clear_all_b8`

### Register `do_intr_block_bit`

### Register `part_activate`

### Register `part_activate_d0`

### Register `part_init_node_e8`

### Register `hub_error_init_f0`

### Register `set_timer_intr`

### Register `set_timer_intr_110`

### Register `startkgclock`

### Register `acktmoclock`

### Register `acktmoclock_128`

### Register `ackkgclock`

### Register `ackkgclock_138`

### Register `hub_rtc_init`

### Register `hub_rtc_init_148`

### Register `startkgclock_150`

### Register `startkgclock_158`

### Register `hubpi_eint_handler`

### Register `err_int_block_mask`

### Register `err_int_block_mask_410`

### Register `hubpi_spool_get_next`

### Register `hubpi_spool_get_next_420`

### Register `show_hub_pi_err`

### Register `hubpi_spool_get_next_430`

### Register `hub_error_clear`

### Register `hubpi_spool_get_next_440`

### Register `hubpi_spool_get_next_448`

### Register `hubpi_spool_get_next_450`

### Register `hub_error_clear_458`

### Register `hubpi_spool_get_next_460`

### Register `hubpi_spool_get_next_468`

### Register `hubpi_eint_handler_4c8`

### Register `hubpi_eint_handler_4d0`

### Register `restore_hub_err`

### Register `part_init_node_200000`

### Register `part_init_node_200010`

### Register `mlreset`

### Register `mlreset_200028`

### Register `per_hub_init_200038`

### Register `hub_error_init_200040`

### Register `hub_error_init_200048`

### Register `hub_error_init_200050`

### Register `hub_error_init_200058`

### Register `sub_1bcf0_200090`

### Register `intr_connect_level`

### Register `intr_clear_all_2000a8`

### Register `intr_clear_all_2000b0`

### Register `intr_clear_all_2000b8`

### Register `do_intr_block_bit_2000c0`

### Register `part_init_node_2000e8`

### Register `hub_error_init_2000f0`

### Register `set_timer_intr_200108`

### Register `set_timer_intr_200110`

### Register `hub_rtc_init_200140`

### Register `hub_rtc_init_200148`

### Register `hub_rtc_init_200150`

### Register `hub_rtc_init_200158`

### Register `sub_3ec6c`

### Register `hub_error_init_200408`

### Register `hub_error_init_200410`

### Register `hub_error_init_200418`

### Register `hub_error_init_200420`

### Register `show_hub_pi_err_200428`

### Register `hub_error_clear_200438`

### Register `hub_error_init_200448`

### Register `hub_error_clear_200458`

### Register `hub_error_init_200468`

### Register `hub_error_clear_2004c8`

### Register `hub_error_clear_2004d0`

### Register `md_perf_start_count`

### Register `hubii_check_widget_disabled`

### Register `hub_widget_id`

### Register `reg_400110`

### Register `hub_device_inquiry`

### Register `hub_widgetdev_enable`

### Register `reg_400128`

### Register `ii_llp_error_monitor`

### Register `hub_error_clear_400138`

### Register `hub_piomap_alloc`

### Register `mlreset_400190`

### Register `hub_error_clear_400198`

### Register `bte_error_handler`

### Register `sub_3d1d8`

### Register `sub_3dbbc`

### Register `bte_error_handler_400220`

### Register `bte_error_handler_400228`

### Register `hub_error_devenable`

### Register `hub_widget_reset`

### Register `hub_widget_reset_400388`

### Register `hubiio_crb_free`

### Register `per_hub_init_4003a8`

### Register `bte_crb_error_handler`

### Register `per_hub_init_4003b8`

### Register `per_hub_init_4003c0`

### Register `hubiio_crb_free_400400`

### Register `hubiio_crb_error_handler`

### Register `hubiio_crb_error_handler_400410`

### Register `dump_crb`

### Register `io_perf_start_count`

### Register `io_perf_start_count_430008`

### Register `sub_1bcf0_600000`

### Register `part_init_node_604000`

### Register `part_init_node_604010`

### Register `sub_1bcf0_604020`

### Register `sub_1bcf0_604028`

### Register `nic_access_hub`

### Register `bte_error_handler_604040`

### Register `hub_error_clear_604048`

### Register `hub_error_clear_604050`

### Register `bte_error_handler_604058`

### Register `bte_error_handler_604060`

### Register `sub_28e3c`

### Register `reg_608000`

### Register `reg_608008`

### Register `reg_608010`

### Register `vector_write_node`

### Register `vector_write_node_60c008`

### Register `vector_write_node_60c010`

### Register `vector_write_node_60c020`

### Register `vector_read_node`

### Register `vector_write_node_60c038`

### Register `sub_11984`

### Register `sub_10c0`

### Register `sub_10c0_680010`

### Register `sub_18a24`

### Register `sub_18a24_680108`

### Register `sub_18a24_680110`

### Register `sub_18a24_680118`

### Register `ni_llp_error_monitor`

### Register `part_discovery`

### Register `part_discovery_681008`

### Register `part_discovery_681010`

### Register `part_discovery_681018`

### Register `part_discovery_682000`

### Register `part_discovery_682008`

### Register `hub_error_clear_700120`

### Register `sub_1bcf0_780000`

### Register `mdir_xlate_addr_mem`

### Register `fetchop_flush`

### Register `fetchop_flush_780028`

### Register `log_md_errors`

### Register `hub_error_clear_780058`

### Register `reg_790010`

### Register `reg_7a0000`

### Register `reg_7a0008`

### Register `doacvec`

### Register `show_dir_state`

### Register `memerror_sbe_intr`

### Register `reg_7c0018`

### Register `hub_error_clear_7c0028`

### Register `migr_effthreshold_diff`

### Register `sub_1242c`

### Register `memerror_sbe_intr_7e0010`

### Register `reg_7e0018`

### Register `boot_space_off_000064`

### Register `boot_space_nic_get_phase_bits`

### Register `boot_space_off_000080`

### Register `boot_space_off_00008c`

### Register `boot_space_off_00009c`

### Register `boot_space_cpuprom_detailed_inventory_info_add`

### Register `boot_space_cpuprom_detailed_inventory_info_add_a4`

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `BOOT_SPACE_OFF_000064_B_15_0` | 0xffff | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `BOOT_SPACE_OFF_000064_B_8_0` | 0x1ff | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `BTE_CRB_ERROR_HANDLER_V_800` | 0x800 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `BTE_ERROR_HANDLER_B_0` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `BTE_ERROR_HANDLER_B_4` | 0x10 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `BTE_ERROR_HANDLER_B_4_0` | 0x11 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `BTE_ERROR_HANDLER_B_8` | 0x100 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `BTE_ERROR_HANDLER_V_101` | 0x101 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `DOACVEC_B_0` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `HUBIIO_CRB_ERROR_HANDLER_B_1_0` | 0x3 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `HUBIIO_CRB_FREE_400400_B_0` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `HUBIIO_CRB_FREE_400400_B_2_0` | 0x7 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `HUBIIO_CRB_FREE_400400_B_3_0` | 0xf | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `HUBIIO_CRB_FREE_400400_B_4_0` | 0x1f | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `HUBIIO_CRB_FREE_B_4` | 0x10 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `HUBIIO_CRB_FREE_V_10` | 0x10 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `HUBPI_EINT_HANDLER_4C8_B_7_0` | 0xff | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `HUB_ERROR_CLEAR_400138_V_1000000` | 0x1000000 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `HUB_PIOMAP_ALLOC_B_3_0` | 0xf | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `HUB_PIOMAP_ALLOC_B_4_0` | 0x1f | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `HUB_PIOMAP_ALLOC_B_7_0` | 0xff | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `HUB_PIOMAP_ALLOC_V_300` | 0x300 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `HUB_WIDGET_ID_B_3_0` | 0xf | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `HUB_WIDGET_RESET_400388_B_4` | 0x10 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `HUB_WIDGET_RESET_B_7_0` | 0xff | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `II_LLP_ERROR_MONITOR_B_15_0` | 0xffff | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `MDIR_XLATE_ADDR_MEM_B_1_0` | 0x3 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `MEMORY_ISCALIAS_V_1` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `NIC_ACCESS_HUB_B_0` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `NIC_ACCESS_HUB_B_1` | 0x2 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `NI_LLP_ERROR_MONITOR_B_3_0` | 0xf | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `NI_LLP_ERROR_MONITOR_B_7_0` | 0xff | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `PER_HUB_INIT_4003A8_V_F0` | 0xf0 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `PER_HUB_INIT_4003B8_V_FF` | 0xff | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `PER_HUB_INIT_V_200000` | 0x200000 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `REG_400110_V_FF01` | 0xff01 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `REG_400128_B_1` | 0x2 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `REG_400128_B_10_0` | 0x7ff | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `REG_400128_B_13` | 0x2000 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `REG_400128_V_100` | 0x100 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `REG_608008_V_7F80000` | 0x7f80000 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `REG_608010_B_8` | 0x100 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `REG_608010_V_7` | 0x7 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `REG_7A0000_B_11_0` | 0xfff | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `REG_7E0018_B_0` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SET_TIMER_INTR_V_1` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SET_TIMER_INTR_V_2` | 0x2 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SET_TIMER_INTR_V_2A` | 0x2a | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SET_TIMER_INTR_V_2B` | 0x2b | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SET_TIMER_INTR_V_3` | 0x3 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SET_TIMER_INTR_V_35` | 0x35 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SET_TIMER_INTR_V_36` | 0x36 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SET_TIMER_INTR_V_4` | 0x4 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SET_TIMER_INTR_V_5` | 0x5 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SET_TIMER_INTR_V_5D` | 0x5d | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SET_TIMER_INTR_V_5E` | 0x5e | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SET_TIMER_INTR_V_5F` | 0x5f | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SET_TIMER_INTR_V_60` | 0x60 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SET_TIMER_INTR_V_81` | 0x81 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SET_TIMER_INTR_V_83` | 0x83 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SET_TIMER_INTR_V_84` | 0x84 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SET_TIMER_INTR_V_A` | 0xa | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SET_TIMER_INTR_V_B` | 0xb | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SET_TIMER_INTR_V_B4` | 0xb4 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SET_TIMER_INTR_V_C` | 0xc | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SET_TIMER_INTR_V_E` | 0xe | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SET_TIMER_INTR_V_F` | 0xf | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SHOW_DIR_STATE_B_0` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_10C0_680010_V_1` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_11984_B_0` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_11984_B_1` | 0x2 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_11984_B_2_1` | 0x6 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_1BCF0_200090_V_100` | 0x100 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_1BCF0_200090_V_64` | 0x64 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_1BCF0_600000_B_1_0` | 0x3 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_1BCF0_600000_B_3_0` | 0xf | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_1BCF0_600000_B_6_0` | 0x7f | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_1BCF0_600000_B_7_0` | 0xff | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_1BCF0_B_0` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_1BCF0_B_1` | 0x2 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_1BCF0_V_CAFE` | 0xcafe | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_200F0_B_4` | 0x10 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_20250_B_0` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_20EE0_B_0` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_20EE0_V_100` | 0x100 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_20EE0_V_40` | 0x40 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_20EE0_V_64` | 0x64 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_20EE0_V_6B` | 0x6b | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_20EE0_V_7` | 0x7 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_28E3C_B_13_4` | 0x3ff0 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_28E3C_B_9_0` | 0x3ff | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_3D1D8_V_1` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_3D1D8_V_10000` | 0x10000 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_3D1D8_V_20000` | 0x20000 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_3D1D8_V_FF0000` | 0xff0000 | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
| `SUB_3D1D8_V_FFFF` | 0xffff | inferred | census: loads and stores in the shipped binaries; names from the shipped diagnostic or monitor name, or the public Linux driver name where none is printed (config register_names) |  |
