<!-- generated from devices/shub/registers-extra.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 a71713403859bad3f91cd418609dac5ba4576ee740d831c7ff0a314da65ada1c -->

# SHub 1 registers listed by SGI's IST 3.24 register table

Registers of the SHub 1 table that devices/shub/registers.toml did not record: names, offsets, fields and reserved bits. Kept apart from registers.toml so the SHub 2 overlay does not inherit SHub 1 offsets. Offsets are node-relative. Widths are derived from the fields (the table states none) and access is unknown. No reset values are taken: the table gives zero for every register. The words give the per-element layouts of two register arrays in registers.toml.

Unit `shub_extra`, macro prefix `SHUB`.
Default source: hwr2perl register table shub_01_mmrs.pm.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `misc_err_hdr_lower` | 0x100000088 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `misc_err_hdr_upper` | 0x100000090 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `dir_uc_err_hdr_lower` | 0x100000098 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `dir_uc_err_hdr_upper` | 0x1000000a0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `dir_cor_err_hdr_lower` | 0x1000000a8 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `dir_cor_err_hdr_upper` | 0x1000000b0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `mem_error_overflow` | 0x1000000c8 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `mem_error_overflow_alias` | 0x1000000d0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `mem_error_mask` | 0x1000000d8 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `x_phase_cfg` | 0x100010018 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `y_phase_cfg` | 0x100010038 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_md_rq_crd_ctl` | 0x100010070 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_md_rq_crd_ctl` | 0x100010080 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_md_rp_crd_ctl` | 0x100010088 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `x_tag0` | 0x100020000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `x_tag1` | 0x100020008 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `x_tag2` | 0x100020010 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `x_tag3` | 0x100020018 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `x_tag4` | 0x100020020 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `x_tag5` | 0x100020028 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `x_tag6` | 0x100020030 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `x_tag7` | 0x100020038 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `y_tag0` | 0x100020040 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `y_tag1` | 0x100020048 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `y_tag2` | 0x100020050 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `y_tag3` | 0x100020058 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `y_tag4` | 0x100020060 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `y_tag5` | 0x100020068 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `y_tag6` | 0x100020070 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `y_tag7` | 0x100020078 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dbug_data_cfg` | 0x100020100 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dbug_trigger_cfg` | 0x100020108 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dbug_compare` | 0x100020110 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `x_mod_dbug_sel` | 0x100020118 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `x_dbug_sel` | 0x100020120 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `x_laddr_cmp` | 0x100020128 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `x_raddr_cmp` | 0x100020130 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `x_tag_cmp` | 0x100020138 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `x_tag_mask` | 0x100020140 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `y_mod_dbug_sel` | 0x100020148 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `y_dbug_sel` | 0x100020150 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `y_laddr_cmp` | 0x100020158 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `y_raddr_cmp` | 0x100020160 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `y_tag_cmp` | 0x100020168 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `y_tag_mask` | 0x100020170 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_jnr_dbug_data_cfg` | 0x100020178 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_last_credit` | 0x100020180 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `mem_capture_addr` | 0x100020300 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `mem_capture_mask` | 0x100020308 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `mem_capture_hdr` | 0x100020310 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqlp_piowd_dir_ecc` | 0x100031010 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqlp_xpiord_xdir_entry` | 0x100032000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqlp_xpiord_xdir_ecc` | 0x100032010 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqlp_ypiord_ydir_entry` | 0x100032800 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqlp_ypiord_ydir_ecc` | 0x100032810 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqlp_xcerr1` | 0x100033000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqlp_xcerr2` | 0x100033010 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqlp_xuerr1` | 0x100033020 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqlp_xuerr2` | 0x100033030 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqlp_xperr` | 0x100033040 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqlp_ycerr1` | 0x100033800 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqlp_ycerr2` | 0x100033810 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqlp_yuerr1` | 0x100033820 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqlp_yuerr2` | 0x100033830 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqlp_yperr` | 0x100033840 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqlp_dir_cmdtrig` | 0x100034000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqlp_dir_tbltrig` | 0x100034010 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqlp_dir_tblmask` | 0x100034020 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqlp_xbist_err_h` | 0x100038020 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqlp_xbist_err_l` | 0x100038030 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqlp_ybist_err_h` | 0x100038820 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqlp_ybist_err_l` | 0x100038830 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqls_xbist_err_h` | 0x100048020 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqls_xbist_err_l` | 0x100048030 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqls_ybist_err_h` | 0x100048820 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqls_ybist_err_l` | 0x100048830 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqls_jnr_debug` | 0x100049000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqls_xamopw_err` | 0x10004a000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrp_piowd_dir_ecc` | 0x100051010 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrp_xpiord_xdir_entry` | 0x100052000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrp_xpiord_xdir_ecc` | 0x100052010 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrp_ypiord_ydir_entry` | 0x100052800 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrp_ypiord_ydir_ecc` | 0x100052810 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrp_xcerr1` | 0x100053000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrp_xcerr2` | 0x100053010 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrp_xuerr1` | 0x100053020 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrp_xuerr2` | 0x100053030 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrp_xperr` | 0x100053040 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrp_ycerr1` | 0x100053800 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrp_ycerr2` | 0x100053810 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrp_yuerr1` | 0x100053820 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrp_yuerr2` | 0x100053830 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrp_yperr` | 0x100053840 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrp_dir_cmdtrig` | 0x100054000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrp_dir_tbltrig` | 0x100054010 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrp_dir_tblmask` | 0x100054020 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrp_xbist_err_h` | 0x100058020 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrp_xbist_err_l` | 0x100058030 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrp_ybist_err_h` | 0x100058820 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrp_ybist_err_l` | 0x100058830 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrs_xbist_err_h` | 0x100068020 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrs_xbist_err_l` | 0x100068030 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrs_ybist_err_h` | 0x100068820 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrs_ybist_err_l` | 0x100068830 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrs_jnr_debug` | 0x100069000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrs_yamopw_err` | 0x10006a000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `junk_latch_time` | 0x110020080 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `junk_nack_reset` | 0x110020100 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `junk_error_status` | 0x110030200 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `lb_loq_ctl` | 0x110040080 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pio_time_out` | 0x110040200 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pio_nack_reset` | 0x110040280 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `lb_credit_status` | 0x110050000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `lb_debug_local_sel` | 0x110050080 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `lb_debug_perf_sel` | 0x110050100 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `lb_debug_trig_sel` | 0x110050180 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `lb_error_mask` | 0x110050480 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `lb_error_overflow` | 0x110050500 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `lb_error_overflow_alias` | 0x110050508 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `lb_error_summary_alias` | 0x110050588 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `lb_first_error` | 0x110050600 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `lb_last_credit` | 0x110050680 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `lb_nack_status` | 0x110050700 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `lb_trigger_compare` | 0x110050780 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `lb_trigger_data` | 0x110050800 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `cpu_perm_ovr` | 0x110060080 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `gc_fil_ctrl` | 0x110060200 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `hard_reset` | 0x110060300 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `soft_reset` | 0x110060800 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `auto_reply_enable0` | 0x110061000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `auto_reply_enable1` | 0x110061080 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `auto_reply_header0` | 0x110061100 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `auto_reply_header1` | 0x110061180 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `enable_rp_auto_reply` | 0x110061200 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `enable_rq_auto_reply` | 0x110061280 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `redirect_inval` | 0x110061300 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `diag_msg_cntrl` | 0x110062000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `diag_msg_data0l` | 0x110062080 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `diag_msg_data0u` | 0x110062100 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `diag_msg_data1l` | 0x110062180 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `diag_msg_data1u` | 0x110062200 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `diag_msg_data2l` | 0x110062280 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `diag_msg_data2u` | 0x110062300 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `diag_msg_data3l` | 0x110062380 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `diag_msg_data3u` | 0x110062400 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `diag_msg_data4l` | 0x110062480 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `diag_msg_data4u` | 0x110062500 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `diag_msg_data5l` | 0x110062580 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `diag_msg_data5u` | 0x110062600 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `diag_msg_data6l` | 0x110062680 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `diag_msg_data6u` | 0x110062700 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `diag_msg_data7l` | 0x110062780 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `diag_msg_data7u` | 0x110062800 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `diag_msg_data8l` | 0x110062880 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `diag_msg_data8u` | 0x110062900 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `diag_msg_hdr0` | 0x110062980 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `diag_msg_hdr1` | 0x110062a00 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `debug_select` | 0x110063000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `trigger_compare_mask` | 0x110063080 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `trigger_compare_pattern` | 0x110063100 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `trigger_sel` | 0x110063180 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `stop_clk_control` | 0x110064000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `stop_clk_delay_phase` | 0x110064080 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `tsf_arm_mask` | 0x110065000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `tsf_counter_presets` | 0x110065080 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `tsf_decrement_ctl` | 0x110065100 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `tsf_diag_msg_ctl` | 0x110065180 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `tsf_disarm_mask` | 0x110065200 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `tsf_enable_ctl` | 0x110065280 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `tsf_software_arm` | 0x110065300 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `tsf_software_disarm` | 0x110065380 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `tsf_software_triggered` | 0x110065400 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `tsf_trigger_mask` | 0x110065480 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `first_error` | 0x110071000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ii_hw_time_stamp` | 0x110071080 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `lb_hw_time_stamp` | 0x110071100 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_cor_time_stamp` | 0x110071180 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_hw_time_stamp` | 0x110071200 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_uncor_time_stamp` | 0x110071280 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_cor_time_stamp` | 0x110071300 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_hw_time_stamp` | 0x110071380 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_uncor_time_stamp` | 0x110071400 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `proc0_adv_time_stamp` | 0x110071480 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `proc0_err_time_stamp` | 0x110071500 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `proc1_adv_time_stamp` | 0x110071580 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `proc1_err_time_stamp` | 0x110071600 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `proc2_adv_time_stamp` | 0x110071680 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `proc2_err_time_stamp` | 0x110071700 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `proc3_adv_time_stamp` | 0x110071780 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `proc3_err_time_stamp` | 0x110071800 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_cor_time_stamp` | 0x110071880 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_hw_time_stamp` | 0x110071900 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_uncor_time_stamp` | 0x110071980 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `debug_port` | 0x110072000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ii_debug_data` | 0x110072080 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ii_wrap_debug_data` | 0x110072100 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `lb_debug_data` | 0x110072180 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_debug_data` | 0x110072200 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_debug_data` | 0x110072280 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_debug_data` | 0x110072300 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `tsf_armed_state` | 0x110073000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `tsf_counter_value` | 0x110073080 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `tsf_triggered_state` | 0x110073100 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `vec_return` | 0x110074080 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `vec_status_alias` | 0x110074108 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `performance_count0_control` | 0x110080000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `performance_count1_control` | 0x110090000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `performance_count2_control` | 0x1100a0000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `performance_count3_control` | 0x1100b0000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `performance_count4_control` | 0x1100c0000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `performance_count5_control` | 0x1100d0000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `performance_count6_control` | 0x1100e0000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `performance_count7_control` | 0x1100f0000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `profile_dn_control` | 0x110100000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `profile_peak_control` | 0x110100080 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `profile_range` | 0x110100100 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `profile_up_control` | 0x110100180 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `performance_counter0` | 0x110110000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `performance_counter1` | 0x110120000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `performance_counter2` | 0x110130000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `performance_counter3` | 0x110140000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `performance_counter4` | 0x110150000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `performance_counter5` | 0x110160000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `performance_counter6` | 0x110170000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `performance_counter7` | 0x110180000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `profile_counter` | 0x110190000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `profile_peak` | 0x110190080 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `int_prof` | 0x1101b0200 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `scratch0` | 0x1101d0000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `scratch0_alias` | 0x1101d0008 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `scratch2_alias` | 0x1101d0108 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `fsb_binit_control` | 0x120010000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `fsb_reset_control` | 0x120010080 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `fsb_reset_status` | 0x120020000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `gfx_credit_count_0` | 0x120030000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `gfx_credit_count_1` | 0x120030080 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `gfx_mode_cntrl_0` | 0x120030100 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `gfx_mode_cntrl_1` | 0x120030180 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `gfx_skid_credit_count_0` | 0x120030200 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `gfx_skid_credit_count_1` | 0x120030280 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `gfx_stall_limit_0` | 0x120030300 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `gfx_stall_limit_1` | 0x120030380 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `gfx_stall_timer_0` | 0x120030400 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `gfx_stall_timer_1` | 0x120030480 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `gfx_window_0` | 0x120030500 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `gfx_window_1` | 0x120030580 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `gfx_interrupt_timer_limit_0` | 0x120030600 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `gfx_interrupt_timer_limit_1` | 0x120030680 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `gfx_write_status_0` | 0x120040000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `gfx_write_status_1` | 0x120040080 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_aec_config` | 0x120050000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_afi_test_point_compare` | 0x120050100 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_afi_test_point_select` | 0x120050180 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_afi_test_point_trigger_select` | 0x120050200 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_auto_reply_enable` | 0x120050280 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_crbc_test_point_compare` | 0x120050380 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_crbc_test_point_select` | 0x120050400 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_crbc_test_point_trigger_select` | 0x120050480 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_crbp_fsb_pipe_compare` | 0x120050580 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_crbp_fsb_pipe_mask` | 0x120050600 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_crbp_test_point_compare` | 0x120050680 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_crbp_test_point_select` | 0x120050700 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_crbp_test_point_trigger_select` | 0x120050780 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_crbp_xb_pipe_compare_0` | 0x120050800 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_crbp_xb_pipe_compare_1` | 0x120050880 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_crbp_xb_pipe_mask_0` | 0x120050900 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_crbp_xb_pipe_mask_1` | 0x120050980 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_dpc_queue_config` | 0x120050a00 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_express_reply_config` | 0x120050b00 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_fsb_compare_mask` | 0x120050b80 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_fsb_compare_value` | 0x120050c00 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_fsb_error_injection` | 0x120050c80 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_md2pi_reply_vc_config` | 0x120050d00 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_md2pi_request_vc_config` | 0x120050d80 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_queue_error_injection` | 0x120050e00 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_test_point_compare` | 0x120050e80 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_test_point_select` | 0x120050f00 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_test_point_trigger_select` | 0x120050f80 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_xn2pi_reply_vc_config` | 0x120051000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_xn2pi_request_vc_config` | 0x120051080 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_aec_status` | 0x120060000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_corrected_detail_1` | 0x120060280 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_corrected_detail_2` | 0x120060300 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_corrected_detail_3` | 0x120060380 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_corrected_detail_4` | 0x120060400 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_error_detail_2` | 0x120060580 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_error_overflow` | 0x120060600 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_error_overflow_alias` | 0x120060608 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_error_summary` | 0x120060680 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_error_summary_alias` | 0x120060688 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_express_reply_status` | 0x120060700 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_first_error` | 0x120060780 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_first_error_alias` | 0x120060788 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_md2pi_reply_vc_status` | 0x120060800 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_md2pi_request_vc_status` | 0x120060880 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_pi2md_reply_vc_status` | 0x120060900 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_pi2md_request_vc_status` | 0x120060980 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_pi2xn_reply_vc_status` | 0x120060a00 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_pi2xn_request_vc_status` | 0x120060a80 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_uncorrected_detail_1` | 0x120060b00 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_uncorrected_detail_2` | 0x120060b80 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_uncorrected_detail_3` | 0x120060c00 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_uncorrected_detail_4` | 0x120060c80 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_xn2pi_reply_vc_status` | 0x120060d00 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_xn2pi_request_vc_status` | 0x120060d80 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `memory_write_status_0` | 0x120070000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `memory_write_status_1` | 0x120070080 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `memory_write_status_non_user_0` | 0x120070400 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `memory_write_status_non_user_1` | 0x120070480 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni0_llp_capt_wd1` | 0x150000030 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni0_llp_capt_wd2` | 0x150000038 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni0_llp_capt_sbcb` | 0x150000040 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni0_llp_to_fifo02_flow` | 0x150001010 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni0_llp_to_fifo13_flow` | 0x150001020 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni0_llp_debit_flow` | 0x150001030 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni1_llp_capt_wd1` | 0x150002030 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni1_llp_capt_wd2` | 0x150002038 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni1_llp_capt_sbcb` | 0x150002040 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni1_llp_to_fifo02_flow` | 0x150003010 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni1_llp_to_fifo13_flow` | 0x150003020 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni1_llp_debit_flow` | 0x150003030 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `iilb_rsp_plane_hint` | 0x150020488 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_rsp_plane_hint` | 0x150021488 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni0_rsp_plane_hint` | 0x150022488 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni1_rsp_plane_hint` | 0x150023488 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_rsp_plane_hint` | 0x150024488 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnpi_sic_flow` | 0x150030000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnpi_to_ni0_port_flow` | 0x150030010 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnpi_to_ni1_port_flow` | 0x150030020 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnpi_to_iilb_port_flow` | 0x150030030 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnpi_fr_ni0_port_flow_fifo` | 0x150030040 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnpi_fr_ni1_port_flow_fifo` | 0x150030050 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnpi_fr_iilb_port_flow_fifo` | 0x150030060 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnmd_sic_flow` | 0x150030100 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnmd_to_ni0_port_flow` | 0x150030110 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnmd_to_ni1_port_flow` | 0x150030120 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnmd_to_iilb_port_flow` | 0x150030130 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnmd_fr_ni0_port_flow_fifo` | 0x150030140 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnmd_fr_ni1_port_flow_fifo` | 0x150030150 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnmd_fr_iilb_port_flow_fifo` | 0x150030160 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnii_intra_flow` | 0x150030200 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnlb_intra_flow` | 0x150030210 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xniilb_to_ni0_intra_flow_debit` | 0x150030220 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xniilb_to_ni1_intra_flow_debit` | 0x150030230 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xniilb_to_md_intra_flow_debit` | 0x150030240 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xniilb_to_iilb_intra_flow_debit` | 0x150030250 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xniilb_to_pi_intra_flow_debit` | 0x150030260 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xniilb_fr_ni0_intra_flow_credit` | 0x150030270 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xniilb_fr_ni1_intra_flow_credit` | 0x150030280 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xniilb_fr_md_intra_flow_credit` | 0x150030290 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xniilb_fr_iilb_intra_flow_credit` | 0x1500302a0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xniilb_fr_pi_intra_flow_credit` | 0x1500302b0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni0_to_pi_intra_flow_debit` | 0x150030300 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni0_to_md_intra_flow_debit` | 0x150030310 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni0_to_iilb_intra_flow_debit` | 0x150030320 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni0_fr_pi_intra_flow_credit` | 0x150030330 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni0_fr_md_intra_flow_credit` | 0x150030340 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni0_fr_iilb_intra_flow_credit` | 0x150030350 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni0_0_intrani_flow` | 0x150030360 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni0_1_intrani_flow` | 0x150030370 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni0_2_intrani_flow` | 0x150030380 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni0_3_intrani_flow` | 0x150030390 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni0_timer_reg` | 0x1500303b0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni1_to_pi_intra_flow_debit` | 0x150030500 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni1_to_md_intra_flow_debit` | 0x150030510 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni1_to_iilb_intra_flow_debit` | 0x150030520 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni1_fr_pi_intra_flow_credit` | 0x150030530 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni1_fr_md_intra_flow_credit` | 0x150030540 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni1_fr_iilb_intra_flow_credit` | 0x150030550 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni1_0_intrani_flow` | 0x150030560 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni1_1_intrani_flow` | 0x150030570 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni1_2_intrani_flow` | 0x150030580 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni1_3_intrani_flow` | 0x150030590 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni1_timer_reg` | 0x1500305b0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_debug_sel` | 0x150031000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_debug_trig_sel` | 0x150031020 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_trigger_compare` | 0x150031040 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_trigger_data` | 0x150031050 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_iilb_debug_sel` | 0x150031060 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_md_debug_sel` | 0x150031080 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_pi_debug_sel` | 0x1500310a0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni0_debug_sel` | 0x1500310c0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni1_debug_sel` | 0x1500310e0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_iilb_lb_cmp_exp_data0` | 0x150031100 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_iilb_ni1_cmp_exp_data1` | 0x150031250 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_pi_ni0_cmp_exp_data1` | 0x150031350 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_pi_ni1_cmp_exp_data0` | 0x150031380 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_pi_ni1_cmp_exp_data1` | 0x150031390 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_pi_ni1_cmp_enable0` | 0x1500313a0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_pi_ni1_cmp_enable1` | 0x1500313b0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_pi_sic_cmp_data0` | 0x150031400 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_pi_sic_cmp_data1` | 0x150031410 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_pi_sic_cmp_data2` | 0x150031420 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_pi_sic_cmp_data3` | 0x150031430 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_pi_sic_cmp_data_enable0` | 0x150031440 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_pi_sic_cmp_data_enable1` | 0x150031450 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_pi_sic_cmp_data_enable2` | 0x150031460 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_pi_sic_cmp_data_enable3` | 0x150031470 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_md_sic_cmp_exp_hdr1` | 0x1500315d0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_md_sic_cmp_hdr_enable1` | 0x1500315f0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni0_iilb_cmp_exp_data0` | 0x150031700 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni0_iilb_cmp_exp_data1` | 0x150031710 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni0_iilb_cmp_enable0` | 0x150031720 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni0_iilb_cmp_enable1` | 0x150031730 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni0_pi_cmp_exp_data0` | 0x150031740 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni0_pi_cmp_exp_data1` | 0x150031750 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni0_pi_cmp_enable0` | 0x150031760 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni0_pi_cmp_enable1` | 0x150031770 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni0_md_cmp_exp_data0` | 0x150031780 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni0_md_cmp_exp_data1` | 0x150031790 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni0_md_cmp_enable0` | 0x1500317a0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni0_md_cmp_enable1` | 0x1500317b0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni0_ni_cmp_exp_data0` | 0x1500317c0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni0_ni_cmp_exp_data1` | 0x1500317d0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni0_ni_cmp_enable0` | 0x1500317e0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni0_ni_cmp_enable1` | 0x1500317f0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni0_llp_cmp_exp_data0` | 0x150031800 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni0_llp_cmp_exp_data1` | 0x150031810 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni0_llp_cmp_enable0` | 0x150031820 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni0_llp_cmp_enable1` | 0x150031830 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni1_iilb_cmp_exp_data0` | 0x150031900 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni1_iilb_cmp_exp_data1` | 0x150031910 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni1_iilb_cmp_enable0` | 0x150031920 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni1_iilb_cmp_enable1` | 0x150031930 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni1_pi_cmp_exp_data0` | 0x150031940 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni1_pi_cmp_exp_data1` | 0x150031950 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni1_pi_cmp_enable0` | 0x150031960 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni1_pi_cmp_enable1` | 0x150031970 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni1_md_cmp_exp_data0` | 0x150031980 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni1_md_cmp_exp_data1` | 0x150031990 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni1_md_cmp_enable0` | 0x1500319a0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni1_md_cmp_enable1` | 0x1500319b0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni1_ni_cmp_exp_data0` | 0x1500319c0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni1_ni_cmp_exp_data1` | 0x1500319d0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni1_ni_cmp_enable0` | 0x1500319e0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni1_ni_cmp_enable1` | 0x1500319f0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni1_llp_cmp_exp_data0` | 0x150031a00 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni1_llp_cmp_exp_data1` | 0x150031a10 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni1_llp_cmp_enable0` | 0x150031a20 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_ni1_llp_cmp_enable1` | 0x150031a30 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnpi_ecc_inj_reg` | 0x150032000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnpi_ecc0_inj_mask_reg` | 0x150032008 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnpi_ecc1_inj_mask_reg` | 0x150032010 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnpi_ecc2_inj_mask_reg` | 0x150032018 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnpi_ecc3_inj_mask_reg` | 0x150032020 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnmd_ecc_inj_reg` | 0x150032030 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnmd_ecc0_inj_mask_reg` | 0x150032038 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnmd_ecc1_inj_mask_reg` | 0x150032040 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnmd_ecc2_inj_mask_reg` | 0x150032048 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnmd_ecc3_inj_mask_reg` | 0x150032050 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnmd_ecc_err_report` | 0x150032058 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_error_summary` | 0x150040000 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_errors_alias` | 0x150040008 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_error_overflow` | 0x150040020 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_error_overflow_alias` | 0x150040028 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_error_mask` | 0x150040040 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_first_error` | 0x150040060 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_corrected_detail_1` | 0x150040070 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_corrected_detail_2` | 0x150040080 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_corrected_detail_3` | 0x150040090 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_corrected_detail_4` | 0x1500400a0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_uncorrected_detail_1` | 0x1500400b0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_uncorrected_detail_2` | 0x1500400c0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_uncorrected_detail_3` | 0x1500400d0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_uncorrected_detail_4` | 0x1500400e0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnmd_error_detail_1` | 0x1500400f0 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnpi_error_detail_1` | 0x150040100 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xniilb_error_detail_1` | 0x150040110 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xniilb_error_detail_2` | 0x150040120 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xniilb_error_detail_3` | 0x150040130 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni0_error_detail_3` | 0x150040140 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni1_error_detail_3` | 0x150040150 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xniilb_error_summary` | 0x150040200 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xniilb_errors_alias` | 0x150040208 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xniilb_error_overflow` | 0x150040220 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xniilb_error_overflow_alias` | 0x150040228 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xniilb_error_mask` | 0x150040240 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xniilb_first_error` | 0x150040260 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnpi_error_summary` | 0x150040300 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnpi_errors_alias` | 0x150040308 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnpi_error_overflow` | 0x150040320 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnpi_error_overflow_alias` | 0x150040328 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnpi_error_mask` | 0x150040340 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnpi_first_error` | 0x150040360 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnmd_error_summary` | 0x150040400 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnmd_errors_alias` | 0x150040408 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnmd_error_overflow` | 0x150040420 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnmd_error_overflow_alias` | 0x150040428 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnmd_error_mask` | 0x150040440 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnmd_first_error` | 0x150040460 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni0_error_summary_1` | 0x150040500 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni0_error_summary_1_alias` | 0x150040508 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni0_error_summary_2` | 0x150040510 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni0_error_summary_2_alias` | 0x150040518 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni0_error_overflow_1` | 0x150040520 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni0_error_overflow_1_alias` | 0x150040528 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni0_error_overflow_2` | 0x150040530 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni0_error_overflow_2_alias` | 0x150040538 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni0_error_mask_1` | 0x150040540 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni0_error_mask_2` | 0x150040550 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni0_first_error_1` | 0x150040560 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni0_first_error_2` | 0x150040570 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni0_error_detail_1` | 0x150040580 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni0_error_detail_2` | 0x150040590 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni1_error_summary_1` | 0x150040600 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni1_error_summary_1_alias` | 0x150040608 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni1_error_summary_2` | 0x150040610 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni1_error_summary_2_alias` | 0x150040618 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni1_error_overflow_1` | 0x150040620 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni1_error_overflow_1_alias` | 0x150040628 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni1_error_overflow_2` | 0x150040630 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni1_error_overflow_2_alias` | 0x150040638 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni1_error_mask_1` | 0x150040640 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni1_error_mask_2` | 0x150040650 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni1_first_error_1` | 0x150040660 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni1_first_error_2` | 0x150040670 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni1_error_detail_1` | 0x150040680 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni1_error_detail_2` | 0x150040690 | unknown | 64 |  |  | unknown | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |

### Register `misc_err_hdr_lower`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `write` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57:44 | `src` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43:36 | `cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:3 | `addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `misc_err_hdr_upper`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 28:20 | `echo` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `xn_pkt_size` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `pi_pkt_size` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `dir_acc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `rmw_cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `rmw_uc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `nonexist_addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `illegal_cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `dir_protocol` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `dir_uc_err_hdr_lower`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `write` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57:44 | `src` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43:36 | `cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:3 | `addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `dir_uc_err_hdr_upper`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 28:20 | `echo` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `dir_uc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `dir_cor_err_hdr_lower`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `write` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57:44 | `src` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43:36 | `cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:3 | `addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `dir_cor_err_hdr_upper`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 28:20 | `echo` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `dir_cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `mem_error_overflow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 34 | `xn_pkt_size` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `pi_pkt_size` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `red_black_err_timeout` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `xn_request_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `pi_request_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `xn_reply_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `pi_reply_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `dqrs_int_hw` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `dqrs_int_cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `dqrs_int_uc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `dqrp_int_hw` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `dqrp_int_cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `dqrp_int_uc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `dqls_int_hw` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `dqls_int_cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `dqls_int_uc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `dqlp_int_hw` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `dqlp_int_cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `dqlp_int_uc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `dir_acc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `acy_int_hw` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `acx_int_hw` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `dqrp_dir_cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `dqrp_dir_uc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `dqlp_dir_cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `dqlp_dir_uc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `dqrp_dir_perr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `dqlp_dir_perr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `nonexist_addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `illegal_cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `mem_error_overflow_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 34 | `xn_pkt_size` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `pi_pkt_size` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `red_black_err_timeout` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `xn_request_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `pi_request_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `xn_reply_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `pi_reply_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `dqrs_int_hw` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `dqrs_int_cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `dqrs_int_uc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `dqrp_int_hw` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `dqrp_int_cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `dqrp_int_uc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `dqls_int_hw` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `dqls_int_cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `dqls_int_uc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `dqlp_int_hw` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `dqlp_int_cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `dqlp_int_uc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `dir_acc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `acy_int_hw` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `acx_int_hw` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `dqrp_dir_cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `dqrp_dir_uc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `dqlp_dir_cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `dqlp_dir_uc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `dqrp_dir_perr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `dqlp_dir_perr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `nonexist_addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `illegal_cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `mem_error_mask`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 34 | `xn_pkt_size` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `pi_pkt_size` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `red_black_err_timeout` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `xn_request_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `pi_request_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `xn_reply_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `pi_reply_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `dqrs_int_hw` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `dqrs_int_cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `dqrs_int_uc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `dqrp_int_hw` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `dqrp_int_cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `dqrp_int_uc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `dqls_int_hw` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `dqls_int_cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `dqls_int_uc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `dqlp_int_hw` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `dqlp_int_cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `dqlp_int_uc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `dir_acc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `acy_int_hw` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `acx_int_hw` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `dqrp_dir_cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `dqrp_dir_uc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `dqlp_dir_cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `dqlp_dir_uc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `dqrp_dir_perr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `dqlp_dir_perr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `nonexist_addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `illegal_cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `x_phase_cfg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:59 | `dq_sel_a` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58:55 | `sel_a` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `phe_bubble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51:49 | `phd_bubble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48:46 | `phc_bubble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45:43 | `phb_bubble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42:40 | `pha_bubble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39:35 | `bubble_en` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:30 | `add_cp` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29:25 | `hold_req` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24:20 | `hold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19:15 | `dq_ld_b` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:10 | `dq_ld_a` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9:5 | `ld_b` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4:0 | `ld_a` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `y_phase_cfg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:59 | `dq_sel_a` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58:55 | `sel_a` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `phe_bubble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51:49 | `phd_bubble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48:46 | `phc_bubble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45:43 | `phb_bubble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42:40 | `pha_bubble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39:35 | `bubble_en` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:30 | `add_cp` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29:25 | `hold_req` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24:20 | `hold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19:15 | `dq_ld_b` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:10 | `dq_ld_a` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9:5 | `ld_b` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4:0 | `ld_a` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_md_rq_crd_ctl`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5:0 | `depth` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_md_rq_crd_ctl`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5:0 | `depth` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_md_rp_crd_ctl`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5:0 | `depth` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `x_tag0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `tag` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `x_tag1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `tag` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `x_tag2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `tag` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `x_tag3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `tag` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `x_tag4`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `tag` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `x_tag5`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `tag` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `x_tag6`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `tag` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `x_tag7`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `tag` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `y_tag0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `tag` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `y_tag1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `tag` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `y_tag2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `tag` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `y_tag3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `tag` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `y_tag4`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `tag` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `y_tag5`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `tag` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `y_tag6`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `tag` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `y_tag7`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `tag` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dbug_data_cfg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `nibble7_nibble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58:56 | `nibble7_chiplet` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `nibble6_nibble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50:48 | `nibble6_chiplet` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:44 | `nibble5_nibble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42:40 | `nibble5_chiplet` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:36 | `nibble4_nibble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:32 | `nibble4_chiplet` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:28 | `nibble3_nibble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26:24 | `nibble3_chiplet` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:20 | `nibble2_nibble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18:16 | `nibble2_chiplet` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:12 | `nibble1_nibble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10:8 | `nibble1_chiplet` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:4 | `nibble0_nibble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `nibble0_chiplet` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dbug_trigger_cfg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:60 | `nibble7_nibble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58:56 | `nibble7_chiplet` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `nibble6_nibble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50:48 | `nibble6_chiplet` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:44 | `nibble5_nibble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42:40 | `nibble5_chiplet` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:36 | `nibble4_nibble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:32 | `nibble4_chiplet` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:28 | `nibble3_nibble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26:24 | `nibble3_chiplet` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:20 | `nibble2_nibble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18:16 | `nibble2_chiplet` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:12 | `nibble1_nibble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10:8 | `nibble1_chiplet` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:4 | `nibble0_nibble` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `nibble0_chiplet` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dbug_compare`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `mask` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31:0 | `pattern` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `x_mod_dbug_sel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 57:52 | `dqr_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51:46 | `dql_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45:35 | `atr_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:24 | `atl_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23:16 | `arb_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15:8 | `wbq_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:0 | `tag_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `x_dbug_sel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:0 | `dbg_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `x_laddr_cmp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59:32 | `mask_val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27:0 | `cmp_val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `x_raddr_cmp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59:32 | `mask_val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27:0 | `cmp_val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `x_tag_cmp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 54:41 | `src` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40:8 | `addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:0 | `cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `x_tag_mask`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 54:41 | `src` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40:8 | `addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:0 | `cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `y_mod_dbug_sel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 57:52 | `dqr_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51:46 | `dql_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45:35 | `atr_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:24 | `atl_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23:16 | `arb_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15:8 | `wbq_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:0 | `tag_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `y_dbug_sel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:0 | `dbg_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `y_laddr_cmp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59:32 | `mask_val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27:0 | `cmp_val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `y_raddr_cmp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59:32 | `mask_val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27:0 | `cmp_val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `y_tag_cmp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 54:41 | `src` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40:8 | `addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:0 | `cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `y_tag_mask`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 54:41 | `src` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40:8 | `addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:0 | `cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_jnr_dbug_data_cfg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30:28 | `nibble7_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26:24 | `nibble6_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:20 | `nibble5_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18:16 | `nibble4_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:12 | `nibble3_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10:8 | `nibble2_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:4 | `nibble1_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `nibble0_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_last_credit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37:32 | `to_lb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29:24 | `rp_to_xn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21:16 | `rq_to_xn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `rp_to_pi` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `rq_to_pi` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `mem_capture_addr`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 43:36 | `cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:3 | `addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `mem_capture_mask`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 45 | `enable_remote` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `enable_local` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43:36 | `cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:3 | `addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `mem_capture_hdr`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:58 | `cntr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57:44 | `src` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43:36 | `cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:3 | `addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqlp_piowd_dir_ecc`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13:7 | `eccb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:0 | `ecca` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqlp_xpiord_xdir_entry`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59 | `unc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57:55 | `acc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `pri` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51:26 | `dirb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25:0 | `dira` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqlp_xpiord_xdir_ecc`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13:7 | `eccb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:0 | `ecca` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqlp_ypiord_ydir_entry`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59 | `unc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57:55 | `acc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `pri` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51:26 | `dirb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25:0 | `dira` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqlp_ypiord_ydir_ecc`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13:7 | `eccb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:0 | `ecca` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqlp_xcerr1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 38 | `arm` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:0 | `grp1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqlp_xcerr2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:0 | `grp2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqlp_xuerr1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 38 | `arm` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:0 | `grp1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqlp_xuerr2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:0 | `grp2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqlp_xperr`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `arm` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59:52 | `mybit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `unc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `priv` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `prige` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47:34 | `src` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33:26 | `cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25:0 | `dir` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqlp_ycerr1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 38 | `arm` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:0 | `grp1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqlp_ycerr2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:0 | `grp2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqlp_yuerr1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 38 | `arm` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:0 | `grp1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqlp_yuerr2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:0 | `grp2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqlp_yperr`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `arm` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59:52 | `mybit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `unc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `priv` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `prige` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47:34 | `src` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33:26 | `cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25:0 | `dir` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqlp_dir_cmdtrig`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `cmd3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23:16 | `cmd2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15:8 | `cmd1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:0 | `cmd0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqlp_dir_tbltrig`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41:34 | `mybit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33:25 | `dirst` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `prige` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23:22 | `acc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21:14 | `cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:0 | `src` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqlp_dir_tblmask`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41:34 | `mybit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33:25 | `dirst` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `prige` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23:22 | `acc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21:14 | `cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:0 | `src` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqlp_xbist_err_h`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31:0 | `pat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqlp_xbist_err_l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31:0 | `pat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqlp_ybist_err_h`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31:0 | `pat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqlp_ybist_err_l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31:0 | `pat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqls_xbist_err_h`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39:0 | `pat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqls_xbist_err_l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39:0 | `pat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqls_ybist_err_h`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39:0 | `pat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqls_ybist_err_l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39:0 | `pat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqls_jnr_debug`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `rw` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `px` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqls_xamopw_err`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 32 | `arm` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `runc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `rcor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23:16 | `rsyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `sunc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `scor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:0 | `ssyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrp_piowd_dir_ecc`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13:7 | `eccb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:0 | `ecca` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrp_xpiord_xdir_entry`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59 | `unc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57:55 | `acc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `pri` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51:26 | `dirb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25:0 | `dira` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrp_xpiord_xdir_ecc`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13:7 | `eccb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:0 | `ecca` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrp_ypiord_ydir_entry`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59 | `unc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57:55 | `acc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `pri` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51:26 | `dirb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25:0 | `dira` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrp_ypiord_ydir_ecc`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13:7 | `eccb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:0 | `ecca` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrp_xcerr1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 38 | `arm` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:0 | `grp1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrp_xcerr2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:0 | `grp2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrp_xuerr1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 38 | `arm` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:0 | `grp1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrp_xuerr2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:0 | `grp2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrp_xperr`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `arm` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59:52 | `mybit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `unc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `priv` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `prige` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47:34 | `src` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33:26 | `cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25:0 | `dir` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrp_ycerr1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 38 | `arm` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:0 | `grp1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrp_ycerr2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:0 | `grp2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrp_yuerr1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 38 | `arm` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:0 | `grp1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrp_yuerr2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:0 | `grp2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrp_yperr`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `arm` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59:52 | `mybit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `unc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `cor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `priv` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `prige` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47:34 | `src` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33:26 | `cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25:0 | `dir` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrp_dir_cmdtrig`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `cmd3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23:16 | `cmd2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15:8 | `cmd1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:0 | `cmd0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrp_dir_tbltrig`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41:34 | `mybit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33:25 | `dirst` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `prige` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23:22 | `acc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21:14 | `cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:0 | `src` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrp_dir_tblmask`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41:34 | `mybit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33:25 | `dirst` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `prige` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23:22 | `acc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21:14 | `cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:0 | `src` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrp_xbist_err_h`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31:0 | `pat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrp_xbist_err_l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31:0 | `pat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrp_ybist_err_h`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31:0 | `pat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrp_ybist_err_l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31:0 | `pat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrs_xbist_err_h`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39:0 | `pat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrs_xbist_err_l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39:0 | `pat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrs_ybist_err_h`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39:0 | `pat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrs_ybist_err_l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41 | `more` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39:0 | `pat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrs_jnr_debug`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `rw` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `px` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrs_yamopw_err`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 32 | `arm` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `runc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `rcor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23:16 | `rsyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `sunc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `scor` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:0 | `ssyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `junk_latch_time`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2:0 | `setup_hold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `junk_nack_reset`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `pulse` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `junk_error_status`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 60:57 | `status` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `mode` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55:48 | `cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:0 | `address` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `lb_loq_ctl`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `loq_rpl_ctl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `loq_req_ctl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pio_time_out`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `value` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pio_nack_reset`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `pulse` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `lb_credit_status`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:23 | `loq_rp_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:18 | `loq_rq_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17:12 | `linvv_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9:6 | `liq_rp_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4:0 | `liq_rq_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `lb_debug_local_sel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `trigger_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:60 | `nibble7_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58:56 | `nibble7_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `nibble6_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50:48 | `nibble6_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:44 | `nibble5_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42:40 | `nibble5_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:36 | `nibble4_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:32 | `nibble4_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:28 | `nibble3_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26:24 | `nibble3_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:20 | `nibble2_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18:16 | `nibble2_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:12 | `nibble1_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10:8 | `nibble1_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:4 | `nibble0_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `nibble0_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `lb_debug_perf_sel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `nibble7_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58:56 | `nibble7_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `nibble6_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50:48 | `nibble6_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:44 | `nibble5_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42:40 | `nibble5_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:36 | `nibble4_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:32 | `nibble4_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:28 | `nibble3_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26:24 | `nibble3_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:20 | `nibble2_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18:16 | `nibble2_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:12 | `nibble1_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10:8 | `nibble1_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:4 | `nibble0_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `nibble0_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `lb_debug_trig_sel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `trigger7_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58:56 | `trigger7_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `trigger6_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50:48 | `trigger6_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:44 | `trigger5_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42:40 | `trigger5_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:36 | `trigger4_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:32 | `trigger4_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:28 | `trigger3_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26:24 | `trigger3_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:20 | `trigger2_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18:16 | `trigger2_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:12 | `trigger1_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10:8 | `trigger1_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:4 | `trigger0_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `trigger0_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `lb_error_mask`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 22 | `rp_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `rq_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `unexp_valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `rp_fifo_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `rq_fifo_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `gclk_drop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `vector_rp_route_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `vector_rq_route_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `pio_cb_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `junk_bus_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `ptc_1_timeout` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `unexpected_linv` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `linvv_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `rq_time_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `rq_bad_addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `rp_bad_data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `rq_bad_data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `rp_long` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `rq_long` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `rp_short` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `rq_short` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `rp_bad_cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `rq_bad_cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `lb_error_overflow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 22 | `rp_credit_overflow_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `rq_credit_overflow_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `unexp_valid_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `rp_fifo_error_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `rq_fifo_error_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `gclk_drop_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `vector_rp_route_error_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `vector_rq_route_error_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `pio_cb_err_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `junk_bus_err_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `ptc_1_timeout_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `unexpected_linv_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `linvv_overflow_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `rq_time_out_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `rq_bad_addr_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `rp_bad_data_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `rq_bad_data_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `rp_long_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `rq_long_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `rp_short_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `rq_short_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `rp_bad_cmd_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `rq_bad_cmd_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `lb_error_overflow_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 22 | `rp_credit_overflow_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `rq_credit_overflow_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `unexp_valid_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `rp_fifo_error_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `rq_fifo_error_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `gclk_drop_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `vector_rp_route_error_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `vector_rq_route_error_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `pio_cb_err_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `junk_bus_err_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `ptc_1_timeout_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `unexpected_linv_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `linvv_overflow_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `rq_time_out_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `rq_bad_addr_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `rp_bad_data_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `rq_bad_data_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `rp_long_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `rq_long_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `rp_short_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `rq_short_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `rp_bad_cmd_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `rq_bad_cmd_ovrfl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `lb_error_summary_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 22 | `rp_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `rq_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `unexp_valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `rp_fifo_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `rq_fifo_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `gclk_drop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `vector_rp_route_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `vector_rq_route_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `pio_cb_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `junk_bus_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `ptc_1_timeout` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `unexpected_linv` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `linvv_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `rq_time_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `rq_bad_addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `rp_bad_data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `rq_bad_data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `rp_long` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `rq_long` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `rp_short` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `rq_short` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `rp_bad_cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `rq_bad_cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `lb_first_error`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 22 | `rp_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `rq_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `unexp_valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `rp_fifo_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `rq_fifo_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `gclk_drop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `vector_rp_route_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `vector_rq_route_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `pio_cb_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `junk_bus_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `ptc_1_timeout` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `unexpected_linv` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `linvv_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `rq_time_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `rq_bad_addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `rp_bad_data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `rq_bad_data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `rp_long` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `rq_long` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `rp_short` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `rq_short` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `rp_bad_cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `rq_bad_cmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `lb_last_credit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:23 | `loq_rp_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:18 | `loq_rq_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17:12 | `linvv_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9:6 | `liq_rp_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4:0 | `liq_rq_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `lb_nack_status`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61:60 | `cb_state` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59:48 | `cb_timeout_count` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47:32 | `junk_nack` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27:16 | `pio_nack_b` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11:0 | `pio_nack_a` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `lb_trigger_compare`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `mask` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `lb_trigger_data`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `compare_pattern` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `cpu_perm_ovr`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `override` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `gc_fil_ctrl`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 57:48 | `error_counter` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45:36 | `dropout_thresh` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33:24 | `dropout_counter` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `mask_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19:8 | `mask_counter` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4:0 | `offset` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `hard_reset`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `hard_reset` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `soft_reset`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `soft_reset` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `auto_reply_enable0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `auto_reply_enable1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `auto_reply_header0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `header0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `auto_reply_header1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `header1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `enable_rp_auto_reply`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `enable_rq_auto_reply`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `redirect_inval`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `redirect` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `diag_msg_cntrl`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `busy` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `start` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `port` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `error_inject_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11:6 | `error_inject_point` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `msg_length` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `diag_msg_data0l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_lower` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `diag_msg_data0u`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_upper` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `diag_msg_data1l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_lower` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `diag_msg_data1u`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_upper` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `diag_msg_data2l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_lower` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `diag_msg_data2u`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_upper` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `diag_msg_data3l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_lower` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `diag_msg_data3u`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_upper` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `diag_msg_data4l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_lower` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `diag_msg_data4u`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_upper` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `diag_msg_data5l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_lower` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `diag_msg_data5u`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_upper` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `diag_msg_data6l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_lower` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `diag_msg_data6u`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_upper` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `diag_msg_data7l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_lower` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `diag_msg_data7u`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_upper` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `diag_msg_data8l`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_lower` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `diag_msg_data8u`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_upper` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `diag_msg_hdr0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `header0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `diag_msg_hdr1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `header1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `debug_select`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `trigger_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59:51 | `sel_ii` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50:48 | `debug_ii_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47:45 | `nibble7_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44:42 | `nibble7_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41:39 | `nibble6_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:36 | `nibble6_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:33 | `nibble5_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32:30 | `nibble5_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29:27 | `nibble4_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26:24 | `nibble4_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23:21 | `nibble3_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20:18 | `nibble3_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17:15 | `nibble2_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:12 | `nibble2_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11:9 | `nibble1_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8:6 | `nibble1_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:3 | `nibble0_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `nibble0_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `trigger_compare_mask`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `mask` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `trigger_compare_pattern`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `trigger_sel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `nibble7_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58:56 | `nibble7_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `nibble6_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50:48 | `nibble6_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:44 | `nibble5_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42:40 | `nibble5_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:36 | `nibble4_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:32 | `nibble4_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:28 | `nibble3_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26:24 | `nibble3_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:20 | `nibble2_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18:16 | `nibble2_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:12 | `nibble1_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10:8 | `nibble1_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:4 | `nibble0_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `nibble0_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `stop_clk_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `mode` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `polarity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `event` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4:0 | `stimulus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `stop_clk_delay_phase`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `delay` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `tsf_arm_mask`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `mask` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `tsf_counter_presets`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:56 | `count_8a` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55:48 | `count_8b` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47:32 | `count_16` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31:0 | `count_32` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `tsf_decrement_ctl`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `ctl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `tsf_diag_msg_ctl`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `tsf_disarm_mask`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `mask` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `tsf_enable_ctl`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `ctl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `tsf_software_arm`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `bit7` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `bit6` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `bit5` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `bit4` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `bit3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `bit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `bit1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `bit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `tsf_software_disarm`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `bit7` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `bit6` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `bit5` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `bit4` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `bit3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `bit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `bit1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `bit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `tsf_software_triggered`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `bit7` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `bit6` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `bit5` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `bit4` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `bit3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `bit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `bit1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `bit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `tsf_trigger_mask`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `mask` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `first_error`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 18 | `proc_3_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `proc_2_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `proc_1_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `proc_0_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `proc_3_adv` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `proc_2_adv` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `proc_1_adv` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `proc_0_adv` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `xn_uce_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `md_uce_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `pi_uce_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `xn_ce_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `md_ce_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `pi_ce_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `ii_hw_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `lb_hw_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `xn_hw_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `md_hw_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `pi_hw_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ii_hw_time_stamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:0 | `time` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `lb_hw_time_stamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:0 | `time` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_cor_time_stamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:0 | `time` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_hw_time_stamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:0 | `time` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_uncor_time_stamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:0 | `time` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_cor_time_stamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:0 | `time` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_hw_time_stamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:0 | `time` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_uncor_time_stamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:0 | `time` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `proc0_adv_time_stamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:0 | `time` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `proc0_err_time_stamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:0 | `time` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `proc1_adv_time_stamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:0 | `time` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `proc1_err_time_stamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:0 | `time` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `proc2_adv_time_stamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:0 | `time` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `proc2_err_time_stamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:0 | `time` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `proc3_adv_time_stamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:0 | `time` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `proc3_err_time_stamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:0 | `time` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_cor_time_stamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:0 | `time` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_hw_time_stamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:0 | `time` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_uncor_time_stamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:0 | `time` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `debug_port`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `debug_nibble7` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27:24 | `debug_nibble6` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23:20 | `debug_nibble5` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19:16 | `debug_nibble4` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15:12 | `debug_nibble3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11:8 | `debug_nibble2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:4 | `debug_nibble1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `debug_nibble0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ii_debug_data`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `ii_data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ii_wrap_debug_data`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `ii_wrap_data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `lb_debug_data`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `lb_data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_debug_data`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `md_data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_debug_data`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `pi_data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_debug_data`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `xn_data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `tsf_armed_state`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `state` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `tsf_counter_value`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:56 | `count_8a` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55:48 | `count_8b` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47:32 | `count_16` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31:0 | `count_32` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `tsf_triggered_state`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `state` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `vec_return`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `route` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `vec_status_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `status_valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `overrun` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59:46 | `source` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45:35 | `pio_id` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:3 | `address` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `type` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `performance_count0_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 18 | `peak_det_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `dec_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `inc_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `dn_mode` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `dn_polarity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `dn_event` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12:8 | `dn_stimulus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `up_mode` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `up_polarity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `up_event` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4:0 | `up_stimulus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `performance_count1_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 18 | `peak_det_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `dec_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `inc_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `dn_mode` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `dn_polarity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `dn_event` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12:8 | `dn_stimulus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `up_mode` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `up_polarity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `up_event` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4:0 | `up_stimulus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `performance_count2_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 18 | `peak_det_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `dec_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `inc_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `dn_mode` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `dn_polarity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `dn_event` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12:8 | `dn_stimulus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `up_mode` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `up_polarity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `up_event` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4:0 | `up_stimulus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `performance_count3_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 18 | `peak_det_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `dec_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `inc_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `dn_mode` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `dn_polarity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `dn_event` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12:8 | `dn_stimulus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `up_mode` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `up_polarity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `up_event` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4:0 | `up_stimulus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `performance_count4_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 18 | `peak_det_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `dec_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `inc_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `dn_mode` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `dn_polarity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `dn_event` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12:8 | `dn_stimulus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `up_mode` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `up_polarity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `up_event` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4:0 | `up_stimulus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `performance_count5_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 18 | `peak_det_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `dec_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `inc_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `dn_mode` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `dn_polarity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `dn_event` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12:8 | `dn_stimulus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `up_mode` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `up_polarity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `up_event` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4:0 | `up_stimulus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `performance_count6_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 18 | `peak_det_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `dec_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `inc_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `dn_mode` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `dn_polarity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `dn_event` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12:8 | `dn_stimulus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `up_mode` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `up_polarity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `up_event` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4:0 | `up_stimulus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `performance_count7_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 18 | `peak_det_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `dec_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `inc_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `dn_mode` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `dn_polarity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `dn_event` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12:8 | `dn_stimulus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `up_mode` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `up_polarity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `up_event` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4:0 | `up_stimulus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `profile_dn_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `mode` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `polarity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `event` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4:0 | `stimulus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `profile_peak_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `polarity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `event` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `stimulus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `profile_range`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:56 | `range7` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55:48 | `range6` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47:40 | `range5` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39:32 | `range4` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31:24 | `range3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23:16 | `range2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15:8 | `range1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:0 | `range0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `profile_up_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `mode` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `polarity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `event` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4:0 | `stimulus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `performance_counter0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `count` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `performance_counter1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `count` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `performance_counter2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `count` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `performance_counter3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `count` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `performance_counter4`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `count` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `performance_counter5`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `count` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `performance_counter6`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `count` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `performance_counter7`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `count` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `profile_counter`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `counter` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `profile_peak`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `counter` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `int_prof`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `profile_compare` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `scratch0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `scratch0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `scratch0_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `scratch0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `scratch2_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `scratch2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `fsb_binit_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `binit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `fsb_reset_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `reset` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `fsb_reset_status`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `reset_in_progress` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `gfx_credit_count_0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `reset_gfx_state` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19:0 | `count` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `gfx_credit_count_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `reset_gfx_state` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19:0 | `count` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `gfx_mode_cntrl_0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2 | `relaxed_ordering` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `mixed_mode_credits` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `dword_credits` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `gfx_mode_cntrl_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2 | `relaxed_ordering` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `mixed_mode_credits` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `dword_credits` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `gfx_skid_credit_count_0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `skid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `gfx_skid_credit_count_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `skid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `gfx_stall_limit_0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 25:0 | `limit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `gfx_stall_limit_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 25:0 | `limit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `gfx_stall_timer_0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 25:0 | `timer_value` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `gfx_stall_timer_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 25:0 | `timer_value` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `gfx_window_0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `gfx_window_en` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:24 | `base_addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `gfx_window_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `gfx_window_en` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:24 | `base_addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `gfx_interrupt_timer_limit_0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `interrupt_timer_limit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `gfx_interrupt_timer_limit_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `interrupt_timer_limit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `gfx_write_status_0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `re_enable_gfx_stall` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `busy` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `gfx_write_status_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `re_enable_gfx_stall` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `busy` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_aec_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2:0 | `mode` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_afi_test_point_compare`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `compare_pattern` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31:0 | `compare_mask` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_afi_test_point_select`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `trigger_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:60 | `nibble7_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59:56 | `nibble7_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `nibble6_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51:48 | `nibble6_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:44 | `nibble5_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43:40 | `nibble5_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:36 | `nibble4_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:32 | `nibble4_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:28 | `nibble3_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27:24 | `nibble3_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:20 | `nibble2_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19:16 | `nibble2_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:12 | `nibble1_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11:8 | `nibble1_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:4 | `nibble0_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `nibble0_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_afi_test_point_trigger_select`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `trigger7_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59:56 | `trigger7_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `trigger6_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51:48 | `trigger6_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:44 | `trigger5_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43:40 | `trigger5_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:36 | `trigger4_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:32 | `trigger4_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:28 | `trigger3_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27:24 | `trigger3_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:20 | `trigger2_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19:16 | `trigger2_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:12 | `trigger1_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11:8 | `trigger1_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:4 | `trigger0_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `trigger0_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_auto_reply_enable`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `auto_reply_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_crbc_test_point_compare`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `compare_pattern` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31:0 | `compare_mask` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_crbc_test_point_select`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `trigger_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:60 | `nibble7_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58:56 | `nibble7_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `nibble6_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50:48 | `nibble6_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:44 | `nibble5_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42:40 | `nibble5_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:36 | `nibble4_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:32 | `nibble4_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:28 | `nibble3_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26:24 | `nibble3_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:20 | `nibble2_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18:16 | `nibble2_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:12 | `nibble1_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10:8 | `nibble1_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:4 | `nibble0_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `nibble0_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_crbc_test_point_trigger_select`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `trigger7_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58:56 | `trigger7_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `trigger6_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50:48 | `trigger6_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:44 | `trigger5_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42:40 | `trigger5_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:36 | `trigger4_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:32 | `trigger4_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:28 | `trigger3_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26:24 | `trigger3_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:20 | `trigger2_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18:16 | `trigger2_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:12 | `trigger1_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10:8 | `trigger1_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:4 | `trigger0_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `trigger0_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_crbp_fsb_pipe_compare`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 52:47 | `compare_req` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:0 | `compare_address` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_crbp_fsb_pipe_mask`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 52:47 | `compare_req_mask` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:0 | `compare_address_mask` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_crbp_test_point_compare`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `compare_pattern` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31:0 | `compare_mask` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_crbp_test_point_select`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `trigger_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:60 | `nibble7_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58:56 | `nibble7_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `nibble6_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50:48 | `nibble6_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:44 | `nibble5_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42:40 | `nibble5_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:36 | `nibble4_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:32 | `nibble4_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:28 | `nibble3_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26:24 | `nibble3_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:20 | `nibble2_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18:16 | `nibble2_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:12 | `nibble1_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10:8 | `nibble1_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:4 | `nibble0_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `nibble0_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_crbp_test_point_trigger_select`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `trigger7_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58:56 | `trigger7_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `trigger6_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50:48 | `trigger6_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:44 | `trigger5_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42:40 | `trigger5_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:36 | `trigger4_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:32 | `trigger4_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:28 | `trigger3_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26:24 | `trigger3_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:20 | `trigger2_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18:16 | `trigger2_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:12 | `trigger1_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10:8 | `trigger1_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:4 | `trigger0_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `trigger0_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_crbp_xb_pipe_compare_0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 54:47 | `compare_command` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:0 | `compare_address` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_crbp_xb_pipe_compare_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 40:32 | `compare_echo` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29:16 | `compare_supplemental` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:0 | `compare_source` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_crbp_xb_pipe_mask_0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 54:47 | `compare_command_mask` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:0 | `compare_address_mask` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_crbp_xb_pipe_mask_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 40:32 | `compare_echo_mask` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29:16 | `compare_supplemental_mask` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:0 | `compare_source_mask` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_dpc_queue_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 28:24 | `fwcq_af_thresh` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20:16 | `fwcq_ae_level` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12:8 | `dwcq_af_thresh` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4:0 | `dwcq_ae_level` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_express_reply_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2:0 | `mode` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_fsb_compare_mask`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `mask_value` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_fsb_compare_value`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `compare_value` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_fsb_error_injection`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 34 | `bus_hang` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `livelock` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `ioq_overrun` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `dw3_uce_from_fsb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `dw3_ce_from_fsb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `dw2_uce_from_fsb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `dw2_ce_from_fsb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `dw1_uce_from_fsb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `dw1_ce_from_fsb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `dw0_uce_from_fsb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `dw0_ce_from_fsb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `rsp_pe_from_fsb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `ap1_pe_from_fsb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `ap0_pe_from_fsb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `rp_pe_from_fsb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `ip1_pe_to_fsb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `ip0_pe_to_fsb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `dw1_uce_to_fsb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `dw1_ce_to_fsb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `dw0_uce_to_fsb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `dw0_ce_to_fsb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `rsp_pe_to_fsb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `ap1_pe_to_fsb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `ap0_pe_to_fsb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `rp_pe_to_fsb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_md2pi_reply_vc_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `capture_credit_status` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `force_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `max_credits` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:4 | `data_depth` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `hdr_depth` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_md2pi_request_vc_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `capture_credit_status` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `force_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `max_credits` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:4 | `data_depth` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `hdr_depth` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_queue_error_injection`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `xnpi_rpy_bfr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `rxl_rdy_q` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `rxl_kill_q` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `ptc_intr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `mdpi_rpy_bfr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `fsb_wtl_cmnd_q` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `dxb_wtl_cmnd_q` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `dat_dfr_q` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_test_point_compare`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `compare_pattern` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31:0 | `compare_mask` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_test_point_select`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `trigger_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:60 | `nibble7_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58:56 | `nibble7_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `nibble6_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50:48 | `nibble6_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:44 | `nibble5_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42:40 | `nibble5_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:36 | `nibble4_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:32 | `nibble4_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:28 | `nibble3_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26:24 | `nibble3_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:20 | `nibble2_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18:16 | `nibble2_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:12 | `nibble1_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10:8 | `nibble1_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:4 | `nibble0_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `nibble0_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_test_point_trigger_select`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `trigger7_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58:56 | `trigger7_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `trigger6_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50:48 | `trigger6_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:44 | `trigger5_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42:40 | `trigger5_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:36 | `trigger4_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:32 | `trigger4_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:28 | `trigger3_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26:24 | `trigger3_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:20 | `trigger2_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18:16 | `trigger2_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:12 | `trigger1_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10:8 | `trigger1_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:4 | `trigger0_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `trigger0_chiplet_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_xn2pi_reply_vc_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `capture_credit_status` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `force_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `max_credits` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:4 | `data_depth` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `hdr_depth` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_xn2pi_request_vc_config`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `capture_credit_status` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `force_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `max_credits` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:4 | `data_depth` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `hdr_depth` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_aec_status`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2:0 | `state` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_corrected_detail_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:56 | `dep` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55:48 | `syndrome` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47:0 | `address` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_corrected_detail_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_corrected_detail_3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:56 | `dep` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55:48 | `syndrome` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47:0 | `address` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_corrected_detail_4`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_error_detail_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `status` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_error_overflow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 34 | `msg_length` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `fsb_tbl_miss` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `bad_snoop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `livelock` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `shub_fsb_ce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `shub_fsb_uce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `shub_fsb_dqe` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `addr_parity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `req_parity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `addr_access` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `req_format` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `ioq_overrun` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `rsp_parity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `hung_bus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `xn_rp_crd_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `xn_rq_crd_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `md_rp_crd_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `md_rq_crd_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `gfx_int_1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `gfx_int_0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `nack_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `xn_rp_q_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `xn_rq_q_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `md_rp_q_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `md_rq_q_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `msg_color_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `fsb_shub_ce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `fsb_shub_uce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `pio_to_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `mem_to_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `pio_rp_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `mem_rp_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `xb_proto_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `gfx_rp_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `fsb_proto_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_error_overflow_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 34 | `msg_length` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `fsb_tbl_miss` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `bad_snoop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `livelock` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `shub_fsb_ce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `shub_fsb_uce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `shub_fsb_dqe` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `addr_parity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `req_parity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `addr_access` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `req_format` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `ioq_overrun` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `rsp_parity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `hung_bus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `xn_rp_crd_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `xn_rq_crd_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `md_rp_crd_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `md_rq_crd_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `gfx_int_1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `gfx_int_0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `nack_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `xn_rp_q_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `xn_rq_q_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `md_rp_q_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `md_rq_q_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `msg_color_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `fsb_shub_ce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `fsb_shub_uce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `pio_to_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `mem_to_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `pio_rp_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `mem_rp_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `xb_proto_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `gfx_rp_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `fsb_proto_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_error_summary`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 34 | `msg_length` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `fsb_tbl_miss` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `bad_snoop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `livelock` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `shub_fsb_ce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `shub_fsb_uce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `shub_fsb_dqe` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `addr_parity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `req_parity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `addr_access` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `req_format` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `ioq_overrun` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `rsp_parity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `hung_bus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `xn_rp_crd_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `xn_rq_crd_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `md_rp_crd_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `md_rq_crd_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `gfx_int_1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `gfx_int_0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `nack_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `xn_rp_q_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `xn_rq_q_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `md_rp_q_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `md_rq_q_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `msg_color_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `fsb_shub_ce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `fsb_shub_uce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `pio_to_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `mem_to_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `pio_rp_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `mem_rp_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `xb_proto_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `gfx_rp_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `fsb_proto_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_error_summary_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 34 | `msg_length` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `fsb_tbl_miss` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `bad_snoop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `livelock` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `shub_fsb_ce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `shub_fsb_uce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `shub_fsb_dqe` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `addr_parity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `req_parity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `addr_access` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `req_format` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `ioq_overrun` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `rsp_parity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `hung_bus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `xn_rp_crd_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `xn_rq_crd_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `md_rp_crd_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `md_rq_crd_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `gfx_int_1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `gfx_int_0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `nack_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `xn_rp_q_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `xn_rq_q_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `md_rp_q_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `md_rq_q_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `msg_color_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `fsb_shub_ce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `fsb_shub_uce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `pio_to_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `mem_to_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `pio_rp_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `mem_rp_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `xb_proto_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `gfx_rp_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `fsb_proto_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_express_reply_status`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2:0 | `state` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_first_error`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 34 | `msg_length` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `fsb_tbl_miss` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `bad_snoop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `livelock` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `shub_fsb_ce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `shub_fsb_uce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `shub_fsb_dqe` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `addr_parity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `req_parity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `addr_access` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `req_format` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `ioq_overrun` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `rsp_parity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `hung_bus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `xn_rp_crd_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `xn_rq_crd_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `md_rp_crd_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `md_rq_crd_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `gfx_int_1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `gfx_int_0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `nack_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `xn_rp_q_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `xn_rq_q_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `md_rp_q_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `md_rq_q_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `msg_color_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `fsb_shub_ce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `fsb_shub_uce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `pio_to_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `mem_to_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `pio_rp_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `mem_rp_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `xb_proto_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `gfx_rp_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `fsb_proto_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_first_error_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 34 | `msg_length` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `fsb_tbl_miss` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `bad_snoop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `livelock` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `shub_fsb_ce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `shub_fsb_uce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `shub_fsb_dqe` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `addr_parity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `req_parity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `addr_access` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `req_format` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `ioq_overrun` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `rsp_parity` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `hung_bus` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `xn_rp_crd_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `xn_rq_crd_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `md_rp_crd_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `md_rq_crd_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `gfx_int_1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `gfx_int_0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `nack_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `xn_rp_q_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `xn_rq_q_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `md_rp_q_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `md_rq_q_oflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `msg_color_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `fsb_shub_ce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `fsb_shub_uce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `pio_to_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `mem_to_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `pio_rp_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `mem_rp_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `xb_proto_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `gfx_rp_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `fsb_proto_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_md2pi_reply_vc_status`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:8 | `input_queue_stat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:4 | `input_dat_crd_stat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `input_hdr_crd_stat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_md2pi_request_vc_status`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:8 | `input_queue_stat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:4 | `input_dat_crd_stat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `input_hdr_crd_stat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_pi2md_reply_vc_status`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5:0 | `output_crd_stat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_pi2md_request_vc_status`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5:0 | `output_crd_stat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_pi2xn_reply_vc_status`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5:0 | `output_crd_stat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_pi2xn_request_vc_status`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5:0 | `output_crd_stat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_uncorrected_detail_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:56 | `dep` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55:48 | `syndrome` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47:0 | `address` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_uncorrected_detail_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_uncorrected_detail_3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:56 | `dep` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55:48 | `syndrome` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47:0 | `address` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_uncorrected_detail_4`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_xn2pi_reply_vc_status`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:8 | `input_queue_stat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:4 | `input_dat_crd_stat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `input_hdr_crd_stat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_xn2pi_request_vc_status`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:8 | `input_queue_stat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:4 | `input_dat_crd_stat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `input_hdr_crd_stat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `memory_write_status_0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5:0 | `pending_write_count` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `memory_write_status_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5:0 | `pending_write_count` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `memory_write_status_non_user_0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `clear` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `pending_write_count` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `memory_write_status_non_user_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `clear` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `pending_write_count` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni0_llp_capt_wd1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni0_llp_capt_wd2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni0_llp_capt_sbcb`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 36 | `chargeunderflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `chargeoverflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `fakedallsnerrors` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `sentallsnerrors` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `sentallcberrors` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31:16 | `capturedrcvcrc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15:0 | `capturedrcvsbsn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni0_llp_to_fifo02_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61:56 | `credit_vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53:48 | `credit_vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37:32 | `credit_vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29:24 | `credit_vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `debit_vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `debit_vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `debit_vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `debit_vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni0_llp_to_fifo13_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61:56 | `credit_vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53:48 | `credit_vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37:32 | `credit_vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29:24 | `credit_vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `debit_vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `debit_vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `debit_vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `debit_vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni0_llp_debit_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 60:56 | `debit_vc3_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52:48 | `debit_vc3_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44:40 | `debit_vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36:32 | `debit_vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28:24 | `debit_vc1_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20:16 | `debit_vc1_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12:8 | `debit_vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4:0 | `debit_vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni1_llp_capt_wd1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni1_llp_capt_wd2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni1_llp_capt_sbcb`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 36 | `chargeunderflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `chargeoverflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `fakedallsnerrors` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `sentallsnerrors` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `sentallcberrors` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31:16 | `capturedrcvcrc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15:0 | `capturedrcvsbsn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni1_llp_to_fifo02_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61:56 | `credit_vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53:48 | `credit_vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37:32 | `credit_vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29:24 | `credit_vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `debit_vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `debit_vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `debit_vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `debit_vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni1_llp_to_fifo13_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61:56 | `credit_vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53:48 | `credit_vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37:32 | `credit_vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29:24 | `credit_vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `debit_vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `debit_vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `debit_vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `debit_vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni1_llp_debit_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 60:56 | `debit_vc3_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52:48 | `debit_vc3_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44:40 | `debit_vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36:32 | `debit_vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28:24 | `debit_vc1_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20:16 | `debit_vc1_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12:8 | `debit_vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4:0 | `debit_vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `iilb_rsp_plane_hint`

### Register `pi_rsp_plane_hint`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `invert` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni0_rsp_plane_hint`

### Register `ni1_rsp_plane_hint`

### Register `md_rsp_plane_hint`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `invert` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnpi_sic_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `disable_bypass_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60:56 | `credit_vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52:48 | `credit_vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44:40 | `credit_vc2_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36:32 | `credit_vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28:24 | `credit_vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20:16 | `credit_vc0_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `debit_vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12:8 | `debit_vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `debit_vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4:0 | `debit_vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnpi_to_ni0_port_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61:56 | `credit_vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53:48 | `credit_vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37:32 | `credit_vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29:24 | `credit_vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `debit_vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `debit_vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `debit_vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `debit_vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnpi_to_ni1_port_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61:56 | `credit_vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53:48 | `credit_vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37:32 | `credit_vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29:24 | `credit_vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `debit_vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `debit_vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `debit_vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `debit_vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnpi_to_iilb_port_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61:56 | `credit_vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53:48 | `credit_vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37:32 | `credit_vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29:24 | `credit_vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `debit_vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `debit_vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `debit_vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `debit_vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnpi_fr_ni0_port_flow_fifo`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 44:40 | `entry_vc2_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36:32 | `entry_vc0_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29:24 | `entry_vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21:16 | `entry_vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `entry_vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `entry_vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnpi_fr_ni1_port_flow_fifo`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 44:40 | `entry_vc2_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36:32 | `entry_vc0_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29:24 | `entry_vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21:16 | `entry_vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `entry_vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `entry_vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnpi_fr_iilb_port_flow_fifo`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 44:40 | `entry_vc2_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36:32 | `entry_vc0_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29:24 | `entry_vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21:16 | `entry_vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `entry_vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `entry_vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnmd_sic_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `disable_bypass_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60:56 | `credit_vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52:48 | `credit_vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44:40 | `credit_vc2_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36:32 | `credit_vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28:24 | `credit_vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20:16 | `credit_vc0_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `debit_vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12:8 | `debit_vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `debit_vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4:0 | `debit_vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnmd_to_ni0_port_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61:56 | `credit_vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53:48 | `credit_vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37:32 | `credit_vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29:24 | `credit_vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `debit_vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `debit_vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `debit_vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `debit_vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnmd_to_ni1_port_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61:56 | `credit_vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53:48 | `credit_vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37:32 | `credit_vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29:24 | `credit_vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `debit_vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `debit_vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `debit_vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `debit_vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnmd_to_iilb_port_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 61:56 | `credit_vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53:48 | `credit_vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37:32 | `credit_vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29:24 | `credit_vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `debit_vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `debit_vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `debit_vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `debit_vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnmd_fr_ni0_port_flow_fifo`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 44:40 | `entry_vc2_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36:32 | `entry_vc0_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29:24 | `entry_vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21:16 | `entry_vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `entry_vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `entry_vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnmd_fr_ni1_port_flow_fifo`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 44:40 | `entry_vc2_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36:32 | `entry_vc0_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29:24 | `entry_vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21:16 | `entry_vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `entry_vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `entry_vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnmd_fr_iilb_port_flow_fifo`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 44:40 | `entry_vc2_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36:32 | `entry_vc0_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29:24 | `entry_vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21:16 | `entry_vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `entry_vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `entry_vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnii_intra_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:56 | `credit_vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:48 | `credit_vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:40 | `credit_vc2_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:32 | `credit_vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:24 | `credit_vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:16 | `credit_vc0_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `debit_vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `debit_vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `debit_vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `debit_vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnlb_intra_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `disable_bypass_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:56 | `credit_vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:48 | `credit_vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:40 | `credit_vc2_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:32 | `credit_vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:24 | `credit_vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:16 | `credit_vc0_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `debit_vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `debit_vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `debit_vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `debit_vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xniilb_to_ni0_intra_flow_debit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:56 | `vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:48 | `vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:32 | `vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:24 | `vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xniilb_to_ni1_intra_flow_debit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:56 | `vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:48 | `vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:32 | `vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:24 | `vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xniilb_to_md_intra_flow_debit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:56 | `vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:48 | `vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:32 | `vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:24 | `vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xniilb_to_iilb_intra_flow_debit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:56 | `vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:48 | `vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:32 | `vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:24 | `vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xniilb_to_pi_intra_flow_debit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:56 | `vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:48 | `vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:32 | `vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:24 | `vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xniilb_fr_ni0_intra_flow_credit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 46:40 | `vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:32 | `vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:24 | `vc2_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:16 | `vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:8 | `vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:0 | `vc0_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xniilb_fr_ni1_intra_flow_credit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 46:40 | `vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:32 | `vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:24 | `vc2_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:16 | `vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:8 | `vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:0 | `vc0_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xniilb_fr_md_intra_flow_credit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 46:40 | `vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:32 | `vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:24 | `vc2_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:16 | `vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:8 | `vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:0 | `vc0_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xniilb_fr_iilb_intra_flow_credit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 46:40 | `vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:32 | `vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:24 | `vc2_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:16 | `vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:8 | `vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:0 | `vc0_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xniilb_fr_pi_intra_flow_credit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 46:40 | `vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:32 | `vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:24 | `vc2_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:16 | `vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:8 | `vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:0 | `vc0_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni0_to_pi_intra_flow_debit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:56 | `vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:48 | `vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:32 | `vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:24 | `vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni0_to_md_intra_flow_debit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:56 | `vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:48 | `vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:32 | `vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:24 | `vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni0_to_iilb_intra_flow_debit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:56 | `vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:48 | `vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:32 | `vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:24 | `vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni0_fr_pi_intra_flow_credit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 46:40 | `vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:32 | `vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:24 | `vc2_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:16 | `vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:8 | `vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:0 | `vc0_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni0_fr_md_intra_flow_credit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 46:40 | `vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:32 | `vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:24 | `vc2_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:16 | `vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:8 | `vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:0 | `vc0_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni0_fr_iilb_intra_flow_credit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 46:40 | `vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:32 | `vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:24 | `vc2_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:16 | `vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:8 | `vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:0 | `vc0_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni0_0_intrani_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `debit_vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `debit_vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni0_1_intrani_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `debit_vc1_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `debit_vc1_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni0_2_intrani_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `debit_vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `debit_vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni0_3_intrani_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `debit_vc3_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `debit_vc3_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni0_timer_reg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 32 | `linkcleanup_reg` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23:0 | `timeout_reg` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni1_to_pi_intra_flow_debit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:56 | `vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:48 | `vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:32 | `vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:24 | `vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni1_to_md_intra_flow_debit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:56 | `vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:48 | `vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:32 | `vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:24 | `vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni1_to_iilb_intra_flow_debit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:56 | `vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:48 | `vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:32 | `vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:24 | `vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:8 | `vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni1_fr_pi_intra_flow_credit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 46:40 | `vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:32 | `vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:24 | `vc2_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:16 | `vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:8 | `vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:0 | `vc0_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni1_fr_md_intra_flow_credit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 46:40 | `vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:32 | `vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:24 | `vc2_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:16 | `vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:8 | `vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:0 | `vc0_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni1_fr_iilb_intra_flow_credit`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 46:40 | `vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:32 | `vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:24 | `vc2_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:16 | `vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:8 | `vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:0 | `vc0_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni1_0_intrani_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `debit_vc0_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `debit_vc0_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni1_1_intrani_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `debit_vc1_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `debit_vc1_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni1_2_intrani_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `debit_vc2_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `debit_vc2_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni1_3_intrani_flow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `debit_vc3_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `debit_vc3_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni1_timer_reg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 32 | `linkcleanup_reg` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23:0 | `timeout_reg` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_debug_sel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `trigger_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62:60 | `nibble7_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58:56 | `nibble7_rlm_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `nibble6_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50:48 | `nibble6_rlm_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:44 | `nibble5_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42:40 | `nibble5_rlm_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:36 | `nibble4_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:32 | `nibble4_rlm_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:28 | `nibble3_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26:24 | `nibble3_rlm_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:20 | `nibble2_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18:16 | `nibble2_rlm_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:12 | `nibble1_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10:8 | `nibble1_rlm_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:4 | `nibble0_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `nibble0_rlm_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_debug_trig_sel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `trigger7_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58:56 | `trigger7_rlm_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `trigger6_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50:48 | `trigger6_rlm_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:44 | `trigger5_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42:40 | `trigger5_rlm_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:36 | `trigger4_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:32 | `trigger4_rlm_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:28 | `trigger3_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26:24 | `trigger3_rlm_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:20 | `trigger2_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18:16 | `trigger2_rlm_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:12 | `trigger1_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10:8 | `trigger1_rlm_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:4 | `trigger0_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `trigger0_rlm_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_trigger_compare`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `mask` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_trigger_data`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `compare_pattern` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_iilb_debug_sel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `nibble7_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58:56 | `nibble7_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `nibble6_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50:48 | `nibble6_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:44 | `nibble5_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42:40 | `nibble5_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:36 | `nibble4_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:32 | `nibble4_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:28 | `nibble3_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26:24 | `nibble3_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:20 | `nibble2_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18:16 | `nibble2_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:12 | `nibble1_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10:8 | `nibble1_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:4 | `nibble0_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `nibble0_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_md_debug_sel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `nibble7_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58:56 | `nibble7_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `nibble6_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50:48 | `nibble6_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:44 | `nibble5_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42:40 | `nibble5_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:36 | `nibble4_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:32 | `nibble4_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:28 | `nibble3_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26:24 | `nibble3_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:20 | `nibble2_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18:16 | `nibble2_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:12 | `nibble1_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10:8 | `nibble1_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:4 | `nibble0_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `nibble0_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_pi_debug_sel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `nibble7_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58:56 | `nibble7_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `nibble6_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50:48 | `nibble6_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:44 | `nibble5_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42:40 | `nibble5_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:36 | `nibble4_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:32 | `nibble4_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:28 | `nibble3_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26:24 | `nibble3_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:20 | `nibble2_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18:16 | `nibble2_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:12 | `nibble1_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10:8 | `nibble1_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:4 | `nibble0_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `nibble0_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni0_debug_sel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `nibble7_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58:56 | `nibble7_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `nibble6_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50:48 | `nibble6_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:44 | `nibble5_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42:40 | `nibble5_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:36 | `nibble4_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:32 | `nibble4_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:28 | `nibble3_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26:24 | `nibble3_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:20 | `nibble2_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18:16 | `nibble2_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:12 | `nibble1_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10:8 | `nibble1_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:4 | `nibble0_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `nibble0_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni1_debug_sel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62:60 | `nibble7_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58:56 | `nibble7_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `nibble6_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50:48 | `nibble6_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46:44 | `nibble5_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42:40 | `nibble5_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:36 | `nibble4_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:32 | `nibble4_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30:28 | `nibble3_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26:24 | `nibble3_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:20 | `nibble2_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18:16 | `nibble2_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:12 | `nibble1_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10:8 | `nibble1_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:4 | `nibble0_nibble_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `nibble0_input_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_iilb_lb_cmp_exp_data0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_iilb_ni1_cmp_exp_data1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_pi_ni0_cmp_exp_data1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_pi_ni1_cmp_exp_data0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_pi_ni1_cmp_exp_data1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_pi_ni1_cmp_enable0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_pi_ni1_cmp_enable1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_pi_sic_cmp_data0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_pi_sic_cmp_data1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_pi_sic_cmp_data2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_pi_sic_cmp_data3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_pi_sic_cmp_data_enable0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_enable0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_pi_sic_cmp_data_enable1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_enable1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_pi_sic_cmp_data_enable2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_enable2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_pi_sic_cmp_data_enable3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_enable3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_md_sic_cmp_exp_hdr1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_md_sic_cmp_hdr_enable1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni0_iilb_cmp_exp_data0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni0_iilb_cmp_exp_data1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni0_iilb_cmp_enable0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni0_iilb_cmp_enable1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni0_pi_cmp_exp_data0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni0_pi_cmp_exp_data1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni0_pi_cmp_enable0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni0_pi_cmp_enable1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni0_md_cmp_exp_data0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni0_md_cmp_exp_data1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni0_md_cmp_enable0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni0_md_cmp_enable1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni0_ni_cmp_exp_data0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni0_ni_cmp_exp_data1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni0_ni_cmp_enable0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni0_ni_cmp_enable1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni0_llp_cmp_exp_data0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni0_llp_cmp_exp_data1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni0_llp_cmp_enable0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni0_llp_cmp_enable1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni1_iilb_cmp_exp_data0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni1_iilb_cmp_exp_data1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni1_iilb_cmp_enable0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni1_iilb_cmp_enable1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni1_pi_cmp_exp_data0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni1_pi_cmp_exp_data1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni1_pi_cmp_enable0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni1_pi_cmp_enable1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni1_md_cmp_exp_data0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni1_md_cmp_exp_data1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni1_md_cmp_enable0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni1_md_cmp_enable1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni1_ni_cmp_exp_data0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni1_ni_cmp_exp_data1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni1_ni_cmp_enable0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni1_ni_cmp_enable1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni1_llp_cmp_exp_data0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni1_llp_cmp_exp_data1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni1_llp_cmp_enable0`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_ni1_llp_cmp_enable1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnpi_ecc_inj_reg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `data_cb_cont3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `data_cb_1shot3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `data_cont3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `data_1shot3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55:48 | `byte3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `data_cb_cont2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `data_cb_1shot2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `data_cont2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `data_1shot2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39:32 | `byte2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `data_cb_cont1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `data_cb_1shot1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `data_cont1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `data_1shot1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23:16 | `byte1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `data_cb_cont0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `data_cb_1shot0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `data_cont0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `data_1shot0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:0 | `byte0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnpi_ecc0_inj_mask_reg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `mask_ecc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnpi_ecc1_inj_mask_reg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `mask_ecc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnpi_ecc2_inj_mask_reg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `mask_ecc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnpi_ecc3_inj_mask_reg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `mask_ecc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnmd_ecc_inj_reg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `data_cb_cont3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `data_cb_1shot3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `data_cont3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `data_1shot3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55:48 | `byte3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `data_cb_cont2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `data_cb_1shot2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `data_cont2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `data_1shot2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39:32 | `byte2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `data_cb_cont1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `data_cb_1shot1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `data_cont1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `data_1shot1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23:16 | `byte1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `data_cb_cont0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `data_cb_1shot0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `data_cont0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `data_1shot0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:0 | `byte0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnmd_ecc0_inj_mask_reg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `mask_ecc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnmd_ecc1_inj_mask_reg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `mask_ecc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnmd_ecc2_inj_mask_reg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `mask_ecc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnmd_ecc3_inj_mask_reg`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `mask_ecc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnmd_ecc_err_report`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 48 | `ecc_disable3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `ecc_disable2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `ecc_disable1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `ecc_disable0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_error_summary`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37 | `iilb_chiplet_or_lut` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `iilb_fifo_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `iilb_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `iilb_fifo_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `iilb_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `iilb_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `xnpi_lut_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `xnpi_uce_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `xnpi_sbe_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `xnpi_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `xnpi_data_buff_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `xnpi_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `xnpi_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `xnmd_lut_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `xnmd_uce_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `xnmd_sbe_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `xnmd_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `xnmd_data_buff_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `xnmd_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `xnmd_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `ni1_pipe_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `ni1_llp_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `ni1_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `ni1_push_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `ni1_pop_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `ni1_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `ni1_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `ni1_push_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `ni1_pop_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `ni0_pipe_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `ni0_llp_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `ni0_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `ni0_push_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `ni0_pop_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `ni0_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `ni0_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `ni0_push_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `ni0_pop_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_errors_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37 | `iilb_chiplet_or_lut` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `iilb_fifo_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `iilb_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `iilb_fifo_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `iilb_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `iilb_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `xnpi_lut_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `xnpi_uce_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `xnpi_sbe_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `xnpi_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `xnpi_data_buff_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `xnpi_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `xnpi_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `xnmd_lut_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `xnmd_uce_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `xnmd_sbe_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `xnmd_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `xnmd_data_buff_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `xnmd_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `xnmd_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `ni1_pipe_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `ni1_llp_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `ni1_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `ni1_push_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `ni1_pop_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `ni1_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `ni1_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `ni1_push_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `ni1_pop_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `ni0_pipe_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `ni0_llp_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `ni0_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `ni0_push_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `ni0_pop_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `ni0_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `ni0_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `ni0_push_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `ni0_pop_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_error_overflow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37 | `iilb_chiplet_or_lut` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `iilb_fifo_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `iilb_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `iilb_fifo_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `iilb_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `iilb_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `xnpi_lut_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `xnpi_uce_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `xnpi_sbe_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `xnpi_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `xnpi_data_buff_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `xnpi_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `xnpi_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `xnmd_lut_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `xnmd_uce_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `xnmd_sbe_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `xnmd_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `xnmd_data_buff_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `xnmd_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `xnmd_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `ni1_pipe_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `ni1_llp_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `ni1_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `ni1_push_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `ni1_pop_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `ni1_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `ni1_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `ni1_push_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `ni1_pop_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `ni0_pipe_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `ni0_llp_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `ni0_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `ni0_push_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `ni0_pop_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `ni0_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `ni0_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `ni0_push_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `ni0_pop_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_error_overflow_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37 | `iilb_chiplet_or_lut` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `iilb_fifo_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `iilb_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `iilb_fifo_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `iilb_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `iilb_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `xnpi_lut_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `xnpi_uce_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `xnpi_sbe_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `xnpi_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `xnpi_data_buff_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `xnpi_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `xnpi_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `xnmd_lut_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `xnmd_uce_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `xnmd_sbe_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `xnmd_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `xnmd_data_buff_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `xnmd_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `xnmd_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `ni1_pipe_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `ni1_llp_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `ni1_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `ni1_push_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `ni1_pop_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `ni1_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `ni1_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `ni1_push_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `ni1_pop_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `ni0_pipe_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `ni0_llp_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `ni0_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `ni0_push_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `ni0_pop_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `ni0_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `ni0_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `ni0_push_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `ni0_pop_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_error_mask`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37 | `iilb_chiplet_or_lut` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `iilb_fifo_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `iilb_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `iilb_fifo_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `iilb_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `iilb_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `xnpi_lut_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `xnpi_uce_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `xnpi_sbe_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `xnpi_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `xnpi_data_buff_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `xnpi_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `xnpi_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `xnmd_lut_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `xnmd_uce_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `xnmd_sbe_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `xnmd_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `xnmd_data_buff_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `xnmd_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `xnmd_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `ni1_pipe_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `ni1_llp_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `ni1_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `ni1_push_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `ni1_pop_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `ni1_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `ni1_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `ni1_push_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `ni1_pop_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `ni0_pipe_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `ni0_llp_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `ni0_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `ni0_push_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `ni0_pop_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `ni0_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `ni0_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `ni0_push_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `ni0_pop_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_first_error`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37 | `iilb_chiplet_or_lut` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `iilb_fifo_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `iilb_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `iilb_fifo_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `iilb_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `iilb_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `xnpi_lut_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `xnpi_uce_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `xnpi_sbe_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `xnpi_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `xnpi_data_buff_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `xnpi_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `xnpi_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `xnmd_lut_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `xnmd_uce_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `xnmd_sbe_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `xnmd_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `xnmd_data_buff_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `xnmd_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `xnmd_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `ni1_pipe_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `ni1_llp_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `ni1_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `ni1_push_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `ni1_pop_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `ni1_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `ni1_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `ni1_push_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `ni1_pop_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `ni0_pipe_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `ni0_llp_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `ni0_credit_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `ni0_push_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `ni0_pop_underflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `ni0_debit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `ni0_credit_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `ni0_push_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `ni0_pop_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_corrected_detail_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59:58 | `ecc3_vc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57:56 | `ecc3_wc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55:48 | `ecc3_syndrome` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43:42 | `ecc2_vc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41:40 | `ecc2_wc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39:32 | `ecc2_syndrome` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27:26 | `ecc1_vc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25:24 | `ecc1_wc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23:16 | `ecc1_syndrome` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11:10 | `ecc0_vc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9:8 | `ecc0_wc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:0 | `ecc0_syndrome` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_corrected_detail_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_corrected_detail_3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `header0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_corrected_detail_4`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:62 | `err_group` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41:0 | `header1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_uncorrected_detail_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59:58 | `ecc3_vc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57:56 | `ecc3_wc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55:48 | `ecc3_syndrome` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43:42 | `ecc2_vc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41:40 | `ecc2_wc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39:32 | `ecc2_syndrome` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27:26 | `ecc1_vc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25:24 | `ecc1_wc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23:16 | `ecc1_syndrome` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11:10 | `ecc0_vc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9:8 | `ecc0_wc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:0 | `ecc0_syndrome` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_uncorrected_detail_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_uncorrected_detail_3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `header0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_uncorrected_detail_4`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:62 | `err_group` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41:0 | `header1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnmd_error_detail_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10:0 | `lut_addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnpi_error_detail_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10:0 | `lut_addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xniilb_error_detail_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `header` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xniilb_error_detail_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `header` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xniilb_error_detail_3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10:0 | `lut_addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni0_error_detail_3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10:0 | `lut_addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni1_error_detail_3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10:0 | `lut_addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xniilb_error_summary`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `chiplet_nomatch` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `underflow_ni1_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `underflow_ni1_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `underflow_ni0_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `underflow_ni0_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `underflow_iilb_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `underflow_iilb_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `underflow_md_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `underflow_md_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `underflow_pi_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `underflow_pi_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `overflow_ni1_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `overflow_ni1_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `overflow_ni0_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_ni0_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `overflow_iilb_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_iilb_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `overflow_md_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_md_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `overflow_pi_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_pi_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `overflow_ni1_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_ni1_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `overflow_ni0_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni0_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `overflow_md_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_md_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_iilb_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_pi_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_pi_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `underflow_ni1_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `underflow_ni0_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `underflow_md_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `underflow_iilb_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `underflow_pi_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `underflow_ni1_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `underflow_ni0_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `underflow_md_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `underflow_iilb_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `underflow_pi_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `overflow_ni1_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `overflow_ni0_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `overflow_md_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `overflow_iilb_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow_pi_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow_ni1_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_ni0_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `overflow_md_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_iilb_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `overflow_pi_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `underflow_lb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_lb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_lb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `overflow_lb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `underflow_ii_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_ii_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_ii_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `overflow_ii_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_lb_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `overflow_lb_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_ii_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `overflow_ii_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xniilb_errors_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `chiplet_nomatch` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `underflow_ni1_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `underflow_ni1_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `underflow_ni0_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `underflow_ni0_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `underflow_iilb_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `underflow_iilb_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `underflow_md_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `underflow_md_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `underflow_pi_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `underflow_pi_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `overflow_ni1_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `overflow_ni1_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `overflow_ni0_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_ni0_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `overflow_iilb_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_iilb_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `overflow_md_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_md_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `overflow_pi_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_pi_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `overflow_ni1_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_ni1_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `overflow_ni0_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni0_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `overflow_md_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_md_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_iilb_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_pi_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_pi_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `underflow_ni1_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `underflow_ni0_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `underflow_md_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `underflow_iilb_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `underflow_pi_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `underflow_ni1_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `underflow_ni0_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `underflow_md_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `underflow_iilb_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `underflow_pi_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `overflow_ni1_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `overflow_ni0_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `overflow_md_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `overflow_iilb_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow_pi_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow_ni1_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_ni0_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `overflow_md_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_iilb_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `overflow_pi_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `underflow_lb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_lb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_lb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `overflow_lb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `underflow_ii_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_ii_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_ii_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `overflow_ii_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_lb_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `overflow_lb_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_ii_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `overflow_ii_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xniilb_error_overflow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `chiplet_nomatch` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `underflow_ni1_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `underflow_ni1_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `underflow_ni0_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `underflow_ni0_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `underflow_iilb_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `underflow_iilb_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `underflow_md_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `underflow_md_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `underflow_pi_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `underflow_pi_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `overflow_ni1_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `overflow_ni1_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `overflow_ni0_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_ni0_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `overflow_iilb_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_iilb_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `overflow_md_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_md_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `overflow_pi_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_pi_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `overflow_ni1_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_ni1_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `overflow_ni0_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni0_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `overflow_md_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_md_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_iilb_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_pi_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_pi_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `underflow_ni1_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `underflow_ni0_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `underflow_md_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `underflow_iilb_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `underflow_pi_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `underflow_ni1_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `underflow_ni0_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `underflow_md_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `underflow_iilb_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `underflow_pi_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `overflow_ni1_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `overflow_ni0_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `overflow_md_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `overflow_iilb_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow_pi_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow_ni1_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_ni0_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `overflow_md_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_iilb_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `overflow_pi_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `underflow_lb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_lb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_lb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `overflow_lb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `underflow_ii_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_ii_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_ii_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `overflow_ii_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_lb_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `overflow_lb_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_ii_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `overflow_ii_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xniilb_error_overflow_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `chiplet_nomatch` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `underflow_ni1_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `underflow_ni1_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `underflow_ni0_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `underflow_ni0_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `underflow_iilb_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `underflow_iilb_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `underflow_md_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `underflow_md_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `underflow_pi_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `underflow_pi_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `overflow_ni1_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `overflow_ni1_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `overflow_ni0_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_ni0_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `overflow_iilb_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_iilb_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `overflow_md_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_md_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `overflow_pi_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_pi_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `overflow_ni1_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_ni1_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `overflow_ni0_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni0_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `overflow_md_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_md_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_iilb_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_pi_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_pi_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `underflow_ni1_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `underflow_ni0_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `underflow_md_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `underflow_iilb_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `underflow_pi_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `underflow_ni1_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `underflow_ni0_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `underflow_md_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `underflow_iilb_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `underflow_pi_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `overflow_ni1_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `overflow_ni0_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `overflow_md_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `overflow_iilb_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow_pi_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow_ni1_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_ni0_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `overflow_md_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_iilb_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `overflow_pi_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `underflow_lb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_lb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_lb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `overflow_lb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `underflow_ii_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_ii_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_ii_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `overflow_ii_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_lb_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `overflow_lb_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_ii_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `overflow_ii_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xniilb_error_mask`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `chiplet_nomatch` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `underflow_ni1_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `underflow_ni1_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `underflow_ni0_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `underflow_ni0_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `underflow_iilb_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `underflow_iilb_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `underflow_md_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `underflow_md_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `underflow_pi_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `underflow_pi_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `overflow_ni1_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `overflow_ni1_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `overflow_ni0_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_ni0_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `overflow_iilb_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_iilb_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `overflow_md_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_md_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `overflow_pi_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_pi_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `overflow_ni1_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_ni1_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `overflow_ni0_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni0_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `overflow_md_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_md_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_iilb_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_pi_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_pi_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `underflow_ni1_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `underflow_ni0_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `underflow_md_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `underflow_iilb_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `underflow_pi_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `underflow_ni1_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `underflow_ni0_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `underflow_md_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `underflow_iilb_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `underflow_pi_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `overflow_ni1_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `overflow_ni0_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `overflow_md_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `overflow_iilb_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow_pi_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow_ni1_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_ni0_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `overflow_md_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_iilb_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `overflow_pi_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `underflow_lb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_lb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_lb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `overflow_lb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `underflow_ii_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_ii_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_ii_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `overflow_ii_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_lb_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `overflow_lb_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_ii_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `overflow_ii_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xniilb_first_error`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `chiplet_nomatch` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `underflow_ni1_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `underflow_ni1_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `underflow_ni0_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `underflow_ni0_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `underflow_iilb_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `underflow_iilb_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `underflow_md_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `underflow_md_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `underflow_pi_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `underflow_pi_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `overflow_ni1_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `overflow_ni1_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `overflow_ni0_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_ni0_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `overflow_iilb_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_iilb_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `overflow_md_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_md_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `overflow_pi_vc2_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_pi_vc0_credit_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `overflow_ni1_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_ni1_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `overflow_ni0_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni0_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `overflow_md_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_md_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_iilb_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_pi_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_pi_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `underflow_ni1_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `underflow_ni0_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `underflow_md_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `underflow_iilb_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `underflow_pi_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `underflow_ni1_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `underflow_ni0_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `underflow_md_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `underflow_iilb_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `underflow_pi_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `overflow_ni1_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `overflow_ni0_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `overflow_md_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `overflow_iilb_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow_pi_vc2_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow_ni1_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_ni0_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `overflow_md_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_iilb_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `overflow_pi_vc0_credit_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `underflow_lb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_lb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_lb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `overflow_lb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `underflow_ii_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_ii_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_ii_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `overflow_ii_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_lb_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `overflow_lb_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_ii_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `overflow_ii_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnpi_error_summary`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 49 | `overflow_header_cancel_fifo` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_iilb_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `underflow_iilb_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_iilb_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `underflow_iilb_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_ni1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `underflow_ni1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_ni1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `underflow_ni1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_ni0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `underflow_ni0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `underflow_ni0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_iilb_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_ni1_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_ni1_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_ni0_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `overflow_ni0_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `overflow_sic_cntr2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `underflow_sic_cntr2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `overflow_sic_cntr0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `underflow_sic_cntr0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `uncor_error3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `uncor_error2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `uncor_error1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `uncor_error0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `single_bit_error3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `single_bit_error2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `single_bit_error1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `single_bit_error0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow_databuff_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow_databuff_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `underflow_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `underflow_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `overflow_iilb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_iilb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_iilb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `underflow_iilb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `overflow_ni1_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_ni1_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_ni1_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `underflow_ni1_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_ni0_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `underflow_ni0_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_ni0_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `underflow_ni0_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnpi_errors_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 49 | `overflow_header_cancel_fifo` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_iilb_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `underflow_iilb_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_iilb_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `underflow_iilb_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_ni1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `underflow_ni1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_ni1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `underflow_ni1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_ni0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `underflow_ni0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `underflow_ni0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_iilb_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_ni1_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_ni1_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_ni0_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `overflow_ni0_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `overflow_sic_cntr2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `underflow_sic_cntr2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `overflow_sic_cntr0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `underflow_sic_cntr0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `uncor_error3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `uncor_error2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `uncor_error1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `uncor_error0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `single_bit_error3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `single_bit_error2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `single_bit_error1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `single_bit_error0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow_databuff_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow_databuff_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `underflow_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `underflow_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `overflow_iilb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_iilb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_iilb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `underflow_iilb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `overflow_ni1_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_ni1_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_ni1_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `underflow_ni1_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_ni0_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `underflow_ni0_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_ni0_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `underflow_ni0_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnpi_error_overflow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 49 | `overflow_header_cancel_fifo` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_iilb_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `underflow_iilb_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_iilb_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `underflow_iilb_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_ni1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `underflow_ni1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_ni1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `underflow_ni1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_ni0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `underflow_ni0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `underflow_ni0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_iilb_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_ni1_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_ni1_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_ni0_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `overflow_ni0_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `overflow_sic_cntr2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `underflow_sic_cntr2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `overflow_sic_cntr0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `underflow_sic_cntr0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `uncor_error3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `uncor_error2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `uncor_error1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `uncor_error0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `single_bit_error3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `single_bit_error2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `single_bit_error1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `single_bit_error0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow_databuff_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow_databuff_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `underflow_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `underflow_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `overflow_iilb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_iilb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_iilb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `underflow_iilb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `overflow_ni1_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_ni1_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_ni1_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `underflow_ni1_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_ni0_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `underflow_ni0_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_ni0_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `underflow_ni0_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnpi_error_overflow_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 49 | `overflow_header_cancel_fifo` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_iilb_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `underflow_iilb_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_iilb_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `underflow_iilb_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_ni1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `underflow_ni1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_ni1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `underflow_ni1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_ni0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `underflow_ni0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `underflow_ni0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_iilb_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_ni1_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_ni1_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_ni0_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `overflow_ni0_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `overflow_sic_cntr2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `underflow_sic_cntr2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `overflow_sic_cntr0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `underflow_sic_cntr0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `uncor_error3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `uncor_error2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `uncor_error1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `uncor_error0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `single_bit_error3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `single_bit_error2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `single_bit_error1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `single_bit_error0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow_databuff_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow_databuff_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `underflow_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `underflow_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `overflow_iilb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_iilb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_iilb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `underflow_iilb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `overflow_ni1_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_ni1_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_ni1_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `underflow_ni1_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_ni0_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `underflow_ni0_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_ni0_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `underflow_ni0_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnpi_error_mask`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 49 | `overflow_header_cancel_fifo` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_iilb_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `underflow_iilb_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_iilb_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `underflow_iilb_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_ni1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `underflow_ni1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_ni1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `underflow_ni1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_ni0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `underflow_ni0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `underflow_ni0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_iilb_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_ni1_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_ni1_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_ni0_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `overflow_ni0_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `overflow_sic_cntr2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `underflow_sic_cntr2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `overflow_sic_cntr0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `underflow_sic_cntr0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `uncor_error3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `uncor_error2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `uncor_error1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `uncor_error0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `single_bit_error3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `single_bit_error2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `single_bit_error1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `single_bit_error0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow_databuff_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow_databuff_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `underflow_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `underflow_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `overflow_iilb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_iilb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_iilb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `underflow_iilb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `overflow_ni1_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_ni1_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_ni1_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `underflow_ni1_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_ni0_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `underflow_ni0_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_ni0_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `underflow_ni0_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnpi_first_error`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 49 | `overflow_header_cancel_fifo` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_iilb_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `underflow_iilb_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_iilb_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `underflow_iilb_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_ni1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `underflow_ni1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_ni1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `underflow_ni1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_ni0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `underflow_ni0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `underflow_ni0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_iilb_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_ni1_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_ni1_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_ni0_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `overflow_ni0_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `overflow_sic_cntr2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `underflow_sic_cntr2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `overflow_sic_cntr0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `underflow_sic_cntr0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `uncor_error3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `uncor_error2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `uncor_error1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `uncor_error0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `single_bit_error3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `single_bit_error2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `single_bit_error1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `single_bit_error0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow_databuff_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow_databuff_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `underflow_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `underflow_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `overflow_iilb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_iilb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_iilb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `underflow_iilb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `overflow_ni1_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_ni1_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_ni1_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `underflow_ni1_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_ni0_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `underflow_ni0_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_ni0_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `underflow_ni0_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnmd_error_summary`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 49 | `overflow_header_cancel_fifo` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_iilb_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `underflow_iilb_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_iilb_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `underflow_iilb_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_ni1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `underflow_ni1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_ni1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `underflow_ni1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_ni0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `underflow_ni0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `underflow_ni0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_iilb_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_ni1_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_ni1_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_ni0_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `overflow_ni0_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `overflow_sic_cntr2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `underflow_sic_cntr2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `overflow_sic_cntr0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `underflow_sic_cntr0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `uncor_error3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `uncor_error2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `uncor_error1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `uncor_error0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `single_bit_error3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `single_bit_error2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `single_bit_error1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `single_bit_error0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow_databuff_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow_databuff_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `underflow_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `underflow_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `overflow_iilb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_iilb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_iilb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `underflow_iilb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `overflow_ni1_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_ni1_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_ni1_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `underflow_ni1_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_ni0_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `underflow_ni0_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_ni0_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `underflow_ni0_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnmd_errors_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 49 | `overflow_header_cancel_fifo` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_iilb_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `underflow_iilb_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_iilb_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `underflow_iilb_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_ni1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `underflow_ni1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_ni1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `underflow_ni1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_ni0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `underflow_ni0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `underflow_ni0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_iilb_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_ni1_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_ni1_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_ni0_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `overflow_ni0_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `overflow_sic_cntr2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `underflow_sic_cntr2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `overflow_sic_cntr0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `underflow_sic_cntr0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `uncor_error3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `uncor_error2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `uncor_error1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `uncor_error0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `single_bit_error3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `single_bit_error2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `single_bit_error1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `single_bit_error0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow_databuff_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow_databuff_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `underflow_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `underflow_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `overflow_iilb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_iilb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_iilb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `underflow_iilb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `overflow_ni1_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_ni1_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_ni1_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `underflow_ni1_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_ni0_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `underflow_ni0_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_ni0_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `underflow_ni0_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnmd_error_overflow`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 49 | `overflow_header_cancel_fifo` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_iilb_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `underflow_iilb_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_iilb_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `underflow_iilb_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_ni1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `underflow_ni1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_ni1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `underflow_ni1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_ni0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `underflow_ni0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `underflow_ni0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_iilb_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_ni1_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_ni1_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_ni0_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `overflow_ni0_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `overflow_sic_cntr2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `underflow_sic_cntr2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `overflow_sic_cntr0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `underflow_sic_cntr0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `uncor_error3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `uncor_error2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `uncor_error1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `uncor_error0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `single_bit_error3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `single_bit_error2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `single_bit_error1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `single_bit_error0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow_databuff_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow_databuff_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `underflow_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `underflow_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `overflow_iilb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_iilb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_iilb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `underflow_iilb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `overflow_ni1_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_ni1_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_ni1_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `underflow_ni1_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_ni0_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `underflow_ni0_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_ni0_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `underflow_ni0_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnmd_error_overflow_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 49 | `overflow_header_cancel_fifo` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_iilb_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `underflow_iilb_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_iilb_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `underflow_iilb_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_ni1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `underflow_ni1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_ni1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `underflow_ni1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_ni0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `underflow_ni0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `underflow_ni0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_iilb_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_ni1_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_ni1_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_ni0_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `overflow_ni0_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `overflow_sic_cntr2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `underflow_sic_cntr2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `overflow_sic_cntr0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `underflow_sic_cntr0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `uncor_error3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `uncor_error2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `uncor_error1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `uncor_error0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `single_bit_error3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `single_bit_error2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `single_bit_error1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `single_bit_error0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow_databuff_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow_databuff_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `underflow_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `underflow_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `overflow_iilb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_iilb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_iilb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `underflow_iilb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `overflow_ni1_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_ni1_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_ni1_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `underflow_ni1_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_ni0_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `underflow_ni0_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_ni0_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `underflow_ni0_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnmd_error_mask`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 49 | `overflow_header_cancel_fifo` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_iilb_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `underflow_iilb_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_iilb_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `underflow_iilb_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_ni1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `underflow_ni1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_ni1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `underflow_ni1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_ni0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `underflow_ni0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `underflow_ni0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_iilb_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_ni1_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_ni1_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_ni0_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `overflow_ni0_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `overflow_sic_cntr2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `underflow_sic_cntr2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `overflow_sic_cntr0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `underflow_sic_cntr0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `uncor_error3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `uncor_error2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `uncor_error1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `uncor_error0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `single_bit_error3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `single_bit_error2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `single_bit_error1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `single_bit_error0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow_databuff_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow_databuff_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `underflow_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `underflow_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `overflow_iilb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_iilb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_iilb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `underflow_iilb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `overflow_ni1_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_ni1_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_ni1_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `underflow_ni1_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_ni0_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `underflow_ni0_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_ni0_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `underflow_ni0_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnmd_first_error`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 49 | `overflow_header_cancel_fifo` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_iilb_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `underflow_iilb_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_iilb_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `underflow_iilb_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_ni1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `underflow_ni1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_ni1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `underflow_ni1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_ni0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `underflow_ni0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `underflow_ni0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_iilb_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_ni1_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_ni1_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_ni0_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `overflow_ni0_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `overflow_sic_cntr2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `underflow_sic_cntr2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `overflow_sic_cntr0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `underflow_sic_cntr0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `uncor_error3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `uncor_error2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `uncor_error1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `uncor_error0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `single_bit_error3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `single_bit_error2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `single_bit_error1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `single_bit_error0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow_databuff_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow_databuff_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `underflow_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `underflow_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `overflow_iilb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_iilb_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_iilb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `underflow_iilb_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `overflow_ni1_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_ni1_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_ni1_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `underflow_ni1_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_ni0_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `underflow_ni0_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_ni0_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `underflow_ni0_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni0_error_summary_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `tail_timeout_ni_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `tail_timeout_ni_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `tail_timeout_ni_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `tail_timeout_ni_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `tail_timeout_fifo13_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `tail_timeout_fifo13_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `tail_timeout_fifo02_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `tail_timeout_fifo02_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `overflow_ni_fifo_vc3_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `overflow_ni_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `overflow_ni_fifo_vc1_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `overflow_ni_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `overflow_md_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `overflow_md_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `overflow_iilb_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_iilb_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `overflow_pi_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_pi_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `overflow_md_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_md_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `overflow_iilb_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_iilb_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `overflow_pi_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_pi_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `overflow_ni_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `overflow_md_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_md_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_iilb_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_pi_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_pi_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `overflow_ni_fifo_debit3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `overflow_ni_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `overflow_ni_fifo_debit1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `overflow_ni_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `overflow_md_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `overflow_md_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `overflow_iilb_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `overflow_iilb_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `overflow_pi_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `overflow_pi_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `overflow2_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `overflow1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `overflow0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `overflow2_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_fifo13_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `overflow_fifo13_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_fifo02_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `overflow_fifo02_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `overflow_fifo13_vc3_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `overflow_fifo13_vc1_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_fifo02_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `overflow_fifo02_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `overflow_fifo13_vc3_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `overflow_fifo13_vc1_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_fifo02_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `overflow_fifo02_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_fifo13_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `overflow_fifo13_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_fifo02_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `overflow_fifo02_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni0_error_summary_1_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `tail_timeout_ni_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `tail_timeout_ni_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `tail_timeout_ni_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `tail_timeout_ni_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `tail_timeout_fifo13_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `tail_timeout_fifo13_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `tail_timeout_fifo02_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `tail_timeout_fifo02_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `overflow_ni_fifo_vc3_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `overflow_ni_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `overflow_ni_fifo_vc1_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `overflow_ni_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `overflow_md_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `overflow_md_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `overflow_iilb_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_iilb_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `overflow_pi_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_pi_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `overflow_md_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_md_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `overflow_iilb_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_iilb_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `overflow_pi_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_pi_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `overflow_ni_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `overflow_md_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_md_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_iilb_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_pi_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_pi_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `overflow_ni_fifo_debit3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `overflow_ni_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `overflow_ni_fifo_debit1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `overflow_ni_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `overflow_md_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `overflow_md_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `overflow_iilb_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `overflow_iilb_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `overflow_pi_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `overflow_pi_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `overflow2_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `overflow1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `overflow0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `overflow2_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_fifo13_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `overflow_fifo13_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_fifo02_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `overflow_fifo02_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `overflow_fifo13_vc3_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `overflow_fifo13_vc1_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_fifo02_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `overflow_fifo02_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `overflow_fifo13_vc3_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `overflow_fifo13_vc1_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_fifo02_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `overflow_fifo02_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_fifo13_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `overflow_fifo13_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_fifo02_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `overflow_fifo02_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni0_error_summary_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `retry_timeout_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `chiplet_nomatch` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `llp_deadlock_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `llp_deadlock_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `llp_deadlock_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `llp_deadlock_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `underflow_ni_fifo_vc3_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `underflow_ni_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `underflow_ni_fifo_vc1_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `underflow_ni_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `underflow_md_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `underflow_md_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `underflow_iilb_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `underflow_iilb_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `underflow_pi_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `underflow_pi_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `underflow_md_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `underflow_md_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `underflow_iilb_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `underflow_iilb_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `underflow_pi_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `underflow_pi_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `underflow_ni_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `underflow_ni_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `underflow_md_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `underflow_md_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `underflow_iilb_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `underflow_iilb_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `underflow_pi_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `underflow_pi_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `underflow2_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `underflow1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `underflow0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `underflow2_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `underflow1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `underflow0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `underflow_fifo13_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `underflow_fifo13_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `underflow_fifo02_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `underflow_fifo02_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `underflow_fifo13_vc3_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_fifo13_vc1_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `underflow_fifo02_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `underflow_fifo02_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `underflow_fifo13_vc3_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_fifo13_vc1_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `underflow_fifo02_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `underflow_fifo02_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `illegal_vciilb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `illegal_vcmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `illegal_vcpi` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `illegal_vcni` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni0_error_summary_2_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `retry_timeout_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `chiplet_nomatch` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `llp_deadlock_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `llp_deadlock_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `llp_deadlock_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `llp_deadlock_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `underflow_ni_fifo_vc3_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `underflow_ni_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `underflow_ni_fifo_vc1_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `underflow_ni_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `underflow_md_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `underflow_md_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `underflow_iilb_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `underflow_iilb_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `underflow_pi_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `underflow_pi_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `underflow_md_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `underflow_md_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `underflow_iilb_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `underflow_iilb_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `underflow_pi_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `underflow_pi_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `underflow_ni_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `underflow_ni_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `underflow_md_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `underflow_md_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `underflow_iilb_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `underflow_iilb_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `underflow_pi_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `underflow_pi_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `underflow2_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `underflow1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `underflow0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `underflow2_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `underflow1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `underflow0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `underflow_fifo13_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `underflow_fifo13_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `underflow_fifo02_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `underflow_fifo02_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `underflow_fifo13_vc3_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_fifo13_vc1_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `underflow_fifo02_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `underflow_fifo02_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `underflow_fifo13_vc3_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_fifo13_vc1_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `underflow_fifo02_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `underflow_fifo02_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `illegal_vciilb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `illegal_vcmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `illegal_vcpi` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `illegal_vcni` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni0_error_overflow_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `tail_timeout_ni_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `tail_timeout_ni_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `tail_timeout_ni_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `tail_timeout_ni_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `tail_timeout_fifo13_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `tail_timeout_fifo13_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `tail_timeout_fifo02_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `tail_timeout_fifo02_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `overflow_ni_fifo_vc3_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `overflow_ni_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `overflow_ni_fifo_vc1_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `overflow_ni_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `overflow_md_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `overflow_md_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `overflow_iilb_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_iilb_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `overflow_pi_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_pi_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `overflow_md_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_md_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `overflow_iilb_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_iilb_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `overflow_pi_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_pi_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `overflow_ni_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `overflow_md_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_md_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_iilb_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_pi_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_pi_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `overflow_ni_fifo_debit3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `overflow_ni_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `overflow_ni_fifo_debit1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `overflow_ni_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `overflow_md_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `overflow_md_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `overflow_iilb_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `overflow_iilb_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `overflow_pi_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `overflow_pi_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `overflow2_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `overflow1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `overflow0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `overflow2_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_fifo13_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `overflow_fifo13_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_fifo02_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `overflow_fifo02_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `overflow_fifo13_vc3_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `overflow_fifo13_vc1_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_fifo02_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `overflow_fifo02_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `overflow_fifo13_vc3_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `overflow_fifo13_vc1_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_fifo02_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `overflow_fifo02_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_fifo13_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `overflow_fifo13_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_fifo02_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `overflow_fifo02_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni0_error_overflow_1_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `tail_timeout_ni_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `tail_timeout_ni_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `tail_timeout_ni_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `tail_timeout_ni_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `tail_timeout_fifo13_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `tail_timeout_fifo13_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `tail_timeout_fifo02_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `tail_timeout_fifo02_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `overflow_ni_fifo_vc3_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `overflow_ni_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `overflow_ni_fifo_vc1_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `overflow_ni_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `overflow_md_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `overflow_md_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `overflow_iilb_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_iilb_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `overflow_pi_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_pi_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `overflow_md_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_md_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `overflow_iilb_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_iilb_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `overflow_pi_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_pi_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `overflow_ni_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `overflow_md_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_md_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_iilb_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_pi_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_pi_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `overflow_ni_fifo_debit3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `overflow_ni_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `overflow_ni_fifo_debit1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `overflow_ni_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `overflow_md_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `overflow_md_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `overflow_iilb_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `overflow_iilb_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `overflow_pi_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `overflow_pi_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `overflow2_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `overflow1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `overflow0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `overflow2_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_fifo13_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `overflow_fifo13_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_fifo02_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `overflow_fifo02_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `overflow_fifo13_vc3_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `overflow_fifo13_vc1_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_fifo02_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `overflow_fifo02_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `overflow_fifo13_vc3_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `overflow_fifo13_vc1_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_fifo02_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `overflow_fifo02_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_fifo13_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `overflow_fifo13_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_fifo02_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `overflow_fifo02_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni0_error_overflow_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `retry_timeout_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `chiplet_nomatch` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `llp_deadlock_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `llp_deadlock_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `llp_deadlock_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `llp_deadlock_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `underflow_ni_fifo_vc3_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `underflow_ni_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `underflow_ni_fifo_vc1_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `underflow_ni_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `underflow_md_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `underflow_md_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `underflow_iilb_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `underflow_iilb_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `underflow_pi_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `underflow_pi_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `underflow_md_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `underflow_md_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `underflow_iilb_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `underflow_iilb_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `underflow_pi_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `underflow_pi_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `underflow_ni_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `underflow_ni_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `underflow_md_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `underflow_md_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `underflow_iilb_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `underflow_iilb_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `underflow_pi_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `underflow_pi_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `underflow2_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `underflow1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `underflow0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `underflow2_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `underflow1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `underflow0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `underflow_fifo13_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `underflow_fifo13_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `underflow_fifo02_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `underflow_fifo02_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `underflow_fifo13_vc3_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_fifo13_vc1_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `underflow_fifo02_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `underflow_fifo02_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `underflow_fifo13_vc3_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_fifo13_vc1_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `underflow_fifo02_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `underflow_fifo02_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `illegal_vciilb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `illegal_vcmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `illegal_vcpi` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `illegal_vcni` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni0_error_overflow_2_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `retry_timeout_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `chiplet_nomatch` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `llp_deadlock_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `llp_deadlock_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `llp_deadlock_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `llp_deadlock_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `underflow_ni_fifo_vc3_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `underflow_ni_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `underflow_ni_fifo_vc1_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `underflow_ni_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `underflow_md_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `underflow_md_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `underflow_iilb_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `underflow_iilb_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `underflow_pi_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `underflow_pi_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `underflow_md_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `underflow_md_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `underflow_iilb_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `underflow_iilb_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `underflow_pi_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `underflow_pi_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `underflow_ni_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `underflow_ni_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `underflow_md_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `underflow_md_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `underflow_iilb_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `underflow_iilb_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `underflow_pi_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `underflow_pi_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `underflow2_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `underflow1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `underflow0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `underflow2_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `underflow1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `underflow0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `underflow_fifo13_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `underflow_fifo13_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `underflow_fifo02_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `underflow_fifo02_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `underflow_fifo13_vc3_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_fifo13_vc1_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `underflow_fifo02_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `underflow_fifo02_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `underflow_fifo13_vc3_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_fifo13_vc1_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `underflow_fifo02_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `underflow_fifo02_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `illegal_vciilb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `illegal_vcmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `illegal_vcpi` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `illegal_vcni` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni0_error_mask_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `tail_timeout_ni_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `tail_timeout_ni_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `tail_timeout_ni_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `tail_timeout_ni_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `tail_timeout_fifo13_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `tail_timeout_fifo13_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `tail_timeout_fifo02_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `tail_timeout_fifo02_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `overflow_ni_fifo_vc3_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `overflow_ni_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `overflow_ni_fifo_vc1_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `overflow_ni_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `overflow_md_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `overflow_md_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `overflow_iilb_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_iilb_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `overflow_pi_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_pi_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `overflow_md_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_md_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `overflow_iilb_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_iilb_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `overflow_pi_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_pi_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `overflow_ni_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `overflow_md_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_md_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_iilb_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_pi_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_pi_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `overflow_ni_fifo_debit3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `overflow_ni_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `overflow_ni_fifo_debit1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `overflow_ni_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `overflow_md_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `overflow_md_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `overflow_iilb_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `overflow_iilb_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `overflow_pi_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `overflow_pi_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `overflow2_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `overflow1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `overflow0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `overflow2_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_fifo13_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `overflow_fifo13_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_fifo02_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `overflow_fifo02_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `overflow_fifo13_vc3_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `overflow_fifo13_vc1_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_fifo02_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `overflow_fifo02_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `overflow_fifo13_vc3_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `overflow_fifo13_vc1_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_fifo02_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `overflow_fifo02_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_fifo13_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `overflow_fifo13_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_fifo02_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `overflow_fifo02_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni0_error_mask_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `retry_timeout_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `chiplet_nomatch` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `llp_deadlock_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `llp_deadlock_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `llp_deadlock_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `llp_deadlock_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `underflow_ni_fifo_vc3_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `underflow_ni_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `underflow_ni_fifo_vc1_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `underflow_ni_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `underflow_md_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `underflow_md_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `underflow_iilb_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `underflow_iilb_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `underflow_pi_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `underflow_pi_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `underflow_md_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `underflow_md_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `underflow_iilb_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `underflow_iilb_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `underflow_pi_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `underflow_pi_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `underflow_ni_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `underflow_ni_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `underflow_md_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `underflow_md_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `underflow_iilb_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `underflow_iilb_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `underflow_pi_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `underflow_pi_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `underflow2_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `underflow1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `underflow0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `underflow2_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `underflow1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `underflow0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `underflow_fifo13_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `underflow_fifo13_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `underflow_fifo02_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `underflow_fifo02_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `underflow_fifo13_vc3_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_fifo13_vc1_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `underflow_fifo02_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `underflow_fifo02_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `underflow_fifo13_vc3_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_fifo13_vc1_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `underflow_fifo02_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `underflow_fifo02_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `illegal_vciilb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `illegal_vcmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `illegal_vcpi` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `illegal_vcni` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni0_first_error_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `tail_timeout_ni_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `tail_timeout_ni_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `tail_timeout_ni_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `tail_timeout_ni_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `tail_timeout_fifo13_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `tail_timeout_fifo13_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `tail_timeout_fifo02_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `tail_timeout_fifo02_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `overflow_ni_fifo_vc3_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `overflow_ni_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `overflow_ni_fifo_vc1_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `overflow_ni_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `overflow_md_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `overflow_md_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `overflow_iilb_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_iilb_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `overflow_pi_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_pi_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `overflow_md_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_md_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `overflow_iilb_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_iilb_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `overflow_pi_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_pi_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `overflow_ni_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `overflow_md_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_md_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_iilb_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_pi_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_pi_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `overflow_ni_fifo_debit3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `overflow_ni_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `overflow_ni_fifo_debit1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `overflow_ni_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `overflow_md_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `overflow_md_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `overflow_iilb_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `overflow_iilb_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `overflow_pi_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `overflow_pi_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `overflow2_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `overflow1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `overflow0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `overflow2_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_fifo13_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `overflow_fifo13_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_fifo02_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `overflow_fifo02_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `overflow_fifo13_vc3_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `overflow_fifo13_vc1_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_fifo02_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `overflow_fifo02_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `overflow_fifo13_vc3_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `overflow_fifo13_vc1_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_fifo02_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `overflow_fifo02_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_fifo13_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `overflow_fifo13_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_fifo02_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `overflow_fifo02_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni0_first_error_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `retry_timeout_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `chiplet_nomatch` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `llp_deadlock_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `llp_deadlock_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `llp_deadlock_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `llp_deadlock_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `underflow_ni_fifo_vc3_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `underflow_ni_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `underflow_ni_fifo_vc1_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `underflow_ni_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `underflow_md_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `underflow_md_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `underflow_iilb_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `underflow_iilb_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `underflow_pi_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `underflow_pi_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `underflow_md_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `underflow_md_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `underflow_iilb_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `underflow_iilb_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `underflow_pi_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `underflow_pi_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `underflow_ni_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `underflow_ni_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `underflow_md_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `underflow_md_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `underflow_iilb_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `underflow_iilb_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `underflow_pi_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `underflow_pi_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `underflow2_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `underflow1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `underflow0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `underflow2_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `underflow1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `underflow0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `underflow_fifo13_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `underflow_fifo13_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `underflow_fifo02_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `underflow_fifo02_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `underflow_fifo13_vc3_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_fifo13_vc1_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `underflow_fifo02_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `underflow_fifo02_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `underflow_fifo13_vc3_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_fifo13_vc1_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `underflow_fifo02_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `underflow_fifo02_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `illegal_vciilb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `illegal_vcmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `illegal_vcpi` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `illegal_vcni` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni0_error_detail_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `header` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni0_error_detail_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `header` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni1_error_summary_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `tail_timeout_ni_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `tail_timeout_ni_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `tail_timeout_ni_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `tail_timeout_ni_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `tail_timeout_fifo13_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `tail_timeout_fifo13_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `tail_timeout_fifo02_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `tail_timeout_fifo02_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `overflow_ni_fifo_vc3_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `overflow_ni_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `overflow_ni_fifo_vc1_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `overflow_ni_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `overflow_md_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `overflow_md_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `overflow_iilb_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_iilb_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `overflow_pi_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_pi_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `overflow_md_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_md_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `overflow_iilb_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_iilb_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `overflow_pi_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_pi_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `overflow_ni_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `overflow_md_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_md_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_iilb_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_pi_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_pi_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `overflow_ni_fifo_debit3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `overflow_ni_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `overflow_ni_fifo_debit1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `overflow_ni_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `overflow_md_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `overflow_md_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `overflow_iilb_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `overflow_iilb_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `overflow_pi_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `overflow_pi_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `overflow2_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `overflow1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `overflow0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `overflow2_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_fifo13_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `overflow_fifo13_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_fifo02_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `overflow_fifo02_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `overflow_fifo13_vc3_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `overflow_fifo13_vc1_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_fifo02_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `overflow_fifo02_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `overflow_fifo13_vc3_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `overflow_fifo13_vc1_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_fifo02_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `overflow_fifo02_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_fifo13_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `overflow_fifo13_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_fifo02_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `overflow_fifo02_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni1_error_summary_1_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `tail_timeout_ni_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `tail_timeout_ni_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `tail_timeout_ni_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `tail_timeout_ni_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `tail_timeout_fifo13_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `tail_timeout_fifo13_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `tail_timeout_fifo02_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `tail_timeout_fifo02_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `overflow_ni_fifo_vc3_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `overflow_ni_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `overflow_ni_fifo_vc1_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `overflow_ni_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `overflow_md_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `overflow_md_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `overflow_iilb_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_iilb_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `overflow_pi_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_pi_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `overflow_md_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_md_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `overflow_iilb_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_iilb_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `overflow_pi_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_pi_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `overflow_ni_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `overflow_md_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_md_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_iilb_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_pi_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_pi_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `overflow_ni_fifo_debit3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `overflow_ni_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `overflow_ni_fifo_debit1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `overflow_ni_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `overflow_md_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `overflow_md_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `overflow_iilb_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `overflow_iilb_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `overflow_pi_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `overflow_pi_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `overflow2_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `overflow1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `overflow0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `overflow2_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_fifo13_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `overflow_fifo13_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_fifo02_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `overflow_fifo02_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `overflow_fifo13_vc3_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `overflow_fifo13_vc1_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_fifo02_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `overflow_fifo02_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `overflow_fifo13_vc3_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `overflow_fifo13_vc1_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_fifo02_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `overflow_fifo02_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_fifo13_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `overflow_fifo13_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_fifo02_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `overflow_fifo02_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni1_error_summary_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `retry_timeout_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `chiplet_nomatch` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `llp_deadlock_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `llp_deadlock_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `llp_deadlock_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `llp_deadlock_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `underflow_ni_fifo_vc3_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `underflow_ni_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `underflow_ni_fifo_vc1_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `underflow_ni_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `underflow_md_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `underflow_md_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `underflow_iilb_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `underflow_iilb_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `underflow_pi_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `underflow_pi_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `underflow_md_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `underflow_md_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `underflow_iilb_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `underflow_iilb_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `underflow_pi_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `underflow_pi_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `underflow_ni_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `underflow_ni_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `underflow_md_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `underflow_md_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `underflow_iilb_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `underflow_iilb_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `underflow_pi_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `underflow_pi_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `underflow2_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `underflow1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `underflow0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `underflow2_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `underflow1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `underflow0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `underflow_fifo13_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `underflow_fifo13_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `underflow_fifo02_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `underflow_fifo02_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `underflow_fifo13_vc3_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_fifo13_vc1_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `underflow_fifo02_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `underflow_fifo02_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `underflow_fifo13_vc3_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_fifo13_vc1_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `underflow_fifo02_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `underflow_fifo02_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `illegal_vciilb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `illegal_vcmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `illegal_vcpi` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `illegal_vcni` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni1_error_summary_2_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `retry_timeout_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `chiplet_nomatch` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `llp_deadlock_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `llp_deadlock_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `llp_deadlock_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `llp_deadlock_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `underflow_ni_fifo_vc3_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `underflow_ni_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `underflow_ni_fifo_vc1_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `underflow_ni_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `underflow_md_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `underflow_md_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `underflow_iilb_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `underflow_iilb_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `underflow_pi_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `underflow_pi_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `underflow_md_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `underflow_md_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `underflow_iilb_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `underflow_iilb_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `underflow_pi_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `underflow_pi_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `underflow_ni_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `underflow_ni_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `underflow_md_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `underflow_md_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `underflow_iilb_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `underflow_iilb_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `underflow_pi_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `underflow_pi_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `underflow2_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `underflow1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `underflow0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `underflow2_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `underflow1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `underflow0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `underflow_fifo13_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `underflow_fifo13_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `underflow_fifo02_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `underflow_fifo02_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `underflow_fifo13_vc3_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_fifo13_vc1_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `underflow_fifo02_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `underflow_fifo02_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `underflow_fifo13_vc3_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_fifo13_vc1_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `underflow_fifo02_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `underflow_fifo02_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `illegal_vciilb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `illegal_vcmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `illegal_vcpi` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `illegal_vcni` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni1_error_overflow_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `tail_timeout_ni_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `tail_timeout_ni_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `tail_timeout_ni_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `tail_timeout_ni_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `tail_timeout_fifo13_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `tail_timeout_fifo13_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `tail_timeout_fifo02_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `tail_timeout_fifo02_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `overflow_ni_fifo_vc3_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `overflow_ni_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `overflow_ni_fifo_vc1_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `overflow_ni_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `overflow_md_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `overflow_md_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `overflow_iilb_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_iilb_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `overflow_pi_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_pi_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `overflow_md_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_md_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `overflow_iilb_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_iilb_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `overflow_pi_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_pi_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `overflow_ni_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `overflow_md_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_md_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_iilb_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_pi_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_pi_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `overflow_ni_fifo_debit3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `overflow_ni_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `overflow_ni_fifo_debit1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `overflow_ni_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `overflow_md_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `overflow_md_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `overflow_iilb_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `overflow_iilb_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `overflow_pi_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `overflow_pi_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `overflow2_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `overflow1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `overflow0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `overflow2_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_fifo13_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `overflow_fifo13_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_fifo02_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `overflow_fifo02_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `overflow_fifo13_vc3_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `overflow_fifo13_vc1_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_fifo02_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `overflow_fifo02_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `overflow_fifo13_vc3_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `overflow_fifo13_vc1_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_fifo02_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `overflow_fifo02_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_fifo13_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `overflow_fifo13_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_fifo02_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `overflow_fifo02_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni1_error_overflow_1_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `tail_timeout_ni_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `tail_timeout_ni_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `tail_timeout_ni_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `tail_timeout_ni_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `tail_timeout_fifo13_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `tail_timeout_fifo13_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `tail_timeout_fifo02_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `tail_timeout_fifo02_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `overflow_ni_fifo_vc3_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `overflow_ni_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `overflow_ni_fifo_vc1_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `overflow_ni_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `overflow_md_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `overflow_md_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `overflow_iilb_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_iilb_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `overflow_pi_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_pi_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `overflow_md_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_md_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `overflow_iilb_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_iilb_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `overflow_pi_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_pi_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `overflow_ni_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `overflow_md_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_md_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_iilb_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_pi_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_pi_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `overflow_ni_fifo_debit3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `overflow_ni_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `overflow_ni_fifo_debit1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `overflow_ni_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `overflow_md_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `overflow_md_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `overflow_iilb_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `overflow_iilb_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `overflow_pi_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `overflow_pi_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `overflow2_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `overflow1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `overflow0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `overflow2_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_fifo13_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `overflow_fifo13_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_fifo02_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `overflow_fifo02_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `overflow_fifo13_vc3_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `overflow_fifo13_vc1_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_fifo02_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `overflow_fifo02_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `overflow_fifo13_vc3_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `overflow_fifo13_vc1_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_fifo02_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `overflow_fifo02_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_fifo13_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `overflow_fifo13_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_fifo02_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `overflow_fifo02_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni1_error_overflow_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `retry_timeout_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `chiplet_nomatch` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `llp_deadlock_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `llp_deadlock_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `llp_deadlock_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `llp_deadlock_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `underflow_ni_fifo_vc3_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `underflow_ni_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `underflow_ni_fifo_vc1_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `underflow_ni_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `underflow_md_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `underflow_md_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `underflow_iilb_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `underflow_iilb_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `underflow_pi_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `underflow_pi_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `underflow_md_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `underflow_md_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `underflow_iilb_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `underflow_iilb_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `underflow_pi_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `underflow_pi_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `underflow_ni_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `underflow_ni_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `underflow_md_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `underflow_md_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `underflow_iilb_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `underflow_iilb_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `underflow_pi_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `underflow_pi_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `underflow2_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `underflow1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `underflow0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `underflow2_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `underflow1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `underflow0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `underflow_fifo13_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `underflow_fifo13_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `underflow_fifo02_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `underflow_fifo02_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `underflow_fifo13_vc3_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_fifo13_vc1_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `underflow_fifo02_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `underflow_fifo02_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `underflow_fifo13_vc3_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_fifo13_vc1_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `underflow_fifo02_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `underflow_fifo02_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `illegal_vciilb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `illegal_vcmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `illegal_vcpi` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `illegal_vcni` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni1_error_overflow_2_alias`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `retry_timeout_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `chiplet_nomatch` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `llp_deadlock_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `llp_deadlock_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `llp_deadlock_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `llp_deadlock_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `underflow_ni_fifo_vc3_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `underflow_ni_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `underflow_ni_fifo_vc1_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `underflow_ni_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `underflow_md_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `underflow_md_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `underflow_iilb_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `underflow_iilb_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `underflow_pi_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `underflow_pi_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `underflow_md_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `underflow_md_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `underflow_iilb_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `underflow_iilb_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `underflow_pi_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `underflow_pi_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `underflow_ni_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `underflow_ni_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `underflow_md_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `underflow_md_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `underflow_iilb_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `underflow_iilb_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `underflow_pi_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `underflow_pi_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `underflow2_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `underflow1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `underflow0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `underflow2_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `underflow1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `underflow0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `underflow_fifo13_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `underflow_fifo13_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `underflow_fifo02_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `underflow_fifo02_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `underflow_fifo13_vc3_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_fifo13_vc1_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `underflow_fifo02_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `underflow_fifo02_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `underflow_fifo13_vc3_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_fifo13_vc1_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `underflow_fifo02_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `underflow_fifo02_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `illegal_vciilb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `illegal_vcmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `illegal_vcpi` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `illegal_vcni` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni1_error_mask_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `tail_timeout_ni_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `tail_timeout_ni_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `tail_timeout_ni_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `tail_timeout_ni_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `tail_timeout_fifo13_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `tail_timeout_fifo13_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `tail_timeout_fifo02_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `tail_timeout_fifo02_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `overflow_ni_fifo_vc3_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `overflow_ni_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `overflow_ni_fifo_vc1_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `overflow_ni_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `overflow_md_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `overflow_md_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `overflow_iilb_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_iilb_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `overflow_pi_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_pi_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `overflow_md_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_md_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `overflow_iilb_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_iilb_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `overflow_pi_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_pi_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `overflow_ni_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `overflow_md_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_md_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_iilb_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_pi_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_pi_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `overflow_ni_fifo_debit3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `overflow_ni_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `overflow_ni_fifo_debit1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `overflow_ni_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `overflow_md_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `overflow_md_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `overflow_iilb_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `overflow_iilb_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `overflow_pi_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `overflow_pi_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `overflow2_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `overflow1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `overflow0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `overflow2_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_fifo13_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `overflow_fifo13_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_fifo02_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `overflow_fifo02_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `overflow_fifo13_vc3_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `overflow_fifo13_vc1_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_fifo02_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `overflow_fifo02_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `overflow_fifo13_vc3_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `overflow_fifo13_vc1_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_fifo02_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `overflow_fifo02_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_fifo13_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `overflow_fifo13_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_fifo02_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `overflow_fifo02_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni1_error_mask_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `retry_timeout_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `chiplet_nomatch` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `llp_deadlock_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `llp_deadlock_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `llp_deadlock_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `llp_deadlock_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `underflow_ni_fifo_vc3_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `underflow_ni_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `underflow_ni_fifo_vc1_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `underflow_ni_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `underflow_md_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `underflow_md_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `underflow_iilb_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `underflow_iilb_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `underflow_pi_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `underflow_pi_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `underflow_md_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `underflow_md_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `underflow_iilb_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `underflow_iilb_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `underflow_pi_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `underflow_pi_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `underflow_ni_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `underflow_ni_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `underflow_md_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `underflow_md_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `underflow_iilb_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `underflow_iilb_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `underflow_pi_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `underflow_pi_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `underflow2_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `underflow1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `underflow0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `underflow2_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `underflow1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `underflow0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `underflow_fifo13_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `underflow_fifo13_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `underflow_fifo02_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `underflow_fifo02_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `underflow_fifo13_vc3_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_fifo13_vc1_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `underflow_fifo02_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `underflow_fifo02_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `underflow_fifo13_vc3_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_fifo13_vc1_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `underflow_fifo02_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `underflow_fifo02_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `illegal_vciilb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `illegal_vcmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `illegal_vcpi` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `illegal_vcni` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni1_first_error_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `tail_timeout_ni_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `tail_timeout_ni_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `tail_timeout_ni_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `tail_timeout_ni_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `tail_timeout_fifo13_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `tail_timeout_fifo13_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `tail_timeout_fifo02_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `tail_timeout_fifo02_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `overflow_ni_fifo_vc3_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `overflow_ni_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `overflow_ni_fifo_vc1_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `overflow_ni_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `overflow_md_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `overflow_md_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `overflow_iilb_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `overflow_iilb_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `overflow_pi_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `overflow_pi_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `overflow_md_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `overflow_md_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `overflow_iilb_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `overflow_iilb_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `overflow_pi_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `overflow_pi_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `overflow_ni_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `overflow_ni_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `overflow_md_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `overflow_md_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `overflow_iilb_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `overflow_iilb_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `overflow_pi_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `overflow_pi_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31 | `overflow_ni_fifo_debit3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 30 | `overflow_ni_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `overflow_ni_fifo_debit1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `overflow_ni_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `overflow_md_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `overflow_md_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `overflow_iilb_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `overflow_iilb_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `overflow_pi_fifo_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `overflow_pi_fifo_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `overflow2_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `overflow1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `overflow0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `overflow2_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `overflow1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `overflow0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `overflow_fifo13_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `overflow_fifo13_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `overflow_fifo02_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `overflow_fifo02_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `overflow_fifo13_vc3_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `overflow_fifo13_vc1_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `overflow_fifo02_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `overflow_fifo02_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `overflow_fifo13_vc3_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `overflow_fifo13_vc1_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `overflow_fifo02_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `overflow_fifo02_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `overflow_fifo13_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `overflow_fifo13_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `overflow_fifo02_debit2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `overflow_fifo02_debit0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni1_first_error_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `retry_timeout_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `lut_read_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `chiplet_nomatch` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `llp_deadlock_vc3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `llp_deadlock_vc2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `llp_deadlock_vc1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `llp_deadlock_vc0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `underflow_ni_fifo_vc3_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `underflow_ni_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53 | `underflow_ni_fifo_vc1_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `underflow_ni_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51 | `underflow_md_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 50 | `underflow_md_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `underflow_iilb_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `underflow_iilb_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47 | `underflow_pi_fifo_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 46 | `underflow_pi_fifo_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45 | `underflow_md_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 44 | `underflow_md_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43 | `underflow_iilb_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `underflow_iilb_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `underflow_pi_fifo_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `underflow_pi_fifo_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `underflow_ni_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38 | `underflow_ni_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `underflow_md_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `underflow_md_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35 | `underflow_iilb_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34 | `underflow_iilb_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `underflow_pi_fifo_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `underflow_pi_fifo_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `underflow2_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `underflow1_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `underflow0_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `underflow2_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `underflow1_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `underflow0_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `underflow_fifo13_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `underflow_fifo13_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `underflow_fifo02_vc2_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `underflow_fifo02_vc0_credit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `underflow_fifo13_vc3_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `underflow_fifo13_vc1_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `underflow_fifo02_vc2_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `underflow_fifo02_vc0_push` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `underflow_fifo13_vc3_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `underflow_fifo13_vc1_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `underflow_fifo02_vc2_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `underflow_fifo02_vc0_pop` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `illegal_vciilb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `illegal_vcmd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `illegal_vcpi` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `illegal_vcni` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni1_error_detail_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `header` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni1_error_detail_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `header` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

## Words

| Word | Width | Grade | Source |
|---|---|---|---|
| `LB_ERROR_DETAIL_1` | 64 | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `LB_ERROR_DETAIL_2` | 64 | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `LB_ERROR_DETAIL_3` | 64 | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `LB_ERROR_DETAIL_4` | 64 | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `LB_ERROR_DETAIL_5` | 64 | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `PTC_1` | 64 | established | hwr2perl register table shub_01_mmrs.pm; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |

### Word `LB_ERROR_DETAIL_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49 | `data_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48 | `hdr_err` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42:40 | `dest` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37:24 | `source` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21:8 | `suppl` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:0 | `command` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Word `LB_ERROR_DETAIL_2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 46:0 | `address` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Word `LB_ERROR_DETAIL_3`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Word `LB_ERROR_DETAIL_4`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `route` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Word `LB_ERROR_DETAIL_5`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `nack_b_timeout` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `nack_a_timeout` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `count_b_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `count_a_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `write_retry` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `ptc1_write` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `read_retry` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Word `PTC_1`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `start` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60:12 | `vpn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
