<!-- generated from devices/bedrock/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 d653116c99e92fc5bfb3ce155cefb604186c477ea33475216ea29e20ceaa1cd6 -->

# Bedrock (node controller), Origin 3000 family

Offsets and widths are established: a load or store in the cited routine reaches that offset with that width. Names are inferred, from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named. Constants are masks and values the code applies; their meaning is not read. Reset values are unknown unless a register entry cites the source that states one. Bedrock offsets: bits 23:0 of the window address the code forms; the window literals sit 0x1000000 above them, so add 0x1000000 for the offset the kernel uses. The code reaches some registers through the node-indexed alias (node number << 33, bit 23 set); those census offsets are folded onto the local alias, offset - 0x800000, where the same register is [I]. Example: the network-interface error word the code forms as 0xe80100 is 0x680100, where it reads its neighbours (0x680108 to 0x680120) directly.

Unit `bedrock`, macro prefix `BEDROCK`.
Default source: census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| bedrock_boot_space | byte | Registers reached through the boot-space window. |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `pi_cpu_protect` | 0x0 | rw | 64 |  |  | unknown | established | census: 19 sites, 16 routines |
| `pi_io_protect` | 0x10 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi_region_present` | 0x18 | rw | 64 |  |  | 0xffffffffffffffff (established) | established | census: 1 sites, 1 routines (r); census: 8 sites, 5 routines (rw, indexed) |
| `pi_cpu_num` | 0x20 | rw | 64 |  |  | 0x0 (established) | established | census: 115 sites, 24 routines (rw); census: 1 sites, 1 routines (r, indexed) |
| `pi_calias_size` | 0x28 | rw | 64 |  |  | unknown | established | census: 3 sites, 3 routines (rw); census: 2 sites, 2 routines (rw, indexed) |
| `pi_crb_scale_factor` | 0x38 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi_cpu_present_a` | 0x40 | r | 64 |  |  | 0x0 (established) | established | census: 2 sites, 1 routines (r); census: 1 sites, 1 routines (r); census: 2 sites, 1 routines (r, indexed) |
| `pi_cpu_present_b` | 0x48 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines (r); census: 2 sites, 1 routines (r, indexed) |
| `pi_cpu_enable_a` | 0x50 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi_cpu_enable_b` | 0x58 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi_int_pend_mod` | 0x90 | w | 64 |  |  | unknown | established | census: 9 sites, 7 routines (w); census: 9 sites, 8 routines (w, indexed) |
| `pi_int_pend0` | 0x98 | r | 64 |  |  | 0x0 (established) | established | census: 12 sites, 7 routines (r); census: 3 sites, 2 routines (r, indexed) |
| `pi_int_pend1` | 0xa0 | r | 64 |  |  | 0x0 (established) | established | census: 5 sites, 3 routines (r); census: 2 sites, 2 routines (r, indexed) |
| `pi_int_mask0_a` | 0xa8 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi_int_mask1_a` | 0xb0 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi_int_mask0_b` | 0xb8 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi_int_mask1_b` | 0xc0 | rw | 64 |  |  | unknown | established | census: 5 sites, 2 routines |
| `pi_cc_pend_set_a` | 0xc8 | w | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `pi_cc_pend_set_b` | 0xd0 | w | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `pi_cc_mask` | 0xe8 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi_int_pend1_remap` | 0xf0 | rw | 64 |  |  | unknown | established | census: 2 sites, 1 routines |
| `pi_rt_compare_a` | 0x108 | w | 64 |  |  | 0x0 (established) | established | census: 24 sites, 2 routines (w, indexed); census: 3 sites, 3 routines (w, indexed) |
| `pi_rt_compare_b` | 0x110 | w | 64 |  |  | unknown | established | census: 3 sites, 3 routines |
| `pi_profile_compare` | 0x118 | w | 64 |  |  | 0x0 (established) | established | census: 2 sites, 2 routines |
| `pi_rt_int_pend_a` | 0x120 | w | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines |
| `pi_rt_int_pend_b` | 0x128 | w | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines |
| `pi_prof_int_pend_a` | 0x130 | w | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines |
| `pi_prof_int_pend_b` | 0x138 | w | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines |
| `pi_rt_int_en_a` | 0x140 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi_rt_int_en_b` | 0x148 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi_prof_int_en_a` | 0x150 | w | 64 |  |  | 0x0 (established) | established | census: 2 sites, 2 routines (w); census: 1 sites, 1 routines (w, indexed) |
| `pi_prof_int_en_b` | 0x158 | w | 64 |  |  | 0x0 (established) | established | census: 2 sites, 2 routines (w); census: 1 sites, 1 routines (w, indexed) |
| `pi_err_int_pend` | 0x400 | rw | 64 |  |  | unknown | established | census: 14 sites, 4 routines (rw); census: 3 sites, 2 routines (rw, indexed) |
| `pi_err_int_mask_a` | 0x408 | rw | 64 |  |  | 0x0 (established) | established | census: 10 sites, 6 routines (rw); census: 5 sites, 1 routines (rw, indexed) |
| `pi_err_int_mask_b` | 0x410 | rw | 64 |  |  | 0x0 (established) | established | census: 10 sites, 6 routines (rw); census: 5 sites, 1 routines (rw, indexed) |
| `pi_err_stack_addr_a` | 0x418 | r | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines (r); census: 1 sites, 1 routines (r, indexed) |
| `pi_err_stack_addr_b` | 0x420 | r | 64 |  |  | 0x0 (established) | established | census: 2 sites, 2 routines (r); census: 1 sites, 1 routines (r, indexed) |
| `pi_err_stack_size` | 0x428 | r | 64 |  |  | unknown | established | census: 6 sites, 3 routines |
| `pi_err_status0_a` | 0x430 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi_err_status0_a_clr` | 0x438 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi_err_status1_a` | 0x440 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi_err_status1_a_clr` | 0x448 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines (w); census: 1 sites, 1 routines (w, indexed) |
| `pi_err_status0_b` | 0x450 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi_err_status0_b_clr` | 0x458 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi_err_status1_b` | 0x460 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi_err_status1_b_clr` | 0x468 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines (w); census: 1 sites, 1 routines (w, indexed) |
| `pi_spurious_hdr_0` | 0x4c8 | rw | 64 |  |  | unknown | established | census: 2 sites, 1 routines (rw); census: 1 sites, 1 routines (w, indexed) |
| `pi_spurious_hdr_1` | 0x4d0 | rw | 64 |  |  | unknown | established | census: 2 sites, 1 routines (rw); census: 1 sites, 1 routines (w, indexed) |
| `pi_rt_counter` | 0x30100 | rw | 64 |  |  | 0x0 (established) | established | census: 103 sites, 56 routines |
| `pi1_cpu_protect` | 0x200000 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_io_protect` | 0x200010 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_region_present` | 0x200018 | w | 64 |  |  | unknown | established | census: 5 sites, 5 routines |
| `pi1_calias_size` | 0x200028 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_crb_scale_factor` | 0x200038 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_cpu_present_a` | 0x200040 | r | 64 |  |  | unknown | established | census: 2 sites, 1 routines |
| `pi1_cpu_present_b` | 0x200048 | r | 64 |  |  | unknown | established | census: 2 sites, 1 routines |
| `pi1_cpu_enable_a` | 0x200050 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_cpu_enable_b` | 0x200058 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_int_pend_mod` | 0x200090 | w | 64 |  |  | unknown | established | census: 7 sites, 6 routines |
| `pi1_int_pend0` | 0x200098 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_int_mask0_a` | 0x2000a8 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_int_mask1_a` | 0x2000b0 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_int_mask0_b` | 0x2000b8 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_int_mask1_b` | 0x2000c0 | rw | 64 |  |  | unknown | established | census: 5 sites, 2 routines |
| `pi1_cc_mask` | 0x2000e8 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_int_pend1_remap` | 0x2000f0 | rw | 64 |  |  | unknown | established | census: 2 sites, 1 routines |
| `pi1_rt_compare_a` | 0x200108 | w | 64 |  |  | unknown | established | census: 3 sites, 3 routines |
| `pi1_rt_compare_b` | 0x200110 | w | 64 |  |  | unknown | established | census: 3 sites, 3 routines |
| `pi1_rt_int_en_a` | 0x200140 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_rt_int_en_b` | 0x200148 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_prof_int_en_a` | 0x200150 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_prof_int_en_b` | 0x200158 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_err_int_pend` | 0x200400 | rw | 64 |  |  | unknown | established | census: 3 sites, 2 routines |
| `pi1_err_int_mask_a` | 0x200408 | rw | 64 |  |  | unknown | established | census: 5 sites, 1 routines |
| `pi1_err_int_mask_b` | 0x200410 | rw | 64 |  |  | unknown | established | census: 5 sites, 1 routines |
| `pi1_err_stack_addr_a` | 0x200418 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_err_stack_addr_b` | 0x200420 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_err_stack_size` | 0x200428 | r | 64 |  |  | unknown | established | census: 4 sites, 2 routines |
| `pi1_err_status0_a_clr` | 0x200438 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_err_status1_a_clr` | 0x200448 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_err_status0_b_clr` | 0x200458 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_err_status1_b_clr` | 0x200468 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_spurious_hdr_0` | 0x2004c8 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `pi1_spurious_hdr_1` | 0x2004d0 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `reg_210000` | 0x210000 | w | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `ii_widget_status` | 0x400008 | r | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `ii_widget_control` | 0x400020 | r | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `ii_outbound_widget_access` | 0x400110 | rw | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines (w); census: 6 sites, 3 routines (rw, indexed) |
| `ii_inbound_widget_access` | 0x400118 | r | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `ii_inbound_device_error_mask` | 0x400120 | rw | 64 |  |  | unknown | established | census: 5 sites, 3 routines |
| `ii_link_control` | 0x400128 | rw | 64 |  |  | 0x3fc03ff040a (established) | established | census: 3 sites, 1 routines (rw); census: 6 sites, 5 routines (rw, indexed) |
| `ii_llp_log` | 0x400130 | rw | 64 |  |  | 0x0 (established) | established | census: 2 sites, 1 routines (rw); census: 3 sites, 2 routines (rw, indexed) |
| `ii_interrupt_destination` | 0x400138 | rw | 64 |  |  | unknown | established | census: 7 sites, 4 routines |
| `ii_translation_table_entry_1` | 0x400160 | rw | 64 |  |  | unknown | established | census: 5 sites, 4 routines |
| `ii_translation_table_entry_7` | 0x400190 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `ii_pio_request_buffer_w0` | 0x400198 | rw | 64 |  |  | unknown | established | census: 7 sites, 4 routines |
| `ii_misc_error_mask` | 0x4001e8 | rw | 64 |  |  | unknown | established | census: 4 sites, 3 routines |
| `ii_error_clear` | 0x4001f8 | rw | 64 |  |  | 0x0 (established) | established | census: 4 sites, 2 routines (w); census: 5 sites, 4 routines (rw, indexed) |
| `ii_bte_global_control` | 0x400200 | rw | 64 |  |  | unknown | established | census: 5 sites, 3 routines |
| `ii_incoming_error_header_1` | 0x400220 | rw | 64 |  |  | unknown | established | census: 2 sites, 1 routines |
| `ii_incoming_error_header_2` | 0x400228 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `reg_4002c8` | 0x4002c8 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `ii_pio_read_address` | 0x400308 | rw | 64 |  |  | unknown | established | census: 2 sites, 1 routines |
| `ii_pio_deallocation` | 0x400388 | rw | 64 |  |  | unknown | established | census: 3 sites, 2 routines |
| `ii_crb_deallocation` | 0x400390 | rw | 64 |  |  | unknown | established | census: 3 sites, 1 routines |
| `ii_request_buffer_management` | 0x4003a8 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `ii_request_buffer_control` | 0x4003b0 | rw | 64 |  |  | unknown | established | census: 7 sites, 1 routines |
| `ii_crb_timeout` | 0x4003b8 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `ii_crb_timeout_prescaler` | 0x4003c0 | w | 64 |  |  | unknown | established | census: 2 sites, 1 routines |
| `ii_crb_a` | 0x400400 | rw | 64 |  |  | unknown | established | census: 8 sites, 6 routines |
| `ii_crb_b` | 0x400408 | r | 64 |  |  | unknown | established | census: 3 sites, 3 routines |
| `ii_crb_c` | 0x400410 | r | 64 |  |  | unknown | established | census: 3 sites, 3 routines |
| `ii_crb_d` | 0x400418 | r | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `ii_performance_control` | 0x430000 | rw | 64 |  |  | unknown | established | census: 4 sites, 2 routines |
| `ii_performance_profiling` | 0x430008 | r | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `lb_rev_id` | 0x600000 | r | 64 |  |  | 0x23012049 (established) | established | census: 16 sites, 13 routines (r); census: 1 sites, 1 routines (r, indexed) |
| `lb_cpu_permission` | 0x604000 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `lb_io_permission` | 0x604010 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `lb_region_present` | 0x604020 | rw | 64 |  |  | 0xfffffffffffffff (established) | established | census: 1 sites, 1 routines (r); census: 4 sites, 4 routines (w, indexed) |
| `lb_nodes_absent` | 0x604028 | r | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines |
| `lb_microlan_ctl` | 0x604030 | rw | 64 |  |  | unknown | established | census: 6 sites, 1 routines |
| `lb_error_bits` | 0x604040 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `lb_error_mask_clr` | 0x604048 | w | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `lb_error_hdr1` | 0x604050 | w | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `lb_error_hdr2` | 0x604058 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `lb_error_data` | 0x604060 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `lb_rt_local_ctrl` | 0x604200 | rw | 64 |  |  | 0x100000640 (established) | established | census: 67 sites, 36 routines |
| `lb_scratch0` | 0x608000 | w | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines |
| `lb_scratch1` | 0x608008 | rw | 64 |  |  | 0x0 (established) | established | census: 17 sites, 5 routines |
| `lb_scratch2` | 0x608010 | rw | 64 |  |  | 0x0 (established) | established | census: 3 sites, 1 routines (rw); census: 2 sites, 1 routines (w, indexed) |
| `lb_vector_parms` | 0x60c000 | rw | 64 |  |  | unknown | established | census: 6 sites, 2 routines |
| `lb_vector_route` | 0x60c008 | w | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `lb_vector_data` | 0x60c010 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `lb_vector_status` | 0x60c020 | r | 64 |  |  | unknown | established | census: 4 sites, 2 routines |
| `lb_vector_read_data` | 0x60c030 | rw | 64 |  |  | unknown | established | census: 2 sites, 1 routines |
| `lb_vector_status_clear` | 0x60c038 | r | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `ni_port_status` | 0x680000 | r | 64 |  |  | 0x0 (established) | established | census: 2 sites, 2 routines (r); census: 4 sites, 3 routines (r, indexed) |
| `ni_port_reset` | 0x680008 | w | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `ni_reset_enable` | 0x680010 | rw | 64 |  |  | 0x0 (established) | established | census: 2 sites, 2 routines (w); census: 3 sites, 2 routines (r, indexed) |
| `ni_port_errors` | 0x680100 | rw | 64 |  |  | unknown | established | census: 8 sites, 4 routines |
| `ni_port_header_a` | 0x680108 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `ni_port_header_b` | 0x680110 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `ni_port_sideband` | 0x680118 | r | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines |
| `ni_port_error_clear` | 0x680120 | r | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines (r); census: 13 sites, 6 routines (r, indexed) |
| `ni_local_table` | 0x681000 | r | 64 |  |  | 0x0 (established) | established | census: 2 sites, 1 routines (r); census: 3 sites, 1 routines (r, indexed) |
| `ni_local_table_1` | 0x681008 | r | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines |
| `ni_local_table_2` | 0x681010 | r | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines |
| `ni_local_table_3` | 0x681018 | r | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines |
| `ni_global_table` | 0x682000 | r | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines (r); census: 2 sites, 1 routines (r, indexed) |
| `reg_682008` | 0x682008 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `xb_poq0_error_clear` | 0x700120 | w | 64 |  |  | unknown | established | census: 2 sites, 1 routines |
| `md_current_cell` | 0x780000 | rw | 64 |  |  | 0xffffffffffffffff (established) | established | census: 1 sites, 1 routines (r); census: 3 sites, 3 routines (rw, indexed) |
| `md_memory_config` | 0x780008 | rw | 64 |  |  | unknown | established | census: 3 sites, 3 routines (r); census: 4 sites, 3 routines (rw, indexed) |
| `md_fetchop_cache_status0` | 0x780020 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `md_fetchop_cache_status1` | 0x780028 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `md_misc_error0` | 0x780040 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `md_misc_error1_clr` | 0x780058 | r | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `md_perf_counter0` | 0x790010 | w | 64 |  |  | 0x0 (established) | established | census: 2 sites, 2 routines |
| `md_refresh_control` | 0x7a0000 | r | 64 |  |  | 0x800 (established) | established | census: 1 sites, 1 routines |
| `md_junk_bus_timing` | 0x7a0008 | rw | 64 |  |  | 0xffffffffffff (established) | established | census: 2 sites, 1 routines (rw); census: 2 sites, 1 routines (rw, indexed) |
| `md_self_test_data` | 0x7a0038 | rw | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines (r); census: 2 sites, 2 routines (w, indexed) |
| `md_dir_config` | 0x7c0000 | r | 64 |  |  | unknown | established | census: 30 sites, 18 routines |
| `md_dir_error` | 0x7c0010 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `md_dir_error_clr` | 0x7c0018 | r | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines (r); census: 4 sites, 3 routines (r, indexed) |
| `md_protocol_error_clr` | 0x7c0028 | r | 64 |  |  | unknown | established | census: 2 sites, 2 routines |
| `md_mig_diff_thresh` | 0x7c0040 | w | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `md_outgoing_request_queue_size` | 0x7c0050 | rw | 64 |  |  | unknown | established | census: 2 sites, 1 routines |
| `md_mem_error` | 0x7e0010 | r | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `md_mem_error_clr` | 0x7e0018 | r | 64 |  |  | 0x0 (established) | established | census: 1 sites, 1 routines (r); census: 5 sites, 3 routines (r, indexed) |
| `boot_space_off_000064` | 0x64 | r | 32 |  | bedrock_boot_space | unknown | established | census: 2 sites, 1 routines |
| `boot_space_off_000078` | 0x78 | r | 64 |  | bedrock_boot_space | unknown | established | census: 2 sites, 2 routines |
| `boot_space_off_000080` | 0x80 | r | 64 |  | bedrock_boot_space | unknown | established | census: 1 sites, 1 routines |
| `boot_space_off_00008c` | 0x8c | r | 32 |  | bedrock_boot_space | unknown | established | census: 1 sites, 1 routines |
| `boot_space_off_00009c` | 0x9c | r | 32 |  | bedrock_boot_space | unknown | established | census: 1 sites, 1 routines |
| `boot_space_off_0000a0` | 0xa0 | r | 32 |  | bedrock_boot_space | unknown | established | census: 2 sites, 2 routines |
| `boot_space_off_0000a4` | 0xa4 | r | 32 |  | bedrock_boot_space | unknown | established | census: 2 sites, 2 routines |

### Register `pi_cpu_protect`

### Register `pi_io_protect`

### Register `pi_region_present`

### Register `pi_cpu_num`

### Register `pi_calias_size`

### Register `pi_crb_scale_factor`

### Register `pi_cpu_present_a`

### Register `pi_cpu_present_b`

### Register `pi_cpu_enable_a`

### Register `pi_cpu_enable_b`

### Register `pi_int_pend_mod`

### Register `pi_int_pend0`

### Register `pi_int_pend1`

### Register `pi_int_mask0_a`

### Register `pi_int_mask1_a`

### Register `pi_int_mask0_b`

### Register `pi_int_mask1_b`

### Register `pi_cc_pend_set_a`

### Register `pi_cc_pend_set_b`

### Register `pi_cc_mask`

### Register `pi_int_pend1_remap`

### Register `pi_rt_compare_a`

### Register `pi_rt_compare_b`

### Register `pi_profile_compare`

### Register `pi_rt_int_pend_a`

### Register `pi_rt_int_pend_b`

### Register `pi_prof_int_pend_a`

### Register `pi_prof_int_pend_b`

### Register `pi_rt_int_en_a`

### Register `pi_rt_int_en_b`

### Register `pi_prof_int_en_a`

### Register `pi_prof_int_en_b`

### Register `pi_err_int_pend`

### Register `pi_err_int_mask_a`

### Register `pi_err_int_mask_b`

### Register `pi_err_stack_addr_a`

### Register `pi_err_stack_addr_b`

### Register `pi_err_stack_size`

### Register `pi_err_status0_a`

### Register `pi_err_status0_a_clr`

### Register `pi_err_status1_a`

### Register `pi_err_status1_a_clr`

### Register `pi_err_status0_b`

### Register `pi_err_status0_b_clr`

### Register `pi_err_status1_b`

### Register `pi_err_status1_b_clr`

### Register `pi_spurious_hdr_0`

### Register `pi_spurious_hdr_1`

### Register `pi_rt_counter`

### Register `pi1_cpu_protect`

### Register `pi1_io_protect`

### Register `pi1_region_present`

### Register `pi1_calias_size`

### Register `pi1_crb_scale_factor`

### Register `pi1_cpu_present_a`

### Register `pi1_cpu_present_b`

### Register `pi1_cpu_enable_a`

### Register `pi1_cpu_enable_b`

### Register `pi1_int_pend_mod`

### Register `pi1_int_pend0`

### Register `pi1_int_mask0_a`

### Register `pi1_int_mask1_a`

### Register `pi1_int_mask0_b`

### Register `pi1_int_mask1_b`

### Register `pi1_cc_mask`

### Register `pi1_int_pend1_remap`

### Register `pi1_rt_compare_a`

### Register `pi1_rt_compare_b`

### Register `pi1_rt_int_en_a`

### Register `pi1_rt_int_en_b`

### Register `pi1_prof_int_en_a`

### Register `pi1_prof_int_en_b`

### Register `pi1_err_int_pend`

### Register `pi1_err_int_mask_a`

### Register `pi1_err_int_mask_b`

### Register `pi1_err_stack_addr_a`

### Register `pi1_err_stack_addr_b`

### Register `pi1_err_stack_size`

### Register `pi1_err_status0_a_clr`

### Register `pi1_err_status1_a_clr`

### Register `pi1_err_status0_b_clr`

### Register `pi1_err_status1_b_clr`

### Register `pi1_spurious_hdr_0`

### Register `pi1_spurious_hdr_1`

### Register `reg_210000`

### Register `ii_widget_status`

### Register `ii_widget_control`

### Register `ii_outbound_widget_access`

### Register `ii_inbound_widget_access`

### Register `ii_inbound_device_error_mask`

### Register `ii_link_control`

### Register `ii_llp_log`

### Register `ii_interrupt_destination`

### Register `ii_translation_table_entry_1`

### Register `ii_translation_table_entry_7`

### Register `ii_pio_request_buffer_w0`

### Register `ii_misc_error_mask`

### Register `ii_error_clear`

### Register `ii_bte_global_control`

### Register `ii_incoming_error_header_1`

### Register `ii_incoming_error_header_2`

### Register `reg_4002c8`

### Register `ii_pio_read_address`

### Register `ii_pio_deallocation`

### Register `ii_crb_deallocation`

### Register `ii_request_buffer_management`

### Register `ii_request_buffer_control`

### Register `ii_crb_timeout`

### Register `ii_crb_timeout_prescaler`

### Register `ii_crb_a`

### Register `ii_crb_b`

### Register `ii_crb_c`

### Register `ii_crb_d`

### Register `ii_performance_control`

### Register `ii_performance_profiling`

### Register `lb_rev_id`

### Register `lb_cpu_permission`

### Register `lb_io_permission`

### Register `lb_region_present`

### Register `lb_nodes_absent`

### Register `lb_microlan_ctl`

### Register `lb_error_bits`

### Register `lb_error_mask_clr`

### Register `lb_error_hdr1`

### Register `lb_error_hdr2`

### Register `lb_error_data`

### Register `lb_rt_local_ctrl`

### Register `lb_scratch0`

### Register `lb_scratch1`

### Register `lb_scratch2`

### Register `lb_vector_parms`

### Register `lb_vector_route`

### Register `lb_vector_data`

### Register `lb_vector_status`

### Register `lb_vector_read_data`

### Register `lb_vector_status_clear`

### Register `ni_port_status`

### Register `ni_port_reset`

### Register `ni_reset_enable`

### Register `ni_port_errors`

### Register `ni_port_header_a`

### Register `ni_port_header_b`

### Register `ni_port_sideband`

### Register `ni_port_error_clear`

### Register `ni_local_table`

### Register `ni_local_table_1`

### Register `ni_local_table_2`

### Register `ni_local_table_3`

### Register `ni_global_table`

### Register `reg_682008`

### Register `xb_poq0_error_clear`

### Register `md_current_cell`

### Register `md_memory_config`

### Register `md_fetchop_cache_status0`

### Register `md_fetchop_cache_status1`

### Register `md_misc_error0`

### Register `md_misc_error1_clr`

### Register `md_perf_counter0`

### Register `md_refresh_control`

### Register `md_junk_bus_timing`

### Register `md_self_test_data`

### Register `md_dir_config`

### Register `md_dir_error`

### Register `md_dir_error_clr`

### Register `md_protocol_error_clr`

### Register `md_mig_diff_thresh`

### Register `md_outgoing_request_queue_size`

### Register `md_mem_error`

### Register `md_mem_error_clr`

### Register `boot_space_off_000064`

### Register `boot_space_off_000078`

### Register `boot_space_off_000080`

### Register `boot_space_off_00008c`

### Register `boot_space_off_00009c`

### Register `boot_space_off_0000a0`

### Register `boot_space_off_0000a4`

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `BOOT_SPACE_OFF_000064_B_15_0` | 0xffff | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `BOOT_SPACE_OFF_000064_B_8_0` | 0x1ff | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_CRB_A_B_0` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_CRB_A_B_2_0` | 0x7 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_CRB_A_B_3_0` | 0xf | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_CRB_A_B_4_0` | 0x1f | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_CRB_B_B_1_0` | 0x3 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_CRB_DEALLOCATION_B_4` | 0x10 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_CRB_DEALLOCATION_V_10` | 0x10 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_CRB_TIMEOUT_V_FF` | 0xff | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_ERROR_CLEAR_V_1` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_ERROR_CLEAR_V_10000` | 0x10000 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_ERROR_CLEAR_V_20000` | 0x20000 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_ERROR_CLEAR_V_FF0000` | 0xff0000 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_ERROR_CLEAR_V_FFFF` | 0xffff | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_INTERRUPT_DESTINATION_V_1000000` | 0x1000000 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_LINK_CONTROL_B_1` | 0x2 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_LINK_CONTROL_B_10_0` | 0x7ff | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_LINK_CONTROL_B_13` | 0x2000 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_LINK_CONTROL_V_100` | 0x100 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_LLP_LOG_B_15_0` | 0xffff | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_MISC_ERROR_MASK_B_0` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_MISC_ERROR_MASK_B_4` | 0x10 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_MISC_ERROR_MASK_B_4_0` | 0x11 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_MISC_ERROR_MASK_B_8` | 0x100 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_MISC_ERROR_MASK_V_101` | 0x101 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_OUTBOUND_WIDGET_ACCESS_V_FF01` | 0xff01 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_PIO_DEALLOCATION_B_4` | 0x10 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_PIO_READ_ADDRESS_B_7_0` | 0xff | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_REQUEST_BUFFER_CONTROL_V_800` | 0x800 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_REQUEST_BUFFER_MANAGEMENT_V_F0` | 0xf0 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_TRANSLATION_TABLE_ENTRY_1_B_3_0` | 0xf | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_TRANSLATION_TABLE_ENTRY_1_B_4_0` | 0x1f | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_TRANSLATION_TABLE_ENTRY_1_B_7_0` | 0xff | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_TRANSLATION_TABLE_ENTRY_1_V_300` | 0x300 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `II_WIDGET_CONTROL_B_3_0` | 0xf | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `LB_MICROLAN_CTL_B_0` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `LB_MICROLAN_CTL_B_1` | 0x2 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `LB_REV_ID_B_1_0` | 0x3 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `LB_REV_ID_B_3_0` | 0xf | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `LB_REV_ID_B_6_0` | 0x7f | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `LB_REV_ID_B_7_0` | 0xff | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `LB_RT_LOCAL_CTRL_B_13_4` | 0x3ff0 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `LB_RT_LOCAL_CTRL_B_9_0` | 0x3ff | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `LB_SCRATCH1_V_7F80000` | 0x7f80000 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `LB_SCRATCH2_B_8` | 0x100 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `LB_SCRATCH2_V_7` | 0x7 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `MD_DIR_CONFIG_B_0` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `MD_MEMORY_CONFIG_B_1_0` | 0x3 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `MD_MEM_ERROR_CLR_B_0` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `MD_REFRESH_CONTROL_B_11_0` | 0xfff | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `MD_SELF_TEST_DATA_B_0` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `NI_PORT_ERROR_CLEAR_B_3_0` | 0xf | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `NI_PORT_ERROR_CLEAR_B_7_0` | 0xff | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `NI_PORT_STATUS_B_0` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `NI_PORT_STATUS_B_1` | 0x2 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `NI_PORT_STATUS_B_2_1` | 0x6 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `NI_RESET_ENABLE_V_1` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI1_INT_PEND_MOD_V_100` | 0x100 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI1_INT_PEND_MOD_V_64` | 0x64 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_CALIAS_SIZE_V_1` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_CPU_NUM_B_0` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_CPU_NUM_B_1` | 0x2 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_CPU_NUM_V_CAFE` | 0xcafe | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_CRB_SCALE_FACTOR_V_200000` | 0x200000 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_INT_PEND0_B_4` | 0x10 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_INT_PEND1_B_0` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_INT_PEND_MOD_B_0` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_INT_PEND_MOD_V_100` | 0x100 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_INT_PEND_MOD_V_40` | 0x40 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_INT_PEND_MOD_V_64` | 0x64 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_INT_PEND_MOD_V_6B` | 0x6b | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_INT_PEND_MOD_V_7` | 0x7 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_RT_COMPARE_A_V_1` | 0x1 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_RT_COMPARE_A_V_2` | 0x2 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_RT_COMPARE_A_V_2A` | 0x2a | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_RT_COMPARE_A_V_2B` | 0x2b | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_RT_COMPARE_A_V_3` | 0x3 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_RT_COMPARE_A_V_35` | 0x35 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_RT_COMPARE_A_V_36` | 0x36 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_RT_COMPARE_A_V_4` | 0x4 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_RT_COMPARE_A_V_5` | 0x5 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_RT_COMPARE_A_V_5D` | 0x5d | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_RT_COMPARE_A_V_5E` | 0x5e | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_RT_COMPARE_A_V_5F` | 0x5f | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_RT_COMPARE_A_V_60` | 0x60 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_RT_COMPARE_A_V_81` | 0x81 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_RT_COMPARE_A_V_83` | 0x83 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_RT_COMPARE_A_V_84` | 0x84 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_RT_COMPARE_A_V_A` | 0xa | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_RT_COMPARE_A_V_B` | 0xb | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_RT_COMPARE_A_V_B4` | 0xb4 | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_RT_COMPARE_A_V_C` | 0xc | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_RT_COMPARE_A_V_E` | 0xe | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_RT_COMPARE_A_V_F` | 0xf | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
| `PI_SPURIOUS_HDR_0_B_7_0` | 0xff | inferred | census: loads and stores in the shipped binaries; names from the register at the same offset in the sibling Bedrock units (processor, I/O, local-block, network, memory and crossbar), or the offset itself where none is named |  |
