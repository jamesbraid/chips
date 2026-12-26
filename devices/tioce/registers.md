<!-- generated from devices/tioce/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 168aabf2921a08806f14d733b3885553e68f8ccbfc909e6fef849e10ef3079aa -->

# TIOCE (TIO PCI Express bridge), as SGI's Linux Altix platform code defines it

Names and offsets are the definitions of SGI's Linux Altix platform code (header and provider, v5.3). The TIOCE's own register specification is not held. The header gives no access direction and no reset value for any register; rows say what the provider does where it touches one. Bit layouts the header defines are fields of their registers. Where the header names a register with its masks (interrupt status and mask, error summary and mask, force interrupt, the upstream engine control, page map, pipe select and mask, PCIe control, gearbox configuration, downstream engine configuration) the fields are established; the same layout on a sibling register (an alias, say) is inferred and said so on the register. Constants keep the plain values (identifiers, address windows, enhanced configuration masks).

Unit `tioce`, macro prefix `TIOCE`.
Default source: SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `adm_id` | 0x0 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_dyn_credit_status` | 0x10 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_last_credit_status` | 0x18 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_credit_limit` | 0x20 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_force_credit` | 0x28 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_control` | 0x30 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_mmr_chn_timeout` | 0x38 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_ssp_ure_timeout` | 0x40 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_ssp_dre_timeout` | 0x48 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_ssp_debug_sel` | 0x50 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_int_status` | 0x58 | r | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_int_status_alias` | 0x60 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_int_mask` | 0x68 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_int_pending` | 0x70 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_force_int` | 0x78 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_ure_ups_buf_barrier_flush` | 0x80 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_int_dest` | 0x88 | unknown | 64 | 15 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_error_summary` | 0x100 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_error_summary_alias` | 0x108 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_error_mask` | 0x110 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_first_error` | 0x118 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_error_overflow` | 0x120 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_error_overflow_alias` | 0x128 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_tnum_error` | 0x140 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_mmr_err_detail` | 0x148 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_msg_sram_perr_detail` | 0x150 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_bap_sram_perr_detail` | 0x158 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_ce_sram_perr_detail` | 0x160 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_ce_credit_oflow_detail` | 0x168 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_tx_link_idle_max_timer` | 0x170 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_pcie_debug_sel` | 0x178 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_pcie_debug_sel_top` | 0x200 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_pcie_debug_lat_sel_lo_top` | 0x208 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_pcie_debug_lat_sel_hi_top` | 0x210 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_pcie_debug_trig_sel_top` | 0x218 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_pcie_debug_trig_lat_sel_lo_top` | 0x220 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_pcie_debug_trig_lat_sel_hi_top` | 0x228 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_pcie_trig_compare_top` | 0x230 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_pcie_trig_compare_en_top` | 0x238 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_ssp_debug_sel_top` | 0x240 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_ssp_debug_lat_sel_lo_top` | 0x248 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_ssp_debug_lat_sel_hi_top` | 0x250 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_ssp_debug_trig_sel_top` | 0x258 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_ssp_debug_trig_lat_sel_lo_top` | 0x260 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_ssp_debug_trig_lat_sel_hi_top` | 0x268 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_ssp_trig_compare_top` | 0x270 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_ssp_trig_compare_en_top` | 0x278 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_bap_ctrl` | 0x400 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `msg_buf_data63_0` | 0x800 | unknown | 64 | 35 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `msg_buf_data127_64` | 0xa00 | unknown | 64 | 35 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `msg_buf_parity` | 0xc00 | unknown | 64 | 35 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_lpu_id` | 0x2000 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_rst` | 0x2008 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_dbg_stat` | 0x2010 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_dbg_cfg` | 0x2018 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_ltssm_ctrl` | 0x2020 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_lk_stat` | 0x2028 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_int_and_stat` | 0x2040 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_int_mask` | 0x2048 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_lk_perf_cnt_sel` | 0x2100 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_lk_perf_cnt_ctrl` | 0x2110 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_lk_perf_cnt1` | 0x2120 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_lk_perf_cnt1_test` | 0x2128 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_lk_perf_cnt2` | 0x2130 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_lk_perf_cnt2_test` | 0x2138 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_lk_lyr_cfg` | 0x2200 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_lk_lyr_status` | 0x2208 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_lk_lyr_int_stat` | 0x2210 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_lk_ly_int_stat_test` | 0x2218 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_lk_ly_int_stat_mask` | 0x2220 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_fc_upd_ctl` | 0x2240 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_flw_ctl_upd_to_timer` | 0x2260 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_flw_ctl_upd_timer0` | 0x2268 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_flw_ctl_upd_timer1` | 0x2270 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_freq_nak_lat_thrsh` | 0x2400 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_ack_nak_lat_tmr` | 0x2408 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_rply_tmr_thr` | 0x2410 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_rply_tmr` | 0x2418 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_rply_num_stat` | 0x2420 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_rty_buf_max_addr` | 0x2428 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_rty_fifo_ptr` | 0x2430 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_rty_fifo_rd_wr_ptr` | 0x2438 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_rty_fifo_cred` | 0x2440 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_seq_cnt` | 0x2448 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_ack_sent_seq_num` | 0x2450 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_seq_cnt_fifo_max_addr` | 0x2458 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_seq_cnt_fifo_ptr` | 0x2460 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_seq_cnt_rd_wr_ptr` | 0x2468 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_tx_lk_ts_ctl` | 0x2470 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_mem_addr_ctl` | 0x2480 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_mem_d_ld0` | 0x2488 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_mem_d_ld1` | 0x2490 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_mem_d_ld2` | 0x2498 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_mem_d_ld3` | 0x24a0 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_mem_d_ld4` | 0x24a8 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_rty_d_cnt` | 0x24c0 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_seq_buf_cnt` | 0x24c8 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_seq_buf_bt_d` | 0x24d0 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_ack_lat_thr` | 0x24e0 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_nxt_rcv_seq_1_cntr` | 0x2500 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_unsp_dllp_rcvd` | 0x2508 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_rcv_lk_ts_ctl` | 0x2510 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_phy_lyr_cfg` | 0x2600 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_phy_lyr_int_stat` | 0x2610 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_phy_lyr_int_stat_test` | 0x2618 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_phy_lyr_int_mask` | 0x2620 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_rcv_phy_cfg` | 0x2680 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_rcv_phy_stat1` | 0x2688 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_rcv_phy_stat2` | 0x2690 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_rcv_phy_stat3` | 0x2698 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_rcv_phy_int_stat` | 0x26a0 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_rcv_phy_int_stat_test` | 0x26a8 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_rcv_phy_int_mask` | 0x26b0 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_tx_phy_cfg` | 0x2700 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_tx_phy_stat` | 0x2708 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_tx_phy_int_stat` | 0x2710 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_tx_phy_int_stat_test` | 0x2718 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_tx_phy_int_mask` | 0x2720 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_tx_phy_stat2` | 0x2728 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_ltssm_cfg1` | 0x2780 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_ltssm_cfg2` | 0x2788 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_ltssm_cfg3` | 0x2790 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_ltssm_cfg4` | 0x2798 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_ltssm_cfg5` | 0x27a0 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_ltssm_stat1` | 0x27a8 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_ltssm_stat2` | 0x27b0 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_ltssm_int_stat` | 0x27b8 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_ltssm_int_stat_test` | 0x27c0 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_ltssm_int_mask` | 0x27c8 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_ltssm_stat_wr_en` | 0x27d0 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_gb_cfg1` | 0x2800 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_gb_cfg2` | 0x2808 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_gb_cfg3` | 0x2810 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_gb_cfg4` | 0x2818 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_gb_stat` | 0x2820 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_gb_int_stat` | 0x2828 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_gb_int_stat_test` | 0x2830 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_gb_int_mask` | 0x2838 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_gb_pwr_dn1` | 0x2840 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `lsi_gb_pwr_dn2` | 0x2848 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `crm_debug_mux` | 0x4050 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `crm_ssp_err_cmd_wrd` | 0x4060 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `crm_ssp_err_addr` | 0x4068 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `crm_ssp_err_syn` | 0x4070 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `cxm_dyn_credit_status` | 0x5010 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `cxm_last_credit_status` | 0x5018 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `cxm_credit_limit` | 0x5020 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `cxm_force_credit` | 0x5028 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `cxm_disable_bypass` | 0x5030 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `cxm_debug_mux` | 0x5050 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dtl_dtdr_credit_limit` | 0x6000 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dtl_dtdr_credit_force` | 0x6008 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dtl_dyn_credit_status` | 0x6010 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dtl_dtl_last_credit_stat` | 0x6018 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dtl_dtl_ctrl` | 0x6020 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dtl_debug_sel` | 0x6050 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `utl_utl_ctrl` | 0x7000 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `utl_debug_sel` | 0x7008 | unknown | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_dyn_credit_status` | 0xb010 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_last_credit_status` | 0xb018 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_credit_limit` | 0xb020 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_control` | 0xb030 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_status` | 0xb038 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_debug_sel` | 0xb050 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_pcie_debug_sel` | 0xb058 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_ssp_err_cmd_wrd` | 0xb060 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_ssp_err_addr` | 0xb068 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_page_map` | 0xb070 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_dir_map` | 0xb078 | rw | 64 | 2 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_pipe_sel1` | 0xb088 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_pipe_mask1` | 0xb090 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_pipe_sel2` | 0xb098 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_pipe_mask2` | 0xb0a0 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_pcie1_credits_sent` | 0xb0a8 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_pcie1_credits_used` | 0xb0b0 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_pcie1_credit_limit` | 0xb0b8 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_pcie2_credits_sent` | 0xb0c0 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_pcie2_credits_used` | 0xb0c8 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_pcie2_credit_limit` | 0xb0d0 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_pcie_force_credit` | 0xb0d8 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_rd_tnum_val` | 0xb0e0 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_rd_tnum_rsp_rcvd` | 0xb0e8 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_rd_tnum_esent_timer` | 0xb0f0 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_rd_tnum_error` | 0xb0f8 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_rd_tnum_first_cl` | 0xb100 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_rd_tnum_link_buf` | 0xb108 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_wr_tnum_val` | 0xb110 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_sram_err_addr0` | 0xb118 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_sram_err_addr1` | 0xb120 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_sram_err_addr2` | 0xb128 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_sram_rd_addr0` | 0xb130 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_sram_rd_addr1` | 0xb138 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_sram_rd_addr2` | 0xb140 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_sram_wr_addr0` | 0xb148 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_sram_wr_addr1` | 0xb150 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_sram_wr_addr2` | 0xb158 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_buf_flush10` | 0xb160 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_buf_flush11` | 0xb168 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_buf_flush12` | 0xb170 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_buf_flush13` | 0xb178 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_buf_flush20` | 0xb180 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_buf_flush21` | 0xb188 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_buf_flush22` | 0xb190 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_buf_flush23` | 0xb198 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_pcie_control1` | 0xb1a0 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_pcie_control2` | 0xb1a8 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_maint_ups_dat1_data63_0` | 0xc000 | unknown | 64 | 512 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_maint_ups_dat1_data127_64` | 0xd000 | unknown | 64 | 512 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_maint_ups_dat1_parity` | 0xe000 | unknown | 64 | 512 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_maint_ups_hdr1_data63_0` | 0xf000 | unknown | 64 | 512 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_maint_ups_hdr1_data127_64` | 0x10000 | unknown | 64 | 512 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_maint_ups_hdr1_parity` | 0x11000 | unknown | 64 | 512 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_maint_ups_dat2_data63_0` | 0x12000 | unknown | 64 | 512 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_maint_ups_dat2_data127_64` | 0x13000 | unknown | 64 | 512 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_maint_ups_dat2_parity` | 0x14000 | unknown | 64 | 512 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_maint_ups_hdr2_data63_0` | 0x15000 | unknown | 64 | 512 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_maint_ups_hdr2_data127_64` | 0x16000 | unknown | 64 | 512 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_maint_ups_hdr2_parity` | 0x17000 | unknown | 64 | 512 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_maint_dns_dat_data63_0` | 0x18000 | unknown | 64 | 512 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_maint_dns_dat_data127_64` | 0x19000 | unknown | 64 | 512 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_maint_dns_dat_parity` | 0x1a000 | unknown | 64 | 512 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_maint_dns_hdr_data31_0` | 0x1b000 | unknown | 64 | 64 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_maint_dns_hdr_data95_32` | 0x1b200 | unknown | 64 | 64 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_maint_dns_hdr_parity` | 0x1b400 | unknown | 64 | 64 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_maint_rci_data41_0` | 0x1b600 | unknown | 64 | 64 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_maint_rci_data69_42` | 0x1b800 | unknown | 64 | 64 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_maint_rspq` | 0x1ba00 | unknown | 64 | 64 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_maint_bap_buf_data63_0` | 0x24000 | unknown | 64 | 258 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_maint_bap_buf_data127_64` | 0x24810 | unknown | 64 | 258 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `adm_maint_bap_buf_parity` | 0x25020 | unknown | 64 | 258 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_ate40` | 0x30000 | unknown | 64 | 4096 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `ure_ate3240` | 0x38000 | unknown | 64 | 2048 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_dyn_credit_status1` | 0x40010 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_dyn_credit_status2` | 0x40018 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_last_credit_status1` | 0x40020 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_last_credit_status2` | 0x40028 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_credit_limit1` | 0x40030 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_credit_limit2` | 0x40038 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_force_credit1` | 0x40040 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_force_credit2` | 0x40048 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_debug_mux1` | 0x40050 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_debug_mux2` | 0x40058 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_ssp_err_cmd_wrd` | 0x40060 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_ssp_err_addr` | 0x40068 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_comp_err_cmd_wrd` | 0x40070 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_comp_err_addr` | 0x40078 | rw | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_req_status` | 0x40080 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_config1` | 0x40088 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_config2` | 0x40090 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_config_req_status` | 0x40098 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_dyn_fifo` | 0x40100 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_last_fifo` | 0x40120 | unknown | 64 |  |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_maint_ds_head_q_data63_0` | 0x40200 | unknown | 64 | 32 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_maint_ds_head_q_data127_64` | 0x40300 | unknown | 64 | 32 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_maint_ds_head_q_parity` | 0x40400 | unknown | 64 | 32 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_maint_ds_data_q_data63_0` | 0x41000 | unknown | 64 | 256 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_maint_ds_data_q_data127_64` | 0x42000 | unknown | 64 | 256 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_maint_ds_data_q_parity` | 0x43000 | unknown | 64 | 256 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_maint_ure_us_rsp_q_data63_0` | 0x44000 | unknown | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_maint_ure_us_rsp_q_data127_64` | 0x44100 | unknown | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_maint_ure_us_rsp_q_parity` | 0x44200 | unknown | 64 | 8 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `dre_maint_us_wrt_rsp` | 0x44300 | unknown | 64 | 32 |  | unknown | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `hst_id_comp` | 0x4000000 | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `hst_cmd_comp` | 0x4000004 | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `hst_stat_comp` | 0x4000006 | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `hst_ccr_comp` | 0x4000008 | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `hst_cls_comp` | 0x400000c | unknown | 8 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `hst_htr_comp` | 0x400000e | unknown | 8 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_id_comp` | 0x4000800 | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_cmd_comp` | 0x4000804 | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_stat_comp` | 0x4000806 | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_ccr_comp` | 0x4000808 | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_cls_comp` | 0x400080c | unknown | 8 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_htr_comp` | 0x400080e | unknown | 8 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_bus_id_comp` | 0x4000818 | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_iolb_comp` | 0x400081c | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_secstat_comp` | 0x400081e | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_memlimit_comp` | 0x4000820 | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_pmemlimit_comp` | 0x4000824 | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_pmemubase_comp` | 0x4000828 | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_pmemulimit_comp` | 0x400082c | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_ioulb_comp` | 0x4000830 | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_cptr_comp` | 0x4000834 | unknown | 8 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_bctrl_comp` | 0x400083e | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_pcap_comp` | 0x4000840 | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_dcap_comp` | 0x4000844 | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_dcon_comp` | 0x4000848 | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_dstat_comp` | 0x400084a | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_lcap_comp` | 0x400084c | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_lcon_comp` | 0x4000850 | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_lstat_comp` | 0x4000852 | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_scap_comp` | 0x4000854 | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_scon_comp` | 0x4000858 | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_sstat_comp` | 0x400085a | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_rcon_comp` | 0x400085c | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb1_rstat_comp` | 0x4000860 | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_id_comp` | 0x4001000 | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_cmd_comp` | 0x4001004 | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_stat_comp` | 0x4001006 | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_ccr_comp` | 0x4001008 | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_cls_comp` | 0x400100c | unknown | 8 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_htr_comp` | 0x400100e | unknown | 8 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_bus_id_comp` | 0x4001018 | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_iolb_comp` | 0x400101c | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_secstat_comp` | 0x400101e | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_memlimit_comp` | 0x4001020 | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_pmemlimit_comp` | 0x4001024 | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_pmemubase_comp` | 0x4001028 | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_pmemulimit_comp` | 0x400102c | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_ioulb_comp` | 0x4001030 | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_cptr_comp` | 0x4001034 | unknown | 8 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_bctrl_comp` | 0x400103e | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_pcap_comp` | 0x4001040 | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_dcap_comp` | 0x4001044 | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_dcon_comp` | 0x4001048 | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_dstat_comp` | 0x400104a | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_lcap_comp` | 0x400104c | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_lcon_comp` | 0x4001050 | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_lstat_comp` | 0x4001052 | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_scap_comp` | 0x4001054 | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_scon_comp` | 0x4001058 | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_sstat_comp` | 0x400105a | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_rcon_comp` | 0x400105c | unknown | 16 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |
| `ppb2_rstat_comp` | 0x4001060 | unknown | 32 |  |  | unknown | established | hwr2perl register table tio_01_mmrs.pm; tio_01_mmrs.pm sha256 73c00d48fe637bcb76fa20387c629a18c637caaf235019c97bb52e13a1ec3a11 |

### Register `adm_id`

Widget identification word: part 0xce00, source id 1, revision A = 1 (header constants). Revision A needs the access workaround described on the unit page. Name and offset are the vendor header's definition (struct member ce_adm_id). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 35:28 | `rev_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:12 | `part_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:1 | `src_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `one` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_dyn_credit_status`

Name and offset are the vendor header's definition (struct member ce_adm_dyn_credit_status). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 22:20 | `dtl2_bap_credits_rcvd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `dtl1_bap_credits_rcvd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `cxm_rsp_credits_rcvd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `cxm_req_credits_rcvd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `dre_req_credit_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `ure_msg_credits_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_last_credit_status`

Name and offset are the vendor header's definition (struct member ce_adm_last_credit_status). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 22:20 | `dtl2_bap_credits_rcvd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `dtl1_bap_credits_rcvd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `cxm_rsp_credits_rcvd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `cxm_req_credits_rcvd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `dre_req_credits_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `ure_msg_credits_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_credit_limit`

Name and offset are the vendor header's definition (struct member ce_adm_credit_limit). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:20 | `dtl2_credit_rcvd_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:16 | `dtl1_credit_rcvd_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `cxm_rsp_credit_rcvd_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `cxm_req_credit_rcvd_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `dre_credit_send_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `ure_credit_send_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_force_credit`

Name and offset are the vendor header's definition (struct member ce_adm_force_credit). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `ure_force_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `dre_force_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_control`

Name and offset are the vendor header's definition (struct member ce_adm_control). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2 | `pcie_hst_brg_acc_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `bap_buf_par_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `msg_buf_par_disable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_mmr_chn_timeout`

Name and offset are the vendor header's definition (struct member ce_adm_mmr_chn_timeout). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `mmr_chn_timeout_period` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_ssp_ure_timeout`

Name and offset are the vendor header's definition (struct member ce_adm_ssp_ure_timeout). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 36:24 | `ure_ssp_timeout_period` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:0 | `ure_ssp_timeout_prescale` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_ssp_dre_timeout`

Name and offset are the vendor header's definition (struct member ce_adm_ssp_dre_timeout). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 36:24 | `dre_ssp_timeout_period` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:0 | `dre_ssp_timeout_prescale` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_ssp_debug_sel`

Name and offset are the vendor header's definition (struct member ce_adm_ssp_debug_sel). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `debug_nib7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `debug_port7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `debug_nib6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `debug_port6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `debug_nib5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `debug_port5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `debug_nib4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `debug_port4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `debug_nib3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `debug_port3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `debug_nib2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `debug_port2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `debug_nib1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `debug_port1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `debug_nib0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `debug_port0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_int_status`

Interrupt status. Bit n is the interrupt source named by the header (error, link 1 and 2 errors, PCIe error, hot-plug events per port, INTA to INTD of each port, message slots 0 to 3, power-management events). The provider reads it on revision A before forcing an interrupt. Name and offset are the vendor header's definition (struct member ce_adm_int_status). The header gives no access direction or reset value; access r: the provider only reads it (to test a source before forcing an interrupt); every write goes through the alias register (the linux-5.3 provider), so a write to this address is not shown. Field layout: the header defines the bit position of every source. Bit 14 is also named as the first message slot. Bits 18 to 21 and above 23 have no definition.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23 | `port2_pm_pme_msg` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 22 | `port1_pm_pme_msg` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 21:18 | `pcie_msg_slot_perr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `pcie_msg_slot_3` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 16 | `pcie_msg_slot_2` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 15 | `pcie_msg_slot_1` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 14 | `pcie_msg_slot_0` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 13 | `port2_intd` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 12 | `port2_intc` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 11 | `port2_intb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 10 | `port2_inta` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 9 | `port1_intd` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 8 | `port1_intc` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 7 | `port1_intb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 6 | `port1_inta` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 5 | `port2_hotplug_event` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 4 | `port1_hotplug_event` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 3 | `pcie_error` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 2 | `lsi2_ip_error` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 1 | `lsi1_ip_error` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 0 | `ce_error` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |

### Register `adm_int_status_alias`

Interrupt status alias. The provider sets every bit through it at attach to clear transients (the alias is the write path to clear; role from that use). Name and offset are the vendor header's definition (struct member ce_adm_int_status_alias). The header gives no access direction or reset value; access is recorded as unknown. Field layout is inferred: the header gives positions only for the status and mask registers. The provider writes all ones here at attach, after a load and OR, to clear stale interrupts, which reads as a write-to-clear alias of the status word (inferred from the provider comment, not stated by the header).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23 | `port2_pm_pme_msg` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 22 | `port1_pm_pme_msg` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 17 | `pcie_msg_slot_3` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 16 | `pcie_msg_slot_2` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 15 | `pcie_msg_slot_1` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 14 | `pcie_msg_slot_0` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 13 | `port2_intd` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 12 | `port2_intc` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 11 | `port2_intb` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 10 | `port2_inta` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 9 | `port1_intd` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 8 | `port1_intc` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 7 | `port1_intb` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 6 | `port1_inta` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 5 | `port2_hotplug_event` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 4 | `port1_hotplug_event` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 3 | `pcie_error` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 2 | `lsi2_ip_error` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 1 | `lsi1_ip_error` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 0 | `ce_error` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |

### Register `adm_int_mask`

Interrupt mask. The provider sets a source bit, writes its destination, then clears the bit, so a set bit blocks the source while the destination is rewritten. Name and offset are the vendor header's definition (struct member ce_adm_int_mask). The header gives no access direction or reset value; access rw: the provider reads the register, sets or clears one bit and writes it back (the linux-5.3 provider). Field layout: the header defines these positions for the mask and the status register alike. The provider sets a bit before retargeting a source and clears it afterwards.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23 | `port2_pm_pme_msg` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 22 | `port1_pm_pme_msg` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 17 | `pcie_msg_slot_3` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 16 | `pcie_msg_slot_2` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 15 | `pcie_msg_slot_1` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 14 | `pcie_msg_slot_0` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 13 | `port2_intd` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 12 | `port2_intc` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 11 | `port2_intb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 10 | `port2_inta` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 9 | `port1_intd` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 8 | `port1_intc` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 7 | `port1_intb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 6 | `port1_inta` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 5 | `port2_hotplug_event` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 4 | `port1_hotplug_event` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 3 | `pcie_error` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 2 | `lsi2_ip_error` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 1 | `lsi1_ip_error` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 0 | `ce_error` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |

### Register `adm_int_pending`

Name and offset are the vendor header's definition (struct member ce_adm_int_pending). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23 | `port2_pm_pme_msg` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `port1_pm_pme_msg` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `pcie_msg` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `pcie_port2_dev_d` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `pcie_port2_dev_c` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `pcie_port2_dev_b` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `pcie_port2_dev_a` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `pcie_port1_dev_d` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `pcie_port1_dev_c` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `pcie_port1_dev_b` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `pcie_port1_dev_a` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `port2_hotplug_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `port1_hotplug_event` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `pcie_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `lsi2_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `lsi1_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ce_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_force_int`

Force interrupt. Bits 0 to 7 force INTA to INTD of port 1 then port 2; bit 8 forces always. The bit numbering differs from the status register, and the provider maps explicitly. Revision A does not use it (workaround). Name and offset are the vendor header's definition (struct member ce_adm_force_int). The header gives no access direction or reset value; access is recorded as unknown. Field layout from the header: bits 0 to 7 are the four interrupt pins of each port, bit 8 forces unconditionally. These positions differ from the status register, and the provider maps between them explicitly.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8 | `always` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 7 | `port2_intd` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 6 | `port2_intc` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 5 | `port2_intb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 4 | `port2_inta` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 3 | `port1_intd` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 2 | `port1_intc` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 1 | `port1_intb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 0 | `port1_inta` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |

### Register `adm_ure_ups_buf_barrier_flush`

Name and offset are the vendor header's definition (struct member ce_adm_ure_ups_buf_barrier_flush). The header gives no access direction or reset value; access is recorded as unknown. Field layout: the header gives only the shift of each of eight selectors (one per pipe of each port), spaced four bits apart. The four-bit width is inferred from the spacing. The provider never touches it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `port2_pipe3` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 27:24 | `port2_pipe2` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 23:20 | `port2_pipe1` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 19:16 | `port2_pipe0` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 15:12 | `port1_pipe3` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 11:8 | `port1_pipe2` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 7:4 | `port1_pipe1` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 3:0 | `port1_pipe0` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |

### Register `adm_int_dest`

Interrupt destination, one per source (the header declares fifteen). The provider writes the kernel vector in bits 63:56 (shift INTR_VECTOR_SHFT) ORed with the destination coretalk address of the target CPU, indexed by interrupt source bit. Name and offset are the vendor header's definition (struct member ce_adm_int_dest). The header gives no access direction or reset value; access is recorded as unknown. The vector field is inferred: the header gives only the shift 56 and the provider ORs the vector over the destination address; bit 63 as the top is the end of the word, not a header fact. The extent of the address part is unknown.

Array of 15 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:56 | `vector` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 53:3 | `int_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_error_summary`

Name and offset are the vendor header's definition (struct member ce_adm_error_summary). The header gives no access direction or reset value; access is recorded as unknown. Field layout from the header: one bit per error source, bits 0 to 61.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61 | `port2_pcie_fat_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 60 | `port2_pcie_nfat_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 59 | `port2_pcie_cor_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 58 | `port1_pcie_fat_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 57 | `port1_pcie_nfat_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 56 | `port1_pcie_cor_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 55 | `dtl2_posted_d_cred_max_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 54 | `dtl2_posted_hd_cred_max_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 53 | `dtl2_nposted_d_cred_max_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 52 | `dtl2_nposted_hd_cred_max_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 51 | `dtl2_comp_d_cred_max_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 50 | `dtl2_comp_hd_cred_max_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 49 | `dtl2_inf_nposted_cred_updt_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 48 | `dtl2_inf_posted_cred_updt_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 47 | `dtl2_inf_compl_cred_updt_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 46 | `dtl2_min_pdata_credit_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 45 | `dtl1_posted_d_cred_max_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 44 | `dtl1_posted_hd_cred_max_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 43 | `dtl1_nposted_d_cred_max_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 42 | `dtl1_nposted_hd_cred_max_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 41 | `dtl1_comp_d_cred_max_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 40 | `dtl1_comp_hd_cred_max_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 39 | `dtl1_inf_nposted_cred_updt_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 38 | `dtl1_inf_posted_cred_updt_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 37 | `dtl1_inf_compl_cred_updt_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 36 | `dtl1_min_pdata_credit_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 35 | `adm_sram_pe` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 34 | `adm_credit_oflow` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 33 | `mmr_addr_error` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 32 | `mmr_access_error` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 31 | `adm_ssp_req_timeout` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 30 | `adm_ssp_rsp_unexp` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 29 | `ure_sram_pe` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 28 | `ure_credit_oflow` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 27 | `ure_ate40_page_fault` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 26 | `ure_ate3240_page_fault` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 25 | `ure_ssp_rd_req_timeout` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 24 | `ure_ssp_wr_req_timeout` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 23 | `ure_ssp_rsp_unexp` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 22 | `ssp_rsp_sideband` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 21 | `ssp_rsp_short` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 20 | `ssp_rsp_long` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 19 | `ssp_rsp_invalid` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 18 | `dre_sram_pe` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 17 | `dre_credit_oflow` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 16 | `pcie_err_compl` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 15 | `pcie_unexp_compl` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 14 | `pcie_compl_timeout` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 13 | `ssp_req_bad_be` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 12 | `ssp_req_addr_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 11 | `ssp_req_sideband` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 10 | `ssp_req_short` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 9 | `ssp_req_oflow` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 8 | `ssp_req_long` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 7 | `dre_ssp_req_inval` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 6 | `cxm_credit_oflow` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 5 | `ssp_mbe` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 4 | `ssp_sbe` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 3 | `ssp_protocol_error` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 2 | `ssp_rsp_header` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 1 | `ssp_req_header` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 0 | `crm_ssp_req_invalid` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |

### Register `adm_error_summary_alias`

Error summary alias. The provider sets every bit through it at attach to clear transient errors. Name and offset are the vendor header's definition (struct member ce_adm_error_summary_alias). The header gives no access direction or reset value; access is recorded as unknown. Field layout is inferred: the header assigns bits to the summary and mask registers only. The provider writes all ones here at attach with the same clear-transient-errors intent as the status alias; the one-bit-per-source layout is carried over from the summary by that role, not stated.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61 | `port2_pcie_fat_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 60 | `port2_pcie_nfat_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 59 | `port2_pcie_cor_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 58 | `port1_pcie_fat_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 57 | `port1_pcie_nfat_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 56 | `port1_pcie_cor_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 55 | `dtl2_posted_d_cred_max_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 54 | `dtl2_posted_hd_cred_max_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 53 | `dtl2_nposted_d_cred_max_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 52 | `dtl2_nposted_hd_cred_max_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 51 | `dtl2_comp_d_cred_max_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 50 | `dtl2_comp_hd_cred_max_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 49 | `dtl2_inf_nposted_cred_updt_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 48 | `dtl2_inf_posted_cred_updt_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 47 | `dtl2_inf_compl_cred_updt_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 46 | `dtl2_min_pdata_credit_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 45 | `dtl1_posted_d_cred_max_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 44 | `dtl1_posted_hd_cred_max_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 43 | `dtl1_nposted_d_cred_max_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 42 | `dtl1_nposted_hd_cred_max_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 41 | `dtl1_comp_d_cred_max_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 40 | `dtl1_comp_hd_cred_max_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 39 | `dtl1_inf_nposted_cred_updt_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 38 | `dtl1_inf_posted_cred_updt_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 37 | `dtl1_inf_compl_cred_updt_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 36 | `dtl1_min_pdata_credit_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 35 | `adm_sram_pe` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 34 | `adm_credit_oflow` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 33 | `mmr_addr_error` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 32 | `mmr_access_error` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 31 | `adm_ssp_req_timeout` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 30 | `adm_ssp_rsp_unexp` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 29 | `ure_sram_pe` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 28 | `ure_credit_oflow` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 27 | `ure_ate40_page_fault` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 26 | `ure_ate3240_page_fault` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 25 | `ure_ssp_rd_req_timeout` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 24 | `ure_ssp_wr_req_timeout` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 23 | `ure_ssp_rsp_unexp` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 22 | `ssp_rsp_sideband` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 21 | `ssp_rsp_short` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 20 | `ssp_rsp_long` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 19 | `ssp_rsp_invalid` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 18 | `dre_sram_pe` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 17 | `dre_credit_oflow` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 16 | `pcie_err_compl` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 15 | `pcie_unexp_compl` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 14 | `pcie_compl_timeout` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 13 | `ssp_req_bad_be` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 12 | `ssp_req_addr_err` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 11 | `ssp_req_sideband` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 10 | `ssp_req_short` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 9 | `ssp_req_oflow` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 8 | `ssp_req_long` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 7 | `dre_ssp_req_inval` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 6 | `cxm_credit_oflow` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 5 | `ssp_mbe` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 4 | `ssp_sbe` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 3 | `ssp_protocol_error` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 2 | `ssp_rsp_header` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 1 | `ssp_req_header` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 0 | `crm_ssp_req_invalid` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |

### Register `adm_error_mask`

Name and offset are the vendor header's definition (struct member ce_adm_error_mask). The header gives no access direction or reset value; access is recorded as unknown. Field layout from the header: same bit assignment as the summary register. The header does not say whether a set bit enables or masks the source (unknown).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61 | `port2_pcie_fat_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 60 | `port2_pcie_nfat_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 59 | `port2_pcie_cor_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 58 | `port1_pcie_fat_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 57 | `port1_pcie_nfat_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 56 | `port1_pcie_cor_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 55 | `dtl2_posted_d_cred_max_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 54 | `dtl2_posted_hd_cred_max_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 53 | `dtl2_nposted_d_cred_max_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 52 | `dtl2_nposted_hd_cred_max_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 51 | `dtl2_comp_d_cred_max_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 50 | `dtl2_comp_hd_cred_max_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 49 | `dtl2_inf_nposted_cred_updt_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 48 | `dtl2_inf_posted_cred_updt_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 47 | `dtl2_inf_compl_cred_updt_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 46 | `dtl2_min_pdata_credit_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 45 | `dtl1_posted_d_cred_max_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 44 | `dtl1_posted_hd_cred_max_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 43 | `dtl1_nposted_d_cred_max_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 42 | `dtl1_nposted_hd_cred_max_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 41 | `dtl1_comp_d_cred_max_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 40 | `dtl1_comp_hd_cred_max_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 39 | `dtl1_inf_nposted_cred_updt_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 38 | `dtl1_inf_posted_cred_updt_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 37 | `dtl1_inf_compl_cred_updt_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 36 | `dtl1_min_pdata_credit_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 35 | `adm_sram_pe` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 34 | `adm_credit_oflow` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 33 | `mmr_addr_error` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 32 | `mmr_access_error` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 31 | `adm_ssp_req_timeout` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 30 | `adm_ssp_rsp_unexp` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 29 | `ure_sram_pe` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 28 | `ure_credit_oflow` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 27 | `ure_ate40_page_fault` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 26 | `ure_ate3240_page_fault` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 25 | `ure_ssp_rd_req_timeout` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 24 | `ure_ssp_wr_req_timeout` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 23 | `ure_ssp_rsp_unexp` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 22 | `ssp_rsp_sideband` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 21 | `ssp_rsp_short` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 20 | `ssp_rsp_long` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 19 | `ssp_rsp_invalid` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 18 | `dre_sram_pe` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 17 | `dre_credit_oflow` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 16 | `pcie_err_compl` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 15 | `pcie_unexp_compl` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 14 | `pcie_compl_timeout` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 13 | `ssp_req_bad_be` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 12 | `ssp_req_addr_err` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 11 | `ssp_req_sideband` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 10 | `ssp_req_short` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 9 | `ssp_req_oflow` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 8 | `ssp_req_long` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 7 | `dre_ssp_req_inval` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 6 | `cxm_credit_oflow` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 5 | `ssp_mbe` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 4 | `ssp_sbe` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 3 | `ssp_protocol_error` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 2 | `ssp_rsp_header` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 1 | `ssp_req_header` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 0 | `crm_ssp_req_invalid` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |

### Register `adm_first_error`

Name and offset are the vendor header's definition (struct member ce_adm_first_error). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61 | `port2_pcie_fat_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `port2_pcie_nfat_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59 | `port2_pcie_cor_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `port1_pcie_fat_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57 | `port1_pcie_nfat_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 56 | `port1_pcie_cor_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55 | `dtl2_posted_d_cred_max_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54 | `dtl2_posted_hd_cred_max_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53 | `dtl2_nposted_d_cred_max_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 52 | `dtl2_nposted_hd_cred_max_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `dtl2_comp_d_cred_max_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `dtl2_comp_hd_cred_max_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `dtl2_inf_nposted_cred_updt_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `dtl2_inf_posted_cred_updt_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `dtl2_inf_compl_cred_updt_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `dtl2_min_pdata_credit_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `dtl1_posted_d_cred_max_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `dtl1_posted_hd_cred_max_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `dtl1_nposted_d_cred_max_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `dtl1_nposted_hd_cred_max_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `dtl1_comp_d_cred_max_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `dtl1_comp_hd_cred_max_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `dtl1_inf_nposted_cred_updt_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `dtl1_inf_posted_cred_updt_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `dtl1_inf_compl_cred_updt_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `dtl1_min_pdata_credit_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `adm_sram_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `adm_credit_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `mmr_addr_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `mmr_access_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `adm_ssp_req_timeout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `adm_ssp_rsp_unexp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `ure_sram_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `ure_credit_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `ure_ate40_page_fault` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `ure_ate3240_page_fault` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `ure_ssp_rd_req_timeout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `ure_ssp_wr_req_timeout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `ure_ssp_rsp_unexp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `ssp_rsp_sideband` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `ssp_rsp_short` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `ssp_rsp_long` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `ssp_rsp_invalid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `dre_sram_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `dre_credit_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `pcie_err_compl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `pcie_unexp_compl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `pcie_compl_timeout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `ssp_req_bad_be` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `ssp_req_addr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `ssp_req_sideband` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `ssp_req_short` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `ssp_req_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `ssp_req_long` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `dre_ssp_req_inval` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `cxm_credit_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `ssp_mbe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `ssp_sbe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `ssp_protocol_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `ssp_rsp_header` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `ssp_req_header` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `crm_ssp_req_invalid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_error_overflow`

Name and offset are the vendor header's definition (struct member ce_adm_error_overflow). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61 | `port2_pcie_fat_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60 | `port2_pcie_nfat_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 59 | `port2_pcie_cor_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58 | `port1_pcie_fat_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 57 | `port1_pcie_nfat_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 56 | `port1_pcie_cor_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55 | `dtl2_posted_d_cred_max_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54 | `dtl2_posted_hd_cred_max_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53 | `dtl2_nposted_d_cred_max_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 52 | `dtl2_nposted_hd_cred_max_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51 | `dtl2_comp_d_cred_max_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50 | `dtl2_comp_hd_cred_max_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 49 | `dtl2_inf_nposted_cred_updt_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 48 | `dtl2_inf_posted_cred_updt_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `dtl2_inf_compl_cred_updt_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `dtl2_min_pdata_credit_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45 | `dtl1_posted_d_cred_max_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 44 | `dtl1_posted_hd_cred_max_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `dtl1_nposted_d_cred_max_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `dtl1_nposted_hd_cred_max_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41 | `dtl1_comp_d_cred_max_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 40 | `dtl1_comp_hd_cred_max_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39 | `dtl1_inf_nposted_cred_updt_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38 | `dtl1_inf_posted_cred_updt_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37 | `dtl1_inf_compl_cred_updt_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36 | `dtl1_min_pdata_credit_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `adm_sram_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `adm_credit_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `mmr_addr_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `mmr_access_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31 | `adm_ssp_req_timeout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `adm_ssp_rsp_unexp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `ure_sram_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `ure_credit_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `ure_ate40_page_fault` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `ure_ate3240_page_fault` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `ure_ssp_rd_req_timeout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `ure_ssp_wr_req_timeout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `ure_ssp_rsp_unexp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `ssp_rsp_sideband` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `ssp_rsp_short` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `ssp_rsp_long` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `ssp_rsp_invalid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `dre_sram_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `dre_credit_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `pcie_err_compl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `pcie_unexp_compl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `pcie_compl_timeout` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `ssp_req_bad_be` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `ssp_req_addr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `ssp_req_sideband` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `ssp_req_short` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `ssp_req_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `ssp_req_long` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `dre_ssp_req_inval` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `cxm_credit_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `ssp_mbe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `ssp_sbe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `ssp_protocol_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `ssp_rsp_header` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `ssp_req_header` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `crm_ssp_req_invalid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_error_overflow_alias`

Name and offset are the vendor header's definition (struct member ce_adm_error_overflow_alias). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_tnum_error`

Name and offset are the vendor header's definition (struct member ce_adm_tnum_error). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:8 | `adm_unexp_tnum_val` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `adm_tnumto_val` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_mmr_err_detail`

Name and offset are the vendor header's definition (struct member ce_adm_mmr_err_detail). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 36 | `mmr_req_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 35 | `mmr_addr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34 | `mmr_be_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 33 | `mmr_rsp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32 | `mmr_wr_req` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:3 | `mmr_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_msg_sram_perr_detail`

Name and offset are the vendor header's definition (struct member ce_adm_msg_sram_perr_detail). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5:0 | `msg_sram_perr_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_bap_sram_perr_detail`

Name and offset are the vendor header's definition (struct member ce_adm_bap_sram_perr_detail). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `bap_sram_perr_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_ce_sram_perr_detail`

Name and offset are the vendor header's definition (struct member ce_adm_ce_sram_perr_detail). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `adm_bap_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `adm_msg_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `ure_dns_db_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `ure_dns_hb_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `ure_rspq_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `ure_rci_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `ure_ate40_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `ure_ate3240_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `ure_ups_db1_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `ure_ups_db0_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `ure_ups_hb1_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `ure_ups_hb0_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `dre_usrsp_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `dre_uswrt_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `dre_dsdata_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `dre_dshead_pe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_ce_credit_oflow_detail`

Name and offset are the vendor header's definition (struct member ce_adm_ce_credit_oflow_detail). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `adm_dtl2_credit_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `adm_dtl1_credit_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `adm_cxm_req_credit_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `adm_cxm_rsp_credit_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `ure_dtl2_credit_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `ure_dtl1_credit_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `ure_cxm_credit_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `ure_dre_credit_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `ure_adm_credit_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `dre_rsp_err_credit_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `dre_dtl2_credit_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `dre_dtl1_credit_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `dre_cxm_credit_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `dre_adm_credit_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `cxm_ssp_rsp_credit_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `cxm_ssp_req_credit_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_tx_link_idle_max_timer`

Name and offset are the vendor header's definition (struct member ce_adm_tx_link_idle_max_timer). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 26:16 | `port2_tx_link_idle_max_time` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:0 | `port1_tx_link_idle_max_time` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_pcie_debug_sel`

Name and offset are the vendor header's definition (struct member ce_adm_pcie_debug_sel). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `debug_nib7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `debug_port7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `debug_nib6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `debug_port6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `debug_nib5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `debug_port5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `debug_nib4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `debug_port4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `debug_nib3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `debug_port3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `debug_nib2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `debug_port2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `debug_nib1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `debug_port1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `debug_nib0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `debug_port0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_pcie_debug_sel_top`

Name and offset are the vendor header's definition (struct member ce_adm_pcie_debug_sel_top). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30:28 | `debug_port7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `debug_port6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `debug_port5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `debug_port4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `debug_port3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `debug_port2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `debug_port1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `debug_port0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_pcie_debug_lat_sel_lo_top`

Name and offset are the vendor header's definition (struct member ce_adm_pcie_debug_lat_sel_lo_top). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `debug_lat_sel_15` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `debug_lat_sel_14` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `debug_lat_sel_13` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `debug_lat_sel_12` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `debug_lat_sel_11` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `debug_lat_sel_10` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `debug_lat_sel_9` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `debug_lat_sel_8` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `debug_lat_sel_7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `debug_lat_sel_6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `debug_lat_sel_5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `debug_lat_sel_4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `debug_lat_sel_3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `debug_lat_sel_2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `debug_lat_sel_1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `debug_lat_sel_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_pcie_debug_lat_sel_hi_top`

Name and offset are the vendor header's definition (struct member ce_adm_pcie_debug_lat_sel_hi_top). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `debug_lat_sel_31` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `debug_lat_sel_30` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `debug_lat_sel_29` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `debug_lat_sel_28` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `debug_lat_sel_27` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `debug_lat_sel_26` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `debug_lat_sel_25` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `debug_lat_sel_24` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `debug_lat_sel_23` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `debug_lat_sel_22` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `debug_lat_sel_21` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `debug_lat_sel_20` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `debug_lat_sel_19` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `debug_lat_sel_18` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `debug_lat_sel_17` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `debug_lat_sel_16` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_pcie_debug_trig_sel_top`

Name and offset are the vendor header's definition (struct member ce_adm_pcie_debug_trig_sel_top). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `debug_trig_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `debug_trig_port7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `debug_trig_port6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `debug_trig_port5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `debug_trig_port4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `debug_trig_port3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `debug_trig_port2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `debug_trig_port0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_pcie_debug_trig_lat_sel_lo_top`

Name and offset are the vendor header's definition (struct member ce_adm_pcie_debug_trig_lat_sel_lo_top). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `debug_trig_lat_sel_15` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `debug_trig_lat_sel_14` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `debug_trig_lat_sel_13` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `debug_trig_lat_sel_12` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `debug_trig_lat_sel_11` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `debug_trig_lat_sel_10` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `debug_trig_lat_sel_9` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `debug_trig_lat_sel_8` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `debug_trig_lat_sel_7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `debug_trig_lat_sel_6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `debug_trig_lat_sel_5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `debug_trig_lat_sel_4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `debug_trig_lat_sel_3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `debug_trig_lat_sel_2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `debug_trig_lat_sel_1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `debug_trig_lat_sel_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_pcie_debug_trig_lat_sel_hi_top`

Name and offset are the vendor header's definition (struct member ce_adm_pcie_debug_trig_lat_sel_hi_top). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `debug_trig_lat_sel_31` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `debug_trig_lat_sel_30` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `debug_trig_lat_sel_29` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `debug_trig_lat_sel_28` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `debug_trig_lat_sel_27` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `debug_trig_lat_sel_26` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `debug_trig_lat_sel_25` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `debug_trig_lat_sel_24` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `debug_trig_lat_sel_23` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `debug_trig_lat_sel_22` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `debug_trig_lat_sel_21` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `debug_trig_lat_sel_20` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `debug_trig_lat_sel_19` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `debug_trig_lat_sel_18` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `debug_trig_lat_sel_17` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `debug_trig_lat_sel_16` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_pcie_trig_compare_top`

Name and offset are the vendor header's definition (struct member ce_adm_pcie_trig_compare_top). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `debug_trig_cmp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_pcie_trig_compare_en_top`

Name and offset are the vendor header's definition (struct member ce_adm_pcie_trig_compare_en_top). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `debug_trig_cmp_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_ssp_debug_sel_top`

Name and offset are the vendor header's definition (struct member ce_adm_ssp_debug_sel_top). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30:28 | `debug_port7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `debug_port6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `debug_port5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `debug_port4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `debug_port3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `debug_port2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `debug_port1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `debug_port0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_ssp_debug_lat_sel_lo_top`

Name and offset are the vendor header's definition (struct member ce_adm_ssp_debug_lat_sel_lo_top). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `debug_lat_sel_15` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `debug_lat_sel_14` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `debug_lat_sel_13` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `debug_lat_sel_12` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `debug_lat_sel_11` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `debug_lat_sel_10` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `debug_lat_sel_9` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `debug_lat_sel_8` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `debug_lat_sel_7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `debug_lat_sel_6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `debug_lat_sel_5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `debug_lat_sel_4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `debug_lat_sel_3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `debug_lat_sel_2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `debug_lat_sel_1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `debug_lat_sel_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_ssp_debug_lat_sel_hi_top`

Name and offset are the vendor header's definition (struct member ce_adm_ssp_debug_lat_sel_hi_top). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `debug_lat_sel_31` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `debug_lat_sel_30` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `debug_lat_sel_29` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `debug_lat_sel_28` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `debug_lat_sel_27` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `debug_lat_sel_26` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `debug_lat_sel_25` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `debug_lat_sel_24` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `debug_lat_sel_23` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `debug_lat_sel_22` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `debug_lat_sel_21` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `debug_lat_sel_20` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `debug_lat_sel_19` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `debug_lat_sel_18` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `debug_lat_sel_17` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `debug_lat_sel_16` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_ssp_debug_trig_sel_top`

Name and offset are the vendor header's definition (struct member ce_adm_ssp_debug_trig_sel_top). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `debug_trig_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `debug_trig_port7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `debug_trig_port6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `debug_trig_port5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `debug_trig_port4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `debug_trig_port3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `debug_trig_port2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `debug_trig_port1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `debug_trig_port0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_ssp_debug_trig_lat_sel_lo_top`

Name and offset are the vendor header's definition (struct member ce_adm_ssp_debug_trig_lat_sel_lo_top). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `debug_trig_lat_sel_15` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `debug_trig_lat_sel_14` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `debug_trig_lat_sel_13` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `debug_trig_lat_sel_12` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `debug_trig_lat_sel_11` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `debug_trig_lat_sel_10` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `debug_trig_lat_sel_9` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `debug_trig_lat_sel_8` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `debug_trig_lat_sel_7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `debug_trig_lat_sel_6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `debug_trig_lat_sel_5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `debug_trig_lat_sel_4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `debug_trig_lat_sel_3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `debug_trig_lat_sel_2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `debug_trig_lat_sel_1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `debug_trig_lat_sel_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_ssp_debug_trig_lat_sel_hi_top`

Name and offset are the vendor header's definition (struct member ce_adm_ssp_debug_trig_lat_sel_hi_top). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `debug_trig_lat_sel_31` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `debug_trig_lat_sel_30` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `debug_trig_lat_sel_29` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `debug_trig_lat_sel_28` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `debug_trig_lat_sel_27` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `debug_trig_lat_sel_26` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `debug_trig_lat_sel_25` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `debug_trig_lat_sel_24` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `debug_trig_lat_sel_23` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `debug_trig_lat_sel_22` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `debug_trig_lat_sel_21` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `debug_trig_lat_sel_20` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `debug_trig_lat_sel_19` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `debug_trig_lat_sel_18` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `debug_trig_lat_sel_17` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `debug_trig_lat_sel_16` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_ssp_trig_compare_top`

Name and offset are the vendor header's definition (struct member ce_adm_ssp_trig_compare_top). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `debug_trig_cmp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_ssp_trig_compare_en_top`

Name and offset are the vendor header's definition (struct member ce_adm_ssp_trig_compare_en_top). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `debug_trig_cmp_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_bap_ctrl`

Name and offset are the vendor header's definition (struct member ce_adm_bap_ctrl). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `busy` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `send` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `port_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:0 | `xfer_len` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `msg_buf_data63_0`

Name and offset are the vendor header's definition (struct member ce_msg_buf_data63_0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 35 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `msg_buf_data127_64`

Name and offset are the vendor header's definition (struct member ce_msg_buf_data127_64). The header gives no access direction or reset value; access is recorded as unknown.

Array of 35 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `msg_buf_parity`

Name and offset are the vendor header's definition (struct member ce_msg_buf_parity). The header gives no access direction or reset value; access is recorded as unknown.

Array of 35 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_lpu_id`

Name and offset are the vendor header's definition (struct member ce_lsi_lpu_id). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:20 | `lk_type_bw` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:16 | `phy_type_lane_w` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:12 | `tp_rev_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `lk_rev_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:4 | `phy_rev_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `gb_rev_id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_rst`

Name and offset are the vendor header's definition (struct member ce_lsi_rst). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `rst_we` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:9 | `u_rst` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `glb_rst_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `glb_rst_txl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `glb_rst_rxl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `glb_rst_sml` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `glb_rst_ltssm` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `glb_rst_txphy` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `glb_rst_rxphy` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `glb_rst_txpcs` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `glb_rst_rxpcs` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_dbg_stat`

Name and offset are the vendor header's definition (struct member ce_lsi_dbg_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:8 | `dbg_b_stat` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `dbg_a_stat` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_dbg_cfg`

Name and offset are the vendor header's definition (struct member ce_lsi_dbg_cfg). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:16 | `dbg_b_cfg` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:0 | `dbg_a_cfg` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_ltssm_ctrl`

Name and offset are the vendor header's definition (struct member ce_lsi_ltssm_ctrl). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `wr_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `rcv_to_cfg` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `l0_to_rcv` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `goto_det_qut` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `dsbl_scram_req` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `lk_lb_req` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `lk_dsbl_req` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `hot_rst_req` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_lk_stat`

Name and offset are the vendor header's definition (struct member ce_lsi_lk_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 12 | `slt_clk_cfg` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `lk_trn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `lk_trn_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:4 | `neg_w` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `lk_spd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_int_and_stat`

Name and offset are the vendor header's definition (struct member ce_lsi_int_and_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `int_actv` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `perf_cnt2_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `perf_cnt1_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `lk_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `phy_err_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `ltssm_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `tx_phy_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `rx_phy_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `phy_gb_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_int_mask`

Name and offset are the vendor header's definition (struct member ce_lsi_int_mask). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `int_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `perf_cnt2_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `perf_cnt1_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `lk_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `phy_err_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `ltssm_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `tx_phy_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `rx_phy_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `phy_gb_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_lk_perf_cnt_sel`

Name and offset are the vendor header's definition (struct member ce_lsi_lk_perf_cnt_sel). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `perf_cnt2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `perf_cnt1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_lk_perf_cnt_ctrl`

Name and offset are the vendor header's definition (struct member ce_lsi_lk_perf_cnt_ctrl). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `set_perf_cnt_oflow2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `set_perf_cnt_oflow1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `rst_perf_cnt2_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `rst_perf_cnt2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `rst_perf_cnt1_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `rst_perf_cnt1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_lk_perf_cnt1`

Name and offset are the vendor header's definition (struct member ce_lsi_lk_perf_cnt1). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `perf_cnt1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_lk_perf_cnt1_test`

Name and offset are the vendor header's definition (struct member ce_lsi_lk_perf_cnt1_test). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `perf_cnt1_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_lk_perf_cnt2`

Name and offset are the vendor header's definition (struct member ce_lsi_lk_perf_cnt2). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `perf_cnt2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_lk_perf_cnt2_test`

Name and offset are the vendor header's definition (struct member ce_lsi_lk_perf_cnt2_test). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `perf_cnt2_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_lk_lyr_cfg`

Name and offset are the vendor header's definition (struct member ce_lsi_lk_lyr_cfg). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19 | `auto_updt_dsbl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `freq_nak_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `rply_post_recry_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `lat_thres_wr_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `vc0_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `l0s_adj_fct_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `tlp_tx_fc_init2_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `frq_ack_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `retry_dsbl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_lk_lyr_status`

Name and offset are the vendor header's definition (struct member ce_lsi_lk_lyr_status). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 9 | `init_flw_ctl_sm_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `lk_st_dl_up_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:4 | `init_flw_ctrl_sm_stat` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `dl_up_stat` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `lk_sm_stat` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_lk_lyr_int_stat`

Name and offset are the vendor header's definition (struct member ce_lsi_lk_lyr_int_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `lk_err_act_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `unsup_dllp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `dllp_rcv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `bad_dllp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `tlp_rcv_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `src_err_tlp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `bad_tlp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `rty_buf_uflow_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `rty_buf_oflow_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `eg_tlp_min_l_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `eg_trunc_frm_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `rty_buf_par_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `eg_par_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `rply_tmr_to` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `rply_num_rlvr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `data_lk_prot_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_lk_ly_int_stat_test`

Name and offset are the vendor header's definition (struct member ce_lsi_lk_ly_int_stat_test). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 22 | `unsup_dllp_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `dllp_rcv_err_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `bad_dllp_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `tlp_rcv_err_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `src_err_tlp_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `bad_tlp_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `rty_buf_uflow_err_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `rty_buf_oflow_err_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `eg_tlp_min_l_err_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `eg_trunc_frm_err_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `rty_buf_par_err_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `eg_par_err_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `rply_tmr_to_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `rply_num_rlvr_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `data_lk_prot_err_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_lk_ly_int_stat_mask`

Name and offset are the vendor header's definition (struct member ce_lsi_lk_ly_int_stat_mask). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `lk_err_act_int_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22 | `unsup_dllp_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21 | `dllp_rcv_err_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `bad_dllp_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18 | `tlp_rcv_err_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `src_err_tlp_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `bad_tlp_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `rty_buf_uflow_err_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `rty_buf_oflow_err_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `eg_tlp_min_l_err_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `eg_trunc_frm_err_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `rty_buf_par_err_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `eg_par_err_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `rply_tmr_to_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `rply_num_rlvr_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `data_lk_prot_err_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_fc_upd_ctl`

Name and offset are the vendor header's definition (struct member ce_lsi_fc_upd_ctl). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2 | `fc0_upd_c_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `fc0_upd_np_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `fc0_upd_p_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_flw_ctl_upd_to_timer`

Name and offset are the vendor header's definition (struct member ce_lsi_flw_ctl_upd_to_timer). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 14:0 | `flw_ctl_timer_val` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_flw_ctl_upd_timer0`

Name and offset are the vendor header's definition (struct member ce_lsi_flw_ctl_upd_timer0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30:16 | `vc0_flw_ctl_np_timer_val` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:0 | `vc0_flw_ctl_p_timer_val` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_flw_ctl_upd_timer1`

Name and offset are the vendor header's definition (struct member ce_lsi_flw_ctl_upd_timer1). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 14:0 | `vc0_flw_ctl_c_timer_val` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_freq_nak_lat_thrsh`

Name and offset are the vendor header's definition (struct member ce_lsi_freq_nak_lat_thrsh). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `nak_lat_timer_thrsh` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_ack_nak_lat_tmr`

Name and offset are the vendor header's definition (struct member ce_lsi_ack_nak_lat_tmr). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `acknak_latency_timer` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_rply_tmr_thr`

Name and offset are the vendor header's definition (struct member ce_lsi_rply_tmr_thr). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `rply_tmr_thr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_rply_tmr`

Name and offset are the vendor header's definition (struct member ce_lsi_rply_tmr). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `rply_tmr_thr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_rply_num_stat`

Name and offset are the vendor header's definition (struct member ce_lsi_rply_num_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1:0 | `rply_number_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_rty_buf_max_addr`

Name and offset are the vendor header's definition (struct member ce_lsi_rty_buf_max_addr). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `rty_buf_max_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_rty_fifo_ptr`

Name and offset are the vendor header's definition (struct member ce_lsi_rty_fifo_ptr). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `rty_fifo_tl_ptr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `rty_fifo_hd_ptr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_rty_fifo_rd_wr_ptr`

Name and offset are the vendor header's definition (struct member ce_lsi_rty_fifo_rd_wr_ptr). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `rty_fifo_wr_ptr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `rty_fifo_rd_ptr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_rty_fifo_cred`

Name and offset are the vendor header's definition (struct member ce_lsi_rty_fifo_cred). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `rty_fifo_cred` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_seq_cnt`

Name and offset are the vendor header's definition (struct member ce_lsi_seq_cnt). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `nxt_tx_seq_cnt_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `ackd_seq_cnt_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:16 | `ackd_seq_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:0 | `nxt_tx_seq_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_ack_sent_seq_num`

Name and offset are the vendor header's definition (struct member ce_lsi_ack_sent_seq_num). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:0 | `ack_sent_seq_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_seq_cnt_fifo_max_addr`

Name and offset are the vendor header's definition (struct member ce_lsi_seq_cnt_fifo_max_addr). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:0 | `seq_cnt_fifo_max_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_seq_cnt_fifo_ptr`

Name and offset are the vendor header's definition (struct member ce_lsi_seq_cnt_fifo_ptr). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:16 | `seq_cnt_tl_ptr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:0 | `seq_cnt_hd_ptr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_seq_cnt_rd_wr_ptr`

Name and offset are the vendor header's definition (struct member ce_lsi_seq_cnt_rd_wr_ptr). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:16 | `seq_cnt_wr_ptr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:0 | `seq_cnt_rd_ptr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_tx_lk_ts_ctl`

Name and offset are the vendor header's definition (struct member ce_lsi_tx_lk_ts_ctl). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3 | `dsb_ackl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `frc_nak` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `frc_bd_tlp_crc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `frc_retx_tlp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_mem_addr_ctl`

Name and offset are the vendor header's definition (struct member ce_lsi_mem_addr_ctl). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `done` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `go_bit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `rd_wr_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `fifo_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `mem_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_mem_d_ld0`

Name and offset are the vendor header's definition (struct member ce_lsi_mem_d_ld0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `mem_rd_wr_data0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_mem_d_ld1`

Name and offset are the vendor header's definition (struct member ce_lsi_mem_d_ld1). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `mem_rd_wr_data1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_mem_d_ld2`

Name and offset are the vendor header's definition (struct member ce_lsi_mem_d_ld2). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `mem_rd_wr_data2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_mem_d_ld3`

Name and offset are the vendor header's definition (struct member ce_lsi_mem_d_ld3). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `mem_rd_wr_data3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_mem_d_ld4`

Name and offset are the vendor header's definition (struct member ce_lsi_mem_d_ld4). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `mem_rd_wr_data4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_rty_d_cnt`

Name and offset are the vendor header's definition (struct member ce_lsi_rty_d_cnt). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `rty_d_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_seq_buf_cnt`

Name and offset are the vendor header's definition (struct member ce_lsi_seq_buf_cnt). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:0 | `seq_buf_cnt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_seq_buf_bt_d`

Name and offset are the vendor header's definition (struct member ce_lsi_seq_buf_bt_d). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30 | `sbuf_bdata_par` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:18 | `sbdata_seq_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17:2 | `sbdata_rty_ptr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1:0 | `sbdata_eop_pos` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_ack_lat_thr`

Name and offset are the vendor header's definition (struct member ce_lsi_ack_lat_thr). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `ack_lat_thr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_nxt_rcv_seq_1_cntr`

Name and offset are the vendor header's definition (struct member ce_lsi_nxt_rcv_seq_1_cntr). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:0 | `nxt_rcv_seq_1_cntr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_unsp_dllp_rcvd`

Name and offset are the vendor header's definition (struct member ce_lsi_unsp_dllp_rcvd). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `dllp_rcvd_byte3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:16 | `dllp_rcvd_byte2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `dllp_rcvd_byte1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `dllp_rcvd_byte0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_rcv_lk_ts_ctl`

Name and offset are the vendor header's definition (struct member ce_lsi_rcv_lk_ts_ctl). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `frc_init_flw_ctl_dllp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `frc_dllp_perr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_phy_lyr_cfg`

Name and offset are the vendor header's definition (struct member ce_lsi_phy_lyr_cfg). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `phy_ts_md_enb` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30 | `fst_sim_md` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `frc_dsbl_scram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `frc_extd_sync_bit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `unused_ctl_bits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `tx_ord_set_posam_val` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `tx_ord_set_byte_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `tx_ord_set_pream_val` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `tx_rdet_byp_md` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `tx_rdet_sf_md` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `tx_per_rplc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_phy_lyr_int_stat`

Name and offset are the vendor header's definition (struct member ce_lsi_phy_lyr_int_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `phy_lyr_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `kchar_dllp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `ilgl_end_pos` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `lk_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `trn_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `edb_det` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `sdp_wo_end` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `stp_wo_end_edb` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `ilgl_pad_pos` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `mult_sdp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `mult_stp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `ilgl_sdp_pos` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ilgl_stp_pos` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_phy_lyr_int_stat_test`

Name and offset are the vendor header's definition (struct member ce_lsi_phy_lyr_int_stat_test). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11 | `kchar_dllp_err_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `ilgl_end_pos_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `lk_err_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `trn_err_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `edb_det_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `sdp_wo_end_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `stp_wo_end_edb_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `ilgl_pad_pos_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `mult_sdp_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `mult_stp_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `ilgl_sdp_pos_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ilgl_stp_pos_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_phy_lyr_int_mask`

Name and offset are the vendor header's definition (struct member ce_lsi_phy_lyr_int_mask). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `phy_lyr_err_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `kchar_dllp_err_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `ilgl_end_pos_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `lk_err_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `trn_err_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `edb_det_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `sdp_wo_end_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `stp_wo_end_edb_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `ilgl_pad_pos_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `mult_sdp_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `mult_stp_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `ilgl_sdp_pos_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ilgl_stp_pos_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_rcv_phy_cfg`

Name and offset are the vendor header's definition (struct member ce_lsi_rcv_phy_cfg). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `rcv_phy_ts_md` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17:16 | `elast_fifo_mk_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `rst_rcv_ln` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_rcv_phy_stat1`

Name and offset are the vendor header's definition (struct member ce_lsi_rcv_phy_stat1). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16 | `algn_stat` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `rcv_phy_stat_ltssm` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_rcv_phy_stat2`

Name and offset are the vendor header's definition (struct member ce_lsi_rcv_phy_stat2). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27 | `rcvd_dsbl_scram` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `rcvd_en_lpbk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `rcvd_dsbl_lk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `rcvd_hot_rst` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:16 | `rcvd_data_rt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `rcvd_fts_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `rcvd_lk_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_rcv_phy_stat3`

Name and offset are the vendor header's definition (struct member ce_lsi_rcv_phy_stat3). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `pol_rvsl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `byte_sync_stat` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_rcv_phy_int_stat`

Name and offset are the vendor header's definition (struct member ce_lsi_rcv_phy_int_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `rcv_phy_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `algn_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `elast_fifo_oflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `elast_fifo_uflow` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_rcv_phy_int_stat_test`

Name and offset are the vendor header's definition (struct member ce_lsi_rcv_phy_int_stat_test). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2 | `algn_err_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `elast_fifo_oflow_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `elast_fifo_uflow_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_rcv_phy_int_mask`

Name and offset are the vendor header's definition (struct member ce_lsi_rcv_phy_int_mask). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `rcv_phy_int_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `algn_err_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `elast_fifo_oflow_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `elast_fifo_uflow_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_tx_phy_cfg`

Name and offset are the vendor header's definition (struct member ce_lsi_tx_phy_cfg). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `frc_rcv_det` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `frc_ele_idl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_tx_phy_stat`

Name and offset are the vendor header's definition (struct member ce_lsi_tx_phy_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `neg_ln_wd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `tx_phy_scrb_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26 | `tx_ln_rvsl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25 | `tx_ts1_ts2_ln_pad` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `tx_ts1_ts2_lk_pad` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:0 | `tx_phy_fsm_st` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_tx_phy_int_stat`

Name and offset are the vendor header's definition (struct member ce_lsi_tx_phy_int_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `any_unmask_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `rcvd_idle_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `rcvd_ts2_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `rcvd_ts1_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `skp_err` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `skp_dn_bk_bk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `skp_ack_dec` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `skp_dn_dec` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `skp_trig` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `rcv_det_val_vld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `tx_perr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_tx_phy_int_stat_test`

Name and offset are the vendor header's definition (struct member ce_lsi_tx_phy_int_stat_test). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11 | `rcvd_idle_int_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `rcvd_ts2_int_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `rcvd_ts1_int_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `skp_err_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `skp_dn_bk_bk_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `skp_ack_dec_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `skp_dn_dec_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `skp_trig_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `rcv_det_val_vld_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `tx_perr_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_tx_phy_int_mask`

Name and offset are the vendor header's definition (struct member ce_lsi_tx_phy_int_mask). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `any_unmask_int_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `rcvd_idle_int_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `rcvd_ts2_int_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `rcvd_ts1_int_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `skp_err_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `skp_dn_bk_bk_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `skp_ack_dec_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `skp_dn_dec_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `skp_trig_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `rcv_det_val_vld_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `tx_perr_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_tx_phy_stat2`

Name and offset are the vendor header's definition (struct member ce_lsi_tx_phy_stat2). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `tx_phy_rcvr_det_pres` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `tx_phy_rcvr_det_term_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_ltssm_cfg1`

Name and offset are the vendor header's definition (struct member ce_lsi_ltssm_cfg1). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `ltssm_ts_md` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17 | `lpbk_mst` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `hgr_data_rt_sup` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `ltssm_8_to_val` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `ltssm_20_to_val` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_ltssm_cfg2`

Name and offset are the vendor header's definition (struct member ce_lsi_ltssm_cfg2). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `twelve_ms_timer` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_ltssm_cfg3`

Name and offset are the vendor header's definition (struct member ce_lsi_ltssm_cfg3). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `two_ms_timer` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_ltssm_cfg4`

Name and offset are the vendor header's definition (struct member ce_lsi_ltssm_cfg4). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `tx_trn_ctl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:16 | `tx_data_rt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `tx_fts_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `lk_num` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_ltssm_cfg5`

Name and offset are the vendor header's definition (struct member ce_lsi_ltssm_cfg5). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 12 | `rcvr_det_ts_md` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `poll_comp_dsbl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `txl0s_idle_to_txl0s_fts` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `rxl0s_fts_to_rec_rcvrlk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `lpbk_ent_to_lpbk_act` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `lpbk_ent_to_lpbk_ext` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `lpbk_to_lpbk_exit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `l1_idle_to_rec_rcvrlock` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `l0_to_trn_ctl_rst` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `l0_to_lpbk` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_ltssm_stat1`

Name and offset are the vendor header's definition (struct member ce_lsi_ltssm_stat1). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `rcv_ln_en_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `rcv_alg_cmd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `mst_ln_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `lk_op_rcv` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `lk_op_tx` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `ln_rev` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `lk_up_dn_stat` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:4 | `ltssm_st` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `cfg_lk_wd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_ltssm_stat2`

Name and offset are the vendor header's definition (struct member ce_lsi_ltssm_stat2). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `tx_cmd_tx_phy` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `rcv_cmd_rcv_phy` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_ltssm_int_stat`

Name and offset are the vendor header's definition (struct member ce_lsi_ltssm_int_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `ltssm_int_act` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `ltssm_intr_rcvd_skip_os` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `ltssm_intr_rcvd_fts` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `ltssm_intr_rcvd_ts2_recov` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `ltssm_intr_rcvd_8idle_data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `ltssm_intr_rcvd_idle_data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `ltssm_intr_rcvd_tsx_poll` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `ltssm_intr_rcvd_tsx_inv` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `ltssm_intr_rcvd_eidle_exit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `ltssm_intr_rcvd_tsx_comp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `ltssm_intr_rcvd_tsx_lb` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `ltssm_intr_rcvd_tsx_dis` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `ltssm_intr_rcvd_tsx_rst` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `ltssm_intr_rcvd_eidle` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `ltssm_intr_rcvd_ts2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `ltssm_intr_rcvd_ts1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ltssm_intr_none` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_ltssm_int_stat_test`

Name and offset are the vendor header's definition (struct member ce_lsi_ltssm_int_stat_test). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `ltssm_intr_rcvd_skip_os_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `ltssm_intr_rcvd_fts_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `ltssm_intr_rcvd_ts2_recov_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `ltssm_intr_rcvd_8idle_data_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `ltssm_intr_rcvd_idle_data_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `ltssm_intr_rcvd_tsx_poll_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `ltssm_intr_rcvd_tsx_inv_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `ltssm_intr_rcvd_eidle_exit_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `ltssm_intr_rcvd_tsx_comp_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `ltssm_intr_rcvd_tsx_lb_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `ltssm_intr_rcvd_tsx_dis_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `ltssm_intr_rcvd_tsx_rst_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `ltssm_intr_rcvd_eidle_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `ltssm_intr_rcvd_ts2_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `ltssm_intr_rcvd_ts1_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ltssm_intr_none_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_ltssm_int_mask`

Name and offset are the vendor header's definition (struct member ce_lsi_ltssm_int_mask). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `ltssm_int_act_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15 | `ltssm_intr_rcvd_skip_os_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `ltssm_intr_rcvd_fts_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `ltssm_intr_rcvd_ts2_recov_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `ltssm_intr_rcvd_8idle_data_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `ltssm_intr_rcvd_idle_data_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `ltssm_intr_rcvd_tsx_poll_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `ltssm_intr_rcvd_tsx_inv_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `ltssm_intr_rcvd_eidle_exit_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `ltssm_intr_rcvd_tsx_comp_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `ltssm_intr_rcvd_tsx_lb_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `ltssm_intr_rcvd_tsx_dis_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `ltssm_intr_rcvd_tsx_rst_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `ltssm_intr_rcvd_eidle_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `ltssm_intr_rcvd_ts2_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `ltssm_intr_rcvd_ts1_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ltssm_intr_none_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_ltssm_stat_wr_en`

Name and offset are the vendor header's definition (struct member ce_lsi_ltssm_stat_wr_en). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `wr_en_ltssm_stat2_31_16` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `wr_en_ltssm_stat2_15_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `wr_en_ltssm_stat1_31_16` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7 | `wr_en_ltssm_stat1_15` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `wr_en_ltssm_stat1_14` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `wr_en_ltssm_stat1_13` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `wr_en_ltssm_stat1_12` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `wr_en_ltssm_stat1_11` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `wr_en_ltssm_stat1_10` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `wr_en_ltssm_stat1_9_4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `wr_en_ltssm_stat1_3_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_gb_cfg1`

Name and offset are the vendor header's definition (struct member ce_lsi_gb_cfg1). The header gives no access direction or reset value; access is recorded as unknown. Field layout from the header masks (gearbox configuration). Meanings of the fields are unknown beyond their names.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:24 | `slf_ts` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 21:20 | `rvrs_clk` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 19 | `rvrs_lb` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 18 | `lpbk_en` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 17:16 | `lpbk_sel` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 15 | `rxl0s_flt` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 14:12 | `rxl0s_adj` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 11:8 | `rxl0s_smp` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 7:0 | `rxl0s_ths` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |

### Register `lsi_gb_cfg2`

Name and offset are the vendor header's definition (struct member ce_lsi_gb_cfg2). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:30 | `tx_vlt_pls_ctl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:28 | `tx_vlt_mux_ctl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:25 | `tx_rs_fl_slw_ctl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24:22 | `tx_pre_eph_ctl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 21:18 | `tx_vlt_sw_ctl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17:16 | `tx_pll_zero_ctl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:14 | `tx_pll_pl_ctl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:12 | `rcv_pll_zero_ctl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:10 | `rcv_pll_pl_ctl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:6 | `rcv_eq_ctl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `ohm_50_75_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `rtrim_en` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:2 | `tx_term` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1:0 | `rvc_term` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_gb_cfg3`

Name and offset are the vendor header's definition (struct member ce_lsi_gb_cfg3). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 26 | `out_bias_ctl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 25:24 | `tx_rcvr_det_win` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23 | `tx_hlf_rt_ctl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `tx_pll_fdbk_div` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19 | `rcv_hlf_rt_ctl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `rcv_pll_fdbk_div` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `bit_lck_tm` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_gb_cfg4`

Name and offset are the vendor header's definition (struct member ce_lsi_gb_cfg4). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `rcv_pll_lk_tm` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_gb_stat`

Name and offset are the vendor header's definition (struct member ce_lsi_gb_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `rcvd_elec_idle` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `bit_sync_dn_stat` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_gb_int_stat`

Name and offset are the vendor header's definition (struct member ce_lsi_gb_int_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `glb_unmsk_int` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `byte_sync_stat_chg` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_gb_int_stat_test`

Name and offset are the vendor header's definition (struct member ce_lsi_gb_int_stat_test). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `byte_sync_stat_chg_test` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_gb_int_mask`

Name and offset are the vendor header's definition (struct member ce_lsi_gb_int_mask). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `glb_unmsk_int_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `byte_sync_stat_chg_mask` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_gb_pwr_dn1`

Name and offset are the vendor header's definition (struct member ce_lsi_gb_pwr_dn1). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `tx_pwr_dn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `rcv_ln_pwr_dn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `lsi_gb_pwr_dn2`

Name and offset are the vendor header's definition (struct member ce_lsi_gb_pwr_dn2). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21 | `pwe_dn_clk_buf` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20 | `pwr_dn_rest_trm` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:16 | `tx_pll_pwr_dn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `rvc_rxl0s_pwr_dn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `crm_debug_mux`

Name and offset are the vendor header's definition (struct member ce_crm_debug_mux). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `debug_nib7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `debug_grp7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `debug_nib6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `debug_grp6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `debug_nib5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `debug_grp5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `debug_nib4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `debug_grp4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `debug_nib3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `debug_grp3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `debug_nib2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `debug_grp2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `debug_nib1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `debug_grp1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `debug_nib0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `debug_grp0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `crm_ssp_err_cmd_wrd`

Name and offset are the vendor header's definition (struct member ce_crm_ssp_err_cmd_wrd). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `cmd_wrd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `crm_ssp_err_addr`

Name and offset are the vendor header's definition (struct member ce_crm_ssp_err_addr). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `cmd_wrd_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:0 | `pkt_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `crm_ssp_err_syn`

Name and offset are the vendor header's definition (struct member ce_crm_ssp_err_syn). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 25:24 | `syn_mbe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17:16 | `syn_sbe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `syn_hi` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `syn_lo` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `cxm_dyn_credit_status`

Name and offset are the vendor header's definition (struct member ce_cxm_dyn_credit_status). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 45:40 | `ssp_rsp_credit_rcvd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37:32 | `ssp_req_credit_rcvd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `ure_credit_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `ure_credit_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `adm_req_credit_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `adm_req_credit_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `adm_rsp_credit_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `adm_rsp_credit_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `dre_credit_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `dre_credit_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `cxm_last_credit_status`

Name and offset are the vendor header's definition (struct member ce_cxm_last_credit_status). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 44:40 | `ssp_rsp_credit_rcvd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 36:32 | `ssp_req_credit_rcvd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `ure_credit_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `ure_credit_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `adm_req_credits_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `adm_req_credit_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `adm_rsp_credits_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `adm_rsp_credit_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `dre_credit_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `dre_credit_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `cxm_credit_limit`

Name and offset are the vendor header's definition (struct member ce_cxm_credit_limit). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 14:12 | `ure_credit_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `adm_req_credit_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `adm_rsp_credit_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `dre_credit_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `cxm_force_credit`

Name and offset are the vendor header's definition (struct member ce_cxm_force_credit). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3 | `ure_force_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `adm_rsp_force_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `adm_req_force_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `dre_force_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `cxm_disable_bypass`

Name and offset are the vendor header's definition (struct member ce_cxm_disable_bypass). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `cxm_debug_mux`

Name and offset are the vendor header's definition (struct member ce_cxm_debug_mux). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `debug_nib7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `debug_port7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `debug_nib6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `debug_port6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `debug_nib5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `debug_port5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `debug_nib4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `debug_port4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `debug_nib3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `debug_port3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `debug_nib2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `debug_port2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `debug_nib1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `debug_port1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `debug_nib0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `debug_port0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dtl_dtdr_credit_limit`

Name and offset are the vendor header's definition (struct member ce_dtl_dtdr_credit_limit). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 8192.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:8 | `dmscl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:4 | `drscl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `drqcl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dtl_dtdr_credit_force`

Name and offset are the vendor header's definition (struct member ce_dtl_dtdr_credit_force). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 8192.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2 | `dmscf` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `drscf` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `drqcf` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dtl_dyn_credit_status`

Name and offset are the vendor header's definition (struct member ce_dtl_dyn_credit_status). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 8192.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:8 | `dmscc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:4 | `drscc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `drqcc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dtl_dtl_last_credit_stat`

Name and offset are the vendor header's definition (struct member ce_dtl_dtl_last_credit_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 8192.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:8 | `dmslc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:4 | `drslc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `drqlc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dtl_dtl_ctrl`

Name and offset are the vendor header's definition (struct member ce_dtl_dtl_ctrl). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 8192.

### Register `dtl_debug_sel`

Name and offset are the vendor header's definition (struct member ce_dtl_debug_sel). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 8192.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `debug_nib7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `debug_port7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `debug_nib6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `debug_port6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `debug_nib5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `debug_port5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `debug_nib4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `debug_port4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `debug_nib3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `debug_port3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `debug_nib2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `debug_port2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `debug_nib1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `debug_port1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `debug_nib0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `debug_port0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `utl_utl_ctrl`

Name and offset are the vendor header's definition (struct member ce_utl_utl_ctrl). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 8192.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `dllp_hi_pri` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `utl_debug_sel`

Name and offset are the vendor header's definition (struct member ce_utl_debug_sel). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 8192.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `debug_nib7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `debug_port7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `debug_nib6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `debug_port6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `debug_nib5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `debug_port5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `debug_nib4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `debug_port4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `debug_nib3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `debug_port3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `debug_nib2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `debug_port2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `debug_nib1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `debug_port1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `debug_nib0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `debug_port0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_dyn_credit_status`

Name and offset are the vendor header's definition (struct member ce_ure_dyn_credit_status). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 18:16 | `adm` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:12 | `cxm` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `dre` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:4 | `dtl2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `dtl1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_last_credit_status`

Name and offset are the vendor header's definition (struct member ce_ure_last_credit_status). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 18:16 | `adm` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:12 | `cxm` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `dre` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:4 | `dtl2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `dtl1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_credit_limit`

Name and offset are the vendor header's definition (struct member ce_ure_credit_limit). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 18:16 | `adm` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:12 | `cxm` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `dre` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:4 | `dtl2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `dtl1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_control`

Name and offset are the vendor header's definition (struct member ce_ure_control). The header gives no access direction or reset value; access is recorded as unknown. Field layout from the header: write-merge timer is the eleven-bit mask at bit 12; the rest are single bits. The parity-disable and malform-disable bits are the header names; their effects are not described.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 45 | `unsup_disable` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 44 | `malform_disable` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 40 | `dns_hdr_par_disable` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 39 | `dns_dat_par_disable` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 38 | `rspq_par_disable` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 37 | `rci_par_disable` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 36 | `ate_par_disable` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 35 | `ups_hdr2_par_disable` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 34 | `ups_dat2_par_disable` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 33 | `ups_hdr1_par_disable` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 32 | `ups_dat1_par_disable` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 24 | `rspq_bypass_disable` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 22:12 | `wrt_mrg_timer` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 5 | `wrt_mrg_enable2` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 4 | `wrt_mrg_enable1` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 0 | `rd_mrg_enable` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |

### Register `ure_status`

Name and offset are the vendor header's definition (struct member ce_ure_status). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13 | `cdat_oflow2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `chdr_oflow2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `ndat_oflow2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `nhdr_oflow2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `pdat_oflow2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `phdr_oflow2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `cdat_oflow1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `chdr_oflow1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `ndat_oflow1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `nhdr_oflow1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `pdat_oflow1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `phdr_oflow1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_debug_sel`

Name and offset are the vendor header's definition (struct member ce_ure_debug_sel). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `debug_nib7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `debug_port7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `debug_nib6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `debug_port6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `debug_nib5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `debug_port5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `debug_nib4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `debug_port4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `debug_nib3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `debug_port3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `debug_nib2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `debug_port2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `debug_nib1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `debug_port1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `debug_nib0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `debug_port0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_pcie_debug_sel`

Name and offset are the vendor header's definition (struct member ce_ure_pcie_debug_sel). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `debug_nib7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `debug_port7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `debug_nib6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `debug_port6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `debug_nib5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `debug_port5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `debug_nib4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `debug_port4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `debug_nib3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `debug_port3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `debug_nib2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `debug_port2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `debug_nib1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `debug_port1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `debug_nib0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `debug_port0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_ssp_err_cmd_wrd`

Name and offset are the vendor header's definition (struct member ce_ure_ssp_err_cmd_wrd). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `cmd_wrd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_ssp_err_addr`

Name and offset are the vendor header's definition (struct member ce_ure_ssp_err_addr). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `cmd_wrd_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:3 | `pkt_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_page_map`

Upstream request engine page size map. The provider clears the page-size field and sets it to the 256 KiB encoding (4) at attach, the largest the code uses; the 32/40-bit entries are then 256 KiB pages. Name and offset are the vendor header's definition (struct member ce_ure_page_map). The header gives no access direction or reset value; access is recorded as unknown. Field layout from the header. The pagesize field holds the encodings the header names (0 to 4); 5 to 7 are unknown. The provider uses 4.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6:4 | `pagesize` | established | ure_pagesize (4k=0, 16k=1, 64k=2, 128k=3, 256k=4) | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 2 | `man_par_enable` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `ate40_enable` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 0 | `ate3240_enable` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |

### Register `ure_dir_map`

Upstream request engine direct map, one per port. For 32-bit direct DMA the provider stores the target's coretalk address with the low 30 bits cleared (a 1 GiB-aligned base), reads it back to flush, and refcounts users: a second user needs the same base. Name and offset are the vendor header's definition (struct member ce_ure_dir_map). The header gives no access direction or reset value; access rw: the provider writes the base and reads it back to flush (the linux-5.3 provider).

Array of 2 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 53:30 | `dir_offset` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `msi_dbl_wrd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_pipe_sel1`

Name and offset are the vendor header's definition (struct member ce_ure_pipe_sel1). The header gives no access direction or reset value; access is recorded as unknown. Three 19-bit selectors at bits 0, 20 and 40 (header selector masks). Within a selector the header defines traffic class, bus, device and function masks at bits 18:16, 15:8, 7:3 and 2:0; they sum to 19 bits. The layout is established for the first selector, whose position the macros give; for the second and third it is inferred from the identical selector width. Meaning of each selector (a source id match for a pipe) is inferred from the register name.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 58:56 | `sel3_tc` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 55:48 | `sel3_bus` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 47:43 | `sel3_dev` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 42:40 | `sel3_fnc` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 38:36 | `sel2_tc` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 35:28 | `sel2_bus` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 27:23 | `sel2_dev` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 22:20 | `sel2_fnc` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 18:16 | `sel1_tc` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 15:8 | `sel1_bus` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 7:3 | `sel1_dev` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 2:0 | `sel1_fnc` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |

### Register `ure_pipe_mask1`

Name and offset are the vendor header's definition (struct member ce_ure_pipe_mask1). The header gives no access direction or reset value; access is recorded as unknown. Three 19-bit mask fields at bits 0, 20 and 40 from the header masks. That each mask applies to the selector of the same index is inferred from naming.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 58:40 | `mask3` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 38:20 | `mask2` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 18:0 | `mask1` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |

### Register `ure_pipe_sel2`

Name and offset are the vendor header's definition (struct member ce_ure_pipe_sel2). The header gives no access direction or reset value; access is recorded as unknown. Same selector layout as the first pipe select register (see there); the header comment covers both under one name. Selector two and three sub-layout is inferred.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 58:56 | `sel3_tc` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 55:48 | `sel3_bus` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 47:43 | `sel3_dev` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 42:40 | `sel3_fnc` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 38:36 | `sel2_tc` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 35:28 | `sel2_bus` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 27:23 | `sel2_dev` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 22:20 | `sel2_fnc` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 18:16 | `sel1_tc` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 15:8 | `sel1_bus` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 7:3 | `sel1_dev` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 2:0 | `sel1_fnc` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |

### Register `ure_pipe_mask2`

Name and offset are the vendor header's definition (struct member ce_ure_pipe_mask2). The header gives no access direction or reset value; access is recorded as unknown. Same layout as the first pipe mask register; the header comment covers both.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 58:40 | `mask3` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 38:20 | `mask2` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 18:0 | `mask1` | inferred |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |

### Register `ure_pcie1_credits_sent`

Name and offset are the vendor header's definition (struct member ce_ure_pcie1_credits_sent). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59:48 | `cdat_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `chdr_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39:28 | `ndat_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:20 | `nhdr_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:8 | `pdat_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `phdr_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_pcie1_credits_used`

Name and offset are the vendor header's definition (struct member ce_ure_pcie1_credits_used). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59:48 | `cdat_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `chdr_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39:28 | `ndat_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:20 | `nhdr_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:8 | `pdat_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `phdr_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_pcie1_credit_limit`

Name and offset are the vendor header's definition (struct member ce_ure_pcie1_credit_limit). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 42:40 | `mps` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39:28 | `ndat_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:20 | `nhdr_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:8 | `pdat_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `phdr_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_pcie2_credits_sent`

Name and offset are the vendor header's definition (struct member ce_ure_pcie2_credits_sent). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59:48 | `cdat_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `chdr_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39:28 | `ndat_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:20 | `nhdr_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:8 | `pdat_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `phdr_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_pcie2_credits_used`

Name and offset are the vendor header's definition (struct member ce_ure_pcie2_credits_used). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59:48 | `cdat_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47:40 | `chdr_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39:28 | `ndat_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:20 | `nhdr_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:8 | `pdat_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `phdr_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_pcie2_credit_limit`

Name and offset are the vendor header's definition (struct member ce_ure_pcie2_credit_limit). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 42:40 | `mps` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 39:28 | `ndat_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:20 | `nhdr_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:8 | `pdat_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `phdr_credits` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_pcie_force_credit`

Name and offset are the vendor header's definition (struct member ce_ure_pcie_force_credit). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `ndat_credit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `nhdr_credit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `pdat_credit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `phdr_credit2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `ndat_credit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `nhdr_credit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `pdat_credit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `phdr_credit1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_rd_tnum_val`

Name and offset are the vendor header's definition (struct member ce_ure_rd_tnum_val). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_rd_tnum_rsp_rcvd`

Name and offset are the vendor header's definition (struct member ce_ure_rd_tnum_rsp_rcvd). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `rsp_rcvd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_rd_tnum_esent_timer`

Name and offset are the vendor header's definition (struct member ce_ure_rd_tnum_esent_timer). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `esent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_rd_tnum_error`

Name and offset are the vendor header's definition (struct member ce_ure_rd_tnum_error). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_rd_tnum_first_cl`

Name and offset are the vendor header's definition (struct member ce_ure_rd_tnum_first_cl). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `first_cl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_rd_tnum_link_buf`

Name and offset are the vendor header's definition (struct member ce_ure_rd_tnum_link_buf). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `link_buf` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_wr_tnum_val`

Name and offset are the vendor header's definition (struct member ce_ure_wr_tnum_val). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_sram_err_addr0`

Name and offset are the vendor header's definition (struct member ce_ure_sram_err_addr0). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 44:36 | `ups_dat2_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:24 | `ups_hdr2_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 20:12 | `ups_dat1_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8:0 | `ups_hdr1_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_sram_err_addr1`

Name and offset are the vendor header's definition (struct member ce_ure_sram_err_addr1). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37:32 | `rspq_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:24 | `rci_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:12 | `ate3240_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:0 | `ate40_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_sram_err_addr2`

Name and offset are the vendor header's definition (struct member ce_ure_sram_err_addr2). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16:8 | `dns_dat_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `dns_hdr_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_sram_rd_addr0`

Name and offset are the vendor header's definition (struct member ce_ure_sram_rd_addr0). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `ups_hdr1_pipe3_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:16 | `ups_hdr1_pipe2_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `ups_hdr1_pipe1_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `ups_hdr1_pipe0_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_sram_rd_addr1`

Name and offset are the vendor header's definition (struct member ce_ure_sram_rd_addr1). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37:32 | `rspq_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:24 | `ups_hdr2_pipe3_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:16 | `ups_hdr2_pipe2_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `ups_hdr2_pipe1_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `ups_hdr2_pipe0_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_sram_rd_addr2`

Name and offset are the vendor header's definition (struct member ce_ure_sram_rd_addr2). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6:0 | `dns_hdr_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_sram_wr_addr0`

Name and offset are the vendor header's definition (struct member ce_ure_sram_wr_addr0). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `ups_hdr1_pipe3_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:16 | `ups_hdr1_pipe2_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `ups_hdr1_pipe1_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `ups_hdr1_pipe0_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_sram_wr_addr1`

Name and offset are the vendor header's definition (struct member ce_ure_sram_wr_addr1). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `ups_hdr2_pipe3_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:16 | `ups_hdr2_pipe2_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `ups_hdr2_pipe1_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `ups_hdr2_pipe0_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_sram_wr_addr2`

Name and offset are the vendor header's definition (struct member ce_ure_sram_wr_addr2). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13:8 | `rspq_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:0 | `dns_hdr_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_buf_flush10`

Name and offset are the vendor header's definition (struct member ce_ure_buf_flush10). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_buf_flush11`

Name and offset are the vendor header's definition (struct member ce_ure_buf_flush11). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_buf_flush12`

Name and offset are the vendor header's definition (struct member ce_ure_buf_flush12). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_buf_flush13`

Name and offset are the vendor header's definition (struct member ce_ure_buf_flush13). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_buf_flush20`

Name and offset are the vendor header's definition (struct member ce_ure_buf_flush20). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_buf_flush21`

Name and offset are the vendor header's definition (struct member ce_ure_buf_flush21). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_buf_flush22`

Name and offset are the vendor header's definition (struct member ce_ure_buf_flush22). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_buf_flush23`

Name and offset are the vendor header's definition (struct member ce_ure_buf_flush23). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_pcie_control1`

Name and offset are the vendor header's definition (struct member ce_ure_pcie_control1). The header gives no access direction or reset value; access is recorded as unknown. Field layout from the header masks. Names ELAL, PN and SI match the PCI Express capability fields of the same abbreviations (exit latency, port number, slot implemented); that reading is inferred from the names and unconfirmed.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `pn2` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 23:16 | `pn1` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 12 | `scc` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 10:8 | `elal1` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 6:4 | `elal` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 0 | `si` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |

### Register `ure_pcie_control2`

Name and offset are the vendor header's definition (struct member ce_ure_pcie_control2). The header gives no access direction or reset value; access is recorded as unknown. Field layout from the header masks. The names abp, pcp, msp, aip, pip, hps, hpc, splv, spls and psn match the slot capabilities fields of the public PCI Express specification (attention button, power controller, MRL sensor, attention and power indicators, hot-plug surprise and capable, slot power limit value and scale, physical slot number); that reading is inferred from the names. The provider never writes these.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 44:32 | `psn2` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 31:19 | `psn1` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 16:15 | `spls` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 14:7 | `splv` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 6 | `hpc` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 5 | `hps` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 4 | `pip` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 3 | `aip` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 2 | `msp` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 1 | `pcp` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 0 | `abp` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |

### Register `ure_maint_ups_dat1_data63_0`

Name and offset are the vendor header's definition (struct member ce_ure_maint_ups_dat1_data63_0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_maint_ups_dat1_data127_64`

Name and offset are the vendor header's definition (struct member ce_ure_maint_ups_dat1_data127_64). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_maint_ups_dat1_parity`

Name and offset are the vendor header's definition (struct member ce_ure_maint_ups_dat1_parity). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_maint_ups_hdr1_data63_0`

Name and offset are the vendor header's definition (struct member ce_ure_maint_ups_hdr1_data63_0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `dw2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:0 | `dw3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_maint_ups_hdr1_data127_64`

Name and offset are the vendor header's definition (struct member ce_ure_maint_ups_hdr1_data127_64). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `db5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62:61 | `fmt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60:56 | `type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55 | `db4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `tc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51:48 | `db3_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `td` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `ep` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45:44 | `attr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `unsup` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `align` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41:32 | `length` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:16 | `id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `byte6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `byte7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_maint_ups_hdr1_parity`

Name and offset are the vendor header's definition (struct member ce_ure_maint_ups_hdr1_parity). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_maint_ups_dat2_data63_0`

Name and offset are the vendor header's definition (struct member ce_ure_maint_ups_dat2_data63_0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_maint_ups_dat2_data127_64`

Name and offset are the vendor header's definition (struct member ce_ure_maint_ups_dat2_data127_64). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_maint_ups_dat2_parity`

Name and offset are the vendor header's definition (struct member ce_ure_maint_ups_dat2_parity). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_maint_ups_hdr2_data63_0`

Name and offset are the vendor header's definition (struct member ce_ure_maint_ups_hdr2_data63_0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `dw2` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:0 | `dw3` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_maint_ups_hdr2_data127_64`

Name and offset are the vendor header's definition (struct member ce_ure_maint_ups_hdr2_data127_64). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `db5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62:61 | `fmt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60:56 | `type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55 | `db4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `tc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51:48 | `db3_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `td` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `ep` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45:44 | `attr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 43 | `unsup` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42 | `align` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41:32 | `length` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:16 | `id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `byte6` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `byte7` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_maint_ups_hdr2_parity`

Name and offset are the vendor header's definition (struct member ce_ure_maint_ups_hdr2_parity). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_maint_dns_dat_data63_0`

Name and offset are the vendor header's definition (struct member ce_ure_maint_dns_dat_data63_0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_maint_dns_dat_data127_64`

Name and offset are the vendor header's definition (struct member ce_ure_maint_dns_dat_data127_64). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_maint_dns_dat_parity`

Name and offset are the vendor header's definition (struct member ce_ure_maint_dns_dat_parity). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_maint_dns_hdr_data31_0`

Name and offset are the vendor header's definition (struct member ce_ure_maint_dns_hdr_data31_0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 64 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `reqid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `tag` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:0 | `addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_maint_dns_hdr_data95_32`

Name and offset are the vendor header's definition (struct member ce_ure_maint_dns_hdr_data95_32). The header gives no access direction or reset value; access is recorded as unknown.

Array of 64 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `db5` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62:61 | `fmt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 60:56 | `type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55 | `db4` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `tc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 51:48 | `db3_0` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 47 | `td` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46 | `ep` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 45:44 | `attr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 41:32 | `length` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:16 | `id` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:13 | `stat` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `bcm` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:0 | `byte_count` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_maint_dns_hdr_parity`

Name and offset are the vendor header's definition (struct member ce_ure_maint_dns_hdr_parity). The header gives no access direction or reset value; access is recorded as unknown.

Array of 64 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5:0 | `parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_maint_rci_data41_0`

Name and offset are the vendor header's definition (struct member ce_ure_maint_rci_data41_0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 64 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41:30 | `length` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29 | `port` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 28 | `ro` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27 | `nosnoop` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `tc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:8 | `reqid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `tag` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_maint_rci_data69_42`

Name and offset are the vendor header's definition (struct member ce_ure_maint_rci_data69_42). The header gives no access direction or reset value; access is recorded as unknown.

Array of 64 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:24 | `parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:14 | `ups_buf` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `merge` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12:7 | `next` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:0 | `saddr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_maint_rspq`

Name and offset are the vendor header's definition (struct member ce_ure_maint_rspq). The header gives no access direction or reset value; access is recorded as unknown.

Array of 64 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `tnum` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_maint_bap_buf_data63_0`

Name and offset are the vendor header's definition (struct member ce_adm_maint_bap_buf_data63_0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 258 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_maint_bap_buf_data127_64`

Name and offset are the vendor header's definition (struct member ce_adm_maint_bap_buf_data127_64). The header gives no access direction or reset value; access is recorded as unknown.

Array of 258 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `adm_maint_bap_buf_parity`

Name and offset are the vendor header's definition (struct member ce_adm_maint_bap_buf_parity). The header gives no access direction or reset value; access is recorded as unknown.

Array of 258 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_ate40`

Upstream request engine 40-bit address translation entries, 4096 entries. The provider uses 64 MiB pages: bus address 0x4000000000 plus index times 64 MiB. Entry bit 63 valid, bit 62 message-signalled interrupt (not capable here), the rest the page-aligned coretalk address. Name and offset are the vendor header's definition (struct member ce_ure_ate40). The header gives no access direction or reset value; access is recorded as unknown.

Array of 4096 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:26 | `addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ure_ate3240`

Upstream request engine 32/40-bit address translation entries, 2048 entries. Entries 0 to 31 serve port 1 and 32 to 63 port 2 for 16 GiB super-page mappings; entries 64 and up map the 32-bit window in 256 KiB pages from bus address 0. Same entry layout as ce_ure_ate40, and message-signalled interrupt capable. Name and offset are the vendor header's definition (struct member ce_ure_ate3240). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2048 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 62 | `msi` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 61:60 | `parity` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 53:12 | `addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_dyn_credit_status1`

Name and offset are the vendor header's definition (struct member ce_dre_dyn_credit_status1). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30:28 | `cxm_credit_count` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:24 | `ure_credit_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:16 | `ure_credit_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:8 | `ssp_credit_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `ssp_credit_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_dyn_credit_status2`

Name and offset are the vendor header's definition (struct member ce_dre_dyn_credit_status2). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 45:40 | `rspbuf_credit_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37:32 | `rspbuf_credit_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:24 | `rspbuf_credit_rcvd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `adm_credit_rcvd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `dtl1_credit_rcvd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `dtl0_credit_rcvd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_last_credit_status1`

Name and offset are the vendor header's definition (struct member ce_dre_last_credit_status1). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30:28 | `cxm_credit_count` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:24 | `ure_credit_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:16 | `ure_credit_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:8 | `ssp_credit_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `ssp_credit_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_last_credit_status2`

Name and offset are the vendor header's definition (struct member ce_dre_last_credit_status2). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 45:40 | `rspbuf_credit_used` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 37:32 | `rspbuf_credit_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:24 | `rspbuf_credit_rcvd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `adm_credit_rcvd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `dtl1_credit_rcvd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `dtl0_credit_rcvd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_credit_limit1`

Name and offset are the vendor header's definition (struct member ce_dre_credit_limit1). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 26:24 | `cxm_credit_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:16 | `ure_credit_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13:8 | `ssp_fifo_credit_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5:0 | `ssp_credit_limit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_credit_limit2`

Name and offset are the vendor header's definition (struct member ce_dre_credit_limit2). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37:32 | `rspbuf_credit_sent` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 29:24 | `rspbuf_credit_rcvd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `adm_credit_rcvd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:8 | `dtl1_credit_rcvd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `dtl0_credit_rcvd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_force_credit1`

Name and offset are the vendor header's definition (struct member ce_dre_force_credit1). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `ure_force_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ssp_force_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_force_credit2`

Name and offset are the vendor header's definition (struct member ce_dre_force_credit2). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `rspbuf_force_credit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_debug_mux1`

Name and offset are the vendor header's definition (struct member ce_dre_debug_mux1). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `debug_nib7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `debug_port7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `debug_nib6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `debug_port6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `debug_nib5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `debug_port5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `debug_nib4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `debug_port4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `debug_nib3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `debug_port3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `debug_nib2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `debug_port2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `debug_nib1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `debug_port1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `debug_nib0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `debug_port0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_debug_mux2`

Name and offset are the vendor header's definition (struct member ce_dre_debug_mux2). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `debug_nib7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 58:56 | `debug_port7_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 54:52 | `debug_nib6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 50:48 | `debug_port6_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 46:44 | `debug_nib5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 42:40 | `debug_port5_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 38:36 | `debug_nib4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 34:32 | `debug_port4_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 30:28 | `debug_nib3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `debug_port3_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 22:20 | `debug_nib2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `debug_port2_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `debug_nib1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10:8 | `debug_port1_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `debug_nib0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `debug_port0_sel` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_ssp_err_cmd_wrd`

Name and offset are the vendor header's definition (struct member ce_dre_ssp_err_cmd_wrd). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `cmd_wrd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_ssp_err_addr`

Name and offset are the vendor header's definition (struct member ce_dre_ssp_err_addr). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `cmd_wrd_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 55:0 | `pkt_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_comp_err_cmd_wrd`

Name and offset are the vendor header's definition (struct member ce_dre_comp_err_cmd_wrd). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `cmd_wrd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_comp_err_addr`

Downstream request engine completion error address. The provider ORs zero into it at attach, after setting the interrupt and error summary alias bits, so the value is read and written back unchanged. Name and offset are the vendor header's definition (struct member ce_dre_comp_err_addr). The header gives no access direction or reset value; access rw: the provider reads it, ORs in zero and writes it back (the linux-5.3 provider).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `comp_err_valid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 31:0 | `pkt_addr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_req_status`

Name and offset are the vendor header's definition (struct member ce_dre_req_status). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `tnum_in_use` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_config1`

Name and offset are the vendor header's definition (struct member ce_dre_config1). The header gives no access direction or reset value; access is recorded as unknown. Header-defined bits 0 to 3. The address mode field starts at bit 4 (constant DRE_ADDR_MODE_SHFT); its width and values are unknown, so it is not a field.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `force_rcb_4dw_rd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9 | `sup_ure_rsp_p_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `sup_wrt_rsp_p_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6:4 | `addr_mode` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `sup_io_comp_error` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 2 | `sup_config_comp_error` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 1 | `dyn_ro_enable` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 0 | `ro_enable` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |

### Register `dre_config2`

Name and offset are the vendor header's definition (struct member ce_dre_config2). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `sup_dsbuf_data_p_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `sup_dsbuf_head_p_error` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_config_req_status`

Name and offset are the vendor header's definition (struct member ce_dre_config_req_status). The header gives no access direction or reset value; access is recorded as unknown. Field layout from the header masks.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5 | `config_request_active` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 4 | `config_completion_valid` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 3 | `downstream_config_error` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 2:0 | `last_config_completion` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |

### Register `dre_dyn_fifo`

Name and offset are the vendor header's definition (struct member ce_dre_dyn_fifo). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 40:36 | `us_wrtrsp_queue_rdaddr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:28 | `us_wrtrsp_queue_wrtaddr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 26:24 | `us_ure_queue_rdaddr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 18:16 | `us_ure_queue_wrtaddr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12:8 | `ds_head_queue_rdaddr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:0 | `ds_head_queue_wrtaddr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_last_fifo`

Name and offset are the vendor header's definition (struct member ce_dre_last_fifo). The header gives no access direction or reset value; access is recorded as unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 40:36 | `us_wrtrsp_queue_rdaddr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 32:28 | `us_wrtrsp_queue_wrtaddr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 27:24 | `us_ure_queue_rdaddr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:16 | `us_ure_queue_wrtaddr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12:8 | `ds_head_queue_rdaddr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:0 | `ds_head_queue_wrtaddr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_maint_ds_head_q_data63_0`

Name and offset are the vendor header's definition (struct member ce_dre_maint_ds_head_q_data63_0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 32 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_maint_ds_head_q_data127_64`

Name and offset are the vendor header's definition (struct member ce_dre_maint_ds_head_q_data127_64). The header gives no access direction or reset value; access is recorded as unknown.

Array of 32 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_maint_ds_head_q_parity`

Name and offset are the vendor header's definition (struct member ce_dre_maint_ds_head_q_parity). The header gives no access direction or reset value; access is recorded as unknown.

Array of 32 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_maint_ds_data_q_data63_0`

Name and offset are the vendor header's definition (struct member ce_dre_maint_ds_data_q_data63_0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 256 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_maint_ds_data_q_data127_64`

Name and offset are the vendor header's definition (struct member ce_dre_maint_ds_data_q_data127_64). The header gives no access direction or reset value; access is recorded as unknown.

Array of 256 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_maint_ds_data_q_parity`

Name and offset are the vendor header's definition (struct member ce_dre_maint_ds_data_q_parity). The header gives no access direction or reset value; access is recorded as unknown.

Array of 256 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_maint_ure_us_rsp_q_data63_0`

Name and offset are the vendor header's definition (struct member ce_dre_maint_ure_us_rsp_q_data63_0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 8 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_maint_ure_us_rsp_q_data127_64`

Name and offset are the vendor header's definition (struct member ce_dre_maint_ure_us_rsp_q_data127_64). The header gives no access direction or reset value; access is recorded as unknown.

Array of 8 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_maint_ure_us_rsp_q_parity`

Name and offset are the vendor header's definition (struct member ce_dre_maint_ure_us_rsp_q_parity). The header gives no access direction or reset value; access is recorded as unknown.

Array of 8 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `dre_maint_us_wrt_rsp`

Name and offset are the vendor header's definition (struct member ce_dre_maint_us_wrt_rsp). The header gives no access direction or reset value; access is recorded as unknown.

Array of 32 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:0 | `data` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `hst_id_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `did` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `svi` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `hst_cmd_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `idis` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `sen` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `pen` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `bme` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `mde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ide` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `hst_stat_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `dpe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `sse` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `rma` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `rta` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `sta` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `mdpe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `clist` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `istat` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `hst_ccr_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:8 | `ccd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `rid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `hst_cls_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `hst_htr_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_id_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `did` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `svi` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_cmd_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `idis` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `sen` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `pen` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `bme` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `mde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ide` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_stat_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `dpe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `sse` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `rma` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `rta` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `sta` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `mdpe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `clist` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `istat` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_ccr_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:8 | `ccd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `rid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_cls_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_htr_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_bus_id_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `subbn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `sbn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `pbn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_iolb_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:8 | `iolimit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `iobase` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_secstat_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `dpe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `rse` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `rma` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `rta` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `sta` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `mdpe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_memlimit_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `memlimit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `membase` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_pmemlimit_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `pmemlimit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `pmembase` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_pmemubase_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `pmemubase` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_pmemulimit_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `pmemulimit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_ioulb_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `ioulimit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `ioubase` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_cptr_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `cptr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_bctrl_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `sbr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `sen` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `per` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_pcap_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29:25 | `imn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `si` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:20 | `dpt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:16 | `version` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `next` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `capid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_dcap_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:18 | `csp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `hpip` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:9 | `elal1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8:6 | `elal` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `etfs` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:3 | `pfs` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `mpss` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_dcon_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 14:12 | `mrrs` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `etfe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:5 | `mps` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `urre` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `fere` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `nere` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `cere` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_dstat_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3 | `urd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `fed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `ned` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ced` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_lcap_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `pn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17:15 | `l1el` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `l0el` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:10 | `aspms` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:4 | `mlw` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `mls` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_lcon_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `es` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `ccc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `rl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `ld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `rcb` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1:0 | `aspmc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_lstat_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 12 | `scc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `lt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `te` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:4 | `lw` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `ls` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_scap_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:19 | `psn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16:15 | `spls` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:7 | `splv` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `hpc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `hps` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `pip` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `aip` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `msp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `pcp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `abp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_scon_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `pcc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:8 | `pic` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:6 | `aic` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `hpie` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `ccie` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `pdce` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `msce` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `pfde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `abpe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_sstat_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `pds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `mss` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `cc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `pdc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `msc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `pfd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `abp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_rcon_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3 | `pie` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `sefee` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `senee` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `secee` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb1_rstat_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 17 | `pp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `ps` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `pri` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_id_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `did` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `svi` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_cmd_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `idis` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `sen` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `pen` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `bme` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `mde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ide` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_stat_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `dpe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `sse` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `rma` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `rta` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `sta` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `mdpe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `clist` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `istat` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_ccr_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:8 | `ccd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `rid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_cls_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `size` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_htr_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `type` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_bus_id_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `subbn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `sbn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `pbn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_iolb_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:8 | `iolimit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `iobase` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_secstat_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `dpe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14 | `rse` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 13 | `rma` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 12 | `rta` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `sta` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `mdpe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_memlimit_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `memlimit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `membase` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_pmemlimit_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `pmemlimit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `pmembase` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_pmemubase_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `pmemubase` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_pmemulimit_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `pmemulimit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_ioulb_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `ioulimit` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `ioubase` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_cptr_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `cptr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_bctrl_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `sbr` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `sen` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `per` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_pcap_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29:25 | `imn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 24 | `si` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 23:20 | `dpt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 19:16 | `version` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:8 | `next` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:0 | `capid` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_dcap_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:18 | `csp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `hpip` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:9 | `elal1` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8:6 | `elal` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `etfs` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4:3 | `pfs` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2:0 | `mpss` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_dcon_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 14:12 | `mrrs` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 8 | `etfe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:5 | `mps` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `urre` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `fere` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `nere` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `cere` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_dstat_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3 | `urd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `fed` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `ned` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `ced` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_lcap_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `pn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 17:15 | `l1el` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:12 | `l0el` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11:10 | `aspms` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:4 | `mlw` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `mls` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_lcon_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `es` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `ccc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `rl` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `ld` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `rcb` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1:0 | `aspmc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_lstat_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 12 | `scc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 11 | `lt` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 10 | `te` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:4 | `lw` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3:0 | `ls` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_scap_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:19 | `psn` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16:15 | `spls` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 14:7 | `splv` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 6 | `hpc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `hps` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `pip` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `aip` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `msp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `pcp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `abp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_scon_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `pcc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 9:8 | `pic` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 7:6 | `aic` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `hpie` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `ccie` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `pdce` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `msce` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `pfde` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `abpe` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_sstat_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `pds` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 5 | `mss` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 4 | `cc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 3 | `pdc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `msc` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `pfd` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `abp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_rcon_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3 | `pie` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 2 | `sefee` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 1 | `senee` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 0 | `secee` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

### Register `ppb2_rstat_comp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 17 | `pp` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 16 | `ps` | established |  | hwr2perl register table tio_01_mmrs.pm |  |
| 15:0 | `pri` | established |  | hwr2perl register table tio_01_mmrs.pm |  |

## Enums

### Enum `ure_pagesize`

| Label | Value | Grade | Source |
|---|---|---|---|
| `4k` | 0 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `16k` | 1 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `64k` | 2 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `128k` | 3 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |
| `256k` | 4 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `BUS_SRC_ID_SHFT` | 0x8 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (BUS_SRC_ID_SHFT) | Header comment: ce_ure_pipe_sel register bit masks & shifts |
| `DEV_SRC_ID_SHFT` | 0x3 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (DEV_SRC_ID_SHFT) | Header comment: ce_ure_pipe_sel register bit masks & shifts |
| `DRE_ADDR_MODE_SHFT` | 0x4 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (CE_DRE_ADDR_MODE_SHFT) | Header comment: ce_dre_config1 register bit masks and shifts |
| `E_CONFIG_BUS_MASK` | 0xff00000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (CE_E_CONFIG_BUS_MASK) | Header comment: CE PCI Enhanced Config Space shifts & masks. Bits of an enhanced configuration space offset that select the bus number. |
| `E_CONFIG_BUS_SHFT` | 0x14 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (CE_E_CONFIG_BUS_SHFT) | Header comment: CE PCI Enhanced Config Space shifts & masks |
| `E_CONFIG_DEVICE_MASK` | 0xf8000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (CE_E_CONFIG_DEVICE_MASK) | Header comment: CE PCI Enhanced Config Space shifts & masks. Bits of an enhanced configuration space offset that select the device number. |
| `E_CONFIG_DEVICE_SHFT` | 0xf | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (CE_E_CONFIG_DEVICE_SHFT) | Header comment: CE PCI Enhanced Config Space shifts & masks |
| `E_CONFIG_FUNC_MASK` | 0x7000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (CE_E_CONFIG_FUNC_MASK) | Header comment: CE PCI Enhanced Config Space shifts & masks. Bits of an enhanced configuration space offset that select the func number. |
| `E_CONFIG_FUNC_SHFT` | 0xc | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (CE_E_CONFIG_FUNC_SHFT) | Header comment: CE PCI Enhanced Config Space shifts & masks |
| `FNC_SRC_ID_SHFT` | 0x0 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (FNC_SRC_ID_SHFT) | Header comment: ce_ure_pipe_sel register bit masks & shifts |
| `HOST_BRIDGE_DEVICE_ID` | 0x4001 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (CE_HOST_BRIDGE_DEVICE_ID) | Header comment: CE Host Bridge Vendor/Device IDs |
| `HOST_BRIDGE_VENDOR_ID` | 0x10a9 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (CE_HOST_BRIDGE_VENDOR_ID) | Header comment: CE Host Bridge Vendor/Device IDs |
| `NUM_M3240_ATES` | 0x800 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (TIOCE_NUM_M3240_ATES) | Array extent of a register array in the header struct; the header has no comment here |
| `NUM_M40_ATES` | 0x1000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (TIOCE_NUM_M40_ATES) | Array extent of a register array in the header struct; the header has no comment here |
| `NUM_PORTS` | 0x2 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (TIOCE_NUM_PORTS) | Array extent of a register array in the header struct; the header has no comment here |
| `PART_NUM` | 0xce00 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (TIOCE_PART_NUM) | Header comment: CE ASIC part & mfgr information |
| `PIO_CONFIG_SPACE` | 0x4000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (CE_PIO_CONFIG_SPACE) | Header comment: PCI Compatible Config Space |
| `PIO_CONFIG_SPACE_LEN` | 0x4000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (CE_PIO_CONFIG_SPACE_LEN) | Header comment: PCI Compatible Config Space |
| `PIO_E_CONFIG_SPACE` | 0x10000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (CE_PIO_E_CONFIG_SPACE) | Header comment: PCI Enhanced Config Space |
| `PIO_E_CONFIG_SPACE_LEN` | 0x10000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (CE_PIO_E_CONFIG_SPACE_LEN) | Header comment: PCI Enhanced Config Space |
| `PIO_IO_SPACE` | 0x100000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (CE_PIO_IO_SPACE) | Header comment: PCI I/O Space |
| `PIO_IO_SPACE_ALIAS` | 0x8000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (CE_PIO_IO_SPACE_ALIAS) | Header comment: PCI I/O Space Alias |
| `PIO_IO_SPACE_ALIAS_LEN` | 0x8000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (CE_PIO_IO_SPACE_ALIAS_LEN) | Header comment: PCI I/O Space Alias |
| `PIO_IO_SPACE_LEN` | 0x100000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (CE_PIO_IO_SPACE_LEN) | Header comment: PCI I/O Space |
| `PIO_MEM_SPACE` | 0x200000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (CE_PIO_MEM_SPACE) | Header comment: PCI MEM Space |
| `PIO_MMR` | 0x0 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (CE_PIO_MMR) | Header comment: Local CE Registers Space |
| `PIO_MMR_LEN` | 0x4000000 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (CE_PIO_MMR_LEN) | Header comment: Local CE Registers Space |
| `PKT_TRAFIC_SHRT` | 0x10 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (PKT_TRAFIC_SHRT) | Header comment: ce_ure_pipe_sel register bit masks & shifts |
| `REV_A` | 0x1 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (TIOCE_REV_A) | Header comment: CE ASIC part & mfgr information |
| `SRC_ID` | 0x1 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (TIOCE_SRC_ID) | Header comment: CE ASIC part & mfgr information |
| `VIRT_PPB_DEVICE_ID` | 0x4002 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (CE_VIRT_PPB_DEVICE_ID) | Header comment: CE Virtual PPB Vendor/Device IDs |
| `VIRT_PPB_VENDOR_ID` | 0x10a9 | established | SGI Linux platform code, linux-5.3 pin 4d856f72c10e, arch/ia64/include/asm/sn/tioce.h (CE_VIRT_PPB_VENDOR_ID) | Header comment: CE Virtual PPB Vendor/Device IDs |
