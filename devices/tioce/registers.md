<!-- generated from devices/tioce/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 bc3a721d152c1657b1ac06ac7d1f4124adaf80a20422aaa7dc8c98a73396dca7 -->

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

### Register `adm_id`

Widget identification word: part 0xce00, source id 1, revision A = 1 (header constants). Revision A needs the access workaround described on the unit page. Name and offset are the vendor header's definition (struct member ce_adm_id). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_dyn_credit_status`

Name and offset are the vendor header's definition (struct member ce_adm_dyn_credit_status). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_last_credit_status`

Name and offset are the vendor header's definition (struct member ce_adm_last_credit_status). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_credit_limit`

Name and offset are the vendor header's definition (struct member ce_adm_credit_limit). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_force_credit`

Name and offset are the vendor header's definition (struct member ce_adm_force_credit). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_control`

Name and offset are the vendor header's definition (struct member ce_adm_control). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_mmr_chn_timeout`

Name and offset are the vendor header's definition (struct member ce_adm_mmr_chn_timeout). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_ssp_ure_timeout`

Name and offset are the vendor header's definition (struct member ce_adm_ssp_ure_timeout). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_ssp_dre_timeout`

Name and offset are the vendor header's definition (struct member ce_adm_ssp_dre_timeout). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_ssp_debug_sel`

Name and offset are the vendor header's definition (struct member ce_adm_ssp_debug_sel). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_int_status`

Interrupt status. Bit n is the interrupt source named by the header (error, link 1 and 2 errors, PCIe error, hot-plug events per port, INTA to INTD of each port, message slots 0 to 3, power-management events). The provider reads it on revision A before forcing an interrupt. Name and offset are the vendor header's definition (struct member ce_adm_int_status). The header gives no access direction or reset value; access r: the provider only reads it (to test a source before forcing an interrupt); every write goes through the alias register (the linux-5.3 provider), so a write to this address is not shown. Field layout: the header defines the bit position of every source. Bit 14 is also named as the first message slot. Bits 18 to 21 and above 23 have no definition.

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

### Register `adm_error_overflow`

Name and offset are the vendor header's definition (struct member ce_adm_error_overflow). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_error_overflow_alias`

Name and offset are the vendor header's definition (struct member ce_adm_error_overflow_alias). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_tnum_error`

Name and offset are the vendor header's definition (struct member ce_adm_tnum_error). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_mmr_err_detail`

Name and offset are the vendor header's definition (struct member ce_adm_mmr_err_detail). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_msg_sram_perr_detail`

Name and offset are the vendor header's definition (struct member ce_adm_msg_sram_perr_detail). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_bap_sram_perr_detail`

Name and offset are the vendor header's definition (struct member ce_adm_bap_sram_perr_detail). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_ce_sram_perr_detail`

Name and offset are the vendor header's definition (struct member ce_adm_ce_sram_perr_detail). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_ce_credit_oflow_detail`

Name and offset are the vendor header's definition (struct member ce_adm_ce_credit_oflow_detail). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_tx_link_idle_max_timer`

Name and offset are the vendor header's definition (struct member ce_adm_tx_link_idle_max_timer). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_pcie_debug_sel`

Name and offset are the vendor header's definition (struct member ce_adm_pcie_debug_sel). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_pcie_debug_sel_top`

Name and offset are the vendor header's definition (struct member ce_adm_pcie_debug_sel_top). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_pcie_debug_lat_sel_lo_top`

Name and offset are the vendor header's definition (struct member ce_adm_pcie_debug_lat_sel_lo_top). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_pcie_debug_lat_sel_hi_top`

Name and offset are the vendor header's definition (struct member ce_adm_pcie_debug_lat_sel_hi_top). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_pcie_debug_trig_sel_top`

Name and offset are the vendor header's definition (struct member ce_adm_pcie_debug_trig_sel_top). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_pcie_debug_trig_lat_sel_lo_top`

Name and offset are the vendor header's definition (struct member ce_adm_pcie_debug_trig_lat_sel_lo_top). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_pcie_debug_trig_lat_sel_hi_top`

Name and offset are the vendor header's definition (struct member ce_adm_pcie_debug_trig_lat_sel_hi_top). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_pcie_trig_compare_top`

Name and offset are the vendor header's definition (struct member ce_adm_pcie_trig_compare_top). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_pcie_trig_compare_en_top`

Name and offset are the vendor header's definition (struct member ce_adm_pcie_trig_compare_en_top). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_ssp_debug_sel_top`

Name and offset are the vendor header's definition (struct member ce_adm_ssp_debug_sel_top). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_ssp_debug_lat_sel_lo_top`

Name and offset are the vendor header's definition (struct member ce_adm_ssp_debug_lat_sel_lo_top). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_ssp_debug_lat_sel_hi_top`

Name and offset are the vendor header's definition (struct member ce_adm_ssp_debug_lat_sel_hi_top). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_ssp_debug_trig_sel_top`

Name and offset are the vendor header's definition (struct member ce_adm_ssp_debug_trig_sel_top). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_ssp_debug_trig_lat_sel_lo_top`

Name and offset are the vendor header's definition (struct member ce_adm_ssp_debug_trig_lat_sel_lo_top). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_ssp_debug_trig_lat_sel_hi_top`

Name and offset are the vendor header's definition (struct member ce_adm_ssp_debug_trig_lat_sel_hi_top). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_ssp_trig_compare_top`

Name and offset are the vendor header's definition (struct member ce_adm_ssp_trig_compare_top). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_ssp_trig_compare_en_top`

Name and offset are the vendor header's definition (struct member ce_adm_ssp_trig_compare_en_top). The header gives no access direction or reset value; access is recorded as unknown.

### Register `adm_bap_ctrl`

Name and offset are the vendor header's definition (struct member ce_adm_bap_ctrl). The header gives no access direction or reset value; access is recorded as unknown.

### Register `msg_buf_data63_0`

Name and offset are the vendor header's definition (struct member ce_msg_buf_data63_0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 35 registers, stride 8.

### Register `msg_buf_data127_64`

Name and offset are the vendor header's definition (struct member ce_msg_buf_data127_64). The header gives no access direction or reset value; access is recorded as unknown.

Array of 35 registers, stride 8.

### Register `msg_buf_parity`

Name and offset are the vendor header's definition (struct member ce_msg_buf_parity). The header gives no access direction or reset value; access is recorded as unknown.

Array of 35 registers, stride 8.

### Register `lsi_lpu_id`

Name and offset are the vendor header's definition (struct member ce_lsi_lpu_id). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_rst`

Name and offset are the vendor header's definition (struct member ce_lsi_rst). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_dbg_stat`

Name and offset are the vendor header's definition (struct member ce_lsi_dbg_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_dbg_cfg`

Name and offset are the vendor header's definition (struct member ce_lsi_dbg_cfg). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_ltssm_ctrl`

Name and offset are the vendor header's definition (struct member ce_lsi_ltssm_ctrl). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_lk_stat`

Name and offset are the vendor header's definition (struct member ce_lsi_lk_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_int_and_stat`

Name and offset are the vendor header's definition (struct member ce_lsi_int_and_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_int_mask`

Name and offset are the vendor header's definition (struct member ce_lsi_int_mask). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_lk_perf_cnt_sel`

Name and offset are the vendor header's definition (struct member ce_lsi_lk_perf_cnt_sel). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_lk_perf_cnt_ctrl`

Name and offset are the vendor header's definition (struct member ce_lsi_lk_perf_cnt_ctrl). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_lk_perf_cnt1`

Name and offset are the vendor header's definition (struct member ce_lsi_lk_perf_cnt1). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_lk_perf_cnt1_test`

Name and offset are the vendor header's definition (struct member ce_lsi_lk_perf_cnt1_test). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_lk_perf_cnt2`

Name and offset are the vendor header's definition (struct member ce_lsi_lk_perf_cnt2). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_lk_perf_cnt2_test`

Name and offset are the vendor header's definition (struct member ce_lsi_lk_perf_cnt2_test). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_lk_lyr_cfg`

Name and offset are the vendor header's definition (struct member ce_lsi_lk_lyr_cfg). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_lk_lyr_status`

Name and offset are the vendor header's definition (struct member ce_lsi_lk_lyr_status). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_lk_lyr_int_stat`

Name and offset are the vendor header's definition (struct member ce_lsi_lk_lyr_int_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_lk_ly_int_stat_test`

Name and offset are the vendor header's definition (struct member ce_lsi_lk_ly_int_stat_test). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_lk_ly_int_stat_mask`

Name and offset are the vendor header's definition (struct member ce_lsi_lk_ly_int_stat_mask). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_fc_upd_ctl`

Name and offset are the vendor header's definition (struct member ce_lsi_fc_upd_ctl). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_flw_ctl_upd_to_timer`

Name and offset are the vendor header's definition (struct member ce_lsi_flw_ctl_upd_to_timer). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_flw_ctl_upd_timer0`

Name and offset are the vendor header's definition (struct member ce_lsi_flw_ctl_upd_timer0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_flw_ctl_upd_timer1`

Name and offset are the vendor header's definition (struct member ce_lsi_flw_ctl_upd_timer1). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_freq_nak_lat_thrsh`

Name and offset are the vendor header's definition (struct member ce_lsi_freq_nak_lat_thrsh). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_ack_nak_lat_tmr`

Name and offset are the vendor header's definition (struct member ce_lsi_ack_nak_lat_tmr). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_rply_tmr_thr`

Name and offset are the vendor header's definition (struct member ce_lsi_rply_tmr_thr). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_rply_tmr`

Name and offset are the vendor header's definition (struct member ce_lsi_rply_tmr). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_rply_num_stat`

Name and offset are the vendor header's definition (struct member ce_lsi_rply_num_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_rty_buf_max_addr`

Name and offset are the vendor header's definition (struct member ce_lsi_rty_buf_max_addr). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_rty_fifo_ptr`

Name and offset are the vendor header's definition (struct member ce_lsi_rty_fifo_ptr). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_rty_fifo_rd_wr_ptr`

Name and offset are the vendor header's definition (struct member ce_lsi_rty_fifo_rd_wr_ptr). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_rty_fifo_cred`

Name and offset are the vendor header's definition (struct member ce_lsi_rty_fifo_cred). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_seq_cnt`

Name and offset are the vendor header's definition (struct member ce_lsi_seq_cnt). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_ack_sent_seq_num`

Name and offset are the vendor header's definition (struct member ce_lsi_ack_sent_seq_num). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_seq_cnt_fifo_max_addr`

Name and offset are the vendor header's definition (struct member ce_lsi_seq_cnt_fifo_max_addr). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_seq_cnt_fifo_ptr`

Name and offset are the vendor header's definition (struct member ce_lsi_seq_cnt_fifo_ptr). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_seq_cnt_rd_wr_ptr`

Name and offset are the vendor header's definition (struct member ce_lsi_seq_cnt_rd_wr_ptr). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_tx_lk_ts_ctl`

Name and offset are the vendor header's definition (struct member ce_lsi_tx_lk_ts_ctl). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_mem_addr_ctl`

Name and offset are the vendor header's definition (struct member ce_lsi_mem_addr_ctl). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_mem_d_ld0`

Name and offset are the vendor header's definition (struct member ce_lsi_mem_d_ld0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_mem_d_ld1`

Name and offset are the vendor header's definition (struct member ce_lsi_mem_d_ld1). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_mem_d_ld2`

Name and offset are the vendor header's definition (struct member ce_lsi_mem_d_ld2). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_mem_d_ld3`

Name and offset are the vendor header's definition (struct member ce_lsi_mem_d_ld3). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_mem_d_ld4`

Name and offset are the vendor header's definition (struct member ce_lsi_mem_d_ld4). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_rty_d_cnt`

Name and offset are the vendor header's definition (struct member ce_lsi_rty_d_cnt). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_seq_buf_cnt`

Name and offset are the vendor header's definition (struct member ce_lsi_seq_buf_cnt). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_seq_buf_bt_d`

Name and offset are the vendor header's definition (struct member ce_lsi_seq_buf_bt_d). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_ack_lat_thr`

Name and offset are the vendor header's definition (struct member ce_lsi_ack_lat_thr). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_nxt_rcv_seq_1_cntr`

Name and offset are the vendor header's definition (struct member ce_lsi_nxt_rcv_seq_1_cntr). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_unsp_dllp_rcvd`

Name and offset are the vendor header's definition (struct member ce_lsi_unsp_dllp_rcvd). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_rcv_lk_ts_ctl`

Name and offset are the vendor header's definition (struct member ce_lsi_rcv_lk_ts_ctl). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_phy_lyr_cfg`

Name and offset are the vendor header's definition (struct member ce_lsi_phy_lyr_cfg). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_phy_lyr_int_stat`

Name and offset are the vendor header's definition (struct member ce_lsi_phy_lyr_int_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_phy_lyr_int_stat_test`

Name and offset are the vendor header's definition (struct member ce_lsi_phy_lyr_int_stat_test). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_phy_lyr_int_mask`

Name and offset are the vendor header's definition (struct member ce_lsi_phy_lyr_int_mask). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_rcv_phy_cfg`

Name and offset are the vendor header's definition (struct member ce_lsi_rcv_phy_cfg). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_rcv_phy_stat1`

Name and offset are the vendor header's definition (struct member ce_lsi_rcv_phy_stat1). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_rcv_phy_stat2`

Name and offset are the vendor header's definition (struct member ce_lsi_rcv_phy_stat2). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_rcv_phy_stat3`

Name and offset are the vendor header's definition (struct member ce_lsi_rcv_phy_stat3). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_rcv_phy_int_stat`

Name and offset are the vendor header's definition (struct member ce_lsi_rcv_phy_int_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_rcv_phy_int_stat_test`

Name and offset are the vendor header's definition (struct member ce_lsi_rcv_phy_int_stat_test). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_rcv_phy_int_mask`

Name and offset are the vendor header's definition (struct member ce_lsi_rcv_phy_int_mask). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_tx_phy_cfg`

Name and offset are the vendor header's definition (struct member ce_lsi_tx_phy_cfg). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_tx_phy_stat`

Name and offset are the vendor header's definition (struct member ce_lsi_tx_phy_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_tx_phy_int_stat`

Name and offset are the vendor header's definition (struct member ce_lsi_tx_phy_int_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_tx_phy_int_stat_test`

Name and offset are the vendor header's definition (struct member ce_lsi_tx_phy_int_stat_test). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_tx_phy_int_mask`

Name and offset are the vendor header's definition (struct member ce_lsi_tx_phy_int_mask). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_tx_phy_stat2`

Name and offset are the vendor header's definition (struct member ce_lsi_tx_phy_stat2). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_ltssm_cfg1`

Name and offset are the vendor header's definition (struct member ce_lsi_ltssm_cfg1). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_ltssm_cfg2`

Name and offset are the vendor header's definition (struct member ce_lsi_ltssm_cfg2). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_ltssm_cfg3`

Name and offset are the vendor header's definition (struct member ce_lsi_ltssm_cfg3). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_ltssm_cfg4`

Name and offset are the vendor header's definition (struct member ce_lsi_ltssm_cfg4). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_ltssm_cfg5`

Name and offset are the vendor header's definition (struct member ce_lsi_ltssm_cfg5). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_ltssm_stat1`

Name and offset are the vendor header's definition (struct member ce_lsi_ltssm_stat1). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_ltssm_stat2`

Name and offset are the vendor header's definition (struct member ce_lsi_ltssm_stat2). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_ltssm_int_stat`

Name and offset are the vendor header's definition (struct member ce_lsi_ltssm_int_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_ltssm_int_stat_test`

Name and offset are the vendor header's definition (struct member ce_lsi_ltssm_int_stat_test). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_ltssm_int_mask`

Name and offset are the vendor header's definition (struct member ce_lsi_ltssm_int_mask). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_ltssm_stat_wr_en`

Name and offset are the vendor header's definition (struct member ce_lsi_ltssm_stat_wr_en). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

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

### Register `lsi_gb_cfg3`

Name and offset are the vendor header's definition (struct member ce_lsi_gb_cfg3). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_gb_cfg4`

Name and offset are the vendor header's definition (struct member ce_lsi_gb_cfg4). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_gb_stat`

Name and offset are the vendor header's definition (struct member ce_lsi_gb_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_gb_int_stat`

Name and offset are the vendor header's definition (struct member ce_lsi_gb_int_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_gb_int_stat_test`

Name and offset are the vendor header's definition (struct member ce_lsi_gb_int_stat_test). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_gb_int_mask`

Name and offset are the vendor header's definition (struct member ce_lsi_gb_int_mask). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_gb_pwr_dn1`

Name and offset are the vendor header's definition (struct member ce_lsi_gb_pwr_dn1). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `lsi_gb_pwr_dn2`

Name and offset are the vendor header's definition (struct member ce_lsi_gb_pwr_dn2). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 4096.

### Register `crm_debug_mux`

Name and offset are the vendor header's definition (struct member ce_crm_debug_mux). The header gives no access direction or reset value; access is recorded as unknown.

### Register `crm_ssp_err_cmd_wrd`

Name and offset are the vendor header's definition (struct member ce_crm_ssp_err_cmd_wrd). The header gives no access direction or reset value; access is recorded as unknown.

### Register `crm_ssp_err_addr`

Name and offset are the vendor header's definition (struct member ce_crm_ssp_err_addr). The header gives no access direction or reset value; access is recorded as unknown.

### Register `crm_ssp_err_syn`

Name and offset are the vendor header's definition (struct member ce_crm_ssp_err_syn). The header gives no access direction or reset value; access is recorded as unknown.

### Register `cxm_dyn_credit_status`

Name and offset are the vendor header's definition (struct member ce_cxm_dyn_credit_status). The header gives no access direction or reset value; access is recorded as unknown.

### Register `cxm_last_credit_status`

Name and offset are the vendor header's definition (struct member ce_cxm_last_credit_status). The header gives no access direction or reset value; access is recorded as unknown.

### Register `cxm_credit_limit`

Name and offset are the vendor header's definition (struct member ce_cxm_credit_limit). The header gives no access direction or reset value; access is recorded as unknown.

### Register `cxm_force_credit`

Name and offset are the vendor header's definition (struct member ce_cxm_force_credit). The header gives no access direction or reset value; access is recorded as unknown.

### Register `cxm_disable_bypass`

Name and offset are the vendor header's definition (struct member ce_cxm_disable_bypass). The header gives no access direction or reset value; access is recorded as unknown.

### Register `cxm_debug_mux`

Name and offset are the vendor header's definition (struct member ce_cxm_debug_mux). The header gives no access direction or reset value; access is recorded as unknown.

### Register `dtl_dtdr_credit_limit`

Name and offset are the vendor header's definition (struct member ce_dtl_dtdr_credit_limit). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 8192.

### Register `dtl_dtdr_credit_force`

Name and offset are the vendor header's definition (struct member ce_dtl_dtdr_credit_force). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 8192.

### Register `dtl_dyn_credit_status`

Name and offset are the vendor header's definition (struct member ce_dtl_dyn_credit_status). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 8192.

### Register `dtl_dtl_last_credit_stat`

Name and offset are the vendor header's definition (struct member ce_dtl_dtl_last_credit_stat). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 8192.

### Register `dtl_dtl_ctrl`

Name and offset are the vendor header's definition (struct member ce_dtl_dtl_ctrl). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 8192.

### Register `dtl_debug_sel`

Name and offset are the vendor header's definition (struct member ce_dtl_debug_sel). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 8192.

### Register `utl_utl_ctrl`

Name and offset are the vendor header's definition (struct member ce_utl_utl_ctrl). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 8192.

### Register `utl_debug_sel`

Name and offset are the vendor header's definition (struct member ce_utl_debug_sel). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2 registers, stride 8192.

### Register `ure_dyn_credit_status`

Name and offset are the vendor header's definition (struct member ce_ure_dyn_credit_status). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_last_credit_status`

Name and offset are the vendor header's definition (struct member ce_ure_last_credit_status). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_credit_limit`

Name and offset are the vendor header's definition (struct member ce_ure_credit_limit). The header gives no access direction or reset value; access is recorded as unknown.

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

### Register `ure_debug_sel`

Name and offset are the vendor header's definition (struct member ce_ure_debug_sel). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_pcie_debug_sel`

Name and offset are the vendor header's definition (struct member ce_ure_pcie_debug_sel). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_ssp_err_cmd_wrd`

Name and offset are the vendor header's definition (struct member ce_ure_ssp_err_cmd_wrd). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_ssp_err_addr`

Name and offset are the vendor header's definition (struct member ce_ure_ssp_err_addr). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_page_map`

Upstream request engine page size map. The provider clears the page-size field and sets it to the 256 KiB encoding (4) at attach, the largest the code uses; the 32/40-bit entries are then 256 KiB pages. Name and offset are the vendor header's definition (struct member ce_ure_page_map). The header gives no access direction or reset value; access is recorded as unknown. Field layout from the header. The pagesize field holds the encodings the header names (0 to 4); 5 to 7 are unknown. The provider uses 4.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6:4 | `pagesize` | established | ure_pagesize (4k=0, 16k=1, 64k=2, 128k=3, 256k=4) | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 1 | `ate40_enable` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 0 | `ate3240_enable` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |

### Register `ure_dir_map`

Upstream request engine direct map, one per port. For 32-bit direct DMA the provider stores the target's coretalk address with the low 30 bits cleared (a 1 GiB-aligned base), reads it back to flush, and refcounts users: a second user needs the same base. Name and offset are the vendor header's definition (struct member ce_ure_dir_map). The header gives no access direction or reset value; access rw: the provider writes the base and reads it back to flush (the linux-5.3 provider).

Array of 2 registers, stride 8.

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

### Register `ure_pcie1_credits_used`

Name and offset are the vendor header's definition (struct member ce_ure_pcie1_credits_used). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_pcie1_credit_limit`

Name and offset are the vendor header's definition (struct member ce_ure_pcie1_credit_limit). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_pcie2_credits_sent`

Name and offset are the vendor header's definition (struct member ce_ure_pcie2_credits_sent). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_pcie2_credits_used`

Name and offset are the vendor header's definition (struct member ce_ure_pcie2_credits_used). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_pcie2_credit_limit`

Name and offset are the vendor header's definition (struct member ce_ure_pcie2_credit_limit). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_pcie_force_credit`

Name and offset are the vendor header's definition (struct member ce_ure_pcie_force_credit). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_rd_tnum_val`

Name and offset are the vendor header's definition (struct member ce_ure_rd_tnum_val). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_rd_tnum_rsp_rcvd`

Name and offset are the vendor header's definition (struct member ce_ure_rd_tnum_rsp_rcvd). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_rd_tnum_esent_timer`

Name and offset are the vendor header's definition (struct member ce_ure_rd_tnum_esent_timer). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_rd_tnum_error`

Name and offset are the vendor header's definition (struct member ce_ure_rd_tnum_error). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_rd_tnum_first_cl`

Name and offset are the vendor header's definition (struct member ce_ure_rd_tnum_first_cl). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_rd_tnum_link_buf`

Name and offset are the vendor header's definition (struct member ce_ure_rd_tnum_link_buf). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_wr_tnum_val`

Name and offset are the vendor header's definition (struct member ce_ure_wr_tnum_val). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_sram_err_addr0`

Name and offset are the vendor header's definition (struct member ce_ure_sram_err_addr0). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_sram_err_addr1`

Name and offset are the vendor header's definition (struct member ce_ure_sram_err_addr1). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_sram_err_addr2`

Name and offset are the vendor header's definition (struct member ce_ure_sram_err_addr2). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_sram_rd_addr0`

Name and offset are the vendor header's definition (struct member ce_ure_sram_rd_addr0). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_sram_rd_addr1`

Name and offset are the vendor header's definition (struct member ce_ure_sram_rd_addr1). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_sram_rd_addr2`

Name and offset are the vendor header's definition (struct member ce_ure_sram_rd_addr2). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_sram_wr_addr0`

Name and offset are the vendor header's definition (struct member ce_ure_sram_wr_addr0). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_sram_wr_addr1`

Name and offset are the vendor header's definition (struct member ce_ure_sram_wr_addr1). The header gives no access direction or reset value; access is recorded as unknown.

### Register `ure_sram_wr_addr2`

Name and offset are the vendor header's definition (struct member ce_ure_sram_wr_addr2). The header gives no access direction or reset value; access is recorded as unknown.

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

### Register `ure_maint_ups_dat1_data127_64`

Name and offset are the vendor header's definition (struct member ce_ure_maint_ups_dat1_data127_64). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

### Register `ure_maint_ups_dat1_parity`

Name and offset are the vendor header's definition (struct member ce_ure_maint_ups_dat1_parity). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

### Register `ure_maint_ups_hdr1_data63_0`

Name and offset are the vendor header's definition (struct member ce_ure_maint_ups_hdr1_data63_0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

### Register `ure_maint_ups_hdr1_data127_64`

Name and offset are the vendor header's definition (struct member ce_ure_maint_ups_hdr1_data127_64). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

### Register `ure_maint_ups_hdr1_parity`

Name and offset are the vendor header's definition (struct member ce_ure_maint_ups_hdr1_parity). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

### Register `ure_maint_ups_dat2_data63_0`

Name and offset are the vendor header's definition (struct member ce_ure_maint_ups_dat2_data63_0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

### Register `ure_maint_ups_dat2_data127_64`

Name and offset are the vendor header's definition (struct member ce_ure_maint_ups_dat2_data127_64). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

### Register `ure_maint_ups_dat2_parity`

Name and offset are the vendor header's definition (struct member ce_ure_maint_ups_dat2_parity). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

### Register `ure_maint_ups_hdr2_data63_0`

Name and offset are the vendor header's definition (struct member ce_ure_maint_ups_hdr2_data63_0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

### Register `ure_maint_ups_hdr2_data127_64`

Name and offset are the vendor header's definition (struct member ce_ure_maint_ups_hdr2_data127_64). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

### Register `ure_maint_ups_hdr2_parity`

Name and offset are the vendor header's definition (struct member ce_ure_maint_ups_hdr2_parity). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

### Register `ure_maint_dns_dat_data63_0`

Name and offset are the vendor header's definition (struct member ce_ure_maint_dns_dat_data63_0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

### Register `ure_maint_dns_dat_data127_64`

Name and offset are the vendor header's definition (struct member ce_ure_maint_dns_dat_data127_64). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

### Register `ure_maint_dns_dat_parity`

Name and offset are the vendor header's definition (struct member ce_ure_maint_dns_dat_parity). The header gives no access direction or reset value; access is recorded as unknown.

Array of 512 registers, stride 8.

### Register `ure_maint_dns_hdr_data31_0`

Name and offset are the vendor header's definition (struct member ce_ure_maint_dns_hdr_data31_0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 64 registers, stride 8.

### Register `ure_maint_dns_hdr_data95_32`

Name and offset are the vendor header's definition (struct member ce_ure_maint_dns_hdr_data95_32). The header gives no access direction or reset value; access is recorded as unknown.

Array of 64 registers, stride 8.

### Register `ure_maint_dns_hdr_parity`

Name and offset are the vendor header's definition (struct member ce_ure_maint_dns_hdr_parity). The header gives no access direction or reset value; access is recorded as unknown.

Array of 64 registers, stride 8.

### Register `ure_maint_rci_data41_0`

Name and offset are the vendor header's definition (struct member ce_ure_maint_rci_data41_0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 64 registers, stride 8.

### Register `ure_maint_rci_data69_42`

Name and offset are the vendor header's definition (struct member ce_ure_maint_rci_data69_42). The header gives no access direction or reset value; access is recorded as unknown.

Array of 64 registers, stride 8.

### Register `ure_maint_rspq`

Name and offset are the vendor header's definition (struct member ce_ure_maint_rspq). The header gives no access direction or reset value; access is recorded as unknown.

Array of 64 registers, stride 8.

### Register `adm_maint_bap_buf_data63_0`

Name and offset are the vendor header's definition (struct member ce_adm_maint_bap_buf_data63_0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 258 registers, stride 8.

### Register `adm_maint_bap_buf_data127_64`

Name and offset are the vendor header's definition (struct member ce_adm_maint_bap_buf_data127_64). The header gives no access direction or reset value; access is recorded as unknown.

Array of 258 registers, stride 8.

### Register `adm_maint_bap_buf_parity`

Name and offset are the vendor header's definition (struct member ce_adm_maint_bap_buf_parity). The header gives no access direction or reset value; access is recorded as unknown.

Array of 258 registers, stride 8.

### Register `ure_ate40`

Upstream request engine 40-bit address translation entries, 4096 entries. The provider uses 64 MiB pages: bus address 0x4000000000 plus index times 64 MiB. Entry bit 63 valid, bit 62 message-signalled interrupt (not capable here), the rest the page-aligned coretalk address. Name and offset are the vendor header's definition (struct member ce_ure_ate40). The header gives no access direction or reset value; access is recorded as unknown.

Array of 4096 registers, stride 8.

### Register `ure_ate3240`

Upstream request engine 32/40-bit address translation entries, 2048 entries. Entries 0 to 31 serve port 1 and 32 to 63 port 2 for 16 GiB super-page mappings; entries 64 and up map the 32-bit window in 256 KiB pages from bus address 0. Same entry layout as ce_ure_ate40, and message-signalled interrupt capable. Name and offset are the vendor header's definition (struct member ce_ure_ate3240). The header gives no access direction or reset value; access is recorded as unknown.

Array of 2048 registers, stride 8.

### Register `dre_dyn_credit_status1`

Name and offset are the vendor header's definition (struct member ce_dre_dyn_credit_status1). The header gives no access direction or reset value; access is recorded as unknown.

### Register `dre_dyn_credit_status2`

Name and offset are the vendor header's definition (struct member ce_dre_dyn_credit_status2). The header gives no access direction or reset value; access is recorded as unknown.

### Register `dre_last_credit_status1`

Name and offset are the vendor header's definition (struct member ce_dre_last_credit_status1). The header gives no access direction or reset value; access is recorded as unknown.

### Register `dre_last_credit_status2`

Name and offset are the vendor header's definition (struct member ce_dre_last_credit_status2). The header gives no access direction or reset value; access is recorded as unknown.

### Register `dre_credit_limit1`

Name and offset are the vendor header's definition (struct member ce_dre_credit_limit1). The header gives no access direction or reset value; access is recorded as unknown.

### Register `dre_credit_limit2`

Name and offset are the vendor header's definition (struct member ce_dre_credit_limit2). The header gives no access direction or reset value; access is recorded as unknown.

### Register `dre_force_credit1`

Name and offset are the vendor header's definition (struct member ce_dre_force_credit1). The header gives no access direction or reset value; access is recorded as unknown.

### Register `dre_force_credit2`

Name and offset are the vendor header's definition (struct member ce_dre_force_credit2). The header gives no access direction or reset value; access is recorded as unknown.

### Register `dre_debug_mux1`

Name and offset are the vendor header's definition (struct member ce_dre_debug_mux1). The header gives no access direction or reset value; access is recorded as unknown.

### Register `dre_debug_mux2`

Name and offset are the vendor header's definition (struct member ce_dre_debug_mux2). The header gives no access direction or reset value; access is recorded as unknown.

### Register `dre_ssp_err_cmd_wrd`

Name and offset are the vendor header's definition (struct member ce_dre_ssp_err_cmd_wrd). The header gives no access direction or reset value; access is recorded as unknown.

### Register `dre_ssp_err_addr`

Name and offset are the vendor header's definition (struct member ce_dre_ssp_err_addr). The header gives no access direction or reset value; access is recorded as unknown.

### Register `dre_comp_err_cmd_wrd`

Name and offset are the vendor header's definition (struct member ce_dre_comp_err_cmd_wrd). The header gives no access direction or reset value; access is recorded as unknown.

### Register `dre_comp_err_addr`

Downstream request engine completion error address. The provider ORs zero into it at attach, after setting the interrupt and error summary alias bits, so the value is read and written back unchanged. Name and offset are the vendor header's definition (struct member ce_dre_comp_err_addr). The header gives no access direction or reset value; access rw: the provider reads it, ORs in zero and writes it back (the linux-5.3 provider).

### Register `dre_req_status`

Name and offset are the vendor header's definition (struct member ce_dre_req_status). The header gives no access direction or reset value; access is recorded as unknown.

### Register `dre_config1`

Name and offset are the vendor header's definition (struct member ce_dre_config1). The header gives no access direction or reset value; access is recorded as unknown. Header-defined bits 0 to 3. The address mode field starts at bit 4 (constant DRE_ADDR_MODE_SHFT); its width and values are unknown, so it is not a field.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3 | `sup_io_comp_error` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 2 | `sup_config_comp_error` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 1 | `dyn_ro_enable` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |
| 0 | `ro_enable` | established |  | SGI Linux platform code, linux-5.3 pin 4d856f72c10e: arch/ia64/include/asm/sn/tioce.h, tioce_provider.h, arch/ia64/sn/pci/tioce_provider.c |  |

### Register `dre_config2`

Name and offset are the vendor header's definition (struct member ce_dre_config2). The header gives no access direction or reset value; access is recorded as unknown.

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

### Register `dre_last_fifo`

Name and offset are the vendor header's definition (struct member ce_dre_last_fifo). The header gives no access direction or reset value; access is recorded as unknown.

### Register `dre_maint_ds_head_q_data63_0`

Name and offset are the vendor header's definition (struct member ce_dre_maint_ds_head_q_data63_0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 32 registers, stride 8.

### Register `dre_maint_ds_head_q_data127_64`

Name and offset are the vendor header's definition (struct member ce_dre_maint_ds_head_q_data127_64). The header gives no access direction or reset value; access is recorded as unknown.

Array of 32 registers, stride 8.

### Register `dre_maint_ds_head_q_parity`

Name and offset are the vendor header's definition (struct member ce_dre_maint_ds_head_q_parity). The header gives no access direction or reset value; access is recorded as unknown.

Array of 32 registers, stride 8.

### Register `dre_maint_ds_data_q_data63_0`

Name and offset are the vendor header's definition (struct member ce_dre_maint_ds_data_q_data63_0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 256 registers, stride 8.

### Register `dre_maint_ds_data_q_data127_64`

Name and offset are the vendor header's definition (struct member ce_dre_maint_ds_data_q_data127_64). The header gives no access direction or reset value; access is recorded as unknown.

Array of 256 registers, stride 8.

### Register `dre_maint_ds_data_q_parity`

Name and offset are the vendor header's definition (struct member ce_dre_maint_ds_data_q_parity). The header gives no access direction or reset value; access is recorded as unknown.

Array of 256 registers, stride 8.

### Register `dre_maint_ure_us_rsp_q_data63_0`

Name and offset are the vendor header's definition (struct member ce_dre_maint_ure_us_rsp_q_data63_0). The header gives no access direction or reset value; access is recorded as unknown.

Array of 8 registers, stride 8.

### Register `dre_maint_ure_us_rsp_q_data127_64`

Name and offset are the vendor header's definition (struct member ce_dre_maint_ure_us_rsp_q_data127_64). The header gives no access direction or reset value; access is recorded as unknown.

Array of 8 registers, stride 8.

### Register `dre_maint_ure_us_rsp_q_parity`

Name and offset are the vendor header's definition (struct member ce_dre_maint_ure_us_rsp_q_parity). The header gives no access direction or reset value; access is recorded as unknown.

Array of 8 registers, stride 8.

### Register `dre_maint_us_wrt_rsp`

Name and offset are the vendor header's definition (struct member ce_dre_maint_us_wrt_rsp). The header gives no access direction or reset value; access is recorded as unknown.

Array of 32 registers, stride 8.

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
