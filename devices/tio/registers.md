<!-- generated from devices/tio/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 8f571d75120cb733ef6069fce7889a6e61a3df41a61cd04575b505aad281ae6f -->

# TIO (NUMAlink I/O node ASIC of the Altix generation), from SGI's Linux platform code and IST register table

The constants and the first registers come from SGI's Linux Altix platform code (header and driver, v5.3) and the SHub 1 PROM; the rest of the list is SGI's own register table for design revision 01, shipped with the IST diagnostics, which states no access direction and no usable reset value. Offsets are node offsets inside the TIO's address space, not CPU addresses.

Unit `tio`, macro prefix `TIO`.
Default source: SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/sn/include/tio.h, arch/ia64/include/asm/sn/tiocx.h, arch/ia64/sn/kernel/tiocx.c, arch/ia64/sn/pci/pcibr/pcibr_dma.c.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `int_node_id_config` | 0x90000300 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `local_int0_config` | 0x90000480 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `local_int0_enable` | 0x90000500 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `local_int1_config` | 0x90000580 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `local_int1_enable` | 0x90000600 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `local_int2_config` | 0x90000680 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `local_int2_enable` | 0x90000700 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `local_int3_config` | 0x90000780 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `local_int3_enable` | 0x90000800 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `local_int4_config` | 0x90000880 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `local_int4_enable` | 0x90000900 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `local_int5_config` | 0x90000980 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `local_int5_enable` | 0x90000a00 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `int0` | 0x90001000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `int0_config` | 0x90001080 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `int1` | 0x90001100 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `int1_config` | 0x90001180 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `int2` | 0x90001200 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `int2_config` | 0x90001280 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `int3` | 0x90001300 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `int3_config` | 0x90001380 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `int4` | 0x90001400 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `int4_config` | 0x90001480 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `int5` | 0x90001500 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `int5_config` | 0x90001580 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `int6` | 0x90001600 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `int6_config` | 0x90001680 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `int7` | 0x90001700 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `int7_config` | 0x90001780 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `int0_enable` | 0x90001800 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `int1_enable` | 0x90001880 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `int2_enable` | 0x90001900 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `int3_enable` | 0x90001980 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `int4_enable` | 0x90001a00 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `int5_enable` | 0x90001a80 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `int6_enable` | 0x90001b00 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `int7_enable` | 0x90001b80 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `event_occurred` | 0x90010000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `event_occurred_alias` | 0x90010008 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `event_overflow` | 0x90010080 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `event_overflow_alias` | 0x90010088 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `asic_to_l1_data` | 0x90038000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `asic_to_l1_status` | 0x90038080 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `l1_to_asic_data` | 0x90038100 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `l1_to_asic_status` | 0x90038180 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `lb_liq_ctl` | 0x90040000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `lb_loq_ctl` | 0x90040080 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `lb_max_rep_credit_cnt` | 0x90040100 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `lb_max_req_credit_cnt` | 0x90040180 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `pio_time_out` | 0x90040200 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `lb_credit_status` | 0x90050000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `lb_debug_local_sel` | 0x90050080 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `lb_debug_mux0_sel` | 0x90050100 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `lb_debug_mux1_sel` | 0x90050180 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `lb_debug_compare_sel` | 0x90050200 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `lb_error_detail_1` | 0x90050280 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `lb_error_detail_2` | 0x90050300 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `lb_error_detail_3` | 0x90050380 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `lb_error_detail_4` | 0x90050400 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `lb_error_mask` | 0x90050480 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `lb_error_overflow` | 0x90050500 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `lb_error_overflow_alias` | 0x90050508 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `lb_error_summary` | 0x90050580 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `lb_error_summary_alias` | 0x90050588 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `lb_first_error` | 0x90050600 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `lb_last_credit` | 0x90050680 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `lb_compare_compare` | 0x90050780 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `lb_trigger_data` | 0x90050800 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `cpu_perm0` | 0x90060000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `cpu_perm1` | 0x90060080 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `cpu_perm2` | 0x90060100 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `cpu_perm3` | 0x90060180 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `cpu_perm_ovr` | 0x90060200 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ext_io_perm0` | 0x90060280 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ext_io_perm1` | 0x90060300 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ext_io_perm2` | 0x90060380 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ext_io_perm3` | 0x90060400 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `chiplet_id_config` | 0x90060480 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `gc_fil_ctrl` | 0x90060680 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `gc_src_ctrl` | 0x90060700 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `hard_reset` | 0x90060780 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `cpu_access0` | 0x90060800 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `cpu_access1` | 0x90060880 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `cpu_access2` | 0x90060900 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `cpu_access3` | 0x90060980 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ext_ioi_access0` | 0x90060a00 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ext_ioi_access1` | 0x90060a80 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ext_ioi_access2` | 0x90060b00 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ext_ioi_access3` | 0x90060b80 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `jtag_config` | 0x90060e00 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `node_id` | 0x90060e80 | rw | 64 |  |  | 0x20000124422049 (inferred; post-firmware reading, not a cold-reset value: Prism warm restart after a machine check, before the PROM set the TIO up (the contributor's unpublished reads; QEMU sgi-origami b736e89afef8)) | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/sn/include/tio.h, arch/ia64/include/asm/sn/tiocx.h, arch/ia64/sn/kernel/tiocx.c, arch/ia64/sn/pci/pcibr/pcibr_dma.c; the contributor's unpublished reads of a Prism, SAL 5.02 (reported by QEMU sgi-origami b736e89afef8; dumps not held): low half 0x2442_2049, NASID 1 and 0x20 nodes per bit after a warm restart |
| `soft_reset` | 0x90061100 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `auto_reply_enable0` | 0x90062000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `auto_reply_enable1` | 0x90062080 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `auto_reply_header0` | 0x90062100 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `auto_reply_header1` | 0x90062180 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `enable_rp_auto_reply` | 0x90062200 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `enable_rq_auto_reply` | 0x90062280 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `diag_msg_cntrl` | 0x90063000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `diag_msg_data0l` | 0x90063080 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `diag_msg_data0u` | 0x90063100 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `diag_msg_data1l` | 0x90063180 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `diag_msg_data1u` | 0x90063200 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `diag_msg_data2l` | 0x90063280 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `diag_msg_data2u` | 0x90063300 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `diag_msg_data3l` | 0x90063380 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `diag_msg_data3u` | 0x90063400 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `diag_msg_data4l` | 0x90063480 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `diag_msg_data4u` | 0x90063500 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `diag_msg_data5l` | 0x90063580 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `diag_msg_data5u` | 0x90063600 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `diag_msg_data6l` | 0x90063680 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `diag_msg_data6u` | 0x90063700 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `diag_msg_data7l` | 0x90063780 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `diag_msg_data7u` | 0x90063800 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `diag_msg_data8l` | 0x90063880 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `diag_msg_data8u` | 0x90063900 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `diag_msg_hdr0` | 0x90063980 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `diag_msg_hdr1` | 0x90063a00 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `debug_select` | 0x90064000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `compare_compare_mask` | 0x90064080 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `compare_compare_pattern` | 0x90064100 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `compare_sel` | 0x90064180 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ob_la_control` | 0x90064200 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ob_la_start_control` | 0x90064280 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ob_la_stop_control` | 0x90064300 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ob_la_start_address` | 0x90064380 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ob_la_end_address` | 0x90064400 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `stop_clk_control` | 0x90065000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `stop_clk_delay_phase` | 0x90065080 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `tsf_arm_mask` | 0x90066000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `tsf_counter_presets` | 0x90066080 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `tsf_decrement_ctl` | 0x90066100 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `tsf_diag_msg_ctl` | 0x90066180 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `tsf_disarm_mask` | 0x90066200 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `tsf_enable_ctl` | 0x90066280 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `tsf_software_arm` | 0x90066300 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `tsf_software_disarm` | 0x90066380 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `tsf_software_triggered` | 0x90066400 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `tsf_trigger_mask` | 0x90066480 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `vec_data` | 0x90067000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `vec_parms` | 0x90067080 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `vec_route` | 0x90067100 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `throttle_interval` | 0x90068000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `throttle_time` | 0x90068080 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `throttle_enable` | 0x90068100 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `first_error` | 0x90071000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `lb_hw_time_stamp` | 0x90071100 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_hw_time_stamp` | 0x90071380 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_cor_time_stamp` | 0x90071880 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_hw_time_stamp` | 0x90071900 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_uncor_time_stamp` | 0x90071980 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ca_hw_time_stamp` | 0x90071a00 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `debug_port` | 0x90072000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `aegis_debug_data` | 0x90072080 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `lb_debug_data` | 0x90072180 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_debug_data` | 0x90072280 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_debug_data` | 0x90072300 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ob_la_status` | 0x90072800 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ob_la_sequence` | 0x90072880 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ob_la_current_addr` | 0x90072900 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `tsf_armed_state` | 0x90073000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `tsf_counter_value` | 0x90073080 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `tsf_triggered_state` | 0x90073100 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `vec_rddata` | 0x90074000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `vec_return` | 0x90074080 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `vec_status` | 0x90074100 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `vec_status_alias` | 0x90074108 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `logic_analyzer_buffer` | 0x90075000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `throttle_status` | 0x90077000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `performance_count0_control` | 0x90080000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `performance_count1_control` | 0x90090000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `performance_count2_control` | 0x900a0000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `performance_count3_control` | 0x900b0000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `performance_count4_control` | 0x900c0000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `performance_count5_control` | 0x900d0000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `performance_count6_control` | 0x900e0000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `performance_count7_control` | 0x900f0000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `profile_dn_control` | 0x90100000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `profile_peak_control` | 0x90100080 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `profile_range` | 0x90100100 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `profile_up_control` | 0x90100180 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `performance_monitor_deskew` | 0x90101000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `performance_counter0` | 0x90110000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `performance_counter1` | 0x90120000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `performance_counter2` | 0x90130000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `performance_counter3` | 0x90140000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `performance_counter4` | 0x90150000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `performance_counter5` | 0x90160000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `performance_counter6` | 0x90170000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `performance_counter7` | 0x90180000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `profile_counter` | 0x90190000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `profile_peak` | 0x90190080 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `rtc` | 0x901c0000 | rw | 64 |  |  | unknown | established | SHub 1 PROM image (snprom 10.54, shub1snprom.bin), the TIO class methods that store and read this register during the clock distribution; the low 24 bits of the offset (0x1c_0000) match the SHub's SH_RTC (SH1_RTC 0x1_101c_0000, SH2_RTC 0x2_101c_0000) in SGI's Linux platform code; the contributor's unpublished reads of a Prism, SAL 5.02 (reported by QEMU sgi-origami b736e89afef8; dumps not held): both TIOs count, and hold one value after a warm restart |
| `scratch0` | 0x901d0000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `scratch0_alias` | 0x901d0008 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `scratch1` | 0x901d0080 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `scratch1_alias` | 0x901d0088 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `scratch2` | 0x901d0100 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `scratch2_alias` | 0x901d0108 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `scratch3` | 0x901d0180 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `scratch3_alias` | 0x901d0188 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `scratch4` | 0x901d0200 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `scratch4_alias` | 0x901d0208 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_gms_error_summary` | 0xb0000000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_gms_error_summary_alias` | 0xb0000008 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_gms_error_overflow` | 0xb0000010 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_gms_error_overflow_alias` | 0xb0000018 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_gms_first_error` | 0xb0000020 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_gms_error_mask` | 0xb0000028 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_gms_dbg_trig_compare` | 0xb00000e0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_gms_dbg_trig_select` | 0xb00000e8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_gms_dbg_trig_enable` | 0xb00000f0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_gms_dbg_mux_select` | 0xb00000f8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_gms_timeout_pulse` | 0xb0000100 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_gms_timeout_prescale` | 0xb0000108 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_gms_req_nack_limit` | 0xb0000110 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_gms_req_priority` | 0xb0000118 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_error_summary` | 0xb0002000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_error_summary_alias` | 0xb0002008 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_first_error` | 0xb0002020 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_xn_error_detail_1` | 0xb0002040 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_xn_error_detail_2` | 0xb0002048 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_xn_data0_cmp` | 0xb00020c0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_xn_data1_cmp` | 0xb00020c8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_xn_data0_en` | 0xb00020d0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_xn_data1_en` | 0xb00020d8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_dbg_mux_select` | 0xb00020f8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_wr_acc_cfg` | 0xb0002100 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_wr_req_cfg` | 0xb0002108 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_rd_acc_cfg` | 0xb0002110 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_rd_req_cfg` | 0xb0002118 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_noq_req_cfg` | 0xb0002120 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_noq_rsp_cfg` | 0xb0002128 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_riq_cfg` | 0xb0002130 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_rd_wr_dyn_credit_stat` | 0xb0002140 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_rd_wr_last_credit_stat` | 0xb0002148 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_noq_dyn_credit_stat` | 0xb0002150 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_noq_last_credit_stat` | 0xb0002158 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_riq_dyn_stat` | 0xb0002160 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_riq_last_stat` | 0xb0002168 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_niq_req_cfg` | 0xb0002180 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_niq_rsp_cfg` | 0xb0002188 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_niq_dyn_credit_stat` | 0xb0002190 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_niq_last_credit_stat` | 0xb0002198 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_hq_val_detail0` | 0xb0002200 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_hq_val_detail1` | 0xb0002208 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_hq_entry0` | 0xb0002210 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_npa_hq_eject_head` | 0xb0002218 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_error_summary` | 0xb0004000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_error_summary_alias` | 0xb0004008 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_first_error` | 0xb0004020 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_xn_error_detail_1` | 0xb0004040 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_xn_error_detail_2` | 0xb0004048 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_ct_error_detail_1` | 0xb0004060 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_ct_error_detail_2` | 0xb0004068 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_dbg_mux_select` | 0xb00040f8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_cfg` | 0xb0004100 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_timeout_detail` | 0xb0004108 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_dyn_credit_stat` | 0xb0004110 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_last_credit_stat` | 0xb0004118 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_iq_stat` | 0xb0004120 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_0` | 0xb0004800 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_0` | 0xb0004808 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_1` | 0xb0004810 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_1` | 0xb0004818 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_2` | 0xb0004820 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_2` | 0xb0004828 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_3` | 0xb0004830 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_3` | 0xb0004838 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_4` | 0xb0004840 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_4` | 0xb0004848 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_5` | 0xb0004850 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_5` | 0xb0004858 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_6` | 0xb0004860 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_6` | 0xb0004868 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_7` | 0xb0004870 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_7` | 0xb0004878 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_8` | 0xb0004880 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_8` | 0xb0004888 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_9` | 0xb0004890 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_9` | 0xb0004898 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_10` | 0xb00048a0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_10` | 0xb00048a8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_11` | 0xb00048b0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_11` | 0xb00048b8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_12` | 0xb00048c0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_12` | 0xb00048c8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_13` | 0xb00048d0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_13` | 0xb00048d8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_14` | 0xb00048e0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_14` | 0xb00048e8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_15` | 0xb00048f0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_15` | 0xb00048f8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_16` | 0xb0004900 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_16` | 0xb0004908 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_17` | 0xb0004910 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_17` | 0xb0004918 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_18` | 0xb0004920 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_18` | 0xb0004928 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_19` | 0xb0004930 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_19` | 0xb0004938 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_20` | 0xb0004940 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_20` | 0xb0004948 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_21` | 0xb0004950 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_21` | 0xb0004958 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_22` | 0xb0004960 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_22` | 0xb0004968 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_23` | 0xb0004970 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_23` | 0xb0004978 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_24` | 0xb0004980 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_24` | 0xb0004988 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_25` | 0xb0004990 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_25` | 0xb0004998 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_26` | 0xb00049a0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_26` | 0xb00049a8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_27` | 0xb00049b0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_27` | 0xb00049b8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_28` | 0xb00049c0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_28` | 0xb00049c8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_29` | 0xb00049d0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_29` | 0xb00049d8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_30` | 0xb00049e0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_30` | 0xb00049e8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_31` | 0xb00049f0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_wrc_crb_addr_31` | 0xb00049f8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_error_summary` | 0xb0006000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_error_summary_alias` | 0xb0006008 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_first_error` | 0xb0006020 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_xn_error_detail_1` | 0xb0006040 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_xn_error_detail_2` | 0xb0006048 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_ct_error_detail_1` | 0xb0006060 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_ct_error_detail_2` | 0xb0006068 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_dbg_mux_select` | 0xb00060f8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_cfg` | 0xb0006100 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_timeout_detail` | 0xb0006108 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_dyn_credit_stat` | 0xb0006118 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_last_credit_stat` | 0xb0006120 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_iq_stat` | 0xb0006128 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_0` | 0xb0006800 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_0` | 0xb0006808 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_1` | 0xb0006810 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_1` | 0xb0006818 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_2` | 0xb0006820 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_2` | 0xb0006828 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_3` | 0xb0006830 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_3` | 0xb0006838 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_4` | 0xb0006840 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_4` | 0xb0006848 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_5` | 0xb0006850 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_5` | 0xb0006858 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_6` | 0xb0006860 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_6` | 0xb0006868 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_7` | 0xb0006870 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_7` | 0xb0006878 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_8` | 0xb0006880 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_8` | 0xb0006888 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_9` | 0xb0006890 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_9` | 0xb0006898 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_10` | 0xb00068a0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_10` | 0xb00068a8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_11` | 0xb00068b0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_11` | 0xb00068b8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_12` | 0xb00068c0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_12` | 0xb00068c8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_13` | 0xb00068d0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_13` | 0xb00068d8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_14` | 0xb00068e0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_14` | 0xb00068e8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_15` | 0xb00068f0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_15` | 0xb00068f8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_16` | 0xb0006900 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_16` | 0xb0006908 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_17` | 0xb0006910 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_17` | 0xb0006918 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_18` | 0xb0006920 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_18` | 0xb0006928 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_19` | 0xb0006930 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_19` | 0xb0006938 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_20` | 0xb0006940 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_20` | 0xb0006948 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_21` | 0xb0006950 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_21` | 0xb0006958 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_22` | 0xb0006960 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_22` | 0xb0006968 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_23` | 0xb0006970 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_23` | 0xb0006978 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_24` | 0xb0006980 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_24` | 0xb0006988 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_25` | 0xb0006990 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_25` | 0xb0006998 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_26` | 0xb00069a0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_26` | 0xb00069a8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_27` | 0xb00069b0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_27` | 0xb00069b8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_28` | 0xb00069c0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_28` | 0xb00069c8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_29` | 0xb00069d0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_29` | 0xb00069d8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_30` | 0xb00069e0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_30` | 0xb00069e8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_31` | 0xb00069f0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_31` | 0xb00069f8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_32` | 0xb0006a00 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_32` | 0xb0006a08 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_33` | 0xb0006a10 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_33` | 0xb0006a18 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_34` | 0xb0006a20 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_34` | 0xb0006a28 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_35` | 0xb0006a30 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_35` | 0xb0006a38 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_36` | 0xb0006a40 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_36` | 0xb0006a48 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_37` | 0xb0006a50 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_37` | 0xb0006a58 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_38` | 0xb0006a60 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_38` | 0xb0006a68 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_39` | 0xb0006a70 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_39` | 0xb0006a78 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_40` | 0xb0006a80 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_40` | 0xb0006a88 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_41` | 0xb0006a90 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_41` | 0xb0006a98 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_42` | 0xb0006aa0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_42` | 0xb0006aa8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_43` | 0xb0006ab0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_43` | 0xb0006ab8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_44` | 0xb0006ac0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_44` | 0xb0006ac8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_45` | 0xb0006ad0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_45` | 0xb0006ad8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_46` | 0xb0006ae0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_46` | 0xb0006ae8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_47` | 0xb0006af0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_47` | 0xb0006af8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_48` | 0xb0006b00 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_48` | 0xb0006b08 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_49` | 0xb0006b10 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_49` | 0xb0006b18 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_50` | 0xb0006b20 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_50` | 0xb0006b28 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_51` | 0xb0006b30 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_51` | 0xb0006b38 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_52` | 0xb0006b40 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_52` | 0xb0006b48 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_53` | 0xb0006b50 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_53` | 0xb0006b58 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_54` | 0xb0006b60 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_54` | 0xb0006b68 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_55` | 0xb0006b70 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_55` | 0xb0006b78 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_56` | 0xb0006b80 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_56` | 0xb0006b88 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_57` | 0xb0006b90 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_57` | 0xb0006b98 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_58` | 0xb0006ba0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_58` | 0xb0006ba8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_59` | 0xb0006bb0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_59` | 0xb0006bb8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_60` | 0xb0006bc0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_60` | 0xb0006bc8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_61` | 0xb0006bd0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_61` | 0xb0006bd8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_62` | 0xb0006be0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_62` | 0xb0006be8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_63` | 0xb0006bf0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_rrc_crb_addr_63` | 0xb0006bf8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_error_summary` | 0xb0008000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_error_summary_alias` | 0xb0008008 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_first_error` | 0xb0008020 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_xn_error_detail_1a` | 0xb0008040 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_xn_error_detail_2a` | 0xb0008048 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_xn_error_detail_1b` | 0xb0008050 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_xn_error_detail_2b` | 0xb0008058 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_ct_error_detail_1` | 0xb0008060 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_dbg_mux_select` | 0xb00080f8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_cfg` | 0xb0008100 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/sn/include/tio.h, arch/ia64/include/asm/sn/tiocx.h, arch/ia64/sn/kernel/tiocx.c, arch/ia64/sn/pci/pcibr/pcibr_dma.c |
| `ice_frz_riq_last_stat` | 0xb0008108 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_last_credit_stat` | 0xb0008110 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_timeout_detail` | 0xb0008118 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_dyn_credit_stat` | 0xb0008120 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_riq_stat` | 0xb0008128 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_0` | 0xb0008200 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_1` | 0xb0008210 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_2` | 0xb0008220 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_3` | 0xb0008230 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_4` | 0xb0008240 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_5` | 0xb0008250 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_6` | 0xb0008260 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_7` | 0xb0008270 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_8` | 0xb0008280 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_9` | 0xb0008290 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_10` | 0xb00082a0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_11` | 0xb00082b0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_12` | 0xb00082c0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_13` | 0xb00082d0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_14` | 0xb00082e0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_15` | 0xb00082f0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_16` | 0xb0008300 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_17` | 0xb0008310 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_18` | 0xb0008320 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_19` | 0xb0008330 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_20` | 0xb0008340 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_21` | 0xb0008350 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_22` | 0xb0008360 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_23` | 0xb0008370 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_24` | 0xb0008380 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_25` | 0xb0008390 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_26` | 0xb00083a0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_27` | 0xb00083b0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_28` | 0xb00083c0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_29` | 0xb00083d0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_30` | 0xb00083e0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_prb_31` | 0xb00083f0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `itte` | 0xb0008800 | rw | 64 | 8 |  | 0x0 (inferred; post-firmware reading, not a cold-reset value: Prism warm restart after a machine check (the contributor's unpublished reads; QEMU sgi-origami b736e89afef8)) | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/sn/include/tio.h, arch/ia64/include/asm/sn/tiocx.h, arch/ia64/sn/kernel/tiocx.c, arch/ia64/sn/pci/pcibr/pcibr_dma.c; the contributor's unpublished reads of a Prism, SAL 5.02 (reported by QEMU sgi-origami b736e89afef8; dumps not held): entries 4 to 6 read 0x12003, 0x12002, 0x12001 with Linux up |
| `ice_frz_gfx_big_window_0` | 0xb0008840 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_gfx_big_window_1` | 0xb0008848 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_gfx_big_window_2` | 0xb0008850 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_gfx_big_window_3` | 0xb0008858 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_gfx_big_window_4` | 0xb0008860 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_gfx_big_window_5` | 0xb0008868 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_gfx_big_window_6` | 0xb0008870 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_gfx_big_window_7` | 0xb0008878 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_cpu_perm0` | 0xb0008880 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_cpu_perm1` | 0xb0008888 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_cpu_perm2` | 0xb0008890 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_cpu_perm3` | 0xb0008898 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_ext_io_perm0` | 0xb00088a0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_ext_io_perm1` | 0xb00088a8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_ext_io_perm2` | 0xb00088b0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_ext_io_perm3` | 0xb00088b8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_chiplet_id_config` | 0xb00088c0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_grc_sir_0` | 0xb0009000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_grc_sir_1` | 0xb0009008 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_grc_sir_2` | 0xb0009010 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_grc_sir_3` | 0xb0009018 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_grc_gfx_rsp_0` | 0xb0009020 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_grc_gfx_rsp_1` | 0xb0009028 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_grc_gfx_rsp_2` | 0xb0009030 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_grc_gfx_rsp_3` | 0xb0009038 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_grc_gfx_rsp_4` | 0xb0009040 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_grc_gfx_rsp_5` | 0xb0009048 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_grc_gfx_rsp_6` | 0xb0009050 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_grc_gfx_rsp_7` | 0xb0009058 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_frz_grc_credit` | 0xb0009060 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_rx_error_summary` | 0xb000a000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_rx_error_summary_alias` | 0xb000a008 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_rx_first_error` | 0xb000a020 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_rx_ct_error_detail_1` | 0xb000a060 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_rx_ct_error_detail_2` | 0xb000a068 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_rx_ct_data0_cmp` | 0xb000a0c0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_rx_ct_data1_cmp` | 0xb000a0c8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_rx_ct_data0_en` | 0xb000a0d0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_rx_ct_data1_en` | 0xb000a0d8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_rx_dbg_mux_select` | 0xb000a0f8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_rx_req_buf_cfg` | 0xb000a100 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_rx_req_dyn_credit_stat` | 0xb000a108 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_rx_req_last_credit_stat` | 0xb000a110 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_rx_rsp_buf_cfg` | 0xb000a118 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_rx_rsp_dyn_credit_stat` | 0xb000a120 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_rx_rsp_last_credit_stat` | 0xb000a128 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_tx_error_summary` | 0xb000b000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_tx_error_summary_alias` | 0xb000b008 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_tx_error_overflow` | 0xb000b010 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_tx_error_of_alias` | 0xb000b018 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_tx_first_error` | 0xb000b020 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_tx_cfg` | 0xb000b100 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/sn/include/tio.h, arch/ia64/include/asm/sn/tiocx.h, arch/ia64/sn/kernel/tiocx.c, arch/ia64/sn/pci/pcibr/pcibr_dma.c |
| `ice_pmi_tx_last_cred_stat` | 0xb000b108 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_tx_force_ecc_err` | 0xb000b110 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_tx_nack_cfg_cb0` | 0xb000b800 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_tx_nack_stat_cb0` | 0xb000b808 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_tx_credit_cfg_cb0` | 0xb000b810 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_tx_dyn_credit_stat_cb0` | 0xb000b818 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_tx_nack_cfg_cb1` | 0xb000ba00 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_tx_nack_stat_cb1` | 0xb000ba08 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_tx_credit_cfg_cb1` | 0xb000ba10 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_tx_dyn_credit_stat_cb1` | 0xb000ba18 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_tx_nack_cfg_cb2` | 0xb000bc00 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_tx_nack_stat_cb2` | 0xb000bc08 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_tx_credit_cfg_cb2` | 0xb000bc10 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_tx_dyn_credit_stat_cb2` | 0xb000bc18 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_tx_nack_cfg_cb3` | 0xb000be00 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_tx_nack_stat_cb3` | 0xb000be08 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_tx_credit_cfg_cb3` | 0xb000be10 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_pmi_tx_dyn_credit_stat_cb3` | 0xb000be18 | r | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/sn/include/tio.h, arch/ia64/include/asm/sn/tiocx.h, arch/ia64/sn/kernel/tiocx.c, arch/ia64/sn/pci/pcibr/pcibr_dma.c; the contributor's unpublished reads of a Prism, SAL 5.02 (reported by QEMU sgi-origami b736e89afef8; dumps not held): reads 3 with nothing on the FPGA port |
| `ice_cma_error_summary` | 0xb000e000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_cma_error_summary_alias` | 0xb000e008 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_cma_error_overflow` | 0xb000e010 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_cma_error_overflow_alias` | 0xb000e018 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_cma_first_error` | 0xb000e020 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_cma_dbg_mux_select` | 0xb000e0f8 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_cma_cfg` | 0xb000e100 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_cma_timeout_cfg` | 0xb000e108 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_cma_read_cfg` | 0xb000e110 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_cma_write_cfg` | 0xb000e118 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_cma_port_cfg_0` | 0xb000e120 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_cma_port_cfg_1` | 0xb000e128 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_cma_port_cfg_2` | 0xb000e130 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_cma_port_cfg_3` | 0xb000e138 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_cma_corelet_dbg_mux_select` | 0xb000e140 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_cma_syndrome` | 0xb000e148 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_cma_cl0_dyn_credit_stat` | 0xb000e150 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_cma_cl1_dyn_credit_stat` | 0xb000e158 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_cma_cl2_dyn_credit_stat` | 0xb000e160 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_cma_cl3_dyn_credit_stat` | 0xb000e168 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_cma_cl0_last_credit_stat` | 0xb000e170 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_cma_cl1_last_credit_stat` | 0xb000e178 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_cma_cl2_last_credit_stat` | 0xb000e180 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_cma_cl3_last_credit_stat` | 0xb000e188 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_cma_pmi_dyn_credit_stat` | 0xb000e190 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ice_cma_pmi_last_credit_stat` | 0xb000e198 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_llp_stat` | 0xd0000000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_llp_reset` | 0xd0000008 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni_llp_reset_en` | 0xd0000010 | rw | 64 | 2 |  | unknown | established | SHub 1 PROM register-name table (snprom 10.54, shub1snprom.bin): TIO_NI0_LLP_RESET_EN and TIO_NI1_LLP_RESET_EN, the same names and field count as the SHub's SH_NI0_LLP_RESET_EN and SH_NI1_LLP_RESET_EN in the Linux/MIPS 2.4 SN2 header (commit 8ef7d46c94d5); accesses in devices/tio/prom-access-shub1.md section 14 |
| `ni0_llp_chan_mode` | 0xd0000018 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_llp_config` | 0xd0000020 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_llp_test_ctl` | 0xd0000028 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_llp_capt_wd1` | 0xd0000030 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_llp_capt_wd2` | 0xd0000038 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_llp_capt_sbcb` | 0xd0000040 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_llp_err` | 0xd0000048 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni0_llp_debit_flow` | 0xd0001030 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni0_link_0_flow` | 0xd0001040 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni0_link_1_flow` | 0xd0001050 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni0_link_2_flow` | 0xd0001060 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni0_link_3_flow` | 0xd0001070 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_llp_stat` | 0xd0002000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_llp_reset` | 0xd0002008 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_llp_chan_mode` | 0xd0002018 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_llp_config` | 0xd0002020 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_llp_test_ctl` | 0xd0002028 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_llp_capt_wd1` | 0xd0002030 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_llp_capt_wd2` | 0xd0002038 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_llp_capt_sbcb` | 0xd0002040 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_llp_err` | 0xd0002048 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni1_llp_debit_flow` | 0xd0003030 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni1_link_0_flow` | 0xd0003040 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni1_link_1_flow` | 0xd0003050 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni1_link_2_flow` | 0xd0003060 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni1_link_3_flow` | 0xd0003070 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `iilb_local_table` | 0xd0020000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `iilb_global_table` | 0xd0020800 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `iilb_over_ride_table` | 0xd0021000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_local_table` | 0xd0024000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_global_table` | 0xd0024800 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_over_ride_table` | 0xd0025000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_local_table` | 0xd0026000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_global_table` | 0xd0026800 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_over_ride_table` | 0xd0027000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnii_intra_flow` | 0xd0030200 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnlb_intra_flow` | 0xd0030210 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_to_ni0_intra_flow_debit` | 0xd0030220 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_to_ni0_intra_flow_debit13` | 0xd0030230 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_to_ni1_intra_flow_debit` | 0xd0030240 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_to_ni1_intra_flow_debit13` | 0xd0030250 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_to_iilb_intra_flow_debit` | 0xd0030260 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_fr_ni0_intra_flow_credit` | 0xd00302b0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_fr_ni1_intra_flow_credit` | 0xd00302c0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_fr_iilb_intra_flow_credit` | 0xd00302d0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_ii_fifo_credit_cnt` | 0xd0030300 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_lb_fifo_credit_cnt` | 0xd0030310 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_arb_config_si` | 0xd0030320 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_arb_config_so` | 0xd0030330 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_age_wrap0` | 0xd0030340 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_age_wrap1` | 0xd0030350 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_age_wrap2` | 0xd0030360 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni0_to_iilb_intra_flow_debit` | 0xd0030400 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni0_0_intrani_flow` | 0xd0030450 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni0_1_intrani_flow` | 0xd0030460 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni0_2_intrani_flow` | 0xd0030470 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni0_3_intrani_flow` | 0xd0030480 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni0_vcswitch_flow` | 0xd0030490 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni0_timer_reg` | 0xd00304a0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni0_iilb_tailto` | 0xd00304b0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni0_ni_tailto` | 0xd00304c0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni0_ni_tailto_support` | 0xd00304f0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni0_deadlck_flow` | 0xd0030500 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni0_deadlck_flow_support` | 0xd0030510 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni0_inject_age` | 0xd0030520 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni0_network_age` | 0xd0030530 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni0_arb_config` | 0xd0030540 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni0_local_age0` | 0xd0030550 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni0_queue_cntr` | 0xd0030570 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni1_to_iilb_intra_flow_debit` | 0xd0030600 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni1_0_intrani_flow` | 0xd0030650 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni1_1_intrani_flow` | 0xd0030660 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni1_2_intrani_flow` | 0xd0030670 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni1_3_intrani_flow` | 0xd0030680 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni1_vcswitch_flow` | 0xd0030690 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni1_timer_reg` | 0xd00306a0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni1_iilb_tailto` | 0xd00306b0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni1_ni_tailto` | 0xd00306c0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni1_ni_tailto_support` | 0xd00306f0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni1_deadlck_flow` | 0xd0030700 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni1_deadlck_flow_support` | 0xd0030710 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni1_inject_age` | 0xd0030720 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni1_network_age` | 0xd0030730 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni1_arb_config` | 0xd0030740 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni1_local_age0` | 0xd0030750 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xnni1_queue_cntr` | 0xd0030770 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_debug_sel` | 0xd0031000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_debug_trig_sel` | 0xd0031020 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_trigger_compare` | 0xd0031040 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_trigger_data` | 0xd0031050 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_iilb_debug_sel` | 0xd0031060 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni0_debug_sel` | 0xd00310c0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni1_debug_sel` | 0xd00310e0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_iilb_lb_cmp_exp_data0` | 0xd0031100 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_iilb_lb_cmp_exp_data1` | 0xd0031110 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_iilb_lb_cmp_enable0` | 0xd0031120 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_iilb_lb_cmp_enable1` | 0xd0031130 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_iilb_ii_cmp_exp_data0` | 0xd0031140 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_iilb_ii_cmp_exp_data1` | 0xd0031150 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_iilb_ii_cmp_enable0` | 0xd0031160 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_iilb_ii_cmp_enable1` | 0xd0031170 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_iilb_ni0_cmp_exp_data0` | 0xd0031280 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_iilb_ni0_cmp_exp_data1` | 0xd0031290 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_iilb_ni0_cmp_enable0` | 0xd00312a0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_iilb_ni0_cmp_enable1` | 0xd00312b0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_iilb_ni1_cmp_exp_data0` | 0xd00312c0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_iilb_ni1_cmp_exp_data1` | 0xd00312d0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_iilb_ni1_cmp_enable0` | 0xd00312e0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_iilb_ni1_cmp_enable1` | 0xd00312f0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni0_iilb_cmp_exp_data0` | 0xd0031700 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni0_iilb_cmp_exp_data1` | 0xd0031710 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni0_iilb_cmp_enable0` | 0xd0031720 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni0_iilb_cmp_enable1` | 0xd0031730 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni0_ni_cmp_exp_data0` | 0xd00317c0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni0_ni_cmp_exp_data1` | 0xd00317d0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni0_ni_cmp_enable0` | 0xd00317e0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni0_ni_cmp_enable1` | 0xd00317f0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni0_llp_cmp_exp_data0` | 0xd0031800 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni0_llp_cmp_exp_data1` | 0xd0031810 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni0_llp_cmp_enable0` | 0xd0031820 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni0_llp_cmp_enable1` | 0xd0031830 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni1_iilb_cmp_exp_data0` | 0xd0031900 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni1_iilb_cmp_exp_data1` | 0xd0031910 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni1_iilb_cmp_enable0` | 0xd0031920 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni1_iilb_cmp_enable1` | 0xd0031930 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni1_ni_cmp_exp_data0` | 0xd00319c0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni1_ni_cmp_exp_data1` | 0xd00319d0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni1_ni_cmp_enable0` | 0xd00319e0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni1_ni_cmp_enable1` | 0xd00319f0 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni1_llp_cmp_exp_data0` | 0xd0031a00 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni1_llp_cmp_exp_data1` | 0xd0031a10 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni1_llp_cmp_enable0` | 0xd0031a20 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_ni1_llp_cmp_enable1` | 0xd0031a30 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_error_summary` | 0xd0040000 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_error_summary_alias` | 0xd0040008 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_error_overflow` | 0xd0040020 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_error_overflow_alias` | 0xd0040028 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_error_mask` | 0xd0040040 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xn_first_error` | 0xd0040060 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_error_detail_1` | 0xd0040130 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_error_detail_2` | 0xd0040140 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_error_detail_3` | 0xd0040150 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_error_detail_3` | 0xd0040160 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_error_detail_3` | 0xd0040170 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_error_summary` | 0xd0040200 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_error_summary_alias` | 0xd0040208 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_error_summary_1` | 0xd0040210 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_error_summary_alias_1` | 0xd0040218 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_error_overflow` | 0xd0040220 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_error_overflow_alias` | 0xd0040228 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_error_overflow_1` | 0xd0040230 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_error_overflow_alias_1` | 0xd0040238 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_error_mask` | 0xd0040240 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_error_mask_1` | 0xd0040250 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_first_error` | 0xd0040260 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `xniilb_first_error_1` | 0xd0040270 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_error_summary_1` | 0xd0040500 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_error_summary_1_alias` | 0xd0040508 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_error_summary_2` | 0xd0040510 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_error_summary_2_alias` | 0xd0040518 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_error_overflow_1` | 0xd0040520 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_error_overflow_1_alias` | 0xd0040528 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_error_overflow_2` | 0xd0040530 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_error_overflow_2_alias` | 0xd0040538 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_error_mask_1` | 0xd0040540 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_error_mask_2` | 0xd0040550 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_first_error_1` | 0xd0040560 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_first_error_2` | 0xd0040570 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_error_detail_1` | 0xd0040580 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni0_error_detail_2` | 0xd0040590 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_error_summary_1` | 0xd0040600 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_error_summary_1_alias` | 0xd0040608 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_error_summary_2` | 0xd0040610 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_error_summary_2_alias` | 0xd0040618 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_error_overflow_1` | 0xd0040620 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_error_overflow_1_alias` | 0xd0040628 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_error_overflow_2` | 0xd0040630 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_error_overflow_2_alias` | 0xd0040638 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_error_mask_1` | 0xd0040640 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_error_mask_2` | 0xd0040650 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_first_error_1` | 0xd0040660 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_first_error_2` | 0xd0040670 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_error_detail_1` | 0xd0040680 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ni1_error_detail_2` | 0xd0040690 | unknown | 64 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |

### Register `int_node_id_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 38:32 | `vector` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `node_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `local_int0_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59:52 | `idx` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:21 | `base` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:4 | `pid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `agt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `local_int0_enable`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16 | `asic_to_l1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `stop_clock` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `l1_to_asic` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `system_shutdown_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `xn_uce_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `xn_ce_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `lb_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `xn_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ice_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `local_int1_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59:52 | `idx` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:21 | `base` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:4 | `pid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `agt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `local_int1_enable`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16 | `asic_to_l1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `stop_clock` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `l1_to_asic` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `system_shutdown_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `xn_uce_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `xn_ce_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `lb_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `xn_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ice_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `local_int2_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59:52 | `idx` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:21 | `base` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:4 | `pid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `agt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `local_int2_enable`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16 | `asic_to_l1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `stop_clock` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `l1_to_asic` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `system_shutdown_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `xn_uce_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `xn_ce_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `lb_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `xn_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ice_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `local_int3_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59:52 | `idx` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:21 | `base` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:4 | `pid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `agt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `local_int3_enable`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16 | `asic_to_l1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `stop_clock` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `l1_to_asic` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `system_shutdown_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `xn_uce_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `xn_ce_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `lb_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `xn_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ice_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `local_int4_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59:52 | `idx` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:21 | `base` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:4 | `pid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `agt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `local_int4_enable`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16 | `asic_to_l1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `stop_clock` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `l1_to_asic` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `system_shutdown_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `xn_uce_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `xn_ce_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `lb_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `xn_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ice_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `local_int5_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59:52 | `idx` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:21 | `base` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:4 | `pid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `agt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `local_int5_enable`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16 | `asic_to_l1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `stop_clock` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `l1_to_asic` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `system_shutdown_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `xn_uce_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `xn_ce_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `lb_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `xn_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ice_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `int0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8 | `send` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `idx` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `int0_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:50 | `node_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49:20 | `base` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:4 | `pid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `agt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `int1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8 | `send` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `idx` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `int1_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:50 | `node_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49:20 | `base` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:4 | `pid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `agt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `int2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8 | `send` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `idx` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `int2_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:50 | `node_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49:20 | `base` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:4 | `pid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `agt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `int3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8 | `send` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `idx` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `int3_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:50 | `node_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49:20 | `base` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:4 | `pid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `agt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `int4`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8 | `send` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `idx` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `int4_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:50 | `node_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49:20 | `base` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:4 | `pid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `agt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `int5`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8 | `send` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `idx` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `int5_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:50 | `node_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49:20 | `base` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:4 | `pid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `agt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `int6`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8 | `send` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `idx` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `int6_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:50 | `node_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49:20 | `base` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:4 | `pid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `agt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `int7`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8 | `send` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `idx` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `int7_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:50 | `node_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49:20 | `base` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:4 | `pid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `agt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `int0_enable`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `tio_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `int1_enable`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `tio_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `int2_enable`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `tio_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `int3_enable`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `tio_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `int4_enable`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `tio_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `int5_enable`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `tio_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `int6_enable`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `tio_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `int7_enable`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `tio_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `event_occurred`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23 | `asic_to_l1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `stop_clock` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `l1_to_asic` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `system_shutdown_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `xn_uce_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `xn_ce_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `lb_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `xn_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ice_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `event_occurred_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23 | `asic_to_l1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `stop_clock` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `l1_to_asic` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `system_shutdown_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `xn_uce_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `xn_ce_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `lb_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `xn_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ice_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `event_overflow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23 | `asic_to_l1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `stop_clock` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `l1_to_asic` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `system_shutdown_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `xn_uce_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `xn_ce_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `lb_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `xn_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ice_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `event_overflow_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23 | `asic_to_l1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `stop_clock` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `l1_to_asic` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `system_shutdown_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `xn_uce_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `xn_ce_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `lb_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `xn_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ice_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `asic_to_l1_data`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `asic_to_l1_status`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `status` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `l1_to_asic_data`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `l1_to_asic_status`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `status` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lb_liq_ctl`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 17 | `force_rp_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `force_rq_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `liq_rpl_ctl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:0 | `liq_req_ctl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lb_loq_ctl`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `loq_rpl_ctl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `loq_req_ctl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lb_max_rep_credit_cnt`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4:0 | `max_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lb_max_req_credit_cnt`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4:0 | `max_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `pio_time_out`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `value` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lb_credit_status`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:23 | `loq_rp_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:18 | `loq_rq_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:6 | `liq_rp_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:0 | `liq_rq_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lb_debug_local_sel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `compare_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62:60 | `field_select_7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `group_select_7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `field_select_6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `group_select_6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `field_select_5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `group_select_5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `field_select_4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `group_select_4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `field_select_3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `group_select_3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `field_select_2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `group_select_2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `field_select_1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `group_select_1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `field_select_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `group_select_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lb_debug_mux0_sel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `field_select_7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `group_select_7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `field_select_6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `group_select_6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `field_select_5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `group_select_5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `field_select_4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `group_select_4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `field_select_3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `group_select_3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `field_select_2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `group_select_2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `field_select_1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `group_select_1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `field_select_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `group_select_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lb_debug_mux1_sel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `field_select_7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `group_select_7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `field_select_6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `group_select_6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `field_select_5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `group_select_5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `field_select_4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `group_select_4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `field_select_3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `group_select_3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `field_select_2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `group_select_2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `field_select_1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `group_select_1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `field_select_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `group_select_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lb_debug_compare_sel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `field_select_7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `group_select_7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `field_select_6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `group_select_6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `field_select_5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `group_select_5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `field_select_4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `group_select_4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `field_select_3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `group_select_3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `field_select_2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `group_select_2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `field_select_1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `group_select_1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `field_select_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `group_select_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lb_error_detail_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60:52 | `echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `data_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `hdr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41:40 | `dest` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39:38 | `source_chiplet_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37:24 | `source_node_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:8 | `suppl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `command` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lb_error_detail_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 48:0 | `address` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lb_error_detail_3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lb_error_detail_4`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `route` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lb_error_mask`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 24 | `rp_bad_reply` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `rp_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `rq_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `unexp_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `rp_fifo_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `rq_fifo_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `gclk_drop` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `vector_rp_route_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `vector_rq_route_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `rq_time_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `rq_bad_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `rp_bad_data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `rq_bad_data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `rp_long` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `rq_long` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `rp_short` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `rq_short` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `rp_bad_cmd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `rq_bad_cmd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lb_error_overflow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 24 | `rp_bad_reply_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `rp_credit_overflow_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `rq_credit_overflow_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `unexp_valid_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `rp_fifo_error_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `rq_fifo_error_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `gclk_drop_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `vector_rp_route_error_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `vector_rq_route_error_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `rq_time_out_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `rq_bad_addr_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `rp_bad_data_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `rq_bad_data_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `rp_long_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `rq_long_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `rp_short_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `rq_short_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `rp_bad_cmd_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `rq_bad_cmd_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lb_error_overflow_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 24 | `rp_bad_reply_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `rp_credit_overflow_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `rq_credit_overflow_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `unexp_valid_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `rp_fifo_error_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `rq_fifo_error_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `gclk_drop_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `vector_rp_route_error_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `vector_rq_route_error_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `rq_time_out_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `rq_bad_addr_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `rp_bad_data_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `rq_bad_data_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `rp_long_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `rq_long_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `rp_short_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `rq_short_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `rp_bad_cmd_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `rq_bad_cmd_ovrfl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lb_error_summary`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 24 | `rp_bad_reply` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `rp_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `rq_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `unexp_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `rp_fifo_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `rq_fifo_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `gclk_drop` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `vector_rp_route_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `vector_rq_route_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `rq_time_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `rq_bad_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `rp_bad_data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `rq_bad_data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `rp_long` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `rq_long` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `rp_short` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `rq_short` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `rp_bad_cmd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `rq_bad_cmd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lb_error_summary_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 24 | `rp_bad_reply` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `rp_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `rq_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `unexp_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `rp_fifo_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `rq_fifo_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `gclk_drop` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `vector_rp_route_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `vector_rq_route_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `rq_time_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `rq_bad_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `rp_bad_data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `rq_bad_data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `rp_long` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `rq_long` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `rp_short` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `rq_short` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `rp_bad_cmd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `rq_bad_cmd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lb_first_error`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 24 | `rp_bad_reply` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `rp_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `rq_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `unexp_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `rp_fifo_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `rq_fifo_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `gclk_drop` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `vector_rp_route_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `vector_rq_route_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `rq_time_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `rq_bad_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `rp_bad_data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `rq_bad_data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `rp_long` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `rq_long` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `rp_short` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `rq_short` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `rp_bad_cmd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `rq_bad_cmd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lb_last_credit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:23 | `loq_rp_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:18 | `loq_rq_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:6 | `liq_rp_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:0 | `liq_rq_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lb_compare_compare`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lb_trigger_data`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `compare_pattern` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `cpu_perm0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `cpu_perm1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `cpu_perm2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `cpu_perm3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `cpu_perm_ovr`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `override` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ext_io_perm0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ext_io_perm1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ext_io_perm2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ext_io_perm3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `chiplet_id_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:8 | `ext_io_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `cpu_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `gc_fil_ctrl`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 57:48 | `error_counter` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45:36 | `dropout_thresh` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33:24 | `dropout_counter` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `mask_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:8 | `mask_counter` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:0 | `offset` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `gc_src_ctrl`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 33:32 | `source_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `toggle_bit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25:16 | `counter` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:4 | `max_count` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `enable_counter` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `hard_reset`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `hard_reset` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `cpu_access0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `cpu_access1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `cpu_access2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `cpu_access3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ext_ioi_access0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ext_ioi_access1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ext_ioi_access2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ext_ioi_access3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `jtag_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 22:19 | `jtag_config_aux` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `jsel_tp5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `jsel_tp4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `jsel_b0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `warm_fence_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `sim_reset_n` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `cp1_tt_io_pull_up_control` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `cp0_tt_io_pull_up_control` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `cp1_mcpp_io_mode_control` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `cp0_mcpp_io_mode_control` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `p_cp1_bus_int_arb_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `p_cp1_bus_pcix_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:5 | `p_cp1_bus_pci_speed_sel_i` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `p_cp0_bus_int_arb_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `p_cp0_bus_pcix_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `p_cp0_bus_pci_speed_sel_i` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `node_id`

Widget-format identification word of the TIO itself (`TIO_NODE_ID`). The kernel reads the whole 64-bit register, keeps the low 32 bits and splits them with the same macros it uses for every widget identification word: part number, revision, manufacturer. Its one use: the revision field decides whether the write-request flush workaround applies (revision 1). The SHub 2 PROM also read-modify-writes the register to install the node number (bits 45:32) and a six-bit value (bits 53:48); see devices/tio/prom-access.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 60:59 | `ice_chiplet_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `system_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 56 | `ni_port` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:48 | `nodes_per_bit_pow2` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/sn/include/tio.h, arch/ia64/include/asm/sn/tiocx.h, arch/ia64/sn/kernel/tiocx.c, arch/ia64/sn/pci/pcibr/pcibr_dma.c | Six-bit value written by the same method: a power of two derived from the call's size argument. The meaning is inferred from the SHub 2 node register, whose same-position field the PROM names NODES_PER_BIT. |
| 45:32 | `node` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/sn/include/tio.h, arch/ia64/include/asm/sn/tiocx.h, arch/ia64/sn/kernel/tiocx.c, arch/ia64/sn/pci/pcibr/pcibr_dma.c | Node number (NASID), written by the SHub 2 PROM's node-number method with a 14-bit deposit. Read-modify-write: other bits are kept. |
| 31:28 | `rev` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/sn/include/tio.h, arch/ia64/include/asm/sn/tiocx.h, arch/ia64/sn/kernel/tiocx.c, arch/ia64/sn/pci/pcibr/pcibr_dma.c | Revision. 1 is the revision the TIOCP flush erratum applies to. |
| 27:12 | `part` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/sn/include/tio.h, arch/ia64/include/asm/sn/tiocx.h, arch/ia64/sn/kernel/tiocx.c, arch/ia64/sn/pci/pcibr/pcibr_dma.c |  |
| 11:1 | `mfg` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/sn/include/tio.h, arch/ia64/include/asm/sn/tiocx.h, arch/ia64/sn/kernel/tiocx.c, arch/ia64/sn/pci/pcibr/pcibr_dma.c |  |
| 0 | `force1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `soft_reset`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `soft_reset` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `auto_reply_enable0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `auto_reply_enable1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `auto_reply_header0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `header0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `auto_reply_header1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `header1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `enable_rp_auto_reply`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `enable_rq_auto_reply`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `diag_msg_cntrl`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `busy` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `start` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `suppress_header_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `extra_header_flag_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `port` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `error_inject_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:6 | `error_inject_point` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `msg_length` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `diag_msg_data0l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_lower` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `diag_msg_data0u`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_upper` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `diag_msg_data1l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_lower` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `diag_msg_data1u`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_upper` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `diag_msg_data2l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_lower` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `diag_msg_data2u`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_upper` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `diag_msg_data3l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_lower` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `diag_msg_data3u`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_upper` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `diag_msg_data4l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_lower` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `diag_msg_data4u`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_upper` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `diag_msg_data5l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_lower` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `diag_msg_data5u`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_upper` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `diag_msg_data6l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_lower` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `diag_msg_data6u`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_upper` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `diag_msg_data7l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_lower` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `diag_msg_data7u`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_upper` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `diag_msg_data8l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_lower` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `diag_msg_data8u`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_upper` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `diag_msg_hdr0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `header0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `diag_msg_hdr1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `header1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `debug_select`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `compare_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:51 | `sel_aegis` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:45 | `group_select_7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44:42 | `field_select_7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41:39 | `group_select_6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `field_select_6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:33 | `group_select_5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:30 | `field_select_5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:27 | `group_select_4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `field_select_4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:21 | `group_select_3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20:18 | `field_select_3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17:15 | `group_select_2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `field_select_2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:9 | `group_select_1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8:6 | `field_select_1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:3 | `group_select_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `field_select_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `compare_compare_mask`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `compare_compare_pattern`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `compare_sel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `field_select_7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `group_select_7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `field_select_6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `group_select_6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `field_select_5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `group_select_5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `field_select_4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `group_select_4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `field_select_3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `group_select_3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `field_select_2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `group_select_2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `field_select_1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `group_select_1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `field_select_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `group_select_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ob_la_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 32 | `reset` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:16 | `node_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `wrap_mem` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `wrap_buff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `write_mem` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `write_buff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ob_la_start_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 9 | `word_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `trigger` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `source` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:0 | `select` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ob_la_stop_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8 | `trigger` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `source` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:0 | `select` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ob_la_start_address`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37:7 | `address` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ob_la_end_address`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37:7 | `address` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `stop_clk_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:0 | `stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `stop_clk_delay_phase`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `tsf_arm_mask`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `tsf_counter_presets`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:56 | `count_8a` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `count_8b` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:32 | `count_16` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:0 | `count_32` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `tsf_decrement_ctl`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `ctl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `tsf_diag_msg_ctl`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `tsf_disarm_mask`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `tsf_enable_ctl`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `ctl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `tsf_software_arm`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `bit7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `bit6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `bit5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `bit4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `bit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `bit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `bit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `bit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `tsf_software_disarm`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `bit7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `bit6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `bit5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `bit4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `bit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `bit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `bit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `bit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `tsf_software_triggered`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `bit7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `bit6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `bit5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `bit4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `bit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `bit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `bit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `bit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `tsf_trigger_mask`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `vec_data`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `vec_parms`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `busy` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `start` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45:35 | `pio_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:3 | `address` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `ni_port` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `vec_route`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `route` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `throttle_interval`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `reset` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:0 | `count` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `throttle_time`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29:0 | `count` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `throttle_enable`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3 | `xn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `iilb` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `first_error`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `xn_uce_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `xn_ce_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `lb_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `xn_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ice_hw_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lb_hw_time_stamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62:0 | `time` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_hw_time_stamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62:0 | `time` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_cor_time_stamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62:0 | `time` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_hw_time_stamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62:0 | `time` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_uncor_time_stamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62:0 | `time` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ca_hw_time_stamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62:0 | `time` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `debug_port`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `debug_nibble7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:24 | `debug_nibble6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:20 | `debug_nibble5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:16 | `debug_nibble4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:12 | `debug_nibble3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `debug_nibble2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:4 | `debug_nibble1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `debug_nibble0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `aegis_debug_data`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `aegis_data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lb_debug_data`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `lb_data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_debug_data`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `ice_data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_debug_data`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `xn_data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ob_la_status`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 39:32 | `buffer_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `record` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `ncwrf` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ob_la_sequence`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:9 | `rtc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8:0 | `sequence` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ob_la_current_addr`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37:7 | `address` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `tsf_armed_state`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `tsf_counter_value`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:56 | `count_8a` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `count_8b` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:32 | `count_16` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:0 | `count_32` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `tsf_triggered_state`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `vec_rddata`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `vec_return`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `route` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `vec_status`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `status_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `overrun` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:46 | `source` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45:35 | `pio_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:3 | `address` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `vec_status_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `status_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `overrun` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:46 | `source` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45:35 | `pio_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:3 | `address` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `logic_analyzer_buffer`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `throttle_status`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61:32 | `time` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:0 | `interval` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `performance_count0_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 32 | `clr_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `clr_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `clr_polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `clr_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28:24 | `clr_stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `peak_det_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `dec_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `inc_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `dn_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `dn_polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `dn_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12:8 | `dn_stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `up_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `up_polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `up_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:0 | `up_stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `performance_count1_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 32 | `clr_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `clr_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `clr_polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `clr_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28:24 | `clr_stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `peak_det_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `dec_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `inc_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `dn_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `dn_polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `dn_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12:8 | `dn_stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `up_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `up_polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `up_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:0 | `up_stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `performance_count2_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 32 | `clr_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `clr_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `clr_polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `clr_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28:24 | `clr_stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `peak_det_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `dec_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `inc_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `dn_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `dn_polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `dn_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12:8 | `dn_stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `up_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `up_polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `up_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:0 | `up_stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `performance_count3_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 32 | `clr_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `clr_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `clr_polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `clr_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28:24 | `clr_stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `peak_det_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `dec_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `inc_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `dn_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `dn_polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `dn_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12:8 | `dn_stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `up_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `up_polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `up_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:0 | `up_stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `performance_count4_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 32 | `clr_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `clr_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `clr_polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `clr_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28:24 | `clr_stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `peak_det_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `dec_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `inc_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `dn_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `dn_polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `dn_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12:8 | `dn_stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `up_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `up_polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `up_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:0 | `up_stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `performance_count5_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 32 | `clr_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `clr_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `clr_polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `clr_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28:24 | `clr_stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `peak_det_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `dec_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `inc_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `dn_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `dn_polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `dn_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12:8 | `dn_stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `up_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `up_polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `up_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:0 | `up_stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `performance_count6_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 32 | `clr_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `clr_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `clr_polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `clr_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28:24 | `clr_stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `peak_det_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `dec_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `inc_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `dn_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `dn_polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `dn_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12:8 | `dn_stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `up_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `up_polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `up_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:0 | `up_stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `performance_count7_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 32 | `clr_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `clr_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `clr_polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `clr_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28:24 | `clr_stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `peak_det_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `dec_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `inc_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `dn_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `dn_polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `dn_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12:8 | `dn_stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `up_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `up_polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `up_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:0 | `up_stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `profile_dn_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:0 | `stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `profile_peak_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `profile_range`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:56 | `range7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `range6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `range5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39:32 | `range4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:24 | `range3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:16 | `range2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `range1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `range0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `profile_up_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `polarity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:0 | `stimulus` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `performance_monitor_deskew`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:62 | `bit_31_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `bit_30_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `bit_29_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `bit_28_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:54 | `bit_27_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:52 | `bit_26_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51:50 | `bit_25_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49:48 | `bit_24_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:46 | `bit_23_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45:44 | `bit_22_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43:42 | `bit_21_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41:40 | `bit_20_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39:38 | `bit_19_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37:36 | `bit_18_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:34 | `bit_17_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33:32 | `bit_16_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:30 | `bit_15_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:28 | `bit_14_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:26 | `bit_13_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25:24 | `bit_12_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:22 | `bit_11_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:20 | `bit_10_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:18 | `bit_9_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17:16 | `bit_8_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:14 | `bit_7_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:12 | `bit_6_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:10 | `bit_5_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:8 | `bit_4_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:6 | `bit_3_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:4 | `bit_2_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:2 | `bit_1_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1:0 | `bit_0_delay` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `performance_counter0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `count` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `performance_counter1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `count` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `performance_counter2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `count` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `performance_counter3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `count` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `performance_counter4`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `count` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `performance_counter5`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `count` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `performance_counter6`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `count` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `performance_counter7`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `count` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `profile_counter`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `counter` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `profile_peak`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `counter` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `rtc`

Real-time clock counter. The PROM stores the master node's counter value into it and, 5 microseconds of the master's clock later, reads it back and expects a strictly greater value; a register that returns the stored value makes the PROM print `clock is bad` for the TIO. The access is established. That it is a free-running counter of the SHub's kind is inferred from the offset and from that check. The PROM writes period 50 ns (`0x1_0000_0041`) into the clock-control register `0x9006_0700` just before it first stores 0 here, so the rate is inferred to be the SHub's 20 MHz; whether the counter needs that register's bit 0 to count is unknown. Linux reads no TIO counter. Details and addresses: devices/tio/rtc.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 54:0 | `real_time_clock` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `scratch0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `scratch0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `scratch0_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `scratch0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `scratch1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `scratch1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `scratch1_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `scratch1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `scratch2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `scratch2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `scratch2_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `scratch2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `scratch3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `scratch3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `scratch3_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `scratch3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `scratch4`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `scratch4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `scratch4_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `scratch4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_gms_error_summary`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `ice_mmr_acc_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `ice_mmr_addr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `cma_ct_tail_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59 | `cma_ct_ube_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `cma_ct_sbe_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57 | `cma_ct_prot_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 56 | `cma_ct_bfr_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54 | `pmi_tx_ct_req_cred_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53 | `pmi_tx_pio_hd_retry_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 52 | `pmi_tx_pio_nack_cnt_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `pmi_rx_ct_rsp_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `pmi_rx_ct_req_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `pmi_rx_ct_rsp_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `pmi_rx_ct_req_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `frz_tt_inval_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `frz_ct_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `frz_ct_rsp_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `frz_ct_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `frz_ct_rsp_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `frz_prb_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `frz_prb_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `frz_xn_gfx_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `frz_xn_gfx_req_addr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `frz_xn_req_perm_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `frz_xn_req_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `frz_xn_req_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `frz_xn_req_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `rrc_ct_rd_req_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `rrc_crb_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `rrc_rd_crb_nack_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `rrc_rd_crb_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `rrc_xn_rd_rsp_acc_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `rrc_xn_rd_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `rrc_xn_rd_rsp_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `rrc_xn_rd_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `rrc_xn_rd_rsp_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `scratch0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `wrc_ct_wr_req_bad_be` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `wrc_ct_wr_req_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `wrc_ct_wr_req_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `wrc_ct_wr_req_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `wrc_wr_crb_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `wrc_wr_crb_nack_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `wrc_wr_crb_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `wrc_xn_wr_rsp_acc_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `wrc_xn_wr_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `wrc_xn_wr_rsp_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `wrc_xn_wr_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `wrc_xn_wr_rsp_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `npa_xn_rsp_cred_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `npa_xn_req_cred_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `npa_xn_req_bfr_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `npa_xn_rsp_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `npa_xn_req_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `npa_xn_rsp_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `npa_xn_req_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_gms_error_summary_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `ice_mmr_acc_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `ice_mmr_addr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `cma_ct_tail_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59 | `cma_ct_ube_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `cma_ct_sbe_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57 | `cma_ct_prot_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 56 | `cma_ct_bfr_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54 | `pmi_tx_ct_req_cred_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53 | `pmi_tx_pio_hd_retry_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 52 | `pmi_tx_pio_nack_cnt_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `pmi_rx_ct_rsp_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `pmi_rx_ct_req_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `pmi_rx_ct_rsp_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `pmi_rx_ct_req_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `frz_tt_inval_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `frz_ct_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `frz_ct_rsp_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `frz_ct_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `frz_ct_rsp_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `frz_prb_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `frz_prb_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `frz_xn_gfx_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `frz_xn_gfx_req_addr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `frz_xn_req_perm_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `frz_xn_req_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `frz_xn_req_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `frz_xn_req_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `rrc_ct_rd_req_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `rrc_crb_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `rrc_rd_crb_nack_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `rrc_rd_crb_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `rrc_xn_rd_rsp_acc_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `rrc_xn_rd_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `rrc_xn_rd_rsp_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `rrc_xn_rd_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `rrc_xn_rd_rsp_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `scratch0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `wrc_ct_wr_req_bad_be` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `wrc_ct_wr_req_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `wrc_ct_wr_req_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `wrc_ct_wr_req_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `wrc_wr_crb_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `wrc_wr_crb_nack_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `wrc_wr_crb_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `wrc_xn_wr_rsp_acc_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `wrc_xn_wr_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `wrc_xn_wr_rsp_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `wrc_xn_wr_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `wrc_xn_wr_rsp_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `npa_xn_rsp_cred_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `npa_xn_req_cred_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `npa_xn_req_bfr_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `npa_xn_rsp_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `npa_xn_req_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `npa_xn_rsp_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `npa_xn_req_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_gms_error_overflow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `ice_mmr_acc_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `ice_mmr_addr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `cma_ct_tail_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59 | `cma_ct_ube_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `cma_ct_sbe_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57 | `cma_ct_prot_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 56 | `cma_ct_bfr_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54 | `pmi_tx_ct_req_cred_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53 | `pmi_tx_pio_hd_retry_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 52 | `pmi_tx_pio_nack_cnt_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `pmi_rx_ct_rsp_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `pmi_rx_ct_req_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `pmi_rx_ct_rsp_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `pmi_rx_ct_req_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `frz_tt_inval_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `frz_ct_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `frz_ct_rsp_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `frz_ct_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `frz_ct_rsp_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `frz_prb_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `frz_prb_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `frz_xn_gfx_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `frz_xn_gfx_req_addr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `frz_xn_req_perm_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `frz_xn_req_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `frz_xn_req_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `frz_xn_req_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `rrc_ct_rd_req_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `rrc_crb_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `rrc_rd_crb_nack_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `rrc_rd_crb_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `rrc_xn_rd_rsp_acc_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `rrc_xn_rd_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `rrc_xn_rd_rsp_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `rrc_xn_rd_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `rrc_xn_rd_rsp_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `scratch1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `wrc_ct_wr_req_bad_be` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `wrc_ct_wr_req_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `wrc_ct_wr_req_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `wrc_ct_wr_req_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `wrc_wr_crb_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `wrc_wr_crb_nack_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `wrc_wr_crb_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `wrc_xn_wr_rsp_acc_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `wrc_xn_wr_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `wrc_xn_wr_rsp_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `wrc_xn_wr_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `wrc_xn_wr_rsp_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `npa_xn_rsp_cred_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `npa_xn_req_cred_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `npa_xn_req_bfr_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `npa_xn_rsp_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `npa_xn_req_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `npa_xn_rsp_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `npa_xn_req_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_gms_error_overflow_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `ice_mmr_acc_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `ice_mmr_addr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `cma_ct_tail_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59 | `cma_ct_ube_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `cma_ct_sbe_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57 | `cma_ct_prot_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 56 | `cma_ct_bfr_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54 | `pmi_tx_ct_req_cred_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53 | `pmi_tx_pio_hd_retry_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 52 | `pmi_tx_pio_nack_cnt_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `pmi_rx_ct_rsp_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `pmi_rx_ct_req_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `pmi_rx_ct_rsp_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `pmi_rx_ct_req_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `frz_tt_inval_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `frz_ct_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `frz_ct_rsp_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `frz_ct_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `frz_ct_rsp_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `frz_prb_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `frz_prb_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `frz_xn_gfx_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `frz_xn_gfx_req_addr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `frz_xn_req_perm_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `frz_xn_req_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `frz_xn_req_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `frz_xn_req_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `rrc_ct_rd_req_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `rrc_crb_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `rrc_rd_crb_nack_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `rrc_rd_crb_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `rrc_xn_rd_rsp_acc_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `rrc_xn_rd_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `rrc_xn_rd_rsp_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `rrc_xn_rd_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `rrc_xn_rd_rsp_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `scratch1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `wrc_ct_wr_req_bad_be` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `wrc_ct_wr_req_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `wrc_ct_wr_req_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `wrc_ct_wr_req_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `wrc_wr_crb_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `wrc_wr_crb_nack_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `wrc_wr_crb_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `wrc_xn_wr_rsp_acc_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `wrc_xn_wr_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `wrc_xn_wr_rsp_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `wrc_xn_wr_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `wrc_xn_wr_rsp_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `npa_xn_rsp_cred_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `npa_xn_req_cred_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `npa_xn_req_bfr_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `npa_xn_rsp_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `npa_xn_req_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `npa_xn_rsp_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `npa_xn_req_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_gms_first_error`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `ice_mmr_acc_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `ice_mmr_addr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `cma_ct_tail_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59 | `cma_ct_ube_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `cma_ct_sbe_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57 | `cma_ct_prot_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 56 | `cma_ct_bfr_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54 | `pmi_tx_ct_req_cred_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53 | `pmi_tx_pio_hd_retry_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 52 | `pmi_tx_pio_nack_cnt_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `pmi_rx_ct_rsp_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `pmi_rx_ct_req_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `pmi_rx_ct_rsp_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `pmi_rx_ct_req_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `frz_tt_inval_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `frz_ct_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `frz_ct_rsp_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `frz_ct_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `frz_ct_rsp_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `frz_prb_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `frz_prb_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `frz_xn_gfx_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `frz_xn_gfx_req_addr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `frz_xn_req_perm_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `frz_xn_req_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `frz_xn_req_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `frz_xn_req_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `rrc_ct_rd_req_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `rrc_crb_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `rrc_rd_crb_nack_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `rrc_rd_crb_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `rrc_xn_rd_rsp_acc_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `rrc_xn_rd_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `rrc_xn_rd_rsp_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `rrc_xn_rd_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `rrc_xn_rd_rsp_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `scratch2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `wrc_ct_wr_req_bad_be` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `wrc_ct_wr_req_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `wrc_ct_wr_req_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `wrc_ct_wr_req_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `wrc_wr_crb_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `wrc_wr_crb_nack_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `wrc_wr_crb_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `wrc_xn_wr_rsp_acc_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `wrc_xn_wr_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `wrc_xn_wr_rsp_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `wrc_xn_wr_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `wrc_xn_wr_rsp_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `npa_xn_rsp_cred_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `npa_xn_req_cred_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `npa_xn_req_bfr_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `npa_xn_rsp_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `npa_xn_req_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `npa_xn_rsp_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `npa_xn_req_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_gms_error_mask`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `ice_mmr_acc_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `ice_mmr_addr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `cma_ct_tail_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59 | `cma_ct_ube_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `cma_ct_sbe_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57 | `cma_ct_prot_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 56 | `cma_ct_bfr_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54 | `pmi_tx_ct_req_cred_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53 | `pmi_tx_pio_hd_retry_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 52 | `pmi_tx_pio_nack_cnt_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `pmi_rx_ct_rsp_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `pmi_rx_ct_rsp_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `pmi_rx_ct_req_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `pmi_rx_ct_req_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `frz_tt_inval_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `frz_ct_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `frz_ct_rsp_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `frz_ct_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `frz_ct_rsp_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `frz_prb_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `frz_prb_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `frz_xn_gfx_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `frz_xn_gfx_req_addr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `frz_xn_req_perm_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `frz_xn_req_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `frz_xn_req_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `frz_xn_req_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `rrc_ct_rd_req_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `rrc_crb_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `rrc_rd_crb_nack_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `rrc_rd_crb_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `rrc_xn_rd_rsp_acc_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `rrc_xn_rd_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `rrc_xn_rd_rsp_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `rrc_xn_rd_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `rrc_xn_rd_rsp_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `scratch3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `wrc_ct_wr_req_bad_be` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `wrc_ct_wr_req_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `wrc_ct_wr_req_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `wrc_ct_wr_req_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `wrc_wr_crb_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `wrc_wr_crb_nack_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `wrc_wr_crb_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `wrc_xn_wr_rsp_acc_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `wrc_xn_wr_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `wrc_xn_wr_rsp_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `wrc_xn_wr_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `wrc_xn_wr_rsp_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `npa_xn_rsp_cred_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `npa_xn_req_cred_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `npa_xn_req_bfr_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `npa_xn_rsp_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `npa_xn_req_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `npa_xn_rsp_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `npa_xn_req_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_gms_dbg_trig_compare`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `debug_trig_cmp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_gms_dbg_trig_select`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `debug_trig_nib7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `debug_trig_data7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `debug_trig_nib6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `debug_trig_data6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `debug_trig_nib5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `debug_trig_data5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `debug_trig_nib4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `debug_trig_data4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `debug_trig_nib3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `debug_trig_data3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `debug_trig_nib2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `debug_trig_data2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `debug_trig_nib1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `debug_trig_data1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `debug_trig_nib0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `debug_trig_data0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_gms_dbg_trig_enable`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `debug_trig_cmp_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_gms_dbg_mux_select`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `debug_trig_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62:60 | `debug_nib7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `debug_data7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `debug_nib6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `debug_data6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `debug_nib5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `debug_data5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `debug_nib4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `debug_data4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `debug_nib3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `debug_data3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `debug_nib2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `debug_data2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `debug_nib1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `debug_data1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `debug_nib0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `debug_data0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_gms_timeout_pulse`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 12:0 | `gms_timeout_pulse` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_gms_timeout_prescale`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `gms_timeout_prescale` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_gms_req_nack_limit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:0 | `req_nack_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_gms_req_priority`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3:0 | `req_priority` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_error_summary`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `xn_rsp_cred_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `xn_req_cred_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `xn_req_bfr_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `xn_rsp_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `xn_req_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `xn_rsp_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `xn_req_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_error_summary_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `xn_rsp_cred_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `xn_req_cred_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `xn_req_bfr_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `xn_rsp_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `xn_req_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `xn_rsp_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `xn_req_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_first_error`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `xn_rsp_cred_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `xn_req_cred_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `xn_req_bfr_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `xn_rsp_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `xn_req_head_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `xn_rsp_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `xn_req_inv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_xn_error_detail_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60:52 | `echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `header_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41:40 | `destination_chiplet_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39:38 | `source_chiplet_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37:24 | `source_node_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:8 | `supplemental` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `command` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_xn_error_detail_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 51:3 | `address` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_xn_data0_cmp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `xn_data0_cmp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_xn_data1_cmp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `xn_data1_cmp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_xn_data0_en`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `xn_data0_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_xn_data1_en`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `xn_data1_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_dbg_mux_select`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `nibble7_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `nibble7_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `nibble6_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `nibble6_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `nibble5_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `nibble5_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `nibble4_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `nibble4_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `nibble3_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `nibble3_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `nibble2_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `nibble2_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `nibble1_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `nibble1_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `nibble0_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `nibble0_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_wr_acc_cfg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `wab_bypass_dis` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `wab_cred_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_wr_req_cfg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `wrb_bypass_dis` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `wrb_cred_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_rd_acc_cfg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `rab_bypass_dis` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rab_cred_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_rd_req_cfg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `rrb_bypass_dis` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `rrb_cred_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_noq_req_cfg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 12 | `noq_req_throttle_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `max_req_cred_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_noq_rsp_cfg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 12 | `noq_rsp_throttle_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `max_rsp_cred_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `frz_rsp_bypass_dis` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `frz_rsp_cred_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_riq_cfg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:60 | `scratch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `riq_bypass_dis` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_rd_wr_dyn_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 26:24 | `rrc_req_cred_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `rrc_acc_cred_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `wrc_req_cred_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `wrc_acc_cred_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_rd_wr_last_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 26:24 | `rrc_req_cred_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `rrc_acc_cred_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `wrc_req_cred_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `wrc_acc_cred_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_noq_dyn_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:24 | `xn_rsp_cred_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:16 | `xn_req_cred_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `frz_rsp_cred_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_noq_last_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:24 | `xn_rsp_cred_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:16 | `xn_req_cred_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `frz_rsp_cred_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_riq_dyn_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19 | `riq_wr_rty_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `riq_wr_new_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `riq_rd_rty_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `riq_rd_new_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:8 | `riq_wr_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:0 | `riq_rd_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_riq_last_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19 | `riq_wr_rty_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `riq_wr_new_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `riq_rd_rty_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `riq_rd_new_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:8 | `riq_wr_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:0 | `riq_rd_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_niq_req_cfg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13:8 | `niq_prb_cred_thres` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `force_req_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `niq_req_bypass_dis` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `niq_req_cred_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_niq_rsp_cfg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3:0 | `niq_rsp_cred_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_niq_dyn_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21:16 | `niq_prb_cred_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `niq_rsp_cred_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `niq_req_cred_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_niq_last_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21:16 | `niq_prb_cred_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `niq_rsp_cred_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `niq_req_cred_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_hq_val_detail0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `hq_valid_63_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_hq_val_detail1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `hq_valid_95_64` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_hq_entry0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8 | `hq_val` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `hq_nack_rec` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `hq_rw` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `hq_crb_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_npa_hq_eject_head`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `eject_head` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_error_summary`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11 | `ct_wr_req_bad_be` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `ct_wr_req_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `ct_wr_req_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `ct_wr_req_sh_er` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `wr_crb_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `wr_crb_nack_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `wr_crb_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `xn_wr_rsp_acc_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `xn_wr_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `xn_wr_rsp_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `xn_wr_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `xn_wr_rsp_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_error_summary_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11 | `ct_wr_req_bad_be` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `ct_wr_req_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `ct_wr_req_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `ct_wr_req_sh_er` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `wr_crb_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `wr_crb_nack_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `wr_crb_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `xn_wr_rsp_acc_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `xn_wr_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `xn_wr_rsp_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `xn_wr_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `xn_wr_rsp_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_first_error`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11 | `ct_wr_req_bad_be` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `ct_wr_req_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `ct_wr_req_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `ct_wr_req_sh_er` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `wr_crb_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `wr_crb_nack_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `wr_crb_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `xn_wr_rsp_acc_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `xn_wr_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `xn_wr_rsp_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `xn_wr_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `xn_wr_rsp_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_xn_error_detail_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60:52 | `echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `data_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41:40 | `destination_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39:38 | `source_chiplet_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37:24 | `source_node_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:8 | `supplemental` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `command` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_xn_error_detail_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 51:3 | `address` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_ct_error_detail_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `data_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `command_error_bit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `pio_not_memory` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:16 | `dbl_wrd_data_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:6 | `data_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:4 | `source_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `packet_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_ct_error_detail_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 55:3 | `address` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_dbg_mux_select`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `nibble7_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `nibble7_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `nibble6_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `nibble6_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `nibble5_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `nibble5_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `nibble4_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `nibble4_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `nibble3_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `nibble3_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `nibble2_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `nibble2_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `nibble1_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `nibble1_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `nibble0_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `nibble0_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_cfg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:60 | `scratch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `data_bypass_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `riq_bypass_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `credit_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_timeout_detail`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `timeout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_dyn_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 51:48 | `acc_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:32 | `req_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `pmi_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `crb_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_last_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 51:48 | `last_acc_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:32 | `last_req_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `last_pmi_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `last_crb_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_iq_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 48 | `aiq_output_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44:40 | `aiq_write_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36:32 | `aiq_read_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `riq_output_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12:8 | `riq_write_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:0 | `riq_read_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_4`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_4`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_5`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_5`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_6`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_6`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_7`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_7`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_8`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_8`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_9`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_9`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_10`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_10`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_11`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_11`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_12`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_12`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_13`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_13`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_14`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_14`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_15`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_15`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_16`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_16`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_17`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_17`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_18`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_18`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_19`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_19`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_20`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_20`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_21`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_21`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_22`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_22`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_23`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_23`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_24`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_24`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_25`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_25`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_26`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_26`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_27`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_27`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_28`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_28`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_29`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_29`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_30`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_30`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_31`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_wrc_crb_addr_31`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_error_summary`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8 | `ct_rd_req_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `rd_crb_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `rd_crb_nack_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `rd_crb_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `xn_rd_rsp_acc_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `xn_rd_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `xn_rd_rsp_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `xn_rd_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `xn_rd_rsp_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_error_summary_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8 | `ct_rd_req_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `rd_crb_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `rd_crb_nack_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `rd_crb_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `xn_rd_rsp_acc_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `xn_rd_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `xn_rd_rsp_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `xn_rd_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `xn_rd_rsp_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_first_error`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8 | `ct_rd_req_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `rd_crb_of_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `rd_crb_nack_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `rd_crb_to_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `xn_rd_rsp_acc_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `xn_rd_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `xn_rd_rsp_dsb_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `xn_rd_rsp_lg_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `xn_rd_rsp_sh_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_xn_error_detail_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60:52 | `echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `data_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41:40 | `destination_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39:38 | `source_chiplet_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37:24 | `source_node_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:8 | `supplemental` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `command` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_xn_error_detail_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 51:3 | `address` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_ct_error_detail_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `command_error_bit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `pio_not_memory` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33:32 | `memory_read_param` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:6 | `data_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:4 | `source_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `packet_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_ct_error_detail_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 55:3 | `address` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_dbg_mux_select`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `nibble7_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `nibble7_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `nibble6_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `nibble6_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `nibble5_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `nibble5_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `nibble4_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `nibble4_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `nibble3_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `nibble3_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `nibble2_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `nibble2_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `nibble1_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `nibble1_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `nibble0_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `nibble0_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_cfg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:60 | `scratch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `get_msg_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `riq_bypass_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:0 | `credit_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_timeout_detail`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `timeout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_dyn_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 51:48 | `acc_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:32 | `req_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:16 | `pmi_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:0 | `crb_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_last_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 51:48 | `last_acc_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:32 | `last_req_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:16 | `last_pmi_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:0 | `last_crb_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_iq_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 48 | `aiq_output_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45:40 | `aiq_write_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37:32 | `aiq_read_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `riq_output_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:8 | `riq_write_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `riq_read_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_4`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_4`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_5`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_5`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_6`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_6`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_7`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_7`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_8`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_8`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_9`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_9`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_10`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_10`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_11`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_11`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_12`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_12`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_13`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_13`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_14`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_14`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_15`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_15`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_16`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_16`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_17`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_17`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_18`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_18`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_19`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_19`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_20`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_20`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_21`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_21`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_22`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_22`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_23`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_23`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_24`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_24`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_25`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_25`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_26`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_26`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_27`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_27`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_28`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_28`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_29`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_29`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_30`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_30`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_31`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_31`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_32`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_32`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_33`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_33`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_34`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_34`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_35`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_35`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_36`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_36`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_37`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_37`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_38`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_38`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_39`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_39`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_40`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_40`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_41`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_41`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_42`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_42`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_43`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_43`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_44`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_44`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_45`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_45`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_46`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_46`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_47`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_47`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_48`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_48`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_49`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_49`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_50`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_50`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_51`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_51`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_52`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_52`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_53`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_53`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_54`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_54`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_55`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_55`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_56`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_56`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_57`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_57`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_58`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_58`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_59`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_59`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_60`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_60`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_61`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_61`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_62`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_62`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_63`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `crb_tcnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `crb_bkoff` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:58 | `crb_pmid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57:56 | `crb_ds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `crb_dwde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `crb_tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `crb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `crb_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:28 | `crb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `crb_ncnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `crb_blk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `crb_doomed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:0 | `crb_icnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_rrc_crb_addr_63`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `crb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `crb_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_error_summary`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 12 | `tt_inval_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `ct_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `ct_rsp_data_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `ct_long_packet` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `ct_short_packet` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `prb_oflow_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `prb_timeout_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `xn_gfx_rsp_long_msg` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `xn_gfx_addr_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `xn_req_perm_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `xn_reqdataerror` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `xn_req_long_msg` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `xn_req_short_msg` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_error_summary_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 12 | `tt_inval_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `ct_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `ct_rsp_data_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `ct_long_packet` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `ct_short_packet` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `prb_oflow_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `prb_timeout_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `xn_gfx_rsp_long_msg` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `xn_gfx_addr_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `xn_req_perm_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `xn_reqdataerror` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `xn_req_long_msg` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `xn_req_short_msg` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_first_error`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 12 | `tt_inval_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `ct_rsp_unexp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `ct_rsp_data_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `ct_long_packet` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `ct_short_packet` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `prb_oflow_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `prb_timeout_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `xn_gfx_rsp_long_msg` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `xn_gfx_addr_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `xn_req_perm_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `xn_reqdataerror` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `xn_req_long_msg` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `xn_req_short_msg` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_xn_error_detail_1a`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60:52 | `echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `data_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41:40 | `dest_chip_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39:38 | `src_chip_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37:24 | `src_node_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:8 | `supplemental` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `cw_word` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_xn_error_detail_2a`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 51:3 | `address` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_xn_error_detail_1b`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60:52 | `echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41:40 | `dest_chip_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39:38 | `src_chip_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37:24 | `src_node_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:8 | `supplemental` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `cw_word` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_xn_error_detail_2b`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 51:3 | `address` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_ct_error_detail_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `data_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `header_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `command_error_bit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `pio_not_memory` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33:32 | `mem_read_parameters` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:24 | `graphics_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:16 | `dbl_wrd_data_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:6 | `data_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:4 | `source_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `packet_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_dbg_mux_select`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `nibble7_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `nibble7_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `nibble6_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `nibble6_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `nibble5_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `nibble5_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `nibble4_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `nibble4_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `nibble3_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `nibble3_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `nibble2_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `nibble2_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `nibble1_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `nibble1_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `nibble0_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `nibble0_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_cfg`

ICE chiplet freeze configuration (`TIO_ICE_FRZ_CFG`). Bit 61 disables the conveyor of the FPGA port: the FPGA-port driver clears it to enable and sets it to disable, reading before writing and skipping the write when the bit is already right. Other bits are not read by any code.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61 | `disable_conveyor` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/sn/include/tio.h, arch/ia64/include/asm/sn/tiocx.h, arch/ia64/sn/kernel/tiocx.c, arch/ia64/sn/pci/pcibr/pcibr_dma.c | Named `disable_cb` in the driver. 1 disables the conveyor. |
| 17:12 | `rsp_data_credit_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:4 | `req_credit_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `riq_bypass_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_riq_last_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 45 | `pio_prb_val2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44:40 | `ivack_prb` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `gfx_val` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `pio_prb_val1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28:24 | `pio_prb` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `pio_nack_prb_val` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20:16 | `pio_nack_prb` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:8 | `riq_lpra_wr_address` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `riq_lpra_rd_address` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_last_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 47:44 | `gfx_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37:32 | `data_ucredits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `req_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `resp_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_timeout_detail`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `prb31_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `prb30_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `prb29_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `prb28_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `prb27_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `prb26_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `prb25_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `prb24_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `prb23_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `prb22_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `prb21_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `prb20_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `prb19_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `prb18_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `prb17_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `prb16_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `prb15_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `prb14_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `prb13_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `prb12_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `prb11_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `prb10_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `prb9_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `prb8_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `prb7_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `prb6_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `prb5_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `prb4_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `prb3_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `prb2_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `prb1_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `prb0_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_dyn_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 47:44 | `gfx_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37:32 | `data_ucredits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `req_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `resp_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_riq_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 45 | `pio_prb_val2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44:40 | `ivack_prb` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `gfx_val` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `pio_prb_val1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28:24 | `pio_prb` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `pio_nack_prb_val` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20:16 | `pio_nack_prb` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:8 | `riq_lpra_wr_address` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `riq_lpra_rd_address` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_4`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_5`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_6`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_7`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_8`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_9`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_10`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_11`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_12`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_13`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_14`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_15`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_16`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_17`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_18`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_19`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_20`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_21`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_22`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_23`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_24`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_25`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_26`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_27`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_28`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_29`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_30`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_prb_31`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `prb_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `prb_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `prb_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `prb_to_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `prb_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `prb_nack_belt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:33 | `prb_size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `prb_echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `prb_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `prb_sid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `itte`

Big-window translation table entries (`TIO_ITTE_BASE`, eight entries). An entry maps one 1 GiB window of the TIO's address space onto a widget. The SHub 1 PROM's window allocator uses entry n for big window n + 1 (node-offset bits 32:30 = n + 1, n = 0 to 6) and entry 7 for the high window (node offsets from 8 GiB), and its dma-flush initialiser reads entry w - 1 for window w; the kernel's `TIO_ITTE(bigwin)` macro indexes from 0 and is never used. The kernel defines a store macro (`TIO_ITTE_PUT`) and reads a firmware-held copy of the entries to find the widget for a window; no code read writes the register itself, the PROM does. The field positions are the macro's.

Array of 8 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16 | `valid` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/sn/include/tio.h, arch/ia64/include/asm/sn/tiocx.h, arch/ia64/sn/kernel/tiocx.c, arch/ia64/sn/pci/pcibr/pcibr_dma.c |  |
| 13:12 | `widget` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/sn/include/tio.h, arch/ia64/include/asm/sn/tiocx.h, arch/ia64/sn/kernel/tiocx.c, arch/ia64/sn/pci/pcibr/pcibr_dma.c | Target widget, 0 to 3. |
| 7:0 | `offset` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/sn/include/tio.h, arch/ia64/include/asm/sn/tiocx.h, arch/ia64/sn/kernel/tiocx.c, arch/ia64/sn/pci/pcibr/pcibr_dma.c | Window offset: address bits 37:30 of the target, from `(addr >> 30) & 0xff`. |

### Register `ice_frz_gfx_big_window_0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16 | `gfx_big_window_eval_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:12 | `gfx_big_window_index_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `gfx_big_window_offset_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_gfx_big_window_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16 | `gfx_big_window_eval_1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:12 | `gfx_big_window_index_1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `gfx_big_window_offset_1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_gfx_big_window_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16 | `gfx_big_window_eval_2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:12 | `gfx_big_window_index_2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `gfx_big_window_offset_2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_gfx_big_window_3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16 | `gfx_big_window_eval_3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:12 | `gfx_big_window_index_3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `gfx_big_window_offset_3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_gfx_big_window_4`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16 | `gfx_big_window_eval_4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:12 | `gfx_big_window_index_4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `gfx_big_window_offset_4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_gfx_big_window_5`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16 | `gfx_big_window_eval_5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:12 | `gfx_big_window_index_5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `gfx_big_window_offset_5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_gfx_big_window_6`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16 | `gfx_big_window_eval_6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:12 | `gfx_big_window_index_6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `gfx_big_window_offset_6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_gfx_big_window_7`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16 | `gfx_big_window_eval_7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:12 | `gfx_big_window_index_7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `gfx_big_window_offset_7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_cpu_perm0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_cpu_perm1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_cpu_perm2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_cpu_perm3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_ext_io_perm0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_ext_io_perm1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_ext_io_perm2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_ext_io_perm3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_chiplet_id_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:8 | `ext_io_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `cpu_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_grc_sir_0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 25 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24:16 | `echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `source_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_grc_sir_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 25 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24:16 | `echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `source_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_grc_sir_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 25 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24:16 | `echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `source_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_grc_sir_3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 25 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24:16 | `echo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `source_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_grc_gfx_rsp_0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `rsp_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:2 | `credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1:0 | `wid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_grc_gfx_rsp_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `rsp_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:2 | `credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1:0 | `wid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_grc_gfx_rsp_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `rsp_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:2 | `credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1:0 | `wid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_grc_gfx_rsp_3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `rsp_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:2 | `credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1:0 | `wid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_grc_gfx_rsp_4`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `rsp_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:2 | `credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1:0 | `wid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_grc_gfx_rsp_5`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `rsp_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:2 | `credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1:0 | `wid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_grc_gfx_rsp_6`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `rsp_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:2 | `credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1:0 | `wid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_grc_gfx_rsp_7`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `rsp_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:2 | `credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1:0 | `wid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_frz_grc_credit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:8 | `limit_cntr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:4 | `pmi_credit_cntr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `pmi_in_use_cntr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_rx_error_summary`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3 | `rsp_hdr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `req_hdr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `rsp_inval_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `req_inval_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_rx_error_summary_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3 | `rsp_hdr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `req_hdr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `rsp_inval_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `req_inval_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_rx_first_error`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3 | `rsp_inval_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `rsp_hdr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `req_inval_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `req_hdr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_rx_ct_error_detail_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `err_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `hdr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `cw_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `pio_op` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33:32 | `mem_rd_param` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:24 | `gfx_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:16 | `dw_data_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:6 | `data_sz` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:4 | `src_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `pkt_type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_rx_ct_error_detail_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 55:3 | `pkt_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_rx_ct_data0_cmp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `ct_data0_cmp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_rx_ct_data1_cmp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `ct_data1_cmp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_rx_ct_data0_en`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `ct_data0_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_rx_ct_data1_en`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `ct_data1_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_rx_dbg_mux_select`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `debug_nib_sel_7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `debug_data7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `debug_nib_sel_6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `debug_data6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `debug_nib_sel_5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `debug_data5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `debug_nib_sel_4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `debug_data4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `debug_nib_sel_3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `debug_data3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `debug_nib_sel_2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `debug_data2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `debug_nib_sel_1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `debug_data1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `debug_nib_sel_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `debug_data0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_rx_req_buf_cfg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:60 | `scratch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:4 | `req_credit_lim` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `req_bypass_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_rx_req_dyn_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29:24 | `wrc_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:16 | `rrc_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `req_rd_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `req_wr_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:4 | `req_buf_space` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `req_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_rx_req_last_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29:24 | `wrc_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:16 | `rrc_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `req_rd_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `req_wr_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:4 | `req_buf_space` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `req_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_rx_rsp_buf_cfg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:4 | `rsp_credit_lim` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `rsp_bypass_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_rx_rsp_dyn_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 28:24 | `gfx_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `pio_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `rsp_rd_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `rsp_wr_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:4 | `rsp_buf_space` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `rsp_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_rx_rsp_last_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 28:24 | `gfx_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `pio_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `rsp_rd_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `rsp_wr_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:4 | `rsp_buf_space` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `rsp_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_tx_error_summary`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19 | `cb3_b_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `cb3_a_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `cb2_b_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `cb2_a_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `cb1_b_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `cb1_a_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `cb0_b_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `cb0_a_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `cb3_co` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `cb3_nbo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `cb3_nao` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `cb2_co` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `cb2_nbo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `cb2_nao` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `cb1_co` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `cb1_nbo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `cb1_nao` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `cb0_co` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `cb0_nbo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `cb0_nao` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_tx_error_summary_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19 | `cb3_b_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `cb3_a_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `cb2_b_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `cb2_a_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `cb1_b_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `cb1_a_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `cb0_b_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `cb0_a_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `cb3_co` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `cb3_nbo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `cb3_nao` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `cb2_co` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `cb2_nbo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `cb2_nao` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `cb1_co` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `cb1_nbo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `cb1_nao` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `cb0_co` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `cb0_nbo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `cb0_nao` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_tx_error_overflow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19 | `cb3_b_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `cb3_a_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `cb2_b_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `cb2_a_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `cb1_b_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `cb1_a_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `cb0_b_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `cb0_a_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `cb3_co` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `cb3_nbo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `cb3_nao` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `cb2_co` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `cb2_nbo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `cb2_nao` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `cb1_co` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `cb1_nbo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `cb1_nao` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `cb0_co` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `cb0_nbo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `cb0_nao` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_tx_error_of_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19 | `cb3_b_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `cb3_a_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `cb2_b_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `cb2_a_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `cb1_b_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `cb1_a_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `cb0_b_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `cb0_a_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `cb3_co` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `cb3_nbo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `cb3_nao` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `cb2_co` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `cb2_nbo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `cb2_nao` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `cb1_co` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `cb1_nbo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `cb1_nao` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `cb0_co` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `cb0_nbo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `cb0_nao` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_tx_first_error`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19 | `cb3_b_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `cb3_a_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `cb2_b_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `cb2_a_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `cb1_b_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `cb1_a_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `cb0_b_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `cb0_a_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `cb3_co` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `cb3_nbo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `cb3_nao` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `cb2_co` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `cb2_nbo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `cb2_nao` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `cb1_co` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `cb1_nbo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `cb1_nao` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `cb0_co` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `cb0_nbo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `cb0_nao` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_tx_cfg`

ICE port-module interface transmit configuration (`TIO_ICE_PMI_TX_CFG`). The FPGA-port driver resets corelet n by writing a one in bit n, waiting 2 ms, writing zero, then waiting 2 ms. The FPGA corelet is number 3.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:60 | `scratch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `corelet3_reset` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `corelet2_reset` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `corelet1_reset` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `corelet0_reset` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_tx_last_cred_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:12 | `cb3_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `cb2_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:4 | `cb1_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `cb0_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_tx_force_ecc_err`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59:44 | `err2_offset` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43:40 | `err2_grp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39:24 | `err1_offset` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:20 | `err1_grp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:4 | `err0_offset` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `err0_grp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_tx_nack_cfg_cb0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 58 | `nacka_decr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57 | `nacka_incr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 56 | `nacka_ld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:32 | `nacka_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `nackb_decr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `nackb_incr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `nackb_ld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:0 | `nackb_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_tx_nack_stat_cb0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 55:32 | `nacka_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:0 | `nackb_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_tx_credit_cfg_cb0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 34 | `state_ld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33:32 | `state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `max_credit_cnt_ld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:12 | `max_credit_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `credit_ld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `credit_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_tx_dyn_credit_stat_cb0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 33:32 | `state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `credit_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_tx_nack_cfg_cb1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 58 | `nacka_decr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57 | `nacka_incr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 56 | `nacka_ld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:32 | `nacka_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `nackb_decr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `nackb_incr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `nackb_ld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:0 | `nackb_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_tx_nack_stat_cb1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 55:32 | `nacka_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:0 | `nackb_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_tx_credit_cfg_cb1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 34 | `state_ld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33:32 | `state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `max_credit_cnt_ld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:12 | `max_credit_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `credit_ld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `credit_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_tx_dyn_credit_stat_cb1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 33:32 | `state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `credit_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_tx_nack_cfg_cb2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 58 | `nacka_decr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57 | `nacka_incr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 56 | `nacka_ld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:32 | `nacka_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `nackb_decr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `nackb_incr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `nackb_ld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:0 | `nackb_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_tx_nack_stat_cb2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 55:32 | `nacka_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:0 | `nackb_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_tx_credit_cfg_cb2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 34 | `state_ld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33:32 | `state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `max_credit_cnt_ld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:12 | `max_credit_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `credit_ld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `credit_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_tx_dyn_credit_stat_cb2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 33:32 | `state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `credit_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_tx_nack_cfg_cb3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 58 | `nacka_decr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57 | `nacka_incr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 56 | `nacka_ld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:32 | `nacka_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `nackb_decr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `nackb_incr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `nackb_ld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:0 | `nackb_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_tx_nack_stat_cb3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 55:32 | `nacka_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:0 | `nackb_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_tx_credit_cfg_cb3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 34 | `state_ld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33:32 | `state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `max_credit_cnt_ld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:12 | `max_credit_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `credit_ld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `credit_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_pmi_tx_dyn_credit_stat_cb3`

Dynamic transmit credit status of channel buffer 3 (`TIO_ICE_PMI_TX_DYN_CREDIT_STAT_CB3`). The driver treats a credit count of 15 as proof that an FPGA bitstream is loaded and the port is running.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 33:32 | `state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `credit_count` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/sn/include/tio.h, arch/ia64/include/asm/sn/tiocx.h, arch/ia64/sn/kernel/tiocx.c, arch/ia64/sn/pci/pcibr/pcibr_dma.c |  |

### Register `ice_cma_error_summary`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `tail_to3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `tail_to2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `tail_to1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `tail_to0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `rsp_mbe3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `req_mbe3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `rsp_sbe3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `req_sbe3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `concurrent_dv3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `concurrent_dv2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `concurrent_dv1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `concurrent_dv0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `rsp_buf_oflow3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `req_buf_oflow3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `rsp_buf_oflow2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `req_buf_oflow2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `rsp_buf_oflow1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `req_buf_oflow1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `rsp_buf_oflow0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `req_buf_oflow0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_cma_error_summary_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `tail_to3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `tail_to2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `tail_to1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `tail_to0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `rsp_mbe3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `req_mbe3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `rsp_sbe3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `req_sbe3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `concurrent_dv3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `concurrent_dv2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `concurrent_dv1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `concurrent_dv0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `rsp_buf_oflow3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `req_buf_oflow3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `rsp_buf_oflow2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `req_buf_oflow2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `rsp_buf_oflow1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `req_buf_oflow1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `rsp_buf_oflow0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `req_buf_oflow0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_cma_error_overflow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `tail_to3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `tail_to2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `tail_to1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `tail_to0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `rsp_mbe3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `req_mbe3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `rsp_sbe3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `req_sbe3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `concurrent_dv3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `concurrent_dv2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `concurrent_dv1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `concurrent_dv0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `rsp_buf_oflow3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `req_buf_oflow3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `rsp_buf_oflow2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `req_buf_oflow2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `rsp_buf_oflow1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `req_buf_oflow1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `rsp_buf_oflow0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `req_buf_oflow0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_cma_error_overflow_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `tail_to3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `tail_to2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `tail_to1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `tail_to0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `rsp_mbe3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `req_mbe3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `rsp_sbe3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `req_sbe3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `concurrent_dv3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `concurrent_dv2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `concurrent_dv1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `concurrent_dv0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `rsp_buf_oflow3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `req_buf_oflow3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `rsp_buf_oflow2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `req_buf_oflow2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `rsp_buf_oflow1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `req_buf_oflow1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `rsp_buf_oflow0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `req_buf_oflow0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_cma_first_error`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `tail_to3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `tail_to2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `tail_to1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `tail_to0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `rsp_mbe3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `req_mbe3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `rsp_sbe3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `req_sbe3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `concurrent_dv3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `concurrent_dv2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `concurrent_dv1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `concurrent_dv0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `rsp_buf_oflow3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `req_buf_oflow3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `rsp_buf_oflow2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `req_buf_oflow2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `rsp_buf_oflow1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `req_buf_oflow1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `rsp_buf_oflow0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `req_buf_oflow0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_cma_dbg_mux_select`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `nibble7_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `nibble7_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `nibble6_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `nibble6_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `nibble5_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `nibble5_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `nibble4_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `nibble4_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `nibble3_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `nibble3_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `nibble2_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `nibble2_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `nibble1_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `nibble1_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `nibble0_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `nibble0_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_cma_cfg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `force_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `ecc_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `bypass_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:4 | `ext_credit_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `int_credit_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_cma_timeout_cfg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `timeout_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_cma_read_cfg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 47:32 | `sensitivity_period` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:16 | `read_sensitivity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:0 | `read_period` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_cma_write_cfg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 9:0 | `write_period` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_cma_port_cfg_0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13:8 | `write_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `read_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_cma_port_cfg_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13:8 | `write_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `read_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_cma_port_cfg_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13:8 | `write_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `read_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_cma_port_cfg_3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13:8 | `write_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `read_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_cma_corelet_dbg_mux_select`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 33:32 | `clock_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `nibble7_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `nibble6_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `nibble5_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `nibble4_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `nibble3_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `nibble2_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `nibble1_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `nibble0_port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_cma_syndrome`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `rsp_syn_upper` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:16 | `rsp_syn_lower` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `req_syn_upper` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `req_syn_lower` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_cma_cl0_dyn_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:24 | `rsp_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:16 | `rsp_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `req_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `req_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_cma_cl1_dyn_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:24 | `rsp_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:16 | `rsp_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `req_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `req_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_cma_cl2_dyn_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:24 | `rsp_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:16 | `rsp_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `req_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `req_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_cma_cl3_dyn_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29:24 | `rsp_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `rsp_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:8 | `req_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `req_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_cma_cl0_last_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:24 | `rsp_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:16 | `rsp_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `req_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `req_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_cma_cl1_last_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:24 | `rsp_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:16 | `rsp_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `req_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `req_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_cma_cl2_last_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:24 | `rsp_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:16 | `rsp_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `req_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `req_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_cma_cl3_last_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29:24 | `rsp_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `rsp_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:8 | `req_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `req_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_cma_pmi_dyn_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:4 | `rsp_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `req_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ice_cma_pmi_last_credit_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:4 | `rsp_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `req_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_llp_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3:0 | `link_reset_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_llp_reset`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `warm` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `link` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni_llp_reset_en`

Link reset enable of network-interface port 0 here, port 1 in the block that follows (stride 0x2000; the TIO's two NUMAlink ports). The SHub register of the same name controls whether a warm reset received on the link resets the chip; the TIO's meaning is inferred from it. The PROM reads bit 0 once per port while it brings the port up (through the port's route word, no node number yet), then writes the register in the partition-fence step: 0 for a port whose far end is absent or in another partition, 1 for the others, as 8-byte stores through the node's global window, never read back. The reset value is unknown: the SHub register's header initial value is 1, which is a hypothesis for the TIO and not a source. A model keeps what is stored and may read 1 before the first store, as a hypothesis.

Array of 2 registers, stride 8192.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `ok` | established |  | SHub 1 PROM register field table (snprom 10.54, shub1snprom.bin): the one field of TIO_NI0_LLP_RESET_EN and TIO_NI1_LLP_RESET_EN, bit 0, bits 63:1 outside any field | The only field, OK. The position is from the PROM's own field table, whose layouts for the neighbouring NI registers match the SHub's Linux header. The sense, allow-warm-reset-to-reset, is the SHub register's and is inferred here. |

### Register `ni0_llp_chan_mode`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `enable_clkquad` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `enable_rmt_ft_upd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `enable_tuning` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `ac_encode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `bitmode32` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_llp_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37:26 | `ftu_time` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25:20 | `nulltimeout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:10 | `maxretry` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:0 | `maxburst` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_llp_test_ctl`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `cberror` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `captured` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `fakesnerror` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59 | `sendsnerror` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `sendcberror` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57 | `capturecbonly` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 56 | `armcapture` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:54 | `noise_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:52 | `lfsr_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49:44 | `wire_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41:40 | `send_test_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39:0 | `pattern` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_llp_capt_wd1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_llp_capt_wd2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_llp_capt_sbcb`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 36 | `chargeunderflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `chargeoverflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `fakedallsnerrors` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `sentallsnerrors` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `sentallcberrors` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:16 | `capturedrcvcrc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `capturedrcvsbsn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_llp_err`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 60 | `wire_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:36 | `wire_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `power_not_ok` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `squash` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `rcv_link_reset` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `retry_timeout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:24 | `retry_count` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:8 | `rx_cb_err_count` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `rx_sn_err_count` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni0_llp_debit_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 60:56 | `debit_vc3_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 52:48 | `debit_vc3_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44:40 | `debit_vc2_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36:32 | `debit_vc2_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28:24 | `debit_vc1_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20:16 | `debit_vc1_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12:8 | `debit_vc0_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:0 | `debit_vc0_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni0_link_0_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30:24 | `credit_vc0_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:16 | `credit_vc0_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:8 | `credit_vc0_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `debit_vc0_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `debit_vc0_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni0_link_1_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30:24 | `credit_vc1_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:16 | `credit_vc1_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:8 | `credit_vc1_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `debit_vc1_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `debit_vc1_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni0_link_2_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30:24 | `credit_vc2_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:16 | `credit_vc2_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:8 | `credit_vc2_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `debit_vc2_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `debit_vc2_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni0_link_3_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30:24 | `credit_vc3_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:16 | `credit_vc3_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:8 | `credit_vc3_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `debit_vc3_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `debit_vc3_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_llp_stat`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3:0 | `link_reset_state` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_llp_reset`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `warm` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `link` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_llp_chan_mode`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `enable_clkquad` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `enable_rmt_ft_upd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `enable_tuning` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `ac_encode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `bitmode32` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_llp_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37:26 | `ftu_time` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25:20 | `nulltimeout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:10 | `maxretry` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:0 | `maxburst` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_llp_test_ctl`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `cberror` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `captured` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `fakesnerror` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59 | `sendsnerror` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `sendcberror` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57 | `capturecbonly` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 56 | `armcapture` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:54 | `noise_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:52 | `lfsr_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49:44 | `wire_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41:40 | `send_test_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39:0 | `pattern` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_llp_capt_wd1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_llp_capt_wd2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_llp_capt_sbcb`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 36 | `chargeunderflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `chargeoverflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `fakedallsnerrors` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `sentallsnerrors` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `sentallcberrors` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:16 | `capturedrcvcrc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `capturedrcvsbsn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_llp_err`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 60 | `wire_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:36 | `wire_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `power_not_ok` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `squash` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `rcv_link_reset` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `retry_timeout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:24 | `retry_count` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:8 | `rx_cb_err_count` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `rx_sn_err_count` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni1_llp_debit_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 60:56 | `debit_vc3_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 52:48 | `debit_vc3_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44:40 | `debit_vc2_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36:32 | `debit_vc2_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28:24 | `debit_vc1_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20:16 | `debit_vc1_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12:8 | `debit_vc0_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:0 | `debit_vc0_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni1_link_0_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30:24 | `credit_vc0_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:16 | `credit_vc0_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:8 | `credit_vc0_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `debit_vc0_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `debit_vc0_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni1_link_1_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30:24 | `credit_vc1_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:16 | `credit_vc1_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:8 | `credit_vc1_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `debit_vc1_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `debit_vc1_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni1_link_2_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30:24 | `credit_vc2_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:16 | `credit_vc2_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:8 | `credit_vc2_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `debit_vc2_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `debit_vc2_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni1_link_3_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30:24 | `credit_vc3_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:16 | `credit_vc3_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:8 | `credit_vc3_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `debit_vc3_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `debit_vc3_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `iilb_local_table`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `ni_sel0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `v0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `dir0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `iilb_global_table`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `ni_sel0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `v0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `dir0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `iilb_over_ride_table`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `ni_sel0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `v0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `dir0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_local_table`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `v0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `dir0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_global_table`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `v0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `dir0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_over_ride_table`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `v0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `dir0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_local_table`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `v0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `dir0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_global_table`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `v0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `dir0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_over_ride_table`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `v0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `dir0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnii_intra_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:56 | `credit_vc2_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:48 | `credit_vc2_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:40 | `credit_vc2_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:32 | `credit_vc0_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:24 | `credit_vc0_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:16 | `credit_vc0_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `debit_vc2_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:8 | `debit_vc2_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `debit_vc0_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `debit_vc0_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnlb_intra_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:56 | `credit_vc2_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:48 | `credit_vc2_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:40 | `credit_vc2_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:32 | `credit_vc0_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:24 | `credit_vc0_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:16 | `credit_vc0_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `debit_vc2_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:8 | `debit_vc2_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `debit_vc0_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `debit_vc0_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_to_ni0_intra_flow_debit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61:56 | `vc2_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:48 | `vc2_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37:32 | `vc0_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:24 | `vc0_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `vc2_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:8 | `vc2_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `vc0_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `vc0_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_to_ni0_intra_flow_debit13`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61:56 | `vc3_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:48 | `vc3_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37:32 | `vc1_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:24 | `vc1_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `vc3_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:8 | `vc3_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `vc1_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `vc1_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_to_ni1_intra_flow_debit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61:56 | `vc2_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:48 | `vc2_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37:32 | `vc0_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:24 | `vc0_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `vc2_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:8 | `vc2_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `vc0_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `vc0_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_to_ni1_intra_flow_debit13`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61:56 | `vc3_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:48 | `vc3_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37:32 | `vc1_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:24 | `vc1_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `vc3_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:8 | `vc3_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `vc1_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `vc1_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_to_iilb_intra_flow_debit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61:56 | `vc2_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:48 | `vc2_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37:32 | `vc0_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:24 | `vc0_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `vc2_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:8 | `vc2_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `vc0_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `vc0_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_fr_ni0_intra_flow_credit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 46:40 | `vc2_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:32 | `vc2_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:24 | `vc2_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:16 | `vc0_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:8 | `vc0_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:0 | `vc0_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_fr_ni1_intra_flow_credit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 46:40 | `vc2_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:32 | `vc2_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:24 | `vc2_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:16 | `vc0_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:8 | `vc0_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:0 | `vc0_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_fr_iilb_intra_flow_credit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 46:40 | `vc2_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:32 | `vc2_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:24 | `vc2_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:16 | `vc0_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:8 | `vc0_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:0 | `vc0_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_ii_fifo_credit_cnt`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 45:40 | `vc2_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37:32 | `vc2_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `vc0_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:8 | `vc0_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_lb_fifo_credit_cnt`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 45:40 | `vc2_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37:32 | `vc2_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `vc0_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:8 | `vc0_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_arb_config_si`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `enable_full_byp_si` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_arb_config_so`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `enable_full_byp_so` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_age_wrap0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `src1_vc1_si` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:16 | `src1_vc0_si` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `src0_vc1_si` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `src0_vc0_si` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_age_wrap1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 47:40 | `src2_vc1_so` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39:32 | `src2_vc0_so` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:24 | `src1_vc1_so` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:16 | `src1_vc0_so` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `src0_vc1_so` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `src0_vc0_so` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_age_wrap2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `src4_vc1_so` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:16 | `src4_vc0_so` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `src3_vc1_so` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `src3_vc0_so` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni0_to_iilb_intra_flow_debit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61:56 | `vc2_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:48 | `vc2_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37:32 | `vc0_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:24 | `vc0_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `vc2_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:8 | `vc2_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `vc0_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `vc0_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni0_0_intrani_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37:32 | `vc0_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:24 | `vc0_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `debit_vc0_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `debit_vc0_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni0_1_intrani_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37:32 | `vc1_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:24 | `vc1_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `debit_vc1_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `debit_vc1_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni0_2_intrani_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37:32 | `vc2_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:24 | `vc2_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `debit_vc2_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `debit_vc2_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni0_3_intrani_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37:32 | `vc3_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:24 | `vc3_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `debit_vc3_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `debit_vc3_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni0_vcswitch_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 24 | `iilb_vcfifo_switch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ni_vcfifo_dateline_switch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni0_timer_reg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 34 | `queuecntenable_reg` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `linkresetenable_reg` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `linkcleanup_reg` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:0 | `timeout_reg` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni0_iilb_tailto`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:60 | `vc3_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:56 | `vc3_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51:48 | `vc3_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:44 | `vc2_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43:40 | `vc2_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:32 | `vc2_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:28 | `vc1_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:24 | `vc1_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:16 | `vc1_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:12 | `vc0_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `vc0_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `vc0_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni0_ni_tailto`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:60 | `vc3_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:56 | `vc3_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51:48 | `vc3_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:44 | `vc2_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43:40 | `vc2_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:32 | `vc2_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:28 | `vc1_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:24 | `vc1_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:16 | `vc1_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:12 | `vc0_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `vc0_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `vc0_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni0_ni_tailto_support`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `inject_tail_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni0_deadlck_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:60 | `vc3_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:56 | `vc3_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51:48 | `vc3_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:44 | `vc2_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43:40 | `vc2_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:32 | `vc2_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:28 | `vc1_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:24 | `vc1_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:16 | `vc1_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:12 | `vc0_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `vc0_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `vc0_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni0_deadlck_flow_support`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `flush_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni0_inject_age`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:8 | `reply_inject` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `request_inject` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni0_network_age`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 48 | `fr_mmr_age_threshold_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `fr_mmr_age_threshold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `fr_mmr_freerun_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28:24 | `fr_mmr_mux_sel3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20:16 | `fr_mmr_mux_sel2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12:8 | `fr_mmr_mux_sel1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:0 | `fr_mmr_mux_sel0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni0_arb_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `enable_sync_bypass_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `en_throt_src1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `en_throt_src0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni0_local_age0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:56 | `age_wrap_src1_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `age_wrap_src1_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `age_wrap_src1_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39:32 | `age_wrap_src1_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:24 | `age_wrap_src0_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:16 | `age_wrap_src0_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `age_wrap_src0_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `age_wrap_src0_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni0_queue_cntr`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61:56 | `last_used_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:48 | `dynamic_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45:40 | `last_used_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37:32 | `dynamic_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:24 | `last_used_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `dynamic_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:8 | `last_used_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `dynamic_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni1_to_iilb_intra_flow_debit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61:56 | `vc2_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:48 | `vc2_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37:32 | `vc0_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:24 | `vc0_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `vc2_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:8 | `vc2_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `vc0_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `vc0_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni1_0_intrani_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37:32 | `vc0_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:24 | `vc0_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `debit_vc0_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `debit_vc0_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni1_1_intrani_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37:32 | `vc1_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:24 | `vc1_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `debit_vc1_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `debit_vc1_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni1_2_intrani_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37:32 | `vc2_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:24 | `vc2_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `debit_vc2_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `debit_vc2_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni1_3_intrani_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37:32 | `vc3_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:24 | `vc3_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `debit_vc3_force_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `debit_vc3_withhold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni1_vcswitch_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 24 | `iilb_vcfifo_switch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ni_vcfifo_dateline_switch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni1_timer_reg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 34 | `queuecntenable_reg` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `linkresetenable_reg` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `linkcleanup_reg` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:0 | `timeout_reg` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni1_iilb_tailto`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:60 | `vc3_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:56 | `vc3_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51:48 | `vc3_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:44 | `vc2_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43:40 | `vc2_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:32 | `vc2_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:28 | `vc1_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:24 | `vc1_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:16 | `vc1_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:12 | `vc0_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `vc0_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `vc0_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni1_ni_tailto`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:60 | `vc3_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:56 | `vc3_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51:48 | `vc3_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:44 | `vc2_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43:40 | `vc2_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:32 | `vc2_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:28 | `vc1_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:24 | `vc1_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:16 | `vc1_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:12 | `vc0_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `vc0_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `vc0_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni1_ni_tailto_support`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `inject_tail_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni1_deadlck_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:60 | `vc3_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59:56 | `vc3_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51:48 | `vc3_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:44 | `vc2_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43:40 | `vc2_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35:32 | `vc2_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:28 | `vc1_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:24 | `vc1_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:16 | `vc1_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:12 | `vc0_cap` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `vc0_dyn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `vc0_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni1_deadlck_flow_support`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `flush_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni1_inject_age`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:8 | `reply_inject` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `request_inject` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni1_network_age`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 48 | `fr_mmr_age_threshold_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `fr_mmr_age_threshold` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `fr_mmr_freerun_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28:24 | `fr_mmr_mux_sel3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20:16 | `fr_mmr_mux_sel2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12:8 | `fr_mmr_mux_sel1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:0 | `fr_mmr_mux_sel0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni1_arb_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `enable_sync_bypass_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `en_throt_src1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `en_throt_src0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni1_local_age0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:56 | `age_wrap_src1_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:48 | `age_wrap_src1_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `age_wrap_src1_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39:32 | `age_wrap_src1_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:24 | `age_wrap_src0_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:16 | `age_wrap_src0_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `age_wrap_src0_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `age_wrap_src0_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xnni1_queue_cntr`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61:56 | `last_used_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:48 | `dynamic_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45:40 | `last_used_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37:32 | `dynamic_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:24 | `last_used_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:16 | `dynamic_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:8 | `last_used_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `dynamic_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_debug_sel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `trigger_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62:60 | `nibble7_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `nibble7_rlm_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `nibble6_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `nibble6_rlm_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `nibble5_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `nibble5_rlm_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `nibble4_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `nibble4_rlm_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `nibble3_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `nibble3_rlm_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `nibble2_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `nibble2_rlm_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `nibble1_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `nibble1_rlm_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `nibble0_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `nibble0_rlm_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_debug_trig_sel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `trigger7_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `trigger7_rlm_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `trigger6_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `trigger6_rlm_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `trigger5_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `trigger5_rlm_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `trigger4_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `trigger4_rlm_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `trigger3_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `trigger3_rlm_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `trigger2_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `trigger2_rlm_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `trigger1_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `trigger1_rlm_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `trigger0_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `trigger0_rlm_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_trigger_compare`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_trigger_data`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `compare_pattern` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_iilb_debug_sel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `nibble7_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `nibble7_input_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `nibble6_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `nibble6_input_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `nibble5_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `nibble5_input_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `nibble4_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `nibble4_input_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `nibble3_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `nibble3_input_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `nibble2_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `nibble2_input_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `nibble1_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `nibble1_input_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `nibble0_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `nibble0_input_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni0_debug_sel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `nibble7_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `nibble7_input_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `nibble6_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `nibble6_input_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `nibble5_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `nibble5_input_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `nibble4_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `nibble4_input_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `nibble3_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `nibble3_input_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `nibble2_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `nibble2_input_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `nibble1_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `nibble1_input_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `nibble0_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `nibble0_input_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni1_debug_sel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `nibble7_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `nibble7_input_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `nibble6_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `nibble6_input_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `nibble5_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `nibble5_input_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `nibble4_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `nibble4_input_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `nibble3_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `nibble3_input_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `nibble2_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `nibble2_input_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `nibble1_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `nibble1_input_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `nibble0_nibble_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `nibble0_input_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_iilb_lb_cmp_exp_data0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_iilb_lb_cmp_exp_data1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_iilb_lb_cmp_enable0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_iilb_lb_cmp_enable1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_iilb_ii_cmp_exp_data0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_iilb_ii_cmp_exp_data1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_iilb_ii_cmp_enable0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_iilb_ii_cmp_enable1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_iilb_ni0_cmp_exp_data0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_iilb_ni0_cmp_exp_data1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_iilb_ni0_cmp_enable0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_iilb_ni0_cmp_enable1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_iilb_ni1_cmp_exp_data0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_iilb_ni1_cmp_exp_data1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_iilb_ni1_cmp_enable0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_iilb_ni1_cmp_enable1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni0_iilb_cmp_exp_data0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni0_iilb_cmp_exp_data1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni0_iilb_cmp_enable0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni0_iilb_cmp_enable1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni0_ni_cmp_exp_data0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni0_ni_cmp_exp_data1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni0_ni_cmp_enable0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni0_ni_cmp_enable1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni0_llp_cmp_exp_data0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni0_llp_cmp_exp_data1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni0_llp_cmp_enable0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni0_llp_cmp_enable1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni1_iilb_cmp_exp_data0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni1_iilb_cmp_exp_data1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni1_iilb_cmp_enable0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni1_iilb_cmp_enable1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni1_ni_cmp_exp_data0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni1_ni_cmp_exp_data1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni1_ni_cmp_enable0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni1_ni_cmp_enable1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni1_llp_cmp_exp_data0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni1_llp_cmp_exp_data1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni1_llp_cmp_enable0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_ni1_llp_cmp_enable1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_error_summary`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 22 | `iilb_chiplet_or_lut` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `iilb_fifo_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `iilb_fifo_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `iilb_credit_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `iilb_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `iilb_debit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `ni1_llp_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `ni1_pipe_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `ni1_fifo_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `ni1_fifo_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `ni1_credit_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `ni1_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `ni1_debit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `ni0_llp_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `ni0_pipe_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `ni0_fifo_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `ni0_fifo_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `ni0_credit_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `ni0_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ni0_debit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_error_summary_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 22 | `iilb_chiplet_or_lut` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `iilb_fifo_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `iilb_fifo_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `iilb_credit_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `iilb_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `iilb_debit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `ni1_llp_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `ni1_pipe_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `ni1_fifo_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `ni1_fifo_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `ni1_credit_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `ni1_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `ni1_debit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `ni0_llp_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `ni0_pipe_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `ni0_fifo_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `ni0_fifo_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `ni0_credit_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `ni0_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ni0_debit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_error_overflow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 22 | `iilb_chiplet_or_lut` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `iilb_fifo_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `iilb_fifo_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `iilb_credit_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `iilb_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `iilb_debit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `ni1_llp_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `ni1_pipe_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `ni1_fifo_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `ni1_fifo_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `ni1_credit_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `ni1_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `ni1_debit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `ni0_llp_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `ni0_pipe_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `ni0_fifo_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `ni0_fifo_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `ni0_credit_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `ni0_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ni0_debit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_error_overflow_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 22 | `iilb_chiplet_or_lut` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `iilb_fifo_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `iilb_fifo_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `iilb_credit_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `iilb_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `iilb_debit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `ni1_llp_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `ni1_pipe_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `ni1_fifo_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `ni1_fifo_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `ni1_credit_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `ni1_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `ni1_debit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `ni0_llp_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `ni0_pipe_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `ni0_fifo_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `ni0_fifo_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `ni0_credit_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `ni0_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ni0_debit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_error_mask`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 22 | `iilb_chiplet_or_lut` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `iilb_fifo_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `iilb_fifo_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `iilb_credit_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `iilb_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `iilb_debit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `ni1_llp_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `ni1_pipe_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `ni1_fifo_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `ni1_fifo_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `ni1_credit_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `ni1_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `ni1_debit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `ni0_llp_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `ni0_pipe_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `ni0_fifo_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `ni0_fifo_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `ni0_credit_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `ni0_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ni0_debit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xn_first_error`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 22 | `iilb_chiplet_or_lut` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `iilb_fifo_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `iilb_fifo_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `iilb_credit_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `iilb_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `iilb_debit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `ni1_llp_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `ni1_pipe_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `ni1_fifo_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `ni1_fifo_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `ni1_credit_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `ni1_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `ni1_debit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `ni0_llp_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `ni0_pipe_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `ni0_fifo_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `ni0_fifo_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `ni0_credit_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `ni0_credit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ni0_debit_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_error_detail_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `header` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_error_detail_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `header` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_error_detail_3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `lut_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_error_detail_3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `lut_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_error_detail_3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `lut_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_error_summary`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `overflow_lb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `overflow_ii_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 56 | `overflow_ni1_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55 | `overflow_ni0_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54 | `overflow_iilb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53 | `overflow_lb_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 52 | `overflow_lb_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `overflow_ii_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `overflow_ii_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `overflow_ni1_debit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `overflow_ni1_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `overflow_ni1_debit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `overflow_ni1_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `overflow_ni0_debit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `overflow_ni0_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `overflow_ni0_debit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `overflow_ni0_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `overflow_iilb_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `overflow_iilb_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `overflow_lb_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `overflow_lb_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `overflow_ii_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `overflow_ii_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `overflow_ni1_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `overflow_ni1_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `overflow_ni0_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `overflow_ni0_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `overflow_iilb_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `overflow_iilb_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `overflow_lb_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `overflow_lb_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `overflow_ii_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `overflow_ii_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `overflow_ni1_vc3_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `overflow_ni1_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `overflow_ni1_vc1_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `overflow_ni1_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `overflow_ni0_vc3_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `overflow_ni0_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `overflow_ni0_vc1_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `overflow_ni0_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `overflow_iilb_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `overflow_iilb_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_error_summary_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `overflow_lb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `overflow_ii_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 56 | `overflow_ni1_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55 | `overflow_ni0_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54 | `overflow_iilb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53 | `overflow_lb_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 52 | `overflow_lb_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `overflow_ii_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `overflow_ii_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `overflow_ni1_debit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `overflow_ni1_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `overflow_ni1_debit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `overflow_ni1_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `overflow_ni0_debit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `overflow_ni0_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `overflow_ni0_debit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `overflow_ni0_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `overflow_iilb_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `overflow_iilb_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `overflow_lb_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `overflow_lb_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `overflow_ii_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `overflow_ii_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `overflow_ni1_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `overflow_ni1_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `overflow_ni0_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `overflow_ni0_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `overflow_iilb_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `overflow_iilb_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `overflow_lb_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `overflow_lb_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `overflow_ii_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `overflow_ii_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `overflow_ni1_vc3_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `overflow_ni1_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `overflow_ni1_vc1_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `overflow_ni1_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `overflow_ni0_vc3_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `overflow_ni0_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `overflow_ni0_vc1_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `overflow_ni0_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `overflow_iilb_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `overflow_iilb_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_error_summary_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59 | `lut_read_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `chiplet_nomatch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55 | `error_lb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54 | `error_ii_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `error_ni1_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `error_ni0_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `error_iilb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `underflow_lb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `underflow_ii_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `underflow_ni1_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `underflow_ni0_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `underflow_iilb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `underflow_lb_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `underflow_lb_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `underflow_ii_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `underflow_ii_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `underflow_ni1_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `underflow_ni1_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `underflow_ni0_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `underflow_ni0_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `underflow_iilb_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `underflow_iilb_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `underflow_lb_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `underflow_lb_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `underflow_ii_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `underflow_ii_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `underflow_ni1_vc3_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `underflow_ni1_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `underflow_ni1_vc1_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `underflow_ni1_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `underflow_ni0_vc3_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `underflow_ni0_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `underflow_ni0_vc1_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `underflow_ni0_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `underflow_iilb_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `underflow_iilb_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_error_summary_alias_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59 | `lut_read_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `chiplet_nomatch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55 | `error_lb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54 | `error_ii_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `error_ni1_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `error_ni0_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `error_iilb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `underflow_lb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `underflow_ii_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `underflow_ni1_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `underflow_ni0_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `underflow_iilb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `underflow_lb_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `underflow_lb_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `underflow_ii_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `underflow_ii_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `underflow_ni1_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `underflow_ni1_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `underflow_ni0_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `underflow_ni0_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `underflow_iilb_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `underflow_iilb_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `underflow_lb_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `underflow_lb_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `underflow_ii_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `underflow_ii_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `underflow_ni1_vc3_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `underflow_ni1_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `underflow_ni1_vc1_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `underflow_ni1_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `underflow_ni0_vc3_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `underflow_ni0_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `underflow_ni0_vc1_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `underflow_ni0_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `underflow_iilb_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `underflow_iilb_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_error_overflow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `overflow_lb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `overflow_ii_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 56 | `overflow_ni1_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55 | `overflow_ni0_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54 | `overflow_iilb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53 | `overflow_lb_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 52 | `overflow_lb_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `overflow_ii_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `overflow_ii_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `overflow_ni1_debit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `overflow_ni1_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `overflow_ni1_debit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `overflow_ni1_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `overflow_ni0_debit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `overflow_ni0_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `overflow_ni0_debit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `overflow_ni0_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `overflow_iilb_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `overflow_iilb_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `overflow_lb_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `overflow_lb_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `overflow_ii_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `overflow_ii_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `overflow_ni1_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `overflow_ni1_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `overflow_ni0_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `overflow_ni0_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `overflow_iilb_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `overflow_iilb_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `overflow_lb_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `overflow_lb_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `overflow_ii_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `overflow_ii_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `overflow_ni1_vc3_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `overflow_ni1_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `overflow_ni1_vc1_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `overflow_ni1_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `overflow_ni0_vc3_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `overflow_ni0_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `overflow_ni0_vc1_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `overflow_ni0_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `overflow_iilb_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `overflow_iilb_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_error_overflow_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `overflow_lb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `overflow_ii_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 56 | `overflow_ni1_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55 | `overflow_ni0_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54 | `overflow_iilb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53 | `overflow_lb_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 52 | `overflow_lb_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `overflow_ii_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `overflow_ii_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `overflow_ni1_debit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `overflow_ni1_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `overflow_ni1_debit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `overflow_ni1_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `overflow_ni0_debit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `overflow_ni0_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `overflow_ni0_debit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `overflow_ni0_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `overflow_iilb_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `overflow_iilb_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `overflow_lb_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `overflow_lb_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `overflow_ii_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `overflow_ii_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `overflow_ni1_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `overflow_ni1_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `overflow_ni0_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `overflow_ni0_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `overflow_iilb_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `overflow_iilb_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `overflow_lb_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `overflow_lb_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `overflow_ii_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `overflow_ii_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `overflow_ni1_vc3_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `overflow_ni1_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `overflow_ni1_vc1_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `overflow_ni1_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `overflow_ni0_vc3_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `overflow_ni0_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `overflow_ni0_vc1_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `overflow_ni0_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `overflow_iilb_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `overflow_iilb_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_error_overflow_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59 | `lut_read_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `chiplet_nomatch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55 | `error_lb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54 | `error_ii_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `error_ni1_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `error_ni0_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `error_iilb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `underflow_lb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `underflow_ii_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `underflow_ni1_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `underflow_ni0_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `underflow_iilb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `underflow_lb_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `underflow_lb_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `underflow_ii_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `underflow_ii_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `underflow_ni1_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `underflow_ni1_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `underflow_ni0_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `underflow_ni0_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `underflow_iilb_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `underflow_iilb_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `underflow_lb_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `underflow_lb_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `underflow_ii_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `underflow_ii_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `underflow_ni1_vc3_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `underflow_ni1_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `underflow_ni1_vc1_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `underflow_ni1_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `underflow_ni0_vc3_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `underflow_ni0_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `underflow_ni0_vc1_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `underflow_ni0_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `underflow_iilb_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `underflow_iilb_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_error_overflow_alias_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59 | `lut_read_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `chiplet_nomatch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55 | `error_lb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54 | `error_ii_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `error_ni1_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `error_ni0_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `error_iilb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `underflow_lb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `underflow_ii_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `underflow_ni1_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `underflow_ni0_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `underflow_iilb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `underflow_lb_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `underflow_lb_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `underflow_ii_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `underflow_ii_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `underflow_ni1_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `underflow_ni1_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `underflow_ni0_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `underflow_ni0_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `underflow_iilb_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `underflow_iilb_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `underflow_lb_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `underflow_lb_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `underflow_ii_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `underflow_ii_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `underflow_ni1_vc3_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `underflow_ni1_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `underflow_ni1_vc1_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `underflow_ni1_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `underflow_ni0_vc3_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `underflow_ni0_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `underflow_ni0_vc1_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `underflow_ni0_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `underflow_iilb_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `underflow_iilb_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_error_mask`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `overflow_lb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `overflow_ii_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 56 | `overflow_ni1_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55 | `overflow_ni0_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54 | `overflow_iilb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53 | `overflow_lb_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 52 | `overflow_lb_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `overflow_ii_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `overflow_ii_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `overflow_ni1_debit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `overflow_ni1_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `overflow_ni1_debit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `overflow_ni1_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `overflow_ni0_debit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `overflow_ni0_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `overflow_ni0_debit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `overflow_ni0_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `overflow_iilb_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `overflow_iilb_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `overflow_lb_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `overflow_lb_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `overflow_ii_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `overflow_ii_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `overflow_ni1_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `overflow_ni1_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `overflow_ni0_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `overflow_ni0_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `overflow_iilb_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `overflow_iilb_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `overflow_lb_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `overflow_lb_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `overflow_ii_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `overflow_ii_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `overflow_ni1_vc3_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `overflow_ni1_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `overflow_ni1_vc1_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `overflow_ni1_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `overflow_ni0_vc3_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `overflow_ni0_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `overflow_ni0_vc1_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `overflow_ni0_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `overflow_iilb_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `overflow_iilb_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_error_mask_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59 | `lut_read_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `chiplet_nomatch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55 | `error_lb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54 | `error_ii_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `error_ni1_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `error_ni0_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `error_iilb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `underflow_lb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `underflow_ii_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `underflow_ni1_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `underflow_ni0_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `underflow_iilb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `underflow_lb_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `underflow_lb_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `underflow_ii_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `underflow_ii_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `underflow_ni1_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `underflow_ni1_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `underflow_ni0_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `underflow_ni0_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `underflow_iilb_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `underflow_iilb_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `underflow_lb_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `underflow_lb_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `underflow_ii_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `underflow_ii_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `underflow_ni1_vc3_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `underflow_ni1_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `underflow_ni1_vc1_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `underflow_ni1_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `underflow_ni0_vc3_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `underflow_ni0_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `underflow_ni0_vc1_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `underflow_ni0_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `underflow_iilb_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `underflow_iilb_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_first_error`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `overflow_lb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61 | `overflow_ii_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 56 | `overflow_ni1_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55 | `overflow_ni0_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54 | `overflow_iilb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53 | `overflow_lb_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 52 | `overflow_lb_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `overflow_ii_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `overflow_ii_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `overflow_ni1_debit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `overflow_ni1_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `overflow_ni1_debit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `overflow_ni1_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `overflow_ni0_debit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `overflow_ni0_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `overflow_ni0_debit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `overflow_ni0_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `overflow_iilb_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `overflow_iilb_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `overflow_lb_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `overflow_lb_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `overflow_ii_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `overflow_ii_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `overflow_ni1_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `overflow_ni1_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `overflow_ni0_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `overflow_ni0_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `overflow_iilb_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `overflow_iilb_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `overflow_lb_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `overflow_lb_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `overflow_ii_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `overflow_ii_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `overflow_ni1_vc3_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `overflow_ni1_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `overflow_ni1_vc1_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `overflow_ni1_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `overflow_ni0_vc3_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `overflow_ni0_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `overflow_ni0_vc1_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `overflow_ni0_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `overflow_iilb_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `overflow_iilb_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `xniilb_first_error_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59 | `lut_read_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `chiplet_nomatch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55 | `error_lb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54 | `error_ii_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `error_ni1_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `error_ni0_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `error_iilb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `underflow_lb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `underflow_ii_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `underflow_ni1_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `underflow_ni0_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `underflow_iilb_fast_tail` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `underflow_lb_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `underflow_lb_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `underflow_ii_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `underflow_ii_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `underflow_ni1_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `underflow_ni1_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `underflow_ni0_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `underflow_ni0_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `underflow_iilb_vc2_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `underflow_iilb_vc0_credit_in` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `underflow_lb_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `underflow_lb_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `underflow_ii_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `underflow_ii_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `underflow_ni1_vc3_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `underflow_ni1_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `underflow_ni1_vc1_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `underflow_ni1_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `underflow_ni0_vc3_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `underflow_ni0_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `underflow_ni0_vc1_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `underflow_ni0_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `underflow_iilb_vc2_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `underflow_iilb_vc0_credit_out` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_error_summary_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61 | `ni_tail_timeout_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `ni_tail_timeout_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59 | `ni_tail_timeout_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `ni_tail_timeout_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `iilb_tail_timeout_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `iilb_tail_timeout_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `iilb_tail_timeout_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `iilb_tail_timeout_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `ni_debitsaver_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `ni_debitsaver_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `ni_debitsaver_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `ni_debitsaver_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `ni_queue_cntr_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `ni_queue_cntr_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `ni_queue_cntr_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `ni_queue_cntr_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `ni_fast_tail_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `iilb_fast_tail_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `ni_fifo_credit_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `ni_fifo_credit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `ni_fifo_credit_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `ni_fifo_credit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `iilb_fifo_credit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `iilb_fifo_credit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `ni_debit_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `ni_debit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `ni_debit_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `ni_debit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `iilb_debit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `iilb_debit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `overflow_ni_vc3_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `overflow_ni_vc2_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `overflow_ni_vc1_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `overflow_ni_vc0_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `overflow_llp_debit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `overflow_llp_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `overflow_llp_debit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `overflow_llp_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_error_summary_1_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61 | `ni_tail_timeout_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `ni_tail_timeout_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59 | `ni_tail_timeout_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `ni_tail_timeout_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `iilb_tail_timeout_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `iilb_tail_timeout_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `iilb_tail_timeout_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `iilb_tail_timeout_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `ni_debitsaver_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `ni_debitsaver_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `ni_debitsaver_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `ni_debitsaver_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `ni_queue_cntr_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `ni_queue_cntr_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `ni_queue_cntr_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `ni_queue_cntr_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `ni_fast_tail_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `iilb_fast_tail_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `ni_fifo_credit_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `ni_fifo_credit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `ni_fifo_credit_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `ni_fifo_credit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `iilb_fifo_credit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `iilb_fifo_credit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `ni_debit_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `ni_debit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `ni_debit_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `ni_debit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `iilb_debit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `iilb_debit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `overflow_ni_vc3_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `overflow_ni_vc2_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `overflow_ni_vc1_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `overflow_ni_vc0_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `overflow_llp_debit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `overflow_llp_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `overflow_llp_debit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `overflow_llp_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_error_summary_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 52 | `dam_ni_xmit_msg_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `dam_ni_xmit_msg_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `dam_ni_xmit_msg_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `dam_ni_xmit_msg_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `dam_iilb_xmit_msg_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `dam_iilb_xmit_msg_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `dam_iilb_xmit_msg_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `dam_iilb_xmit_msg_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `retry_timeout_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `lut_read_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `chiplet_nomatch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `ni_illegal_vc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `iilb_illegal_vc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `ni_fast_tail_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `iilb_fast_tail_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `ni_fast_tail_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `iilb_fast_tail_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `ni_fifo_credit_underflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `ni_fifo_credit_underflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `ni_fifo_credit_underflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `ni_fifo_credit_underflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `iilb_fifo_credit_underflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `iilb_fifo_credit_underflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `underflow_ni_vc3_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `underflow_ni_vc2_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `underflow_ni_vc1_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `underflow_ni_vc0_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `llp_deadlock_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `llp_deadlock_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `llp_deadlock_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `llp_deadlock_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_error_summary_2_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 52 | `dam_ni_xmit_msg_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `dam_ni_xmit_msg_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `dam_ni_xmit_msg_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `dam_ni_xmit_msg_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `dam_iilb_xmit_msg_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `dam_iilb_xmit_msg_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `dam_iilb_xmit_msg_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `dam_iilb_xmit_msg_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `retry_timeout_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `lut_read_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `chiplet_nomatch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `ni_illegal_vc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `iilb_illegal_vc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `ni_fast_tail_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `iilb_fast_tail_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `ni_fast_tail_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `iilb_fast_tail_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `ni_fifo_credit_underflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `ni_fifo_credit_underflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `ni_fifo_credit_underflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `ni_fifo_credit_underflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `iilb_fifo_credit_underflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `iilb_fifo_credit_underflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `underflow_ni_vc3_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `underflow_ni_vc2_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `underflow_ni_vc1_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `underflow_ni_vc0_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `llp_deadlock_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `llp_deadlock_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `llp_deadlock_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `llp_deadlock_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_error_overflow_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61 | `ni_tail_timeout_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `ni_tail_timeout_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59 | `ni_tail_timeout_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `ni_tail_timeout_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `iilb_tail_timeout_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `iilb_tail_timeout_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `iilb_tail_timeout_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `iilb_tail_timeout_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `ni_debitsaver_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `ni_debitsaver_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `ni_debitsaver_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `ni_debitsaver_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `ni_queue_cntr_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `ni_queue_cntr_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `ni_queue_cntr_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `ni_queue_cntr_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `ni_fast_tail_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `iilb_fast_tail_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `ni_fifo_credit_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `ni_fifo_credit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `ni_fifo_credit_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `ni_fifo_credit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `iilb_fifo_credit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `iilb_fifo_credit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `ni_debit_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `ni_debit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `ni_debit_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `ni_debit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `iilb_debit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `iilb_debit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `overflow_ni_vc3_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `overflow_ni_vc2_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `overflow_ni_vc1_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `overflow_ni_vc0_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `overflow_llp_debit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `overflow_llp_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `overflow_llp_debit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `overflow_llp_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_error_overflow_1_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61 | `ni_tail_timeout_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `ni_tail_timeout_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59 | `ni_tail_timeout_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `ni_tail_timeout_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `iilb_tail_timeout_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `iilb_tail_timeout_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `iilb_tail_timeout_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `iilb_tail_timeout_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `ni_debitsaver_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `ni_debitsaver_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `ni_debitsaver_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `ni_debitsaver_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `ni_queue_cntr_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `ni_queue_cntr_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `ni_queue_cntr_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `ni_queue_cntr_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `ni_fast_tail_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `iilb_fast_tail_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `ni_fifo_credit_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `ni_fifo_credit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `ni_fifo_credit_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `ni_fifo_credit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `iilb_fifo_credit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `iilb_fifo_credit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `ni_debit_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `ni_debit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `ni_debit_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `ni_debit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `iilb_debit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `iilb_debit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `overflow_ni_vc3_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `overflow_ni_vc2_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `overflow_ni_vc1_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `overflow_ni_vc0_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `overflow_llp_debit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `overflow_llp_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `overflow_llp_debit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `overflow_llp_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_error_overflow_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 52 | `dam_ni_xmit_msg_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `dam_ni_xmit_msg_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `dam_ni_xmit_msg_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `dam_ni_xmit_msg_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `dam_iilb_xmit_msg_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `dam_iilb_xmit_msg_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `dam_iilb_xmit_msg_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `dam_iilb_xmit_msg_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `retry_timeout_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `lut_read_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `chiplet_nomatch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `ni_illegal_vc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `iilb_illegal_vc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `ni_fast_tail_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `iilb_fast_tail_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `ni_fast_tail_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `iilb_fast_tail_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `ni_fifo_credit_underflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `ni_fifo_credit_underflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `ni_fifo_credit_underflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `ni_fifo_credit_underflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `iilb_fifo_credit_underflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `iilb_fifo_credit_underflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `underflow_ni_vc3_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `underflow_ni_vc2_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `underflow_ni_vc1_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `underflow_ni_vc0_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `llp_deadlock_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `llp_deadlock_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `llp_deadlock_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `llp_deadlock_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_error_overflow_2_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 52 | `dam_ni_xmit_msg_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `dam_ni_xmit_msg_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `dam_ni_xmit_msg_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `dam_ni_xmit_msg_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `dam_iilb_xmit_msg_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `dam_iilb_xmit_msg_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `dam_iilb_xmit_msg_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `dam_iilb_xmit_msg_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `retry_timeout_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `lut_read_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `chiplet_nomatch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `ni_illegal_vc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `iilb_illegal_vc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `ni_fast_tail_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `iilb_fast_tail_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `ni_fast_tail_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `iilb_fast_tail_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `ni_fifo_credit_underflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `ni_fifo_credit_underflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `ni_fifo_credit_underflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `ni_fifo_credit_underflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `iilb_fifo_credit_underflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `iilb_fifo_credit_underflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `underflow_ni_vc3_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `underflow_ni_vc2_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `underflow_ni_vc1_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `underflow_ni_vc0_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `llp_deadlock_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `llp_deadlock_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `llp_deadlock_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `llp_deadlock_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_error_mask_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61 | `ni_tail_timeout_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `ni_tail_timeout_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59 | `ni_tail_timeout_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `ni_tail_timeout_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `iilb_tail_timeout_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `iilb_tail_timeout_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `iilb_tail_timeout_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `iilb_tail_timeout_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `ni_debitsaver_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `ni_debitsaver_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `ni_debitsaver_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `ni_debitsaver_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `ni_queue_cntr_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `ni_queue_cntr_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `ni_queue_cntr_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `ni_queue_cntr_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `ni_fast_tail_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `iilb_fast_tail_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `ni_fifo_credit_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `ni_fifo_credit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `ni_fifo_credit_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `ni_fifo_credit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `iilb_fifo_credit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `iilb_fifo_credit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `ni_debit_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `ni_debit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `ni_debit_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `ni_debit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `iilb_debit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `iilb_debit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `overflow_ni_vc3_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `overflow_ni_vc2_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `overflow_ni_vc1_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `overflow_ni_vc0_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `overflow_llp_debit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `overflow_llp_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `overflow_llp_debit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `overflow_llp_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_error_mask_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 52 | `dam_ni_xmit_msg_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `dam_ni_xmit_msg_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `dam_ni_xmit_msg_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `dam_ni_xmit_msg_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `dam_iilb_xmit_msg_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `dam_iilb_xmit_msg_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `dam_iilb_xmit_msg_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `dam_iilb_xmit_msg_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `retry_timeout_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `lut_read_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `chiplet_nomatch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `ni_illegal_vc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `iilb_illegal_vc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `ni_fast_tail_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `iilb_fast_tail_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `ni_fast_tail_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `iilb_fast_tail_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `ni_fifo_credit_underflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `ni_fifo_credit_underflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `ni_fifo_credit_underflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `ni_fifo_credit_underflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `iilb_fifo_credit_underflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `iilb_fifo_credit_underflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `underflow_ni_vc3_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `underflow_ni_vc2_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `underflow_ni_vc1_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `underflow_ni_vc0_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `llp_deadlock_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `llp_deadlock_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `llp_deadlock_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `llp_deadlock_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_first_error_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61 | `ni_tail_timeout_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `ni_tail_timeout_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59 | `ni_tail_timeout_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `ni_tail_timeout_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `iilb_tail_timeout_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `iilb_tail_timeout_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `iilb_tail_timeout_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `iilb_tail_timeout_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `ni_debitsaver_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `ni_debitsaver_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `ni_debitsaver_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `ni_debitsaver_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `ni_queue_cntr_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `ni_queue_cntr_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `ni_queue_cntr_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `ni_queue_cntr_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `ni_fast_tail_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `iilb_fast_tail_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `ni_fifo_credit_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `ni_fifo_credit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `ni_fifo_credit_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `ni_fifo_credit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `iilb_fifo_credit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `iilb_fifo_credit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `ni_debit_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `ni_debit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `ni_debit_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `ni_debit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `iilb_debit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `iilb_debit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `overflow_ni_vc3_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `overflow_ni_vc2_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `overflow_ni_vc1_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `overflow_ni_vc0_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `overflow_llp_debit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `overflow_llp_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `overflow_llp_debit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `overflow_llp_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_first_error_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 52 | `dam_ni_xmit_msg_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `dam_ni_xmit_msg_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `dam_ni_xmit_msg_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `dam_ni_xmit_msg_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `dam_iilb_xmit_msg_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `dam_iilb_xmit_msg_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `dam_iilb_xmit_msg_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `dam_iilb_xmit_msg_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `retry_timeout_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `lut_read_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `chiplet_nomatch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `ni_illegal_vc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `iilb_illegal_vc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `ni_fast_tail_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `iilb_fast_tail_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `ni_fast_tail_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `iilb_fast_tail_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `ni_fifo_credit_underflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `ni_fifo_credit_underflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `ni_fifo_credit_underflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `ni_fifo_credit_underflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `iilb_fifo_credit_underflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `iilb_fifo_credit_underflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `underflow_ni_vc3_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `underflow_ni_vc2_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `underflow_ni_vc1_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `underflow_ni_vc0_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `llp_deadlock_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `llp_deadlock_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `llp_deadlock_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `llp_deadlock_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_error_detail_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `header` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni0_error_detail_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `header` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_error_summary_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61 | `ni_tail_timeout_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `ni_tail_timeout_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59 | `ni_tail_timeout_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `ni_tail_timeout_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `iilb_tail_timeout_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `iilb_tail_timeout_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `iilb_tail_timeout_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `iilb_tail_timeout_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `ni_debitsaver_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `ni_debitsaver_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `ni_debitsaver_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `ni_debitsaver_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `ni_queue_cntr_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `ni_queue_cntr_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `ni_queue_cntr_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `ni_queue_cntr_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `ni_fast_tail_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `iilb_fast_tail_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `ni_fifo_credit_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `ni_fifo_credit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `ni_fifo_credit_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `ni_fifo_credit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `iilb_fifo_credit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `iilb_fifo_credit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `ni_debit_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `ni_debit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `ni_debit_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `ni_debit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `iilb_debit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `iilb_debit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `overflow_ni_vc3_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `overflow_ni_vc2_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `overflow_ni_vc1_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `overflow_ni_vc0_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `overflow_llp_debit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `overflow_llp_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `overflow_llp_debit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `overflow_llp_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_error_summary_1_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61 | `ni_tail_timeout_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `ni_tail_timeout_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59 | `ni_tail_timeout_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `ni_tail_timeout_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `iilb_tail_timeout_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `iilb_tail_timeout_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `iilb_tail_timeout_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `iilb_tail_timeout_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `ni_debitsaver_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `ni_debitsaver_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `ni_debitsaver_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `ni_debitsaver_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `ni_queue_cntr_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `ni_queue_cntr_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `ni_queue_cntr_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `ni_queue_cntr_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `ni_fast_tail_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `iilb_fast_tail_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `ni_fifo_credit_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `ni_fifo_credit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `ni_fifo_credit_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `ni_fifo_credit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `iilb_fifo_credit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `iilb_fifo_credit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `ni_debit_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `ni_debit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `ni_debit_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `ni_debit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `iilb_debit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `iilb_debit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `overflow_ni_vc3_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `overflow_ni_vc2_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `overflow_ni_vc1_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `overflow_ni_vc0_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `overflow_llp_debit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `overflow_llp_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `overflow_llp_debit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `overflow_llp_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_error_summary_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 52 | `dam_ni_xmit_msg_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `dam_ni_xmit_msg_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `dam_ni_xmit_msg_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `dam_ni_xmit_msg_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `dam_iilb_xmit_msg_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `dam_iilb_xmit_msg_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `dam_iilb_xmit_msg_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `dam_iilb_xmit_msg_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `retry_timeout_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `lut_read_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `chiplet_nomatch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `ni_illegal_vc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `iilb_illegal_vc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `ni_fast_tail_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `iilb_fast_tail_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `ni_fast_tail_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `iilb_fast_tail_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `ni_fifo_credit_underflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `ni_fifo_credit_underflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `ni_fifo_credit_underflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `ni_fifo_credit_underflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `iilb_fifo_credit_underflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `iilb_fifo_credit_underflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `underflow_ni_vc3_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `underflow_ni_vc2_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `underflow_ni_vc1_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `underflow_ni_vc0_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `llp_deadlock_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `llp_deadlock_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `llp_deadlock_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `llp_deadlock_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_error_summary_2_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 52 | `dam_ni_xmit_msg_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `dam_ni_xmit_msg_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `dam_ni_xmit_msg_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `dam_ni_xmit_msg_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `dam_iilb_xmit_msg_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `dam_iilb_xmit_msg_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `dam_iilb_xmit_msg_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `dam_iilb_xmit_msg_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `retry_timeout_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `lut_read_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `chiplet_nomatch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `ni_illegal_vc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `iilb_illegal_vc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `ni_fast_tail_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `iilb_fast_tail_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `ni_fast_tail_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `iilb_fast_tail_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `ni_fifo_credit_underflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `ni_fifo_credit_underflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `ni_fifo_credit_underflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `ni_fifo_credit_underflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `iilb_fifo_credit_underflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `iilb_fifo_credit_underflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `underflow_ni_vc3_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `underflow_ni_vc2_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `underflow_ni_vc1_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `underflow_ni_vc0_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `llp_deadlock_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `llp_deadlock_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `llp_deadlock_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `llp_deadlock_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_error_overflow_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61 | `ni_tail_timeout_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `ni_tail_timeout_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59 | `ni_tail_timeout_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `ni_tail_timeout_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `iilb_tail_timeout_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `iilb_tail_timeout_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `iilb_tail_timeout_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `iilb_tail_timeout_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `ni_debitsaver_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `ni_debitsaver_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `ni_debitsaver_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `ni_debitsaver_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `ni_queue_cntr_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `ni_queue_cntr_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `ni_queue_cntr_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `ni_queue_cntr_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `ni_fast_tail_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `iilb_fast_tail_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `ni_fifo_credit_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `ni_fifo_credit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `ni_fifo_credit_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `ni_fifo_credit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `iilb_fifo_credit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `iilb_fifo_credit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `ni_debit_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `ni_debit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `ni_debit_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `ni_debit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `iilb_debit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `iilb_debit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `overflow_ni_vc3_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `overflow_ni_vc2_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `overflow_ni_vc1_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `overflow_ni_vc0_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `overflow_llp_debit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `overflow_llp_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `overflow_llp_debit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `overflow_llp_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_error_overflow_1_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61 | `ni_tail_timeout_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `ni_tail_timeout_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59 | `ni_tail_timeout_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `ni_tail_timeout_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `iilb_tail_timeout_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `iilb_tail_timeout_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `iilb_tail_timeout_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `iilb_tail_timeout_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `ni_debitsaver_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `ni_debitsaver_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `ni_debitsaver_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `ni_debitsaver_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `ni_queue_cntr_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `ni_queue_cntr_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `ni_queue_cntr_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `ni_queue_cntr_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `ni_fast_tail_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `iilb_fast_tail_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `ni_fifo_credit_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `ni_fifo_credit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `ni_fifo_credit_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `ni_fifo_credit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `iilb_fifo_credit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `iilb_fifo_credit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `ni_debit_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `ni_debit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `ni_debit_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `ni_debit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `iilb_debit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `iilb_debit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `overflow_ni_vc3_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `overflow_ni_vc2_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `overflow_ni_vc1_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `overflow_ni_vc0_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `overflow_llp_debit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `overflow_llp_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `overflow_llp_debit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `overflow_llp_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_error_overflow_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 52 | `dam_ni_xmit_msg_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `dam_ni_xmit_msg_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `dam_ni_xmit_msg_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `dam_ni_xmit_msg_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `dam_iilb_xmit_msg_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `dam_iilb_xmit_msg_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `dam_iilb_xmit_msg_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `dam_iilb_xmit_msg_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `retry_timeout_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `lut_read_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `chiplet_nomatch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `ni_illegal_vc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `iilb_illegal_vc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `ni_fast_tail_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `iilb_fast_tail_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `ni_fast_tail_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `iilb_fast_tail_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `ni_fifo_credit_underflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `ni_fifo_credit_underflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `ni_fifo_credit_underflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `ni_fifo_credit_underflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `iilb_fifo_credit_underflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `iilb_fifo_credit_underflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `underflow_ni_vc3_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `underflow_ni_vc2_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `underflow_ni_vc1_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `underflow_ni_vc0_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `llp_deadlock_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `llp_deadlock_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `llp_deadlock_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `llp_deadlock_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_error_overflow_2_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 52 | `dam_ni_xmit_msg_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `dam_ni_xmit_msg_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `dam_ni_xmit_msg_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `dam_ni_xmit_msg_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `dam_iilb_xmit_msg_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `dam_iilb_xmit_msg_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `dam_iilb_xmit_msg_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `dam_iilb_xmit_msg_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `retry_timeout_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `lut_read_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `chiplet_nomatch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `ni_illegal_vc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `iilb_illegal_vc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `ni_fast_tail_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `iilb_fast_tail_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `ni_fast_tail_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `iilb_fast_tail_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `ni_fifo_credit_underflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `ni_fifo_credit_underflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `ni_fifo_credit_underflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `ni_fifo_credit_underflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `iilb_fifo_credit_underflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `iilb_fifo_credit_underflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `underflow_ni_vc3_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `underflow_ni_vc2_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `underflow_ni_vc1_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `underflow_ni_vc0_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `llp_deadlock_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `llp_deadlock_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `llp_deadlock_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `llp_deadlock_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_error_mask_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61 | `ni_tail_timeout_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `ni_tail_timeout_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59 | `ni_tail_timeout_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `ni_tail_timeout_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `iilb_tail_timeout_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `iilb_tail_timeout_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `iilb_tail_timeout_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `iilb_tail_timeout_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `ni_debitsaver_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `ni_debitsaver_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `ni_debitsaver_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `ni_debitsaver_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `ni_queue_cntr_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `ni_queue_cntr_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `ni_queue_cntr_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `ni_queue_cntr_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `ni_fast_tail_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `iilb_fast_tail_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `ni_fifo_credit_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `ni_fifo_credit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `ni_fifo_credit_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `ni_fifo_credit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `iilb_fifo_credit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `iilb_fifo_credit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `ni_debit_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `ni_debit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `ni_debit_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `ni_debit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `iilb_debit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `iilb_debit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `overflow_ni_vc3_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `overflow_ni_vc2_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `overflow_ni_vc1_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `overflow_ni_vc0_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `overflow_llp_debit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `overflow_llp_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `overflow_llp_debit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `overflow_llp_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_error_mask_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 52 | `dam_ni_xmit_msg_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `dam_ni_xmit_msg_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `dam_ni_xmit_msg_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `dam_ni_xmit_msg_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `dam_iilb_xmit_msg_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `dam_iilb_xmit_msg_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `dam_iilb_xmit_msg_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `dam_iilb_xmit_msg_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `retry_timeout_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `lut_read_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `chiplet_nomatch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `ni_illegal_vc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `iilb_illegal_vc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `ni_fast_tail_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `iilb_fast_tail_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `ni_fast_tail_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `iilb_fast_tail_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `ni_fifo_credit_underflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `ni_fifo_credit_underflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `ni_fifo_credit_underflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `ni_fifo_credit_underflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `iilb_fifo_credit_underflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `iilb_fifo_credit_underflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `underflow_ni_vc3_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `underflow_ni_vc2_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `underflow_ni_vc1_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `underflow_ni_vc0_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `llp_deadlock_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `llp_deadlock_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `llp_deadlock_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `llp_deadlock_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_first_error_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61 | `ni_tail_timeout_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `ni_tail_timeout_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59 | `ni_tail_timeout_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `ni_tail_timeout_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `iilb_tail_timeout_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `iilb_tail_timeout_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `iilb_tail_timeout_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `iilb_tail_timeout_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `ni_debitsaver_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `ni_debitsaver_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `ni_debitsaver_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `ni_debitsaver_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `ni_queue_cntr_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `ni_queue_cntr_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `ni_queue_cntr_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `ni_queue_cntr_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `ni_fast_tail_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `iilb_fast_tail_overflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `ni_fifo_credit_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `ni_fifo_credit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `ni_fifo_credit_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `ni_fifo_credit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `iilb_fifo_credit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `iilb_fifo_credit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `ni_debit_overflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `ni_debit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `ni_debit_overflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `ni_debit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `iilb_debit_overflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `iilb_debit_overflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `overflow_ni_vc3_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `overflow_ni_vc2_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `overflow_ni_vc1_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `overflow_ni_vc0_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `overflow_llp_debit3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `overflow_llp_debit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `overflow_llp_debit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `overflow_llp_debit0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_first_error_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 52 | `dam_ni_xmit_msg_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `dam_ni_xmit_msg_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `dam_ni_xmit_msg_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `dam_ni_xmit_msg_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `dam_iilb_xmit_msg_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `dam_iilb_xmit_msg_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `dam_iilb_xmit_msg_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `dam_iilb_xmit_msg_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `retry_timeout_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `lut_read_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `chiplet_nomatch` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `ni_illegal_vc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `iilb_illegal_vc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `ni_fast_tail_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `iilb_fast_tail_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `ni_fast_tail_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `iilb_fast_tail_underflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `ni_fifo_credit_underflow_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `ni_fifo_credit_underflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `ni_fifo_credit_underflow_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `ni_fifo_credit_underflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `iilb_fifo_credit_underflow_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `iilb_fifo_credit_underflow_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `underflow_ni_vc3_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `underflow_ni_vc2_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `underflow_ni_vc1_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `underflow_ni_vc0_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `llp_deadlock_vc3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `llp_deadlock_vc2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `llp_deadlock_vc1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `llp_deadlock_vc0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_error_detail_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `header` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ni1_error_detail_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `header` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `BIG_WINDOW_SIZE_BITS` | 0x1e | established | SGI Linux platform code, arch/ia64/include/asm/sn/addrs.h (TIO_BWIN_SIZE_BITS) | Big windows are 1 GiB; the window number is three bits above that. |
| `CE_PART_NUMBER` | 0xce00 | established | SGI Linux platform code, arch/ia64/include/asm/sn/tiocx.h and tioce.h (TIO_CE_ASIC_PARTNUM, TIOCE_PART_NUM) | Widget part number of the TIOCE, which can sit on the FPGA port's widget. |
| `CTALK_CHIPLET_SHIFT` | 0x26 | established | SGI Linux platform code, arch/ia64/include/asm/sn/addrs.h (CTALK_CID_SHFT, CTALK_CID_MASK 3) | Chiplet id position in a coretalk address, 2 bits. Node offset is bits 37:0. |
| `CTALK_NASID_SHIFT` | 0x28 | established | SGI Linux platform code, arch/ia64/include/asm/sn/addrs.h (CTALK_NASID_SHFT, CTALK_NASID_MASK 0x3fff) | NASID position in a coretalk address, 14 bits. |
| `ERROR_VECTOR` | 0x36 | established | SGI Linux platform code, arch/ia64/include/asm/sn/intr.h (SGI_TIO_ERROR) | Kernel interrupt vector of the TIO error interrupt, shared by every TIO. The handler's only action is a firmware call. |
| `ERROR_VECTOR_TIOCA` | 0x35 | established | SGI Linux platform code, arch/ia64/include/asm/sn/intr.h (SGI_TIOCA_ERROR) | Error vector of the TIOCA. |
| `ERROR_VECTOR_TIOCX` | 0x37 | established | SGI Linux platform code, arch/ia64/include/asm/sn/intr.h (SGI_TIOCX_ERROR) | Defined; no registration of it appears in the files read. |
| `FPGA_CORELET` | 0x3 | established | SGI Linux platform code, arch/ia64/include/asm/sn/tiocx.h (TIOCX_CORELET) | Widget (corelet) number of the FPGA port. |
| `INTR_VECTOR_SHIFT` | 0x38 | established | SGI Linux platform code, arch/ia64/include/asm/sn/tioce.h (INTR_VECTOR_SHFT) | Position of the kernel vector in a TIOCE interrupt destination word; the Crosstalk address supplied by firmware fills the low bits. |
| `KLTYPE_TIO` | 0x12 | established | SGI Linux platform code, arch/ia64/include/asm/sn/klconfig.h (KLTYPE_TIO) | Board type of a TIO in the klconfig list. |
| `SAL_HUB_ERROR_INTERRUPT` | 0x2000060 | established | SGI Linux platform code, arch/ia64/include/asm/sn/sn_sal.h (SN_SAL_HUB_ERROR_INTERRUPT) | Firmware call made by the TIO error handler; a nonzero result is fatal. |
| `SAL_IOIF_INTERRUPT` | 0x200004a | established | SGI Linux platform code, arch/ia64/include/asm/sn/sn_sal.h (SN_SAL_IOIF_INTERRUPT) | Firmware call that allocates (1), frees (2) or redirects (3) a bridge interrupt. |
| `SMALL_WINDOW_SIZE_BITS` | 0x1c | established | SGI Linux platform code, arch/ia64/include/asm/sn/addrs.h (TIO_SWIN_SIZE_BITS, TIO_SWIN_WIDGET_MASK) | Small windows are 256 MiB, one per widget, selected by two address bits, so a TIO has four small-window widgets (0 to 3). |
| `WIDGET_ID_OFFSET` | 0x0 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/sn/include/tio.h, arch/ia64/include/asm/sn/tiocx.h, arch/ia64/sn/kernel/tiocx.c, arch/ia64/sn/pci/pcibr/pcibr_dma.c | Every widget behind the TIO, including the FPGA port, has its identification word (revision 31:28, part 27:12, manufacturer 11:1) at offset 0 of its small window. |
