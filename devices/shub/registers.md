<!-- generated from devices/shub/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 ccb34fad2af786df08bfa9b8724bfdd2ee0a8c5b5fbe0f0b13bd92f980a237b5 -->

# SHub 1 registers outside the I/O interface: interrupts, local block, real-time clock, PIO write status, TLB purge, junk bus LEDs

SHub 1 offsets as the SGI Linux ia64 platform header defines them (SH1_ names), relative to the node's register space; the SHub 2 overlay changes them. Every register is 64 bits wide unless noted, because the kernel reaches all of them with 64-bit loads and stores. The header gives neither the unit a register belongs to nor reset values; the unit named in each doc is inferred from the register's name prefix and address block. Reset values are unknown except where the header's INIT macro names a value, which is recorded as inferred. Roles are paraphrased from the header comments and the kernel's use. For a register Linux does not define, a register-level grade of established covers the offset, width and direction read in the PROM image; what the register means is graded in its fields and doc, inferred unless stated.

Unit `shub`, macro prefix `SHUB`.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `chip_id` | 0x100000000 | r | 64 |  |  | unknown | established | SAL 5.04 PROM site 0xffa0be1c (read), 0xffa0f8c0 (storage of the fields), 0xffa0f7e0 (table walk), 0xffa959a6 (compare against 17251) |
| `md_mbist_status` | 0x100000080 | rw | 64 |  |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_MMRBIST_ERR INIT 0x0; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa6fbac (written 0 at engine start); bit 36 read at site 0xffa702c0 and 0xffa72500; no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_mbist_err` | 0x1000000b8 | r | 64 |  |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_MEM_ERROR_SUMMARY INIT 0x0; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa725f6 (read in the failure report); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_mbist_mask` | 0x1000000c0 | w | 64 |  |  | unknown | established | SAL 5.04 PROM site 0xffa6fbdc (written all ones at engine start); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_bank_cfg0` | 0x100010000 | w | 64 |  |  | 0x26f4f2f0f (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_X_DIMM_CFG INIT 0x26f4f2f0f; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa7701c (write); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_bank_cfg1` | 0x100010008 | rw | 64 |  |  | 0x26f4f2f0f (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_Y_DIMM_CFG INIT 0x26f4f2f0f; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa76c3c (read), 0xffa7704c (write), 0xffa6dedc and 0xffa7ab9c (reads for the bank size); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_bank_cfg2` | 0x100010010 | rw | 64 |  |  | 0x26f4f2f0f (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_JNR_DIMM_CFG INIT 0x26f4f2f0f; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa7707c (write), 0xffa6f2fc and 0xffa7838c (reads); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_timing_0` | 0x100010020 | w | 64 |  |  | 0x108443103322100c (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_X_CFG INIT 0x108443103322100c; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa7710c (write); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_timing_1` | 0x100010028 | w | 64 |  |  | 0x585418 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_X_DQCT_CFG INIT 0x585418; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa770ac (write); no Linux v5.3 name |
| `md_refresh_0` | 0x100010030 | rw | 64 |  |  | 0x9cc300 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_X_REFRESH_CONTROL INIT 0x9cc300; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa77adc (write); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_timing_2` | 0x100010040 | rw | 64 |  |  | 0x108443103322100c (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_Y_CFG INIT 0x108443103322100c; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa76c9c (read), 0xffa7713c (write); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_timing_3` | 0x100010048 | rw | 64 |  |  | 0x585418 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_Y_DQCT_CFG INIT 0x585418; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa76c6c (read), 0xffa770dc (write); no Linux v5.3 name |
| `md_refresh_1` | 0x100010050 | rw | 64 |  |  | 0x9cc300 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_Y_REFRESH_CONTROL INIT 0x9cc300; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa7761c (read), 0xffa77b0c (write); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_const_58` | 0x100010058 | w | 64 |  |  | 0x40000400 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_MEM_RED_BLACK INIT 0x40000400; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa7745c (write); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_ctl_60` | 0x100010060 | w | 64 |  |  | 0x10107 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_MISC_MEM_CFG INIT 0x10107; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa773cc (write), 0xffa7738c (revision read); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_reg_0001_0068` | 0x100010068 | rw | 64 |  |  | 0x2 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_PIO_RQ_CRD_CTL INIT 0x2; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa7ab6c (read), 0xffa7acdc and 0xffa7ad9c (writes); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_const_78` | 0x100010078 | w | 64 |  |  | 0x4 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_PI_MD_RP_CRD_CTL INIT 0x4; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa7748c (write); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_mbist_cmd` | 0x100020080 | w | 64 |  |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_MMRBIST_BASE INIT 0x0; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa6fb7c (written first when the engine starts); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_mbist_ctl` | 0x100020088 | rw | 64 |  |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_MMRBIST_CTL INIT 0x0; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa6fc3c (start), 0xffa6fd3c and 0xffa6fddc (poll), 0xffa6b1dc (failure test); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_reg_0003_0000` | 0x100030000 | rw | 64 |  |  | 0x10 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_MD_DQLP_MMR_DIR_CONFIG_INIT, value 0x10 (macro only); no source states a power-on default) | established | SAL 5.04 PROM sites 0xffa785cc (read) and 0xffa785ec (write); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqlp_dir_presvec` | 0x100030100 | w | 64 | 4 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_MD_DQLP_MMR_DIR_PRESVEC0_INIT, value 0x0 (macro only); no source states a power-on default) | established | SAL 5.04 PROM site 0xffa79310 (stores after the node-table loop; names SH_MD_DQLP_MMR_DIR_PRESVEC0 to 3 in the PROM table); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_reg_0003_0200` | 0x100030200 | w | 64 | 8 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_MD_DQLP_MMR_DIR_LOCVEC0_INIT, value 0x0 (macro only); no source states a power-on default) | established | SAL 5.04 PROM site 0xffa7729c (write loop); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqlp_dir_privilege_vector` | 0x100030300 | rw | 64 |  |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_MD_DQLP_MMR_DIR_PRIVEC0 INIT 0x0; no source states a power-on default) | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqlp_dir_privec` | 0x100030310 | w | 64 | 7 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_MD_DQLP_MMR_DIR_PRIVEC1_INIT, value 0x0 (macro only); no source states a power-on default) | established | SAL 5.04 PROM site 0xffa79960 (constants), names SH_MD_DQLP_MMR_DIR_PRIVEC1 to 7 in the PROM table; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_reg_0003_0400` | 0x100030400 | w | 64 |  |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_MD_DQLP_MMR_DIR_TIMER INIT 0x0; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa773fc (write); the only reference to the address in SAL_A and SAL_B; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dir_access_lp` | 0x100031000 | w | 64 |  |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_MD_DQLP_MMR_PIOWD_DIR_ENTRY INIT 0x0; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa6b10c (memctl_write_dir_access, the string the routine prints); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_bist_data_a0` | 0x100038000 | w | 64 | 4 |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_MD_DQLP_MMR_XBIST_H (and its siblings) INIT 0x0; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa703d0 (the pattern programming routine); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_bist_data_b0` | 0x100038010 | w | 64 | 4 |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_MD_DQLP_MMR_XBIST_L (and its siblings) INIT 0x0; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa703d0 (the pattern programming routine); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_bist_data_a1` | 0x100038800 | w | 64 | 4 |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_MD_DQLP_MMR_YBIST_H (and its siblings) INIT 0x0; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa703d0 (the pattern programming routine); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_bist_data_b1` | 0x100038810 | w | 64 | 4 |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_MD_DQLP_MMR_YBIST_L (and its siblings) INIT 0x0; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa703d0 (the pattern programming routine); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_reg_0005_0000` | 0x100050000 | w | 64 |  |  | 0x10 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_MD_DQRP_MMR_DIR_CONFIG INIT 0x10; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa7861c (write); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrp_dir_presvec` | 0x100050100 | w | 64 | 4 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_MD_DQRP_MMR_DIR_PRESVEC0_INIT, value 0x0 (macro only); no source states a power-on default) | established | SAL 5.04 PROM site 0xffa79310 (names SH_MD_DQRP_MMR_DIR_PRESVEC0 to 3 in the PROM table); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_reg_0005_0200` | 0x100050200 | w | 64 | 8 |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_MD_DQRP_MMR_DIR_LOCVEC0 (and its siblings) INIT 0x0; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa7732c (write loop); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrp_dir_privilege_vector` | 0x100050300 | rw | 64 |  |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_MD_DQRP_MMR_DIR_PRIVEC0 INIT 0x0; no source states a power-on default) | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dqrp_dir_privec` | 0x100050310 | w | 64 | 7 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_MD_DQRP_MMR_DIR_PRIVEC1_INIT, value 0x0 (macro only); no source states a power-on default) | established | SAL 5.04 PROM site 0xffa79960, names SH_MD_DQRP_MMR_DIR_PRIVEC1 to 7 in the PROM table; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_reg_0005_0400` | 0x100050400 | w | 64 |  |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_MD_DQRP_MMR_DIR_TIMER INIT 0x0; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa7742c (write); the only reference to the address in SAL_A and SAL_B; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_dir_access_rp` | 0x100051000 | w | 64 |  |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_MD_DQRP_MMR_PIOWD_DIR_ENTRY INIT 0x0; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa6b14c; no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ii_int` | 0x110000000 | w | 64 | 2 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_II_INT0_INIT, value 0x0 (macro only); no source states a power-on default) | established | SGI SN2 Linux 2.4 tree (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) include/asm-ia64/sn/sn2/shub_mmr.h (SH_II_INT0, SH_II_INT1); arch/ia64/sn/io/sn2/shub_intr.c (do_hub_intr_alloc) |
| `ii_int_config` | 0x110000080 | rw | 64 | 2 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_II_INT0_CONFIG_INIT, value 0x0 (macro only); no source states a power-on default) | established | SGI SN2 Linux 2.4 tree (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) include/asm-ia64/sn/sn2/shub_mmr.h (SH_II_INT0_CONFIG, SH_II_INT1_CONFIG); SAL 5.04 PROM sites 0xffb73bf6 and 0xffb73c26 (stores of pid << 4) |
| `ii_int_enable` | 0x110000200 | rw | 64 | 2 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_II_INT0_ENABLE_INIT, value 0x0 (macro only); no source states a power-on default) | established | SGI SN2 Linux 2.4 tree (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) include/asm-ia64/sn/sn2/shub_mmr.h (SH_II_INT0_ENABLE, SH_II_INT1_ENABLE); SAL 5.04 PROM sites 0xffb73c56 and 0xffb73c86 (store of 1) |
| `int_node_id_config` | 0x110000300 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_INT_NODE_ID_CONFIG_INIT, value 0x0 (macro only); no source states a power-on default) | established | SAL 5.04 PROM site 0xffb73d76 and 0xffa23b16 (0x800 plus the target NASID in bits 10:0); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ipi_int` | 0x110000380 | w | 64 |  |  | unknown | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |
| `ipi_int_enable` | 0x110000400 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_IPI_INT_ENABLE_INIT, value 0x0 (macro only); no source states a power-on default) | established | SAL 5.04 PROM site 0xffa11056 (wake-up of the other processors) and 0xffa314a6; runtime cpu_launch_slave_threads; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `local_int_config` | 0x110000480 | rw | 64 | 6 |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_LOCAL_INT0_CONFIG (and its siblings) INIT 0x0; no source states a power-on default) | established | SAL 5.04 PROM sites 0xffa23a20 (interrupts 0 and 1, PMI vector 1), 0xffa31290 (interrupts 2 and 3, INIT), 0xffb73b86 (interrupt 5, vector 0xe9) |
| `local_int_enable` | 0x110000500 | rw | 64 | 6 |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_LOCAL_INT0_ENABLE (and its siblings) INIT 0x0; no source states a power-on default) | established | SAL 5.04 PROM sites 0xffa23a20 (0x7ef to interrupts 0 and 1), 0xffa31290 (0x4000 to interrupts 2 and 3), 0xffb73bc6 (0x2000 to interrupt 5); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `proc_err_int_config` | 0x110000a80 | rw | 64 | 4 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_PROC0_ERR_INT_CONFIG_INIT, value 0x0 (macro only); no source states a power-on default) | established | SGI SN2 Linux 2.4 tree (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) include/asm-ia64/sn/sn2/shub_mmr.h (SH_PROC0_ERR_INT_CONFIG at 0x110000a80); SAL 5.04 PROM name table 0xffbfabb0 (SH_PROC0 to 3_ERR_INT_CONFIG); read and written by the NASID-change routine 0xffaec340; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `proc_adv_int_config` | 0x110000c80 | rw | 64 | 4 |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_PROC0_ADV_INT_CONFIG (and its siblings) INIT 0x0; no source states a power-on default) | established | PROM name table 0xffbfabb0 (SH_PROC0 to 3_ADV_INT_CONFIG); interrupt table 0xffbbc750 read by 0xffaec340; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `proc_err_int_enable` | 0x110000e80 | rw | 64 | 4 |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_PROC0_ERR_INT_ENABLE (and its siblings) INIT 0x0; no source states a power-on default) | established | PROM name table 0xffbfabb0 (SH_PROC0 to 3_ERR_INT_ENABLE); interrupt table 0xffbbc750 read by 0xffaec340; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `proc_adv_int_enable` | 0x110001080 | rw | 64 | 4 |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_PROC0_ADV_INT_ENABLE (and its siblings) INIT 0x0; no source states a power-on default) | established | PROM name table 0xffbfabb0 (SH_PROC0 to 3_ADV_INT_ENABLE); interrupt table 0xffbbc750 read by 0xffaec340; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `profile_int_config` | 0x110001280 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_PROFILE_INT_CONFIG_INIT, value 0x0 (macro only); no source states a power-on default) | established | PROM name table 0xffbfabb0 (SH_PROFILE_INT_CONFIG); interrupt table 0xffbbc750 read by 0xffaec340; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `profile_int_enable` | 0x110001300 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_PROFILE_INT_ENABLE_INIT, value 0x0 (macro only); no source states a power-on default) | established | PROM name table 0xffbfabb0 (SH_PROFILE_INT_ENABLE); interrupt table 0xffbbc750 read by 0xffaec340; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `rtc0_int_config` | 0x110001380 | rw | 64 |  |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_RTC0_INT_CONFIG INIT 0x0; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa31966 (pid << 4 plus 8: agent bit set, type 0, vector 0); runtime plat_assert_berr; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `rtc0_int_enable` | 0x110001400 | rw | 64 |  |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_RTC0_INT_ENABLE INIT 0x0; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa31a06 (write 1), 0xffa31d76 (write 0); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `rtc_int_config` | 0x110001480 | rw | 64 | 3 |  | 0x0 (inferred; the header's SH_RTC1_INT_CONFIG_INIT macro, value zero; the macro name says initial value, no source states a power-on default) | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |
| `rtc_int_enable` | 0x110001500 | rw | 64 | 3 |  | 0x0 (inferred; the header's SH_RTC1_INT_ENABLE_INIT macro, value zero) | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |
| `event_occurred` | 0x110010000 | rw | 64 |  |  | unknown | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `event_occurred_alias` | 0x110010008 | w | 64 |  |  | unknown | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `event_overflow` | 0x110010080 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_EVENT_OVERFLOW_INIT, value 0x0 (macro only); no source states a power-on default) | inferred | SAL 5.04 PROM register-name table (SH_EVENT_OVERFLOW, pairing by table order); the PROM never accesses it; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `event_overflow_alias` | 0x110010088 | w | 64 |  |  | unknown | established | SAL 5.04 PROM site 0xffa0bb46 (write 8); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `lb_reg_1002_0000` | 0x110020000 | w | 64 |  |  | 0x40404040 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_JUNK_BUS_TIME INIT 0x40404040; no source states a power-on default) | established | SAL 5.04 PROM site 0xffc4e7f0 (offset and use); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `lb_slice_rec` | 0x110030000 | r | 64 | 4 |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_JUNK_BUS_LED0 (and its siblings) INIT 0x0; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa0e020 (read of the running processor's entry), 0xffc4e570 (not reached for reason 0); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `lb_liq_ctl` | 0x110040000 | rw | 64 |  |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header: the SH_LB_LIQ_CTL_INIT macro, value zero; no source states a power-on default) | established | SGI Linux 2.4 ia64 SN2 platform MMR header (linux-2.4 branch of the MIPS-tree mirror, commit 8ef7d46c94d5): SH_LB_LIQ_CTL, 'Local Block LIQ Control' (name, offset, mask 0x70f1f, fields); the PROM's register-name table carries the name (SAL 5.04 image, record 132 of the table from 0xffbfabb0); SAL 5.04 PROM site 0xffa95ccc (read), 0xffa95cfc (write) |
| `lb_max_rep_credit_cnt` | 0x110040100 | rw | 64 |  |  | 0x1f (inferred; SGI Linux 2.4 ia64 SN2 header: the SH_LB_MAX_REP_CREDIT_CNT_INIT macro, value 0x1f) | established | SGI Linux 2.4 ia64 SN2 platform MMR header (linux-2.4 branch of the MIPS-tree mirror, commit 8ef7d46c94d5): SH_LB_MAX_REP_CREDIT_CNT (name, offset, mask 0x1f, field); the PROM's register-name table carries the name (record 134); SAL 5.04 PROM site 0xffa95f3c (read), 0xffa95f6c (write) |
| `lb_max_req_credit_cnt` | 0x110040180 | rw | 64 |  |  | 0x1f (inferred; SGI Linux 2.4 ia64 SN2 header: the SH_LB_MAX_REQ_CREDIT_CNT_INIT macro, value 0x1f) | established | SGI Linux 2.4 ia64 SN2 platform MMR header (linux-2.4 branch of the MIPS-tree mirror, commit 8ef7d46c94d5): SH_LB_MAX_REQ_CREDIT_CNT (name, offset, mask 0x1f, field); the PROM's register-name table carries the name (record 135); SAL 5.04 PROM site 0xffa95f7c (read), 0xffa95fbc (write) |
| `conveyor_belt_time_out` | 0x110040300 | rw | 64 |  |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header: the SH_CONVEYOR_BELT_TIME_OUT_INIT macro, value zero) | established | SGI Linux 2.4 ia64 SN2 platform MMR header (linux-2.4 branch of the MIPS-tree mirror, commit 8ef7d46c94d5): SH_CONVEYOR_BELT_TIME_OUT (name, offset, mask 0xfff, field); the PROM's register-name table carries the name (record 138); SAL 5.04 PROM site 0xffa9613c (read), 0xffa9615c (write) |
| `lb_error_detail` | 0x110050200 | rw | 64 | 5 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_LB_ERROR_DETAIL_1_INIT (macro only; read as zero here)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names SH_LB_ERROR_DETAIL_1 at 0x1_1005_0200; the five-register stride is the PROM's (0xffa0b9a0 and 0xffa0bd20 write 0 to 0x200, 0x280, 0x300, 0x380 and 0x400); the IST table lists SH_LB_ERROR_DETAIL_1 to 5 at these five addresses |
| `lb_error_summary` | 0x110050580 | r | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_LB_ERROR_SUMMARY_INIT (macro only; read as zero here)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_LB_ERROR_SUMMARY; SAL 5.04 PROM 0xffa0b9a0 (vector pre-check) and the poll in 0xffa0bd20 and 0xffa0c560; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `lb_reg_1005_0608` | 0x110050608 | w | 64 |  |  | unknown | inferred | SAL 5.04 PROM site 0xffa24dec (store 0 through 0xffa0e640, in pio_wt_st_force_err 0xffa24cc0); no register at this offset in the SGI 2.4 SN2 header (Linux/MIPS tree, commit 8ef7d46c94d5; SH_LB_FIRST_ERROR is 0x600, SH_LB_LAST_CREDIT 0x680), none in Linux v5.3, none in the PROM's register name table (0xffbfb460) |
| `cpu_perm` | 0x110060000 | rw | 64 |  |  | 0xffffffffffffffff (inferred; SGI Linux 2.4 ia64 SN2 header: the SH_CPU_PERM_INIT macro, 0xffffffffffffffff; no source states a power-on default) | established | SGI Linux 2.4 ia64 SN2 platform MMR header (linux-2.4 branch of the MIPS-tree mirror, commit 8ef7d46c94d5): SH_CPU_PERM (name, offset, mask 0xffffffffffffffff, field ACCESS_BITS, INIT 0xffffffffffffffff); the PROM's register-name table carries the name (SAL 5.04 image, record 529 of the table from 0xffbfabb0); SAL 5.04 PROM site 0xffa97bbc (write); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ext_io_perm` | 0x110060100 | rw | 64 |  |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header: the SH_EXT_IO_PERM_INIT macro, 0; no source states a power-on default) | established | SGI Linux 2.4 ia64 SN2 platform MMR header (linux-2.4 branch of the MIPS-tree mirror, commit 8ef7d46c94d5): SH_EXT_IO_PERM (name, offset, mask 0xffffffffffffffff, field ACCESS_BITS, INIT 0); the PROM's register-name table carries the name (SAL 5.04 image, record 531 of the table from 0xffbfabb0); SAL 5.04 PROM site 0xffa97cac (write); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ext_ioi_access` | 0x110060180 | rw | 64 |  |  | 0xffffffffffffffff (inferred; SGI Linux 2.4 ia64 SN2 header: the SH_EXT_IOI_ACCESS_INIT macro, 0xffffffffffffffff; no source states a power-on default) | established | SGI Linux 2.4 ia64 SN2 platform MMR header (linux-2.4 branch of the MIPS-tree mirror, commit 8ef7d46c94d5): SH_EXT_IOI_ACCESS (name, offset, mask 0xffffffffffffffff, field ACCESS_BITS, INIT 0xffffffffffffffff); the PROM's register-name table carries the name (SAL 5.04 image, record 532 of the table from 0xffbfabb0); SAL 5.04 PROM site 0xffa97c1c (write); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `rtc_ctl` | 0x110060280 | rw | 64 |  |  | 0x100000000 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_GC_SRC_CTRL_INIT 0x100000000, MASK 0x313ff3ff1; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa94d06, 0xffa94d26 (writes), 0xffa0da00 (read of the period); the SAL runtime component's chipset_rtc_period reads the same field |
| `io_perm` | 0x110060380 | rw | 64 |  |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header: the SH_IO_PERM_INIT macro, 0; no source states a power-on default) | established | SGI Linux 2.4 ia64 SN2 platform MMR header (linux-2.4 branch of the MIPS-tree mirror, commit 8ef7d46c94d5): SH_IO_PERM (name, offset, mask 0xffffffffffffffff, field ACCESS_BITS, INIT 0); the PROM's register-name table carries the name (SAL 5.04 image, record 536 of the table from 0xffbfabb0); SAL 5.04 PROM site 0xffa97c4c (write); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ioi_access` | 0x110060400 | rw | 64 |  |  | 0xffffffffffffffff (inferred; SGI Linux 2.4 ia64 SN2 header: the SH_IOI_ACCESS_INIT macro, 0xffffffffffffffff; no source states a power-on default) | established | SGI Linux 2.4 ia64 SN2 platform MMR header (linux-2.4 branch of the MIPS-tree mirror, commit 8ef7d46c94d5): SH_IOI_ACCESS (name, offset, mask 0xffffffffffffffff, field ACCESS_BITS, INIT 0xffffffffffffffff); the PROM's register-name table carries the name (SAL 5.04 image, record 537 of the table from 0xffbfabb0); SAL 5.04 PROM site 0xffa97bec (write); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ipi_access` | 0x110060480 | rw | 64 |  |  | unknown | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_clk_sel` | 0x110060500 | r | 64 |  |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_JTAG_CONFIG INIT 0x0; no source states a power-on default) | inferred | SAL 5.04 PROM site 0xffa77e0c (read through the node's global window), 0xffa77e20 (mask); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `shub_id` | 0x110060580 | rw | 64 |  |  | 0x10300000000000 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_SHUB_ID_INIT 0x0010300000000000, MASK 0x011f37ffffffffff; no source states a power-on default) | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset; the contributor's unpublished reads of an Altix 350 at the EFI shell, SAL 4.56 (reported by QEMU sgi-origami b76609681f83 and 2a5f25844d5c; dumps not held): bits 27:0 read 0x4363049, revision 3; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `shubs_present` | 0x110060600 | w | 64 | 4 |  | 0xffffffffffffffff (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_SHUBS_PRESENT0_INIT, value 0xffffffffffffffff (macro only); no source states a power-on default) | established | SAL 5.04 PROM site 0xffa79310 (names SH_SHUBS_PRESENT0 to 3 in the PROM table); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `vec_data` | 0x110066000 | w | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_VEC_DATA_INIT, value 0x0 (macro only)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_VEC_DATA (mask 0xffffffffffffffff); SAL 5.04 PROM vector write 0xffa0c560 and read 0xffa0bd20; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `vec_parms` | 0x110066080 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_VEC_PARMS_INIT, value 0x0 (macro only)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_VEC_PARMS (mask 0xc0003ffffffffffb); SAL 5.04 PROM 0xffa0bd20 and 0xffa0c560; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `vec_route` | 0x110066100 | w | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_VEC_ROUTE_INIT, value 0x0 (macro only)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_VEC_ROUTE; SAL 5.04 PROM 0xffa0bd20 and 0xffa0c560; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `vec_rddata` | 0x110074000 | r | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_VEC_RDDATA_INIT, value 0x0 (macro only)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_VEC_RDDATA; SAL 5.04 PROM 0xffa0bd20; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `vec_status` | 0x110074100 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_VEC_STATUS_INIT, value 0x0 (macro only)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_VEC_STATUS (mask 0xcfffffffffffffff); SAL 5.04 PROM 0xffa0bd20 and 0xffa0c560; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ptc` | 0x1101a0000 | w | 64 | 2 |  | unknown | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |
| `ptc_parms` | 0x1101a0100 | rw | 64 |  |  | 0x7ffffffff (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_PTC_PARMS_INIT 0x7ffffffff, MASK 0xfffffffff; no source states a power-on default) | inferred | SAL 5.04 PROM site 0xffa960a6 (write, then read back); the PROM's table lists it as SH_PTC_PARMS |
| `int_cmpa` | 0x1101b0000 | rw | 64 |  |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_INT_CMPA INIT 0x0; no source states a power-on default) | established | SAL 5.04 PROM site 0xffa319e6 (the counter plus the delay in ticks); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `int_cmp` | 0x1101b0080 | rw | 64 | 3 |  | 0x0 (inferred; the header's SH_INT_CMPB_INIT, SH_INT_CMPC_INIT and SH_INT_CMPD_INIT macros, value zero) | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |
| `rtc` | 0x1101c0000 | rw | 64 |  |  | unknown | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |
| `scratch1` | 0x1101d0080 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header shub_mmr.h, SH_SCRATCH1_INIT 0x0000000000000000; the first-stage election at SAL 5.04 PROM site 0xffc4e970 also relies on a zero word) | established | SGI 2.4 SN2 header shub_mmr.h and shub_mmr_t.h (SH_SCRATCH1: MASK all ones, INIT 0, one 64-bit field); SAL 5.04 PROM (shub1snprom.bin, snprom 10.54) sites 0xffc4e970, 0xffc4e730 (election), 0xffa0b0f0, 0xffa0aee0, 0xffa4eb40 (bit 41, 39, 40), 0xffa5d2a0, 0xffa1a6d0 (vector path, through 0xffa959d0 and 0xffa96920); no Linux v5.3 name |
| `scratch1_alias` | 0x1101d0088 | w | 64 |  |  | unknown | established | SGI 2.4 SN2 header shub_mmr.h (SH_SCRATCH1_ALIAS, address only); SAL 5.04 PROM site 0xffc4e970 (store of slice + 1); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `lb_l1_state` | 0x1101d0100 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_SCRATCH2_INIT 0x0, MASK 0xffffffffffffffff; no source states a power-on default) | established | SAL 5.04 PROM site 0xffc4e790 and 0xffc4e7a0 (read-modify-write); the PROM's runtime also names the word sc_shub_state_reg and sc_shub_pushed_data_reg |
| `lb_lock2` | 0x1101d0180 | w | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_SCRATCH3_INIT 0x0, MASK 0x1; no source states a power-on default) | inferred | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_SCRATCH3 (mask 0x1, INIT 0); SAL 5.04 PROM site 0xffa0ee40 (release, shared with lb_lock), 0xffa0ed30 (forced release on timeout), 0xffa0eee0 (release on another node), 0xffa0f046 and 0xffa0f5a6 (callers); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `lb_lock2_status` | 0x1101d0188 | r | 64 |  |  | unknown | inferred | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_SCRATCH3_ALIAS (address only); SAL 5.04 PROM site 0xffa0ed30 (this-node poll), 0xffa0ad80 (other-node poll), 0xffa0ef40 (descriptor entry), 0xffa0f056 and 0xffa0f5b6 (callers); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `lb_lock` | 0x1101d0200 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_SCRATCH4_INIT 0x0, MASK 0x1; no source states a power-on default) | inferred | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_SCRATCH4 (mask 0x1, INIT 0); SAL 5.04 PROM site 0xffa0ed30 (take), 0xffa0ee40 (release), 0xffa0e730 (user); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `lb_lock_status` | 0x1101d0208 | r | 64 |  |  | unknown | inferred | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_SCRATCH4_ALIAS (address only); SAL 5.04 PROM site 0xffa0ed30 (the poll); the offset-form variant site 0xffa0e880 reads 0x1101d0208 on a remote node; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `crb_message_control` | 0x120000000 | rw | 64 |  |  | 0x6 (inferred; SGI Linux 2.4 ia64 SN2 header: the SH_CRB_MESSAGE_CONTROL_INIT macro (value 6); the macro name says initial value, no source states a power-on default) | established | SGI Linux 2.4 ia64 SN2 platform MMR header (linux-2.4 branch of the MIPS-tree mirror, commit 8ef7d46c94d5): SH_CRB_MESSAGE_CONTROL, 'Coherent Request Buffer Message Control' (name, offset, bits 11:0 and 63:32); the PROM's own register-name table carries the same name (SAL 5.04 image, table site 0xffbfd280, followed by NACK_LIMIT and TIMEOUT_PRESCALE in the header's order); SAL 5.04 PROM site 0xffa97796 to 0xffa97916 (read, OR, write) and site 0xffc4e276 (SAL_A error path). Linux v5.3 dropped the register; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `crb_nack_limit` | 0x120000080 | rw | 64 |  |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header: the SH_CRB_NACK_LIMIT_INIT macro, value zero) | established | SGI Linux 2.4 ia64 SN2 platform MMR header (linux-2.4 branch of the MIPS-tree mirror, commit 8ef7d46c94d5): SH_CRB_NACK_LIMIT (name, offset, fields); the PROM's register-name table carries the name at the next entry after SH_CRB_MESSAGE_CONTROL |
| `crb_timeout_prescale` | 0x120000100 | rw | 64 |  |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header: the SH_CRB_TIMEOUT_PRESCALE_INIT macro, value zero) | established | SGI Linux 2.4 ia64 SN2 platform MMR header (linux-2.4 branch of the MIPS-tree mirror, commit 8ef7d46c94d5): SH_CRB_TIMEOUT_PRESCALE (name, offset, field); the PROM's register-name table carries the name two entries after SH_CRB_MESSAGE_CONTROL |
| `crb_timeout_skid` | 0x120000180 | rw | 64 |  |  | 0x7 (inferred; SGI Linux 2.4 ia64 SN2 header: the SH_CRB_TIMEOUT_SKID_INIT macro, value 7) | established | SGI Linux 2.4 ia64 SN2 platform MMR header (linux-2.4 branch of the MIPS-tree mirror, commit 8ef7d46c94d5): SH_CRB_TIMEOUT_SKID (name, offset, fields); SAL 5.04 PROM site 0xffa2459c to 0xffa245cc (read, OR bit 63, write); other sites site 0xffae3696; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_reg_2001_0100` | 0x120010100 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_FSB_SYSTEM_AGENT_CONFIG_INIT, value 0x0 (macro only); no source states a power-on default) | established | SAL 5.04 PROM site 0xffc4e800 and 0xffc4e816 (read-modify-write); Linux v5.3 defines no name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `fsb_vga_remap` | 0x120010180 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header SH_FSB_VGA_REMAP_INIT (0); the macro name says initial value, no source states a power-on default) | established | SGI Linux 2.4 ia64 SN2 platform MMR header (linux-2.4 branch of the MIPS-tree mirror, commit 8ef7d46c94d5), SH_FSB_VGA_REMAP (header macro mask 0x4001fffffffe0000); Linux v5.3 does not define it; SAL 5.04 / 10.54 PROM site 0xffaeb22c (read) and 0xffaeb26c (write); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_slice_present` | 0x120020080 | r | 64 |  |  | unknown | established | SAL 5.04 PROM site 0xffa115ac (read through the global window of the node), 0xffa99e2c (caller); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_afi_error_mask` | 0x120050080 | rw | 64 |  |  | 0x7ffe00000 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_PI_AFI_ERROR_MASK_INIT 0x7ffe00000, MASK 0x7ffe00000; no source states a power-on default) | established | SGI Linux 2.4 ia64 SN2 header (name, offset, valid bits, INIT); SAL 5.04 PROM sites 0xffa236f0 (early list) and 0xffa23600 (main_three list), both through the list writer 0xffae3f50; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_cam_control` | 0x120050300 | w | 64 |  |  | unknown | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_crbp_error_mask` | 0x120050500 | rw | 64 |  |  | 0x1fffff (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_PI_CRBP_ERROR_MASK_INIT 0x1fffff, MASK 0x1fffff; no source states a power-on default) | established | SGI Linux 2.4 ia64 SN2 header (name, offset, valid bits, INIT); SAL 5.04 PROM sites 0xffa236f0 (early list) and 0xffa23600 (main_three list), both through the list writer 0xffae3f50; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_error_mask` | 0x120050a80 | rw | 64 |  |  | 0x7ffffffff (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_PI_ERROR_MASK_INIT 0x7ffffffff, MASK 0x7ffffffff; no source states a power-on default) | established | SGI Linux 2.4 ia64 SN2 header (name, offset, valid bits, INIT); SAL 5.04 PROM sites 0xffa236f0 (early list) and 0xffa23600 (main_three list), both through the list writer 0xffae3f50; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_afi_first_error` | 0x120060080 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_PI_AFI_FIRST_ERROR_INIT, value 0x0 (macro only); no source states a power-on default) | inferred | SGI Linux 2.4 ia64 SN2 header (name, offset, valid bits, INIT); SAL 5.04 PROM sites 0xffa236f0 (early list) and 0xffa23600 (main_three list), both through the list writer 0xffae3f50; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_reg_2006_0100` | 0x120060100 | r | 64 |  |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_PI_CAM_ADDRESS_READ_DATA INIT 0x0; no source states a power-on default) | inferred | SAL 5.04 PROM site 0xffa246a6 (read after the pi_cam_control write); no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_reg_2006_0180` | 0x120060180 | r | 64 |  |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_PI_CAM_LPRA_READ_DATA INIT 0x0; no source states a power-on default) | inferred | SAL 5.04 PROM site 0xffa246d6; no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_reg_2006_0200` | 0x120060200 | r | 64 |  |  | 0x0 (inferred; SGI Linux 2.4 ia64 SN2 header (pinned linux-2.4.37): SH_PI_CAM_STATE_READ_DATA INIT 0x0; no source states a power-on default) | inferred | SAL 5.04 PROM site 0xffa246f6; no Linux v5.3 name; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_crbp_first_error` | 0x120060480 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_PI_CRBP_FIRST_ERROR_INIT, value 0x0 (macro only); no source states a power-on default) | inferred | SGI Linux 2.4 ia64 SN2 header (name, offset, valid bits, INIT); SAL 5.04 PROM sites 0xffa236f0 (early list) and 0xffa23600 (main_three list), both through the list writer 0xffae3f50; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_error_detail_1` | 0x120060500 | r | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, commit 8ef7d46c94d5) SH_PI_ERROR_DETAIL_1_INIT, value 0 (macro only)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, commit 8ef7d46c94d5) names the offset (one 64-bit STATUS field); SAL 5.04 PROM site 0xffa24ee8; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pio_write_status` | 0x120070200 | r | 64 | 2 |  | unknown | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |
| `pio_write_status_alias` | 0x120070208 | w | 64 | 2 |  | unknown | inferred | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni_llp_stat` | 0x150000000 | r | 64 | 2 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_NI0_LLP_STAT_INIT, value 0x0 (macro only; no source states a power-on default)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_NI0_LLP_STAT (mask 0xf); the SHub 1 PROM name table agrees (records 81 to 105 and 261 to 281); SAL 5.04 PROM slot 55 (0xffa5d850) and its probe 0xffa5cf40; the contributor's unpublished reads of an Altix 350 at the EFI shell, SAL 4.56 (reported by QEMU sgi-origami b76609681f83 and 2a5f25844d5c; dumps not held): 9 linked, 1 to 6 (mostly 3) open |
| `ni_llp_reset` | 0x150000008 | w | 64 | 2 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_NI0_LLP_RESET_INIT, value 0x0 (macro only; no source states a power-on default)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_NI0_LLP_RESET (mask 0x3); the SHub 1 PROM name table agrees (records 81 to 105 and 261 to 281); SAL 5.04 PROM slot 55 (0xffa5d850) and its probe 0xffa5cf40 |
| `ni_llp_reset_en` | 0x150000010 | rw | 64 | 2 |  | 0x1 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_NI0_LLP_RESET_EN_INIT, value 0x1 (macro only; no source states a power-on default)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_NI0_LLP_RESET_EN (mask 0x1; NI1 at 0x150002010); SAL 5.04 PROM write 0xffa0e650 from the fence method 0xffa60410 (slot 62), called by intcon_pttn_erect_reset_fences 0xffa51200 at 0xffa5167c; read by the port-fill method 0xffa5e0b0 only when SH_SCRATCH1 bit 40 is set |
| `ni_llp_chan_mode` | 0x150000018 | r | 64 | 2 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_NI0_LLP_CHAN_MODE_INIT, value 0x0 (macro only; no source states a power-on default)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_NI0_LLP_CHAN_MODE (mask 0x1f); the SHub 1 PROM name table agrees (records 81 to 105 and 261 to 281); SAL 5.04 PROM slot 55 (0xffa5d850) and its probe 0xffa5cf40; the contributor's unpublished reads of an Altix 350 at the EFI shell, SAL 4.56 (reported by QEMU sgi-origami b76609681f83 and 2a5f25844d5c; dumps not held): reads 5, linked or open; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni_llp_config` | 0x150000020 | rw | 64 | 2 |  | 0x7fc6ffd00 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_NI0_LLP_CONFIG_INIT, value 0x7fc6ffd00 (macro only; no source states a power-on default)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_NI0_LLP_CONFIG (mask 0x3fffffffff); the SHub 1 PROM name table agrees (records 81 to 105 and 261 to 281); SAL 5.04 PROM slot 55 (0xffa5d850) and its probe 0xffa5cf40 |
| `ni_llp_test_ctl` | 0x150000028 | rw | 64 | 2 |  | 0xa5fffff (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_NI0_LLP_TEST_CTL_INIT, value 0xa5fffff (macro only; no source states a power-on default)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_NI0_LLP_TEST_CTL (mask 0x7ff3f3ffffffffff); the SHub 1 PROM name table agrees (records 81 to 105 and 261 to 281); SAL 5.04 PROM slot 55 (0xffa5d850) and its probe 0xffa5cf40; the contributor's unpublished reads of an Altix 350 at the EFI shell, SAL 4.56 (reported by QEMU sgi-origami b76609681f83 and 2a5f25844d5c; dumps not held): reads 0xa00000_0a5fffff, bit 61 also set at times; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni_llp_err` | 0x150000048 | rw | 64 | 2 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_NI0_LLP_ERR_INIT, value 0x0 (macro only; no source states a power-on default)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_NI0_LLP_ERR (mask 0x1fffffffffffff); the SHub 1 PROM name table agrees (records 81 to 105 and 261 to 281); SAL 5.04 PROM slot 55 (0xffa5d850) and its probe 0xffa5cf40; the contributor's unpublished reads of an Altix 350 at the EFI shell, SAL 4.56 (reported by QEMU sgi-origami b76609681f83 and 2a5f25844d5c; dumps not held): open port: POWER_NOT_OK and RCV_LINK_RESET set; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni0_link_flow` | 0x150001040 | r | 64 | 4 |  | 0x1800 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XNNI0_LINK_0_FLOW_INIT, value 0x1800 (macro only)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names SH_XNNI0_LINK_0_FLOW to _3_FLOW; PROM name table agrees (records 104 to 114); SAL 5.04 PROM probe 0xffa5cf40 (read); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni1_link_flow` | 0x150003040 | r | 64 | 4 |  | 0x1800 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XNNI1_LINK_0_FLOW_INIT, value 0x1800 (macro only)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names SH_XNNI1_LINK_0_FLOW to _3_FLOW; PROM name table agrees (records 104 to 114); SAL 5.04 PROM probe 0xffa5cf40 (read); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `iilb_local_table` | 0x150020000 | rw | 64 | 128 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_IILB_LOCAL_TABLE_INIT, value 0x0 (macro only)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_IILB_LOCAL_TABLE (mask 0x800000000000003f, depth 128); SAL 5.04 PROM slot 59 (0xffa5e880), the router set-up method called from the walk 0xffa5b5d0; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `iilb_global_table` | 0x150020400 | rw | 64 | 16 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_IILB_GLOBAL_TABLE_INIT, value 0x0 (macro only)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_IILB_GLOBAL_TABLE (mask 0x800000000000003f, depth 16); SAL 5.04 PROM slot 59 (0xffa5e880), the router set-up method called from the walk 0xffa5b5d0; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `iilb_over_ride_table` | 0x150020480 | rw | 64 |  |  | 0x8000000000000000 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_IILB_OVER_RIDE_TABLE_INIT, value 0x8000000000000000 (macro only; no source states a power-on default)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_IILB_OVER_RIDE_TABLE (mask 0x800000000000003f); SAL 5.04 PROM slot 59 (0xffa5e880), the router set-up method called from the walk 0xffa5b5d0; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_local_table` | 0x150021000 | rw | 64 | 128 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_PI_LOCAL_TABLE_INIT, value 0x0 (macro only)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_PI_LOCAL_TABLE (mask 0x800000000000003f, depth 128); SAL 5.04 PROM slot 59 (0xffa5e880), the router set-up method called from the walk 0xffa5b5d0; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_global_table` | 0x150021400 | rw | 64 | 16 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_PI_GLOBAL_TABLE_INIT, value 0x0 (macro only)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_PI_GLOBAL_TABLE (mask 0x800000000000003f, depth 16); SAL 5.04 PROM slot 59 (0xffa5e880), the router set-up method called from the walk 0xffa5b5d0; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `pi_over_ride_table` | 0x150021480 | rw | 64 |  |  | 0x8000000000002000 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_PI_OVER_RIDE_TABLE_INIT, value 0x8000000000002000 (macro only; no source states a power-on default)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_PI_OVER_RIDE_TABLE (mask 0x8000000000003f3f); SAL 5.04 PROM slot 59 (0xffa5e880), the router set-up method called from the walk 0xffa5b5d0; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni0_local_table` | 0x150022000 | rw | 64 | 128 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_NI0_LOCAL_TABLE_INIT, value 0x0 (macro only)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_NI0_LOCAL_TABLE (mask 0x800000000000003f, depth 128); SAL 5.04 PROM slot 59 (0xffa5e880), the router set-up method called from the walk 0xffa5b5d0; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni0_global_table` | 0x150022400 | rw | 64 | 16 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_NI0_GLOBAL_TABLE_INIT, value 0x0 (macro only)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_NI0_GLOBAL_TABLE (mask 0x800000000000003f, depth 16); SAL 5.04 PROM slot 59 (0xffa5e880), the router set-up method called from the walk 0xffa5b5d0; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni0_over_ride_table` | 0x150022480 | rw | 64 |  |  | 0x8000000000000000 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_NI0_OVER_RIDE_TABLE_INIT, value 0x8000000000000000 (macro only; no source states a power-on default)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_NI0_OVER_RIDE_TABLE (mask 0x800000000000001f); SAL 5.04 PROM slot 59 (0xffa5e880), the router set-up method called from the walk 0xffa5b5d0; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni1_local_table` | 0x150023000 | rw | 64 | 128 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_NI1_LOCAL_TABLE_INIT, value 0x0 (macro only)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_NI1_LOCAL_TABLE (mask 0x800000000000003f, depth 128); SAL 5.04 PROM slot 59 (0xffa5e880), the router set-up method called from the walk 0xffa5b5d0; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni1_global_table` | 0x150023400 | rw | 64 | 16 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_NI1_GLOBAL_TABLE_INIT, value 0x0 (macro only)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_NI1_GLOBAL_TABLE (mask 0x800000000000003f, depth 16); SAL 5.04 PROM slot 59 (0xffa5e880), the router set-up method called from the walk 0xffa5b5d0; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `ni1_over_ride_table` | 0x150023480 | rw | 64 |  |  | 0x8000000000000000 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_NI1_OVER_RIDE_TABLE_INIT, value 0x8000000000000000 (macro only; no source states a power-on default)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_NI1_OVER_RIDE_TABLE (mask 0x800000000000001f); SAL 5.04 PROM slot 59 (0xffa5e880), the router set-up method called from the walk 0xffa5b5d0; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_local_table` | 0x150024000 | rw | 64 | 128 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_MD_LOCAL_TABLE_INIT, value 0x0 (macro only)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_MD_LOCAL_TABLE (mask 0x800000000000003f, depth 128); SAL 5.04 PROM slot 59 (0xffa5e880), the router set-up method called from the walk 0xffa5b5d0; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_global_table` | 0x150024400 | rw | 64 | 16 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_MD_GLOBAL_TABLE_INIT, value 0x0 (macro only)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_MD_GLOBAL_TABLE (mask 0x800000000000003f, depth 16); SAL 5.04 PROM slot 59 (0xffa5e880), the router set-up method called from the walk 0xffa5b5d0; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `md_over_ride_table` | 0x150024480 | rw | 64 |  |  | 0x8000000000002000 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_MD_OVER_RIDE_TABLE_INIT, value 0x8000000000002000 (macro only; no source states a power-on default)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_MD_OVER_RIDE_TABLE (mask 0x8000000000003f3f); SAL 5.04 PROM slot 59 (0xffa5e880), the router set-up method called from the walk 0xffa5b5d0; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni_vcswitch_flow` | 0x1500303a0 | rw | 64 | 2 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XNNI0_VCSWITCH_FLOW_INIT, value 0x0 (macro only)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XNNI0_VCSWITCH_FLOW (mask 0x701010101); SAL 5.04 PROM slot 59 (0xffa5e880), the router set-up method called from the walk 0xffa5b5d0 and SAL 5.04 PROM 0xffa5c900 (progress 0x1c step); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni_fifo02_flow` | 0x1500303c0 | rw | 64 | 2 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XNNI0_FIFO02_FLOW_INIT, value 0x0 (macro only; no source states a power-on default)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XNNI0_FIFO02_FLOW (mask 0x00000f0f0f0f0f0f); the SHub 1 PROM name table agrees (records 81 to 105 and 261 to 281); SAL 5.04 PROM slot 55 (0xffa5d850) and its probe 0xffa5cf40; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni_fifo13_flow` | 0x1500303d0 | rw | 64 | 2 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XNNI0_FIFO13_FLOW_INIT, value 0x0 (macro only; no source states a power-on default)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XNNI0_FIFO13_FLOW (mask 0x00000f0f0f0f0f0f); the SHub 1 PROM name table agrees (records 81 to 105 and 261 to 281); SAL 5.04 PROM slot 55 (0xffa5d850) and its probe 0xffa5cf40; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni_ni_flow` | 0x1500303e0 | rw | 64 | 2 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XNNI0_NI_FLOW_INIT, value 0x0 (macro only; no source states a power-on default)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XNNI0_NI_FLOW (mask 0xff0fff0fff0fff0f); the SHub 1 PROM name table agrees (records 81 to 105 and 261 to 281); SAL 5.04 PROM slot 55 (0xffa5d850) and its probe 0xffa5cf40; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni_dead_flow` | 0x1500303f0 | rw | 64 | 2 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XNNI0_DEAD_FLOW_INIT, value 0x0 (macro only; no source states a power-on default)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XNNI0_DEAD_FLOW (mask 0xff0fff0fff0fff0f); the SHub 1 PROM name table agrees (records 81 to 105 and 261 to 281); SAL 5.04 PROM slot 55 (0xffa5d850) and its probe 0xffa5cf40; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xnni_inject_age` | 0x150030400 | rw | 64 | 2 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XNNI0_INJECT_AGE_INIT, value 0x0 (macro only)) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XNNI0_INJECT_AGE (mask 0xffff); SAL 5.04 PROM slot 59 (0xffa5e880), the router set-up method called from the walk 0xffa5b5d0; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_iilb_lb_cmp_exp_data1` | 0x150031110 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_IILB_LB_CMP_EXP_DATA1_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_IILB_LB_CMP_EXP_DATA1 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbde8); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_iilb_lb_cmp_enable0` | 0x150031120 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_IILB_LB_CMP_ENABLE0_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_IILB_LB_CMP_ENABLE0 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbde8); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_iilb_lb_cmp_enable1` | 0x150031130 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_IILB_LB_CMP_ENABLE1_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_IILB_LB_CMP_ENABLE1 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbde8); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_iilb_ii_cmp_exp_data0` | 0x150031140 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_IILB_II_CMP_EXP_DATA0_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_IILB_II_CMP_EXP_DATA0 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbde8); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_iilb_ii_cmp_exp_data1` | 0x150031150 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_IILB_II_CMP_EXP_DATA1_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_IILB_II_CMP_EXP_DATA1 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbe18); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_iilb_ii_cmp_enable0` | 0x150031160 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_IILB_II_CMP_ENABLE0_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_IILB_II_CMP_ENABLE0 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbe18); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_iilb_ii_cmp_enable1` | 0x150031170 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_IILB_II_CMP_ENABLE1_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_IILB_II_CMP_ENABLE1 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbe18); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_iilb_md_cmp_exp_data0` | 0x150031180 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_IILB_MD_CMP_EXP_DATA0_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_IILB_MD_CMP_EXP_DATA0 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbe18); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_iilb_md_cmp_exp_data1` | 0x150031190 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_IILB_MD_CMP_EXP_DATA1_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_IILB_MD_CMP_EXP_DATA1 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbe18); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_iilb_md_cmp_enable0` | 0x1500311a0 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_IILB_MD_CMP_ENABLE0_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_IILB_MD_CMP_ENABLE0 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbe48); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_iilb_md_cmp_enable1` | 0x1500311b0 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_IILB_MD_CMP_ENABLE1_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_IILB_MD_CMP_ENABLE1 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbe48); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_iilb_pi_cmp_exp_data0` | 0x1500311c0 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_IILB_PI_CMP_EXP_DATA0_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_IILB_PI_CMP_EXP_DATA0 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbe48); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_iilb_pi_cmp_exp_data1` | 0x1500311d0 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_IILB_PI_CMP_EXP_DATA1_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_IILB_PI_CMP_EXP_DATA1 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbe48); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_iilb_pi_cmp_enable0` | 0x1500311e0 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_IILB_PI_CMP_ENABLE0_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_IILB_PI_CMP_ENABLE0 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbe48); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_iilb_pi_cmp_enable1` | 0x1500311f0 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_IILB_PI_CMP_ENABLE1_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_IILB_PI_CMP_ENABLE1 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbe78); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_iilb_ni0_cmp_exp_data0` | 0x150031200 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_IILB_NI0_CMP_EXP_DATA0_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_IILB_NI0_CMP_EXP_DATA0 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbe78); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_iilb_ni0_cmp_exp_data1` | 0x150031210 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_IILB_NI0_CMP_EXP_DATA1_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_IILB_NI0_CMP_EXP_DATA1 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbe78); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_iilb_ni0_cmp_enable0` | 0x150031220 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_IILB_NI0_CMP_ENABLE0_INIT, value zero; the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_IILB_NI0_CMP_ENABLE0 ('IILB compare NI0 input enable0', all 64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM zeroes it twice through the slice-indexed tables at 0xffbd8ae0, 0xffbd8b00 and 0xffbd8b20 in the routine at 0xffa222a0 (local window); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_iilb_ni0_cmp_enable1` | 0x150031230 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_IILB_NI0_CMP_ENABLE1_INIT, value zero; the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_IILB_NI0_CMP_ENABLE1 ('IILB compare NI0 input enable1', all 64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM zeroes it twice through the slice-indexed tables at 0xffbd8ae0, 0xffbd8b00 and 0xffbd8b20 in the routine at 0xffa222a0 (local window); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_iilb_ni1_cmp_exp_data0` | 0x150031240 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_IILB_NI1_CMP_EXP_DATA0_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_IILB_NI1_CMP_EXP_DATA0 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbe78); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_iilb_ni1_cmp_enable0` | 0x150031260 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_IILB_NI1_CMP_ENABLE0_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_IILB_NI1_CMP_ENABLE0 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbe78); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_iilb_ni1_cmp_enable1` | 0x150031270 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_IILB_NI1_CMP_ENABLE1_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_IILB_NI1_CMP_ENABLE1 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbde8); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_pi_iilb_cmp_exp_data0` | 0x150031300 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_PI_IILB_CMP_EXP_DATA0_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_PI_IILB_CMP_EXP_DATA0 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbea8); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_pi_iilb_cmp_exp_data1` | 0x150031310 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_PI_IILB_CMP_EXP_DATA1_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_PI_IILB_CMP_EXP_DATA1 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbea8); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_pi_iilb_cmp_enable0` | 0x150031320 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_PI_IILB_CMP_ENABLE0_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_PI_IILB_CMP_ENABLE0 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbea8); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_pi_iilb_cmp_enable1` | 0x150031330 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_PI_IILB_CMP_ENABLE1_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_PI_IILB_CMP_ENABLE1 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbea8); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_pi_ni0_cmp_exp_data0` | 0x150031340 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_PI_NI0_CMP_EXP_DATA0_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_PI_NI0_CMP_EXP_DATA0 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbea8); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_pi_ni0_cmp_enable0` | 0x150031360 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_PI_NI0_CMP_ENABLE0_INIT, value zero; the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_PI_NI0_CMP_ENABLE0 ('PI compare NI0 input enable0', all 64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM zeroes it through the global window at 0xffa2bd60 and reads it back at 0xffa2b340 and 0xffa2b430; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_pi_ni0_cmp_enable1` | 0x150031370 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_PI_NI0_CMP_ENABLE1_INIT, value zero; the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_PI_NI0_CMP_ENABLE1 ('PI compare NI0 input enable1', all 64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM zeroes it through the global window at 0xffa2bd60 and reads it back at 0xffa2b340 and 0xffa2b430; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_pi_sic_cmp_exp_hdr0` | 0x1500313c0 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_PI_SIC_CMP_EXP_HDR0_INIT, value zero; the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_PI_SIC_CMP_EXP_HDR0 ('PI compare SIC input expected header0', all 64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM zeroes it twice through the slice-indexed tables at 0xffbd8ae0, 0xffbd8b00 and 0xffbd8b20 in the routine at 0xffa222a0 (local window); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_pi_sic_cmp_exp_hdr1` | 0x1500313d0 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_PI_SIC_CMP_EXP_HDR1_INIT, value zero (not individually read for this register); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_PI_SIC_CMP_EXP_HDR1 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM: zeroed through the local window at 0xffa4854c in 0xffa483d0, once per node (gated by 0xffa0ff30); no reader found; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_pi_sic_cmp_hdr_enable0` | 0x1500313e0 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_PI_SIC_CMP_HDR_ENABLE0_INIT, value zero; the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_PI_SIC_CMP_HDR_ENABLE0 ('PI compare SIC header enable0', all 64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM zeroes it twice through the slice-indexed tables at 0xffbd8ae0, 0xffbd8b00 and 0xffbd8b20 in the routine at 0xffa222a0 (local window); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_pi_sic_cmp_hdr_enable1` | 0x1500313f0 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_PI_SIC_CMP_HDR_ENABLE1_INIT, value zero (not individually read for this register); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_PI_SIC_CMP_HDR_ENABLE1 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM: zeroed through the local window at 0xffa4852c in 0xffa483d0, once per node (gated by 0xffa0ff30); no reader found; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `cpu_hist` | 0x150031500 | rw | 64 | 4 |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_MD_IILB_CMP_EXP_DATA0_INIT, value 0x0 (macro only); no source states a power-on default) | established | SAL 5.04 PROM site 0xffc4e5c6 and 0xffc4e5e0 (progress write), 0xffa0ddb0; no Linux v5.3 name; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `fw_word_1540` | 0x150031540 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_MD_NI0_CMP_EXP_DATA0_INIT, value 0x0 (macro only); no source states a power-on default) | inferred | SAL 5.04 PROM site 0xffc4ea06 (zeroed by the election winner), 0xffa0efd0 to 0xffa0f640 (bit methods), 0xffa5d48c (zeroed on another node); no Linux v5.3 name; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `cpu_bits` | 0x150031550 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_MD_NI0_CMP_EXP_DATA1_INIT, value 0x0 (macro only); no source states a power-on default) | established | SAL 5.04 PROM site 0xffc4ea00 (zeroed), 0xffa0e730 (set and clear a bit under the lock), 0xffa1d430 (test), 0xffa99cf0 and 0xffa9a130 (arbitration); no Linux v5.3 name; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `fw_debug_word` | 0x150031560 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_MD_NI0_CMP_ENABLE0_INIT, value 0x0 (macro only); no source states a power-on default) | inferred | SAL 5.04 PROM site 0xffc4ea10 (zeroed in SAL_A), 0xffa19e50 (loaded from the L1 reply in phase 0xe), 0xffa975e0 (bit test), 0xffa974d0 (field setter); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_md_ni0_cmp_enable1` | 0x150031570 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_MD_NI0_CMP_ENABLE1_INIT, value zero (not individually read for this register); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_MD_NI0_CMP_ENABLE1 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM: plain storage in the routine at 0xffa42a30: loaded at 0xffa42d3c and 0xffa42ffc, stored at 0xffa433dc, and zeroed through the local window at 0xffa4850c in 0xffa483d0 (gated by 0xffa0ff30); the stored values are not decoded; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_md_ni1_cmp_exp_data0` | 0x150031580 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_MD_NI1_CMP_EXP_DATA0_INIT, value zero (not individually read for this register); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_MD_NI1_CMP_EXP_DATA0 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM: plain storage used as a counter: 0xffa46980 loads it through the local window and stores the value plus one (0xffa469ac, 0xffa469cc); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_md_ni1_cmp_exp_data1` | 0x150031590 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_MD_NI1_CMP_EXP_DATA1_INIT, value zero (not individually read for this register); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_MD_NI1_CMP_EXP_DATA1 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM: plain storage; stored 0xff00000000 through the local window at 0xffa30d9c in 0xffa30d40, read per slice by 0xffa30dc0 (array at 0xffbdd068); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_md_ni1_cmp_enable0` | 0x1500315a0 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_MD_NI1_CMP_ENABLE0_INIT, value zero; the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_MD_NI1_CMP_ENABLE0 ('MD compare NI1 input enable0', all 64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM zeroes it through the global window at 0xffa2bd60 and reads it back at 0xffa2b340 and 0xffa2b430; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_md_ni1_cmp_enable1` | 0x1500315b0 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_MD_NI1_CMP_ENABLE1_INIT, value zero; the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_MD_NI1_CMP_ENABLE1 ('MD compare NI1 input enable1', all 64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM zeroes it twice through the slice-indexed tables at 0xffbd8ae0, 0xffbd8b00 and 0xffbd8b20 in the routine at 0xffa222a0 (local window); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_md_sic_cmp_exp_hdr0` | 0x1500315c0 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_MD_SIC_CMP_EXP_HDR0_INIT, value zero; the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_MD_SIC_CMP_EXP_HDR0 ('MD compare SIC input expected header0', all 64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM zeroes it twice through the slice-indexed tables at 0xffbd8ae0, 0xffbd8b00 and 0xffbd8b20 in the routine at 0xffa222a0 (local window); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_md_sic_cmp_hdr_enable0` | 0x1500315e0 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_MD_SIC_CMP_HDR_ENABLE0_INIT, value zero (not individually read for this register); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_MD_SIC_CMP_HDR_ENABLE0 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM: plain storage; stored 0xff00000000 through the local window at 0xffa30d7c in 0xffa30d40, read per slice by 0xffa30dc0 (slot picked by cr.lid bits 26:23 from the array at 0xffbdd068); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_md_sic_cmp_data0` | 0x150031600 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_MD_SIC_CMP_DATA0_INIT, value zero (not individually read for this register); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_MD_SIC_CMP_DATA0 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM: read only: loaded through the global window of a NASID passed in (0xffa6b71c, 0xffa6cc9c, 0xffa6cdac); the PROM never writes it, and what it reads is not decoded; shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_md_sic_cmp_data1` | 0x150031610 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_MD_SIC_CMP_DATA1_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_MD_SIC_CMP_DATA1 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbea8); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_md_sic_cmp_data2` | 0x150031620 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_MD_SIC_CMP_DATA2_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_MD_SIC_CMP_DATA2 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbea8); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_md_sic_cmp_data3` | 0x150031630 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_MD_SIC_CMP_DATA3_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_MD_SIC_CMP_DATA3 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbea8); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_md_sic_cmp_data_enable0` | 0x150031640 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_MD_SIC_CMP_DATA_ENABLE0_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_MD_SIC_CMP_DATA_ENABLE0 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbea8); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_md_sic_cmp_data_enable1` | 0x150031650 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_MD_SIC_CMP_DATA_ENABLE1_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_MD_SIC_CMP_DATA_ENABLE1 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbea8); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_md_sic_cmp_data_enable2` | 0x150031660 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_MD_SIC_CMP_DATA_ENABLE2_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_MD_SIC_CMP_DATA_ENABLE2 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbea8); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `xn_md_sic_cmp_data_enable3` | 0x150031670 | rw | 64 |  |  | 0x0 (inferred; SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_XN_MD_SIC_CMP_DATA_ENABLE3_INIT, value zero where read (the 1100 to 11f0 block was read; the rest are by the same pattern, not individually read); the macro says initial value, no source states a power-on default) | established | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_XN_MD_SIC_CMP_DATA_ENABLE3 (64 bits); the SHub 1 PROM's own name table agrees; SAL 5.04 PROM writes 0 to it through the global window of this node, by the list writer at 0xffae3f50 fed from 0xffa2b580 in 0xffa2bd60 (list at 0xffbdbea8); shub_01_mmrs.pm sha256 f4c78fb9e9fd07288073e095ffb7f4365bd94e8076d6ba5867ba894284e88ad3 |
| `junk_bus_led` | 0x7fed00000 | w | 16 | 4 |  | unknown | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |

### Register `chip_id`

Chip identification word at node offset 0x1_0000_0000 (memory and directory block by address); the name is ours. The PROM reads it through the node's global window at node start and stores bits 27:12 as the node's part number and bits 31:28 as its revision. It then offers the part number to four method tables in turn, each of which accepts one value (0x4363, 0x3017, 0x239, 0x4422), and keeps the first match; a part number outside the four stores a null table that two later callers call through without a test. Established covers the access and that chain, read in full; that the field is a part number is inferred, and which chips the other three values belong to is unknown. A bounded read that returns 0x4363 selects the first table.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `revision` | inferred |  | SAL 5.04 PROM site 0xffa0f8c0 (stored) | Revision as stored by the PROM (that the field is a revision is inferred); no value is required here. |
| 27:12 | `part_number` | established |  | SAL 5.04 PROM site 0xffa0f8c0, 0xffa0f7e0 and 0xffa959a6 | Part number, as the PROM names it (inferred). Established, read in full: 0x4363 (17251) selects the first of four method tables; 0x3017, 0x239 and 0x4422 select the others, and any other value ends in a call through a null table. Established is the required value, not what the number identifies. |

### Register `md_mbist_status`

Memory test engine error capture; the 2.4 header names this offset SH_MMRBIST_ERR (error capture for bist read errors): ADDR bits 32:0 (dword address of the error), DETECTED bit 36, MULTIPLE_DETECTED bit 37, CANCELLED bit 38, so the PROM's use agrees with the header and the label is ours. Written 0 before every engine start. Bit 36 is read after each operation 16 poll (site 0xffa702c0, inside the compare wrapper) and treated as failure when set, so it must read 0 on a passing run; the failure report reads it again; with bit 36 set it runs a diagnosis (site 0xffa708e0) that reads bit 36 once more, with bit 36 clear it reads md_mbist_err. Operation 48, the directory write and the DRAM commands never read it. Bits 32:0 are read in the failure report as the failing address in 8-byte units. Plain storage satisfies the PROM. The header's name for bit 36 is DETECTED (error detected flag); that it means a compare error for operation 16 is inferred. See memory-init.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 38 | `cancelled` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 37 | `multiple_detected` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 36 | `cmp_err` | inferred |  | SAL 5.04 PROM sites 0xffa702c0 and 0xffa72500; header SH_MMRBIST_ERR_DETECTED | Set means the compare of an operation 16 run failed (the header's name is DETECTED, error detected flag). Our name. |
| 32:0 | `fail_addr` | inferred |  | SAL 5.04 PROM site 0xffa72500 (extract of 33 bits, times 8) | Failing address in 8-byte units, read only in the failure report; the header's ADDR field is the same bits (dword address of the bist error). Our name. |

### Register `md_mbist_err`

Memory test engine error summary; the 2.4 header names this offset SH_MEM_ERROR_SUMMARY (bit 0 illegal command, bit 1 non-existent address, bits 2 and 3 directory parity errors of the left and right port, and more), so the label is ours. Read only in the failure report, and only when bit 36 of md_mbist_status is found clear (the report then prints that the failure was not a compare error); not read on a passing run, so it needs no particular value. Its field layout is the header's.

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

### Register `md_mbist_mask`

Alias of the memory error summary (header SH_MEM_ERROR_SUMMARY_ALIAS, offset 0xc0 above the summary at 0xb8; the label is ours). Written with all ones each time the engine starts, which on the header's alias convention clears the summary bits (inferred); never read. Must return: plain storage.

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

### Register `md_bank_cfg0`

Memory controller register; the 2.4 header names the three (offsets 0x1_0001_0000, _0008 and _0010) SH_X_DIMM_CFG, SH_Y_DIMM_CFG and SH_JNR_DIMM_CFG: per DIMM one byte holding SIZE (2:0), 2BK (bit 3, two physical banks), REV (bit 4) and CS (6:5, chip select, address bits 35:34 match) and FREQ in bits 35:32. The label is ours. The memory set-up writes the three with the same 64-bit word, built by merging fields into the old value of _0008 (bits it does not deposit keep their old value): a timing index (FREQ) in bits 35:32 and one byte per bank at bit 8k with the density index (SIZE), rank code (2BK) and a two-bit chip-select match equal to the bank number. For a 2 GiB node (one bank, density 3, rank 0) the low byte is 0x03 and banks 1 to 3 read 0x27, 0x47, 0x67 (density 7). This one is never read; accept the store. See memory-init.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 35:32 | `timing_idx` | inferred |  | SAL 5.04 PROM site 0xffa76ec6 (deposit at bit 32, width 4) | Timing-table row index 0 to 8 chosen from the bus clock and CAS latency (100 MHz with CL 2.0 gives 0; 133 MHz 1 and 2; 160 MHz 3 to 5; 200 MHz 6 to 8). Name is ours. |
| 30:29 | `b3_field` | established |  | SAL 5.04 PROM site 0xffa76f56 (bank 0) | Two-bit field of bank 3 taken from the bank record; equals the bank number in the traced run, role unknown. Name is ours. |
| 28 | `dimm3_rev` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `b3_rank` | inferred |  | SAL 5.04 PROM site 0xffa76f06 (bank 0) | Rank code of bank 3: 0 for single-rank DIMMs, 1 for dual-rank. Name is ours. |
| 26:24 | `b3_density` | inferred |  | SAL 5.04 PROM site 0xffa76ee6 (bank 0; the other banks follow in the same function) | Density index of bank 3: 0 to 5 for 64 MB to 2 GB per rank, 7 for an empty bank. Bank size is 0x4000000 << (density + rank code) << 2 bytes, so 3 with rank code 0 is 2 GiB. Name is ours. |
| 22:21 | `b2_field` | established |  | SAL 5.04 PROM site 0xffa76f56 (bank 0) | Two-bit field of bank 2 taken from the bank record; equals the bank number in the traced run, role unknown. Name is ours. |
| 20 | `dimm2_rev` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `b2_rank` | inferred |  | SAL 5.04 PROM site 0xffa76f06 (bank 0) | Rank code of bank 2: 0 for single-rank DIMMs, 1 for dual-rank. Name is ours. |
| 18:16 | `b2_density` | inferred |  | SAL 5.04 PROM site 0xffa76ee6 (bank 0; the other banks follow in the same function) | Density index of bank 2: 0 to 5 for 64 MB to 2 GB per rank, 7 for an empty bank. Bank size is 0x4000000 << (density + rank code) << 2 bytes, so 3 with rank code 0 is 2 GiB. Name is ours. |
| 14:13 | `b1_field` | established |  | SAL 5.04 PROM site 0xffa76f56 (bank 0) | Two-bit field of bank 1 taken from the bank record; equals the bank number in the traced run, role unknown. Name is ours. |
| 12 | `dimm1_rev` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `b1_rank` | inferred |  | SAL 5.04 PROM site 0xffa76f06 (bank 0) | Rank code of bank 1: 0 for single-rank DIMMs, 1 for dual-rank. Name is ours. |
| 10:8 | `b1_density` | inferred |  | SAL 5.04 PROM site 0xffa76ee6 (bank 0; the other banks follow in the same function) | Density index of bank 1: 0 to 5 for 64 MB to 2 GB per rank, 7 for an empty bank. Bank size is 0x4000000 << (density + rank code) << 2 bytes, so 3 with rank code 0 is 2 GiB. Name is ours. |
| 6:5 | `b0_field` | established |  | SAL 5.04 PROM site 0xffa76f56 (bank 0) | Two-bit field of bank 0 taken from the bank record; equals the bank number in the traced run, role unknown. Name is ours. |
| 4 | `dimm0_rev` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `b0_rank` | inferred |  | SAL 5.04 PROM site 0xffa76f06 (bank 0) | Rank code of bank 0: 0 for single-rank DIMMs, 1 for dual-rank. Name is ours. |
| 2:0 | `b0_density` | inferred |  | SAL 5.04 PROM site 0xffa76ee6 (bank 0; the other banks follow in the same function) | Density index of bank 0: 0 to 5 for 64 MB to 2 GB per rank, 7 for an empty bank. Bank size is 0x4000000 << (density + rank code) << 2 bytes, so 3 with rank code 0 is 2 GiB. Name is ours. |

### Register `md_bank_cfg1`

Memory controller register (header SH_Y_DIMM_CFG or SH_JNR_DIMM_CFG; see md_bank_cfg0 for the field layout). One of three registers (offsets 0x1_0001_0000, _0008 and _0010) the memory set-up writes with the same 64-bit word, built by merging fields into the old value of _0008 (bits it does not deposit keep their old value): a timing index in bits 35:32 and one byte per bank at bit 8k with the density index, rank code and a chip-select match equal to the bank number. For a 2 GiB node (one bank, density 3, rank 0) the low byte is 0x03 and banks 1 to 3 read 0x27, 0x47, 0x67 (density 7). Read first by the set-up, then by the memory test and the credit routine to find each bank's size: it must read back what was written. See memory-init.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 35:32 | `timing_idx` | inferred |  | SAL 5.04 PROM site 0xffa76ec6 (deposit at bit 32, width 4) | Timing-table row index 0 to 8 chosen from the bus clock and CAS latency (100 MHz with CL 2.0 gives 0; 133 MHz 1 and 2; 160 MHz 3 to 5; 200 MHz 6 to 8). Name is ours. |
| 30:29 | `b3_field` | established |  | SAL 5.04 PROM site 0xffa76f56 (bank 0) | Two-bit field of bank 3 taken from the bank record; equals the bank number in the traced run, role unknown. Name is ours. |
| 28 | `dimm3_rev` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `b3_rank` | inferred |  | SAL 5.04 PROM site 0xffa76f06 (bank 0) | Rank code of bank 3: 0 for single-rank DIMMs, 1 for dual-rank. Name is ours. |
| 26:24 | `b3_density` | inferred |  | SAL 5.04 PROM site 0xffa76ee6 (bank 0; the other banks follow in the same function) | Density index of bank 3: 0 to 5 for 64 MB to 2 GB per rank, 7 for an empty bank. Bank size is 0x4000000 << (density + rank code) << 2 bytes, so 3 with rank code 0 is 2 GiB. Name is ours. |
| 22:21 | `b2_field` | established |  | SAL 5.04 PROM site 0xffa76f56 (bank 0) | Two-bit field of bank 2 taken from the bank record; equals the bank number in the traced run, role unknown. Name is ours. |
| 20 | `dimm2_rev` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `b2_rank` | inferred |  | SAL 5.04 PROM site 0xffa76f06 (bank 0) | Rank code of bank 2: 0 for single-rank DIMMs, 1 for dual-rank. Name is ours. |
| 18:16 | `b2_density` | inferred |  | SAL 5.04 PROM site 0xffa76ee6 (bank 0; the other banks follow in the same function) | Density index of bank 2: 0 to 5 for 64 MB to 2 GB per rank, 7 for an empty bank. Bank size is 0x4000000 << (density + rank code) << 2 bytes, so 3 with rank code 0 is 2 GiB. Name is ours. |
| 14:13 | `b1_field` | established |  | SAL 5.04 PROM site 0xffa76f56 (bank 0) | Two-bit field of bank 1 taken from the bank record; equals the bank number in the traced run, role unknown. Name is ours. |
| 12 | `dimm1_rev` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `b1_rank` | inferred |  | SAL 5.04 PROM site 0xffa76f06 (bank 0) | Rank code of bank 1: 0 for single-rank DIMMs, 1 for dual-rank. Name is ours. |
| 10:8 | `b1_density` | inferred |  | SAL 5.04 PROM site 0xffa76ee6 (bank 0; the other banks follow in the same function) | Density index of bank 1: 0 to 5 for 64 MB to 2 GB per rank, 7 for an empty bank. Bank size is 0x4000000 << (density + rank code) << 2 bytes, so 3 with rank code 0 is 2 GiB. Name is ours. |
| 6:5 | `b0_field` | established |  | SAL 5.04 PROM site 0xffa76f56 (bank 0) | Two-bit field of bank 0 taken from the bank record; equals the bank number in the traced run, role unknown. Name is ours. |
| 4 | `dimm0_rev` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `b0_rank` | inferred |  | SAL 5.04 PROM site 0xffa76f06 (bank 0) | Rank code of bank 0: 0 for single-rank DIMMs, 1 for dual-rank. Name is ours. |
| 2:0 | `b0_density` | inferred |  | SAL 5.04 PROM site 0xffa76ee6 (bank 0; the other banks follow in the same function) | Density index of bank 0: 0 to 5 for 64 MB to 2 GB per rank, 7 for an empty bank. Bank size is 0x4000000 << (density + rank code) << 2 bytes, so 3 with rank code 0 is 2 GiB. Name is ours. |

### Register `md_bank_cfg2`

Memory controller register (header SH_Y_DIMM_CFG or SH_JNR_DIMM_CFG; see md_bank_cfg0 for the field layout). One of three registers (offsets 0x1_0001_0000, _0008 and _0010) the memory set-up writes with the same 64-bit word, built by merging fields into the old value of _0008 (bits it does not deposit keep their old value): a timing index in bits 35:32 and one byte per bank at bit 8k with the density index, rank code and a chip-select match equal to the bank number. For a 2 GiB node (one bank, density 3, rank 0) the low byte is 0x03 and banks 1 to 3 read 0x27, 0x47, 0x67 (density 7). The memory test driver reads it to skip banks whose density index is 7, and the size sum reads it too: it must read back what was written. See memory-init.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 35:32 | `timing_idx` | inferred |  | SAL 5.04 PROM site 0xffa76ec6 (deposit at bit 32, width 4) | Timing-table row index 0 to 8 chosen from the bus clock and CAS latency (100 MHz with CL 2.0 gives 0; 133 MHz 1 and 2; 160 MHz 3 to 5; 200 MHz 6 to 8). Name is ours. |
| 30:29 | `b3_field` | established |  | SAL 5.04 PROM site 0xffa76f56 (bank 0) | Two-bit field of bank 3 taken from the bank record; equals the bank number in the traced run, role unknown. Name is ours. |
| 28 | `dimm3_rev` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `b3_rank` | inferred |  | SAL 5.04 PROM site 0xffa76f06 (bank 0) | Rank code of bank 3: 0 for single-rank DIMMs, 1 for dual-rank. Name is ours. |
| 26:24 | `b3_density` | inferred |  | SAL 5.04 PROM site 0xffa76ee6 (bank 0; the other banks follow in the same function) | Density index of bank 3: 0 to 5 for 64 MB to 2 GB per rank, 7 for an empty bank. Bank size is 0x4000000 << (density + rank code) << 2 bytes, so 3 with rank code 0 is 2 GiB. Name is ours. |
| 22:21 | `b2_field` | established |  | SAL 5.04 PROM site 0xffa76f56 (bank 0) | Two-bit field of bank 2 taken from the bank record; equals the bank number in the traced run, role unknown. Name is ours. |
| 20 | `dimm2_rev` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `b2_rank` | inferred |  | SAL 5.04 PROM site 0xffa76f06 (bank 0) | Rank code of bank 2: 0 for single-rank DIMMs, 1 for dual-rank. Name is ours. |
| 18:16 | `b2_density` | inferred |  | SAL 5.04 PROM site 0xffa76ee6 (bank 0; the other banks follow in the same function) | Density index of bank 2: 0 to 5 for 64 MB to 2 GB per rank, 7 for an empty bank. Bank size is 0x4000000 << (density + rank code) << 2 bytes, so 3 with rank code 0 is 2 GiB. Name is ours. |
| 14:13 | `b1_field` | established |  | SAL 5.04 PROM site 0xffa76f56 (bank 0) | Two-bit field of bank 1 taken from the bank record; equals the bank number in the traced run, role unknown. Name is ours. |
| 12 | `dimm1_rev` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `b1_rank` | inferred |  | SAL 5.04 PROM site 0xffa76f06 (bank 0) | Rank code of bank 1: 0 for single-rank DIMMs, 1 for dual-rank. Name is ours. |
| 10:8 | `b1_density` | inferred |  | SAL 5.04 PROM site 0xffa76ee6 (bank 0; the other banks follow in the same function) | Density index of bank 1: 0 to 5 for 64 MB to 2 GB per rank, 7 for an empty bank. Bank size is 0x4000000 << (density + rank code) << 2 bytes, so 3 with rank code 0 is 2 GiB. Name is ours. |
| 6:5 | `b0_field` | established |  | SAL 5.04 PROM site 0xffa76f56 (bank 0) | Two-bit field of bank 0 taken from the bank record; equals the bank number in the traced run, role unknown. Name is ours. |
| 4 | `dimm0_rev` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `b0_rank` | inferred |  | SAL 5.04 PROM site 0xffa76f06 (bank 0) | Rank code of bank 0: 0 for single-rank DIMMs, 1 for dual-rank. Name is ours. |
| 2:0 | `b0_density` | inferred |  | SAL 5.04 PROM site 0xffa76ee6 (bank 0; the other banks follow in the same function) | Density index of bank 0: 0 to 5 for 64 MB to 2 GB per rank, 7 for an empty bank. Bank size is 0x4000000 << (density + rank code) << 2 bytes, so 3 with rank code 0 is 2 GiB. Name is ours. |

### Register `md_timing_0`

Memory controller register; the 2.4 header names this offset SH_X_CFG, the label is ours. Timing word built from a 32-byte row of the timing table at flash site 0xffbe0650 (row = the timing index). One of two registers (offsets _0020 and _0040) that carry the same word; bits 63:40 and 7:0 of the old value of _0040 are merged in (read at site 0xffa76c9c). Never read on the one-bank node (the routine for a populated bank above 0, site 0xffae7b90, reads it). Must return: plain storage. See memory-init.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `clr_dir_cache` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `inv_cas_addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61:56 | `req_cntr_val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `req_cntr_dis` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `trcd4` | inferred |  | SAL 5.04 PROM site 0xffa77536 | Also set (bit 52 stays set) when the DIMM-record value at offset 8 is 4, read as a tRCD of 4 clocks (inferred). Name is ours. |
| 53 | `trcd2` | inferred |  | SAL 5.04 PROM site 0xffa76e16 | Also set (bit 52 stays set) when the DIMM-record value at offset 8 is 2, read as a tRCD of 2 clocks (inferred). Name is ours. |
| 52 | `trcd3` | inferred |  | SAL 5.04 PROM site 0xffa76d86 | Always set. The IST table and 2.4 header name bit 52 SSO_WT_EN, so it is not a tRCD bit; the tRCD bits are 53 and 54, and both clear is the 3-clock case (inferred). Name is ours. |
| 51:48 | `row_c` | established |  | SAL 5.04 PROM site 0xffa76e3c | 16-bit value at row offset 12. Name is ours. |
| 47:44 | `row_b` | established |  | SAL 5.04 PROM site 0xffa76e26 | 16-bit value at row offset 10. Name is ours. |
| 43:40 | `row_a` | established |  | SAL 5.04 PROM site 0xffa76df6 | 16-bit value at row offset 8. Name is ours. |
| 39:8 | `row_lo` | established |  | SAL 5.04 PROM site 0xffa76d46 | Low 32 bits of the first doubleword of the 32-byte timing-table row. Name is ours. |
| 7:2 | `dir_counter_init` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `dirc_random_replacement` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `mode_serial` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_timing_1`

Memory controller register; the 2.4 header names this offset SH_X_DQCT_CFG, the label is ours. Six 4-bit timing fields from the 16-bit values at offsets 14, 16, 18, 20, 22 and 24 of the timing-table row; the other bits keep the old value read from _0048 (site 0xffa76c6c). One of two registers (_0028 and _0048) that carry the same word. Never read. Must return: plain storage. See memory-init.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:20 | `u5` | established |  | SAL 5.04 PROM sites 0xffa76d66 to 0xffa76e46 (deposits at bits 0 to 20) | 16-bit value at row offset 24 of the timing-table row. Name is ours. |
| 19:16 | `u4` | established |  | SAL 5.04 PROM sites 0xffa76d66 to 0xffa76e46 (deposits at bits 0 to 20) | 16-bit value at row offset 22 of the timing-table row. Name is ours. |
| 15:12 | `u3` | established |  | SAL 5.04 PROM sites 0xffa76d66 to 0xffa76e46 (deposits at bits 0 to 20) | 16-bit value at row offset 20 of the timing-table row. Name is ours. |
| 11:8 | `u2` | established |  | SAL 5.04 PROM sites 0xffa76d66 to 0xffa76e46 (deposits at bits 0 to 20) | 16-bit value at row offset 18 of the timing-table row. Name is ours. |
| 7:4 | `u1` | established |  | SAL 5.04 PROM sites 0xffa76d66 to 0xffa76e46 (deposits at bits 0 to 20) | 16-bit value at row offset 16 of the timing-table row. Name is ours. |
| 3:0 | `u0` | established |  | SAL 5.04 PROM sites 0xffa76d66 to 0xffa76e46 (deposits at bits 0 to 20) | 16-bit value at row offset 14 of the timing-table row. Name is ours. |

### Register `md_refresh_0`

Memory controller register; the 2.4 header names this offset SH_X_REFRESH_CONTROL, the label is ours. One word is written to both _0030 and _0050, once, after the eight DRAM initialisation runs: it starts as the old value of _0050 with bit 23 cleared and these fields deposited. Read once more by a routine outside the bring-up path (global window, site 0xffb11ffc). See memory-init.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:24 | `bank_small` | established |  | SAL 5.04 PROM site 0xffa77a8c | Bit k set for each present bank whose density index is 1 or less; none for a 2 GiB node. Meaning unknown. Name is ours. |
| 23 | `interleave` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:17 | `trfc` | inferred |  | SAL 5.04 PROM site 0xffa776ec | tRFC in clocks: SPD byte 42 divided by 5, at least 14. Name is ours. |
| 16:8 | `interval` | inferred |  | SAL 5.04 PROM site 0xffa7764c (195) and 0xffa7769c (override) | Refresh interval, 195 unless the flash variable MemoryRefresh gives another number. Name is ours. |
| 7:0 | `cs_enable` | inferred |  | SAL 5.04 PROM site 0xffa77a6c (deposit of bit cs into bits 7:0) | One bit per chip select that exists (chip select = 2 * bank + rank); bit 0 only for a 2 GiB single-rank node. Meaning inferred. Name is ours. |

### Register `md_timing_2`

Memory controller register; the 2.4 header names this offset SH_Y_CFG, the label is ours. Timing word built from a 32-byte row of the timing table at flash site 0xffbe0650 (row = the timing index). One of two registers (offsets _0020 and _0040) that carry the same word; bits 63:40 and 7:0 of the old value of _0040 are merged in (read at site 0xffa76c9c). Read once before the write, so any value is accepted before the first write. See memory-init.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `clr_dir_cache` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `inv_cas_addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61:56 | `req_cntr_val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55 | `req_cntr_dis` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54 | `trcd4` | inferred |  | SAL 5.04 PROM site 0xffa77536 | Also set (bit 52 stays set) when the DIMM-record value at offset 8 is 4, read as a tRCD of 4 clocks (inferred). Name is ours. |
| 53 | `trcd2` | inferred |  | SAL 5.04 PROM site 0xffa76e16 | Also set (bit 52 stays set) when the DIMM-record value at offset 8 is 2, read as a tRCD of 2 clocks (inferred). Name is ours. |
| 52 | `trcd3` | inferred |  | SAL 5.04 PROM site 0xffa76d86 | Always set. The IST table and 2.4 header name bit 52 SSO_WT_EN, so it is not a tRCD bit; the tRCD bits are 53 and 54, and both clear is the 3-clock case (inferred). Name is ours. |
| 51:48 | `row_c` | established |  | SAL 5.04 PROM site 0xffa76e3c | 16-bit value at row offset 12. Name is ours. |
| 47:44 | `row_b` | established |  | SAL 5.04 PROM site 0xffa76e26 | 16-bit value at row offset 10. Name is ours. |
| 43:40 | `row_a` | established |  | SAL 5.04 PROM site 0xffa76df6 | 16-bit value at row offset 8. Name is ours. |
| 39:8 | `row_lo` | established |  | SAL 5.04 PROM site 0xffa76d46 | Low 32 bits of the first doubleword of the 32-byte timing-table row. Name is ours. |
| 7:2 | `dir_counter_init` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `dirc_random_replacement` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `mode_serial` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_timing_3`

Memory controller register; the 2.4 header names this offset SH_Y_DQCT_CFG, the label is ours. Six 4-bit timing fields from the 16-bit values at offsets 14, 16, 18, 20, 22 and 24 of the timing-table row; the other bits keep the old value read from _0048 (site 0xffa76c6c). One of two registers (_0028 and _0048) that carry the same word. Read once before the write, so any value is accepted before the first write. See memory-init.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:20 | `u5` | established |  | SAL 5.04 PROM sites 0xffa76d66 to 0xffa76e46 (deposits at bits 0 to 20) | 16-bit value at row offset 24 of the timing-table row. Name is ours. |
| 19:16 | `u4` | established |  | SAL 5.04 PROM sites 0xffa76d66 to 0xffa76e46 (deposits at bits 0 to 20) | 16-bit value at row offset 22 of the timing-table row. Name is ours. |
| 15:12 | `u3` | established |  | SAL 5.04 PROM sites 0xffa76d66 to 0xffa76e46 (deposits at bits 0 to 20) | 16-bit value at row offset 20 of the timing-table row. Name is ours. |
| 11:8 | `u2` | established |  | SAL 5.04 PROM sites 0xffa76d66 to 0xffa76e46 (deposits at bits 0 to 20) | 16-bit value at row offset 18 of the timing-table row. Name is ours. |
| 7:4 | `u1` | established |  | SAL 5.04 PROM sites 0xffa76d66 to 0xffa76e46 (deposits at bits 0 to 20) | 16-bit value at row offset 16 of the timing-table row. Name is ours. |
| 3:0 | `u0` | established |  | SAL 5.04 PROM sites 0xffa76d66 to 0xffa76e46 (deposits at bits 0 to 20) | 16-bit value at row offset 14 of the timing-table row. Name is ours. |

### Register `md_refresh_1`

Memory controller register; the 2.4 header names this offset SH_Y_REFRESH_CONTROL, the label is ours. One word is written to both _0030 and _0050, once, after the eight DRAM initialisation runs: it starts as the old value of _0050 with bit 23 cleared and these fields deposited. Read once, before the write; keep what was written. See memory-init.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:24 | `bank_small` | established |  | SAL 5.04 PROM site 0xffa77a8c | Bit k set for each present bank whose density index is 1 or less; none for a 2 GiB node. Meaning unknown. Name is ours. |
| 23 | `interleave` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:17 | `trfc` | inferred |  | SAL 5.04 PROM site 0xffa776ec | tRFC in clocks: SPD byte 42 divided by 5, at least 14. Name is ours. |
| 16:8 | `interval` | inferred |  | SAL 5.04 PROM site 0xffa7764c (195) and 0xffa7769c (override) | Refresh interval, 195 unless the flash variable MemoryRefresh gives another number. Name is ours. |
| 7:0 | `cs_enable` | inferred |  | SAL 5.04 PROM site 0xffa77a6c (deposit of bit cs into bits 7:0) | One bit per chip select that exists (chip select = 2 * bank + rank); bit 0 only for a 2 GiB single-rank node. Meaning inferred. Name is ours. |

### Register `md_const_58`

Memory controller register, unnamed; the name is ours. Written once with the constant 0x4004e20; never read. The 2.4 header names this offset SH_MEM_RED_BLACK (MD fairness watchdog timers: TIME bits 15:0, ERR_TIME bits 51:16; INIT 0x4000_0400), so the constant would set TIME 0x4e20 and ERR_TIME 0x400 (inferred). See memory-init.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 51:16 | `err_time` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15:0 | `time` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_ctl_60`

Memory controller register, unnamed; the name is ours. Written 0x4047 when the SHub ID revision (bits 31:28 of 0x1_1006_0580) is above 2 and 0x4045 otherwise; never read. The 2.4 header names this offset SH_MISC_MEM_CFG (INIT 0x10107): bit 0 EXPRESS_HEADER_ENABLE, bit 1 SPEC_HEADER_ENABLE, bit 2 JNR_BYPASS_ENABLE, bit 3 XN_RD_SAME_AS_PI, bits 9:4 LOW_WRITE_BUFFER_THRESHOLD, bits 17:12 LOW_VICTIM_BUFFER_THRESHOLD, bits 27:20 THROTTLE_CNT and more. Read with those positions, 0x4047 enables the express, speculative and junior-bypass paths with both thresholds 4, and 0x4045 leaves the speculative path off, which fits the revision test (inferred). See memory-init.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 52 | `alternate_xn_rp_plane` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49:44 | `disabled_victims` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40:36 | `disabled_write_tnums` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32:28 | `disabled_read_tnums` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27:20 | `throttle_cnt` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17:12 | `low_victim_buffer_threshold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9:4 | `low_write_buffer_threshold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `xn_rd_same_as_pi` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `jnr_bypass_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `spec_header_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `express_header_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_reg_0001_0068`

Memory controller register (SH_PIO_RQ_CRD_CTL in the 2.4 header; the label is ours). The credit routine (site 0xffa7a960) reads it for the first flagged bank, reads md_bank_cfg1, and compares the 32-bit value with its argument, 4 when called from the memory test and 2 from Initializing memory (which always runs). Equal: nothing. Value below the argument: zero-fills the last 1/32 of the bank with engine operation 48, then writes the argument back (sign-extended from 32 bits), then zero-fills with the block transfer engine (IBLS0 written 0x100000 plus twice the difference, polled for bit 20 to clear; a timeout prints a message and returns). Value above: writes the argument back and zero-fills (value minus argument) times 32 8-byte words at the bank base with operation 48. The routine returns at once, touching nothing, when cpuid[2] equals 0xaeeeeeee8badbeef or no bank is flagged present. The register must read back what was written. The 2.4 header names this offset SH_PIO_RQ_CRD_CTL (pio_rq credit circulation control, DEPTH bits 5:0, INIT 2), which agrees with the credit-like count inferred from the comparison. See memory-init.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5:0 | `depth` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_const_78`

Memory controller register, unnamed; the name is ours. Written once with the constant 0x24; never read. The 2.4 header names this offset SH_PI_MD_RP_CRD_CTL (pi_md_rp credit circulation control, DEPTH bits 5:0, total depth of buffering in sic packets, INIT 4), so 0x24 would set a depth of 36 (inferred). See memory-init.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5:0 | `depth` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_mbist_cmd`

Memory test and DRAM initialisation engine, command or address word; the 2.4 header names this offset SH_MMRBIST_BASE (mmr/bist base address, DWORD_ADDR in bits 49:3, so a byte address with bits 2:0 clear); the label is ours. Written with the caller's 64-bit word before the status and control writes of every engine start: for operations 48 and 16 the byte address within the node where the pass starts (bank << 34, plus 32 times the pass number for operation 16), for operation 64 the directory address, for the DRAM initialisation commands (operations 7, 2, 1, 0) a command word. Never read in the passing path. Must return: plain storage. See memory-init.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 49:3 | `dword_addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_mbist_ctl`

Memory test and DRAM initialisation engine control; the 2.4 header names this offset SH_MMRBIST_CTL: BLOCK_LENGTH 30:0 (dwords in the operation), CMD 38:32, IN_PROGRESS 40 (writing 1 starts the operation, hardware clears it on completion), FAIL 41, MEM_IDLE 42, RESET_STATE 44; the label is ours. The PROM starts the engine by writing md_mbist_cmd, then 0 to md_mbist_status and all ones to md_mbist_mask, then this register with go set, an operation code in bits 38:32 and a 31-bit value. It then polls, keeping bits 41:40: it leaves the loop when they are not 01 (go set, fail clear), so 00 is done, 10 is done and failed, 11 is failed with go still set (the PROM then stores the value it read back with bit 40 cleared and polls bit 40 to clear), 01 is busy. The deadline is 20,000,000 microseconds, scaled from the real-time clock by the period in rtc_ctl. An expiry returns -3 (printed as MBIST TIMEOUT). Callers test bit 41 afterwards. Bits 38:0 are never read. A model where go clears at once and fail never sets satisfies the code. See memory-init.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 44 | `reset_state` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `mem_idle` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `fail` | established |  | SAL 5.04 PROM site 0xffa6fd40 (mask 0x30000000000) and 0xffa6b1e6 (bit test) | Set when the operation failed; the PROM stops polling when it sets and the caller reports an error. Never set in the passing path. Name is ours. |
| 40 | `go` | established |  | SAL 5.04 PROM site 0xffa6fc16 (constant 0x10000000000) and the poll site 0xffa6fd40 | Written 1 to start; reads 1 while the engine runs. The PROM waits for it to clear. Name is ours. |
| 38:32 | `op` | established |  | SAL 5.04 PROM site 0xffa6fc26 (seven-bit deposit at bit 32) | Operation code: 48 and 16 for the memory test (inferred as write the pattern and read and compare), 64 for the directory write, 80 for a directory read (not reached on a single node), 7, 2, 0, 0, 2, 1, 1, 0 for the DRAM initialisation sequence of one chip select (meaning inferred). Name is ours. |
| 30:0 | `value` | established |  | SAL 5.04 PROM site 0xffa6fbe6 (mask 0x7fffffff) | Operand written with the operation: the count of 8-byte words for operations 48, 16 and 64 (bank size divided by 8, 0x1000_0000 for a 2 GiB bank), 0 for the DRAM initialisation commands. Name is ours. |

### Register `md_reg_0003_0000`

MD block register; the label is ours. Initializing memory (site 0xffa782c0, which always runs) reads it, sets bit 3 and writes the result to this register and to md_reg_0005_0000. A routine reached only through a function-descriptor table (site 0xffa733d0) writes a size class from 0 to 4 into bits 2:0 of both; another (site 0xffa78f70) reads bits 2:0 plus one as a shift. Whether the table path runs on a single node was not traced. Must return the stored value. The 2.4 header names this offset SH_MD_DQLP_MMR_DIR_CONFIG (mask 0x1f, INIT 0x10): bits 2:0 SYS_SIZE (system size code), bit 3 EN_DIRECC (enable directory ECC correction), bit 4 EN_DIRPOIS.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `en_dirpois` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `en_direcc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `sys_size` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqlp_dir_presvec`

Directory presence vector words 0 to 3 of the left directory queue port. The PROM writes the bit mask of present nodes: for each present NASID n in block A's node table it sets one bit (word and bit from n, the mode in SHUB_ID bits 45:44 and the node's position); for NASID 0 alone word 0 is 1 and words 1 to 3 are 0 in every mode. The same four values go to md_dqrp_dir_presvec and shubs_present. Never read back. The header says: node [63:0] presence bits, 1 = present (INIT 0). The loop includes a node other than the local one only when 0xffa129f0 returns 0 for it.

Array of 4 registers, stride 16.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `vec` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_reg_0003_0200`

MD block registers, unnamed; the name is ours. Eight words at stride 0x10 that the memory set-up fills with all ones, once each, through the global window. Never read. The PROM table names them SH_MD_DQLP_MMR_DIR_LOCVEC0 to 7 (right port: DQRP). The node memory set-up (site 0xffa78f60, slot 97 of the class-0 methods) writes all eight again with the node mask, one bit per group of present nodes (1 for NASID 0 alone). See memory-init.md.

Array of 8 registers, stride 16.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `vec` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqlp_dir_privilege_vector`

Memory and directory unit: privilege vector for access class 0 of the left directory queue port (header SH1_MD_DQLP_MMR_DIR_PRIVEC0, title 'privilege vector for acc=0'). Defined by the header; no use in any kernel file read. Layout and role unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:14 | `out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:0 | `in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqlp_dir_privec`

Privilege vectors 1 to 7 of the left directory queue port (vector 0 is md_dqlp_dir_privilege_vector at 0x1_0003_0300). The PROM writes constants, the same pair of values to the left and right ports: vec 0 0x4bfff, 1 0xc96f25b, 2 0xfffffff, 3 0x96ffff, 4 0, 5 0, 6 0x4803f, 7 0x48000 (the list is vec 0 to 7 at 0x1_0003_0300 to 0x370). Never read back. The header (SH_MD_DQLP_MMR_DIR_PRIVEC1..7, mask 0xfffffff, INIT 0) splits each word into IN, bits 13:0, in-partition privileges for locvec bit = 1, and OUT, bits 27:14, out-of-partition privileges for locvec bit = 0; one vector per access class.

Array of 7 registers, stride 16.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:14 | `out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:0 | `in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_reg_0003_0400`

Memory and directory block register, unnamed; the name is ours. The memory controller set-up writes 0x1000 (bit 12) to it through the global window, between the control register md_ctl_60 and md_const_58. The 2.4 header names this offset SH_MD_DQLP_MMR_DIR_TIMER (mask 0x3f_ffff, INIT 0); the field layout and what 0x1000 sets are not read. Never read. A write-accepting register satisfies the PROM.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21:13 | `timer_cur` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `timer_en` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11:0 | `timer_div` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dir_access_lp`

The PROM's value shifted left 55 lands in the acc field (bits 57:55, inferred from the table layout). Directory memory initial-value write, left queue port block (the 2.4 header names this offset SH_MD_DQLP_MMR_PIOWD_DIR_ENTRY, directory entry write data of the left port); the label is ours. The PROM stores the value shifted left 55 here and to md_dir_access_rp, then runs the engine with operation code 64. No separate initialise register for directory ECC was seen. The routine fails on a -3 timeout or bit 41 of md_mbist_ctl and does not test bit 36 of md_mbist_status. Never read; plain storage satisfies the PROM. Callers pass the value 7 for the first 64 KiB of node 0 and 6 for the 6 MiB PROM image copy (argument positions inferred). See memory-init.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 57:55 | `acc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `pri` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51:26 | `dirb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25:0 | `dira` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_bist_data_a0`

Memory test data pattern word (first A word of each block), one in each of the blocks 0x3, 0x4, 0x5 and 0x6 (stride 0x1_0000); the name is ours. Programmed before every engine operation 48 or 16: the A words get the 40-bit pattern with bit 42 set, the B words the pattern or its 40-bit complement. Never read. Must return: plain storage. See memory-init.md.

Array of 4 registers, stride 65536.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 42 | `arm` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `rot` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `inv` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31:0 | `pat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_bist_data_b0`

Memory test data pattern word (first B word of each block), one in each of the blocks 0x3, 0x4, 0x5 and 0x6 (stride 0x1_0000); the name is ours. Programmed before every engine operation 48 or 16: the A words get the 40-bit pattern with bit 42 set, the B words the pattern or its 40-bit complement. Never read. Must return: plain storage. See memory-init.md.

Array of 4 registers, stride 65536.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41 | `rot` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `inv` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31:0 | `pat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_bist_data_a1`

Memory test data pattern word (second A word of each block), one in each of the blocks 0x3, 0x4, 0x5 and 0x6 (stride 0x1_0000); the name is ours. Programmed before every engine operation 48 or 16: the A words get the 40-bit pattern with bit 42 set, the B words the pattern or its 40-bit complement. Never read. Must return: plain storage. See memory-init.md.

Array of 4 registers, stride 65536.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 42 | `arm` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `rot` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `inv` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31:0 | `pat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_bist_data_b1`

Memory test data pattern word (second B word of each block), one in each of the blocks 0x3, 0x4, 0x5 and 0x6 (stride 0x1_0000); the name is ours. Programmed before every engine operation 48 or 16: the A words get the 40-bit pattern with bit 42 set, the B words the pattern or its 40-bit complement. Never read. Must return: plain storage. See memory-init.md.

Array of 4 registers, stride 65536.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41 | `rot` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `inv` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31:0 | `pat` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_reg_0005_0000`

As md_reg_0003_0000 for the right queue port block (header SH_MD_DQRP_MMR_DIR_CONFIG, mask 0x1f, INIT 0x10); the PROM only writes it, with the value it read from md_reg_0003_0000 with bit 3 set. The label is ours.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `en_dirpois` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `en_direcc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `sys_size` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrp_dir_presvec`

Presence vector words 0 to 3 of the right directory queue port: the same values as md_dqlp_dir_presvec, written beside them. Never read back. Header title: node [63:0] presence bits, 1 = present; INIT 0.

Array of 4 registers, stride 16.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `vec` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_reg_0005_0200`

As md_reg_0003_0200 for the right queue port block. The name is ours.

Array of 8 registers, stride 16.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `vec` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrp_dir_privilege_vector`

Same, right queue port (header SH1_MD_DQRP_MMR_DIR_PRIVEC0). The reading of DQLP and DQRP as left and right ports is inferred from the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:14 | `out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:0 | `in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dqrp_dir_privec`

Privilege vectors 1 to 7 of the right directory queue port: the same constants as md_dqlp_dir_privec, written right after each left word.

Array of 7 registers, stride 16.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:14 | `out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13:0 | `in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_reg_0005_0400`

Same as md_reg_0003_0400 for the right queue port block (header SH_MD_DQRP_MMR_DIR_TIMER). The same routine writes 0x1000 to it straight after md_reg_0003_0400. The label is ours.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21:13 | `timer_cur` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `timer_en` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11:0 | `timer_div` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_dir_access_rp`

As md_dir_access_lp for the right queue port block (header SH_MD_DQRP_MMR_PIOWD_DIR_ENTRY); the label is ours.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 57:55 | `acc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:52 | `pri` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51:26 | `dirb` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25:0 | `dira` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ii_int`

I/O interface interrupt 0 and 1 (SH_II_INT0, SH_II_INT1): the register a PIC's interrupt write lands on, through the Crosstalk address nasid << 36 | 1 << 47 | offset. Bits 7:0 are the processor vector, bit 8 sends it to the processor interface (header: a pulse). The data a PIC writes is inferred to be 0x100 | vector. Not accessed by the PROM.

Array of 2 registers, stride 256.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8 | `send` | established |  | SGI SN2 Linux 2.4 tree (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) include/asm-ia64/sn/sn2/shub_mmr.h (SH_II_INT0, SH_II_INT1); arch/ia64/sn/io/sn2/shub_intr.c (do_hub_intr_alloc) | Send the interrupt message to the processor interface. |
| 7:0 | `idx` | established |  | SGI SN2 Linux 2.4 tree (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) include/asm-ia64/sn/sn2/shub_mmr.h (SH_II_INT0, SH_II_INT1); arch/ia64/sn/io/sn2/shub_intr.c (do_hub_intr_alloc) | Targeted processor interrupt vector. |

### Register `ii_int_config`

Destination of the I/O interface interrupt n (SH_II_INTn_CONFIG): delivery type, target processor id and optional vector base, the ipi_int layout without send or vector. The PROM writes the processor id of slice 0 to n = 0 and of slice 2 to n = 1 and never reads them.

Array of 2 registers, stride 256.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 49:21 | `base` | established |  | SGI SN2 Linux 2.4 tree (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) include/asm-ia64/sn/sn2/shub_mmr.h (SH_II_INT0_CONFIG, SH_II_INT1_CONFIG); SAL 5.04 PROM sites 0xffb73bf6 and 0xffb73c26 (stores of pid << 4) |  |
| 19:4 | `pid` | established |  | SGI SN2 Linux 2.4 tree (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) include/asm-ia64/sn/sn2/shub_mmr.h (SH_II_INT0_CONFIG, SH_II_INT1_CONFIG); SAL 5.04 PROM sites 0xffb73bf6 and 0xffb73c26 (stores of pid << 4) |  |
| 3 | `agent` | established |  | SGI SN2 Linux 2.4 tree (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) include/asm-ia64/sn/sn2/shub_mmr.h (SH_II_INT0_CONFIG, SH_II_INT1_CONFIG); SAL 5.04 PROM sites 0xffb73bf6 and 0xffb73c26 (stores of pid << 4) | Agent, must be 0 for SHub. |
| 2:0 | `type` | established |  | SGI SN2 Linux 2.4 tree (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) include/asm-ia64/sn/sn2/shub_mmr.h (SH_II_INT0_CONFIG, SH_II_INT1_CONFIG); SAL 5.04 PROM sites 0xffb73bf6 and 0xffb73c26 (stores of pid << 4) | Interrupt type: 0 interrupt, 2 PMI, 4 NMI, 5 INIT. |

### Register `ii_int_enable`

Bit 0 enables the I/O interface interrupt n. The PROM writes 1 to both and never reads them.

Array of 2 registers, stride 128.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `enable` | established |  | SGI SN2 Linux 2.4 tree (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) include/asm-ia64/sn/sn2/shub_mmr.h (SH_II_INT0_ENABLE, SH_II_INT1_ENABLE); SAL 5.04 PROM sites 0xffb73c56 and 0xffb73c86 (store of 1) |  |

### Register `int_node_id_config`

Selects the node whose processors take this node's interrupts when it has none of its own (the PROM's table names it SH_INT_NODE_ID_CONFIG). Role inferred.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11 | `id_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10:0 | `node_id` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ipi_int`

Send an interprocessor interrupt (processor interface or local block, inferred). The sender writes this register in the target node's global MMR window with send set, the target's physical processor id, a delivery type, a vector and a fixed base. The kernel stores through uncached physical mode with release ordering, after a memory barrier. On a SHub 1 revision 2 or lower it holds a global lock around the store and waits for the PIO write status to drain.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `send` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | Sending the message; the header says it generates a pulse. |
| 59:52 | `idx` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | Interrupt vector delivered to the target processor. |
| 49:21 | `base` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | Optional interrupt vector area, 2 MiB aligned. The kernel always puts 0xfee here. |
| 19:4 | `pid` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | Processor id, the same value the target processor's SAPIC id holds. |
| 3 | `agent` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | The header says it must be zero for SHub. The SAL 5.04 PROM sets it in its "bus error" assertion message and in the RTC0 comparator configuration; what the processor sees then is unknown (interrupts.md). |
| 2:0 | `type` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | Interrupt type: 0 interrupt, 2 platform management interrupt, 4 NMI, 5 INIT. |

### Register `ipi_int_enable`

Enable for ipi_int delivery (the PROM's table names it SH_IPI_INT_ENABLE). The PROM writes 1 before it sends wake-up messages and never reads it. The header's one field, PIO_ENABLE, is "Enable PIO Interrupt"; whether a store to ipi_int is dropped while it is 0 is unknown. That delivery depends on it is inferred.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `pio_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `local_int_config`

Destination of local interrupt n (0 to 5): the ipi_int message layout without the send bit. The PROM writes type 2 (PMI) vector 1 to interrupts 0 and 1 (slice pairs 0/1 and 2/3), type 5 (INIT) to interrupts 2 and 3 (slices 0 and 2) and vector 0xe9 (Linux SGI_UART_VECTOR) to interrupt 5. Never read. The pairing of these offsets with the PROM's SH_LOCAL_INTn_CONFIG names is by table order (inferred).

Array of 6 registers, stride 256.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59:52 | `idx` | established |  | SAL 5.04 PROM sites 0xffa23a20 (interrupts 0 and 1, PMI vector 1), 0xffa31290 (interrupts 2 and 3, INIT), 0xffb73b86 (interrupt 5, vector 0xe9) |  |
| 49:21 | `base` | established |  | SAL 5.04 PROM sites 0xffa23a20 (interrupts 0 and 1, PMI vector 1), 0xffa31290 (interrupts 2 and 3, INIT), 0xffb73b86 (interrupt 5, vector 0xe9) |  |
| 19:4 | `pid` | established |  | SAL 5.04 PROM sites 0xffa23a20 (interrupts 0 and 1, PMI vector 1), 0xffa31290 (interrupts 2 and 3, INIT), 0xffb73b86 (interrupt 5, vector 0xe9) |  |
| 3 | `agent` | established |  | SAL 5.04 PROM sites 0xffa23a20 (interrupts 0 and 1, PMI vector 1), 0xffa31290 (interrupts 2 and 3, INIT), 0xffb73b86 (interrupt 5, vector 0xe9) |  |
| 2:0 | `type` | established |  | SAL 5.04 PROM sites 0xffa23a20 (interrupts 0 and 1, PMI vector 1), 0xffa31290 (interrupts 2 and 3, INIT), 0xffb73b86 (interrupt 5, vector 0xe9) |  |

### Register `local_int_enable`

Mask of event sources that raise local interrupt n. The PROM writes 0x7ef (the bits it treats as error events), 0x4000 and 0x2000. Mask bit numbers differ from event_occurred above bit 10 (uart_int is 13 here and 20 there); the field names give the pairing. Never read.

Array of 6 registers, stride 256.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `stop_clock` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `l1_nmi_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `uart_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `system_shutdown_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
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

### Register `proc_err_int_config`

Destination of the error interrupt of processor n (0 to 3): the local_int_config layout. The stride 0x80 and the four offsets come from the PROM's name table and its interrupt pair table; the header was read for n = 0 only. The NASID-change routine rewrites bits 19:4 (pid) with the new NASID when the matching enable register is non-zero. The PROM's other uses are not traced.

Array of 4 registers, stride 128.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59:52 | `idx` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49:21 | `base` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19:4 | `pid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `agt` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `type` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `proc_adv_int_config`

Destination of the advisory interrupt of processor n (0 to 3), the local_int_config layout (name only; the meaning of advisory is not in the sources read). Rewritten by the NASID-change routine as proc_err_int_config is.

Array of 4 registers, stride 128.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59:52 | `idx` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49:21 | `base` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19:4 | `pid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `agt` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `type` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `proc_err_int_enable`

Enable of the processor n error interrupt. The NASID-change routine reads it in the new global window and skips the matching config register when it reads 0.

Array of 4 registers, stride 128.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `proc0_err_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `proc_adv_int_enable`

Enable of the processor n advisory interrupt; read by the NASID-change routine as proc_err_int_enable is.

Array of 4 registers, stride 128.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `proc0_adv_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `profile_int_config`

Destination of the profiling interrupt, the local_int_config layout (name only). Rewritten by the NASID-change routine when profile_int_enable is non-zero.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59:52 | `idx` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49:21 | `base` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19:4 | `pid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `agt` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `type` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `profile_int_enable`

Enable of the profiling interrupt; read by the NASID-change routine.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `profile_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `rtc0_int_config`

Destination of comparator RTC0's interrupt, which the SAL keeps for a delayed bus-error assertion (Linux mmtimer: RTC0 is used by SAL). Layout as rtc_int_config. Never read.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59:52 | `idx` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49:21 | `base` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19:4 | `pid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `agt` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `type` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `rtc0_int_enable`

Enable for comparator RTC0; written after the compare value, cleared first on undo. Never read.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `rtc0_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `rtc_int_config`

Where the comparator interrupt of RTC 1, 2 and 3 is sent: type, target processor id, vector area and vector. The mmtimer driver writes the vector and processor id fields and leaves type, agent and base zero. The register has the same layout as the IPI message, without the send bit. A fourth comparator (RTC 0) exists; the driver comment says firmware uses it, and the header defines nothing for it.

Array of 3 registers, stride 256.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59:52 | `idx` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |  |
| 49:21 | `base` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |  |
| 19:4 | `pid` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |  |
| 3 | `agent` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |  |
| 2:0 | `type` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |  |

### Register `rtc_int_enable`

Enable for the comparator interrupt of RTC 1, 2 and 3. The mmtimer driver disables it, sets the comparator to all ones, clears the pending bit, writes the configuration, enables, and only then writes the real expiry, in that order.

Array of 3 registers, stride 256.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `enable` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |  |

### Register `event_occurred`

Pending interrupt events for the node (SHub interrupt event occurred). The kernel's interrupt acknowledge reads it, keeps the bits in the mask of the junk-bus UART, IPI and the two II interrupts, and writes that value to the alias to clear them; Linux only reads it. Bits the header names are established. SAL 5.04 reads it for the error bits (mask 0x7ef, sites 0xffa239a0 and 0xffa23fd6) and for bit 21 (site 0xffa31506), and writes bits 5 and 8 to this register itself (sites 0xffa32816 and 0xffa32996); a model should OR written bits in (inferred). Zero from reset is tolerated; the reset value is unknown (the 2.4 SHub 1 header gives INIT 0, which the SHub 2 overlay cannot inherit). Bit 21 must read 0 for the PROM's INIT handling. See interrupts.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30 | `ii_int1` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | Pending I/O interface interrupt 1. |
| 29 | `ii_int0` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | Pending I/O interface interrupt 0. |
| 28 | `ipi_int` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | Pending IPI interrupt. |
| 27 | `profile_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `rtc3_int` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | Pending RTC comparator 3 interrupt. |
| 25 | `rtc2_int` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | Pending RTC comparator 2 interrupt. |
| 24 | `rtc1_int` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | Pending RTC comparator 1 interrupt. |
| 23 | `rtc0_int` | inferred |  | SAL 5.04 PROM site 0xffa31d96 (alias write 0x800000 right after RTC0's enable is cleared) | Pending RTC comparator 0 interrupt, from the sequence and from Linux numbering comparators 1 to 3 as bits 24 to 26. Name is ours. |
| 22 | `stop_clock` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `bit21` | established |  | hwr2perl register table shub_01_mmrs.pm | L1 controller NMI event (L1_NMI_INT). The PROM INIT handling reads it (site 0xffa31506) and clears it through the alias before forwarding INIT. |
| 20 | `uart_int` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | Pending junk-bus UART interrupt. |
| 19 | `system_shutdown_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `proc3_err_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `proc2_err_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `proc1_err_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `proc0_err_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `proc3_adv_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `proc2_adv_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `proc1_adv_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `proc0_adv_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `xn_uce_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `md_uce_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `bit8` | established |  | hwr2perl register table shub_01_mmrs.pm | Processor interface uncorrectable error (PI_UCE_INT). The PROM also writes this bit to the register itself (site 0xffa32816). |
| 7 | `xn_ce_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `md_ce_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `bit5` | established |  | hwr2perl register table shub_01_mmrs.pm | Processor interface correctable error (PI_CE_INT). The PROM also writes this bit to the register itself (site 0xffa32996). |
| 4 | `ii_hw_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `bit3` | established |  | hwr2perl register table shub_01_mmrs.pm | Local block hardware error (table and 2.4 header name LB_HW_INT). The PROM writes 8 to the alias and overflow alias of another node when it clears an error before a remote access. |
| 2 | `xn_hw_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `md_hw_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `pi_hw_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `event_occurred_alias`

Clears pending events: the kernel writes the bits it wants cleared here and never reads it. That a one clears and a zero leaves a bit alone is inferred from the kernel writing back exactly the bits it read as set (interrupt acknowledge) and a single bit to clear one RTC event (the mmtimer driver). Neither the kernel nor the header says what a read returns.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30 | `ii_int1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 29 | `ii_int0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 28 | `ipi_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `profile_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `rtc3_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `rtc2_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `rtc1_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `rtc0_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `stop_clock` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `l1_nmi_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `uart_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `system_shutdown_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `proc3_err_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `proc2_err_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `proc1_err_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `proc0_err_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `proc3_adv_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `proc2_adv_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `proc1_adv_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `proc0_adv_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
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

### Register `event_overflow`

Second event word next to event_occurred; only its alias is written by the PROM.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27 | `profile_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `rtc3_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `rtc2_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `rtc1_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `rtc0_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `stop_clock` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `l1_nmi_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `uart_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `system_shutdown_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `proc3_err_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `proc2_err_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `proc1_err_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `proc0_err_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `proc3_adv_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `proc2_adv_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `proc1_adv_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `proc0_adv_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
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

### Register `event_overflow_alias`

Clear alias of event_overflow. The PROM writes 8 together with the same write to event_occurred_alias. Accepting the write is enough.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27 | `profile_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 26 | `rtc3_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `rtc2_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `rtc1_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23 | `rtc0_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22 | `stop_clock` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 21 | `l1_nmi_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `uart_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `system_shutdown_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `proc3_err_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `proc2_err_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `proc1_err_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15 | `proc0_err_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14 | `proc3_adv_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `proc2_adv_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `proc1_adv_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `proc0_adv_int` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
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

### Register `lb_reg_1002_0000`

Local block register; the label is ours (address). The 2.4 header names this offset SH_JUNK_BUS_TIME (junk bus timing: FPROM_SETUP_HOLD bits 7:0, FPROM_ENABLE 15:8, UART_SETUP_HOLD 23:16, UART_ENABLE 31:24; INIT 0x4040_4040). SAL_A writes 0x15031010 to it on each of its two entries (reason 3 and reason 0), which on those fields is flash setup/hold and enable 0x10 and UART setup/hold 0x03 and enable 0x15 (inferred). The image holds no other reference to the address, so it is never read back; a plain write-accepting register satisfies the PROM.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `uart_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23:16 | `uart_setup_hold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15:8 | `fprom_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:0 | `fprom_setup_hold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `lb_slice_rec`

Per-slice local block record, 128 bytes apart (index = slice & 3); the label is ours. The 2.4 header names these four offsets SH_JUNK_BUS_LED0 to SH_JUNK_BUS_LED3 (junk bus LED data, one byte each, mask 0xff, INIT 0), which fits the PROM saving the low byte and writing it back as its progress code (inferred); the real LED latches are junk_bus_led. SAL_B reads the running processor's entry in the lock routine and writes its low byte as a progress code, so any value is accepted; SAL_A reads it into r31 for reasons 1 and 2 and for a reason above 3, not for reason 0 (or 3). The meaning of the value is unknown.

Array of 4 registers, stride 128.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `lb_liq_ctl`

Local block LIQ control: request control in bits 4:0, reply control in bits 11:8 and three force-credit bits. The node set-up method (slot 34 of the chip-object table, site 0xffa95c20) reads it once, ORs bit 18 and writes the same value back 63 times in a row; nothing tests the value read. If each write adds one credit to the LINVV credit counter (6 bits wide in lb_credit_status in the header), 63 writes fill it; that role is inferred.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 18 | `force_linvv_credit` | established |  | SGI Linux 2.4 ia64 SN2 header, SH_LB_LIQ_CTL_FORCE_LINVV_CREDIT; SAL 5.04 PROM site 0xffa95cd6 (the constant 0x40000) | Force LINVV credit. The PROM sets it and writes the word 63 times. |
| 17 | `force_rp_credit` | established |  | SGI Linux 2.4 ia64 SN2 header, SH_LB_LIQ_CTL_FORCE_RP_CREDIT | Force reply credit. |
| 16 | `force_rq_credit` | established |  | SGI Linux 2.4 ia64 SN2 header, SH_LB_LIQ_CTL_FORCE_RQ_CREDIT | Force request credit. |
| 11:8 | `liq_rpl_ctl` | established |  | SGI Linux 2.4 ia64 SN2 header, SH_LB_LIQ_CTL_LIQ_RPL_CTL | LIQ reply control. |
| 4:0 | `liq_req_ctl` | established |  | SGI Linux 2.4 ia64 SN2 header, SH_LB_LIQ_CTL_LIQ_REQ_CTL | LIQ request control. |

### Register `lb_max_rep_credit_cnt`

Maximum number of reply credits from the crossbar. The node set-up method (site 0xffa95c20) reads it, deposits 12 into bits 4:0 and writes it back, once, after the CRB set-up.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4:0 | `max_cnt` | established |  | SGI Linux 2.4 ia64 SN2 header, SH_LB_MAX_REP_CREDIT_CNT_MAX_CNT; SAL 5.04 PROM site 0xffa95f66 (deposit of 12) | Maximum reply credits. |

### Register `lb_max_req_credit_cnt`

Maximum number of request credits from the crossbar. The node set-up method (site 0xffa95c20) reads it, deposits 12 into bits 4:0 and writes it back, once.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4:0 | `max_cnt` | established |  | SGI Linux 2.4 ia64 SN2 header, SH_LB_MAX_REQ_CREDIT_CNT_MAX_CNT; SAL 5.04 PROM site 0xffa95fa6 (deposit of 12) | Maximum request credits. |

### Register `conveyor_belt_time_out`

Local block conveyor belt time-out. The node set-up method (site 0xffa95c20) reads it last and writes it back with 0x3e8 (1000) in bits 11:0, the field the header gives.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:0 | `value` | established |  | SGI Linux 2.4 ia64 SN2 header, SH_CONVEYOR_BELT_TIME_OUT_VALUE; SAL 5.04 PROM site 0xffa96156 (deposit of 1000) | Conveyor belt time-out value. |

### Register `lb_error_detail`

Local block error detail words 1 to 5. After its forced PIO write error (see lb_reg_1005_0608) the PROM reads detail 1 (low byte 0xe9 or 0xea) and detail 2 ((value & 0x3fffffff) equal to 0x2200a0c1, the error address >> 3); either match sets bit 3 of the event mask for 0xffa30b40.  A vector read that ends in an error leaves 0xe9 in the low byte of detail 1 (a write 0xea); the PROM then writes 0 to all five and to 0x1_1007_1100, and goes on. Never read otherwise. A plain read/write register that reads 0 satisfies it.

Array of 5 registers, stride 128.

### Register `lb_error_summary`

Local block error summary. The PROM tests bit 16 only: set before a vector request means an old error (it writes the alias at +8 and the mask at 0x1_1005_0508 with 0x10000, clears the detail registers and retries); set while waiting for a reply means the reply status is not examined that pass. A model returns 0.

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

### Register `lb_reg_1005_0608`

Not a register: an unmapped offset in the local block that the PROM stores 0 to on purpose, to force a PIO write error (inferred; the error mechanism is not documented). The store must set pio_write_status bit 2 (or bit 0) of the issuing slice: the PROM then spins with no delay and no deadline until it does (established as code). The PROM later expects lb_error_detail 2 to hold 0x110050608 >> 3 in its low 30 bits, pi_error_detail_1 to hold 0x110050608 in bits 32:3, and lb_error_detail 1 to end in 0xe9 or 0xea; none is required, and zero in all three skips the error-clear lists. Runs on every slice after the node set-up barrier, unless cpuid[2] is 0xaeeeeeee8badbeef. The name is ours.

### Register `cpu_perm`

CPU MMR access permission bits: one access bit per group of nodes (header field ACCESS_BITS, all 64 bits). Bit meaning and what a cleared bit blocks are not in any source read. The SHub 1 node permission set-up (site 0xffa97960): the PROM writes the node mask (one bit per group of nodes, see prom-reset.md); for NASID 0 alone, 1; no read-back.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ext_io_perm`

External I/O MMR access permission bits: one access bit per group of nodes (header field ACCESS_BITS, all 64 bits). Bit meaning and what a cleared bit blocks are not in any source read. The SHub 1 node permission set-up (site 0xffa97960): the PROM writes 0; no read-back.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ext_ioi_access`

External I/O interrupt access permission bits: one access bit per group of nodes (header field ACCESS_BITS, all 64 bits). Bit meaning and what a cleared bit blocks are not in any source read. The SHub 1 node permission set-up (site 0xffa97960): the PROM writes the node mask (one bit per group of nodes, see prom-reset.md); for NASID 0 alone, 1; no read-back.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `rtc_ctl`

Real-time clock control; the name is ours. The PROM writes 0x100000000, then writes 0 to rtc, then writes 0x100000041, all at the SAL_B reset entry, before any read. The tick period in nanoseconds is 10 times (the period field + 1); with the PROM's write the field is 4, 50 ns, 20 MHz, which is also what SAL_FREQ_BASE for the real-time clock returns (1,000,000,000 divided by the period). The reset value never reaches the PROM. The PROM's own name table and the 2.4 header call this offset SH_GC_SRC_CTRL ('SHub Global Clock Control', mask 0x313ff3ff1, INIT 0x100000000: enable counter bit 0, max count bits 13:4, counter 25:16, toggle bit 28, source select 33:32); the 0x100000041 write is enable plus max count 4. Roles of the other bits are inferred only. If a read returned 0 the PROM would assume a 10 ns period (100 MHz); every PROM deadline is in microseconds scaled by this period, so the counter must tick at the rate the field gives.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 33:32 | `mode` | inferred |  | SAL 5.04 PROM site 0xffa96626 (read), 0xffa967e6 (set to 1) and 0xffa94d26 (written 1) | Read by an interconnect-phase routine that branches on 1, 2 and 3, and set to 1 by another. Written 1 by the reset entry. Meaning inferred only; the header calls it SOURCE_SEL. |
| 28 | `toggle_bit` | inferred |  | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_GC_SRC_CTRL_TOGGLE_BIT; shub_mmr_t.h toggle_bit field | Header field TOGGLE_BIT. The header states no role; the PROM's two writes leave it clear. |
| 25:16 | `counter` | inferred |  | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_GC_SRC_CTRL_COUNTER; shub_mmr_t.h counter field | Header field COUNTER, a 10-bit count. The header gives its position only; that the clock advances here is inferred. |
| 13:4 | `period` | inferred |  | SAL 5.04 PROM site 0xffa0da00 and the SAL runtime's chipset_rtc_period | Tick period field: the PROM and the SAL runtime both compute the period in nanoseconds as 10 times (value + 1), established read in two places; that the counter really ticks at that rate is inferred. Written 4 by the PROM. The header calls it MAX_COUNT. |
| 0 | `run` | inferred |  | SAL 5.04 PROM site 0xffa94d06 (clear), 0xffa94d26 (set), 0xffa967e6 (clear) | Clear when the PROM writes the counter to 0, set after; cleared again by an interconnect-phase routine. A run control is inferred from that order only; the header calls it ENABLE_COUNTER. |

### Register `io_perm`

I/O interface (II) MMR access permission bits: one access bit per group of nodes (header field ACCESS_BITS, all 64 bits). Bit meaning and what a cleared bit blocks are not in any source read. The SHub 1 node permission set-up (site 0xffa97960): the PROM writes the node mask (one bit per group of nodes, see prom-reset.md); for NASID 0 alone, 1; no read-back.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ioi_access`

I/O interface (II) interrupt access permission bits: one access bit per group of nodes (header field ACCESS_BITS, all 64 bits). Bit meaning and what a cleared bit blocks are not in any source read. The SHub 1 node permission set-up (site 0xffa97960): the PROM writes the node mask (one bit per group of nodes, see prom-reset.md); for NASID 0 alone, 1; no read-back.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ipi_access`

Which processors may send interprocessor interrupts to this one (header title: CPU interrupt access permission bits). The only use found is the cross-partition driver reading it as the target of a protected remote read; the driver comment says there is no special reason for that choice. So the register can be read without harm; its bit layout and write behaviour are unknown. The SHub 1 PROM writes 1 here once, as the winner of the node election in SAL_A (SAL 5.04 PROM site 0xffc4ea40); the meaning of 1 is unknown. The node set-up (site 0xffa97c7c) later writes the node mask of the permission registers here too (see prom-reset.md); the header gives INIT 0xffffffffffffffff and a 64-bit ACCESS_BITS field. The reset value stays unknown here because the SHub 2 overlay shares this register and cannot inherit a SHub 1 header value; for SHub 1 the INIT is the inferred reset.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `access_bits` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_clk_sel`

DRAM bus clock select (field MD_CLK_SEL of the header register SH_JTAG_CONFIG); the label is ours. The memory-controller set-up reads it and uses bits 1:0 as an index into a four-entry table held in flash (200, 160, 133 and 100 MHz for 0 to 3, table read). The chosen clock and the DIMM's CAS latency must be a pair the PROM supports or it prints that the memory bus speed is not supported and goes on with unusable timing values. Never written by the PROM. Must return: any value whose bits 1:0 give a supported pair; zero (200 MHz) is the simplest. In the local block by address. Linux v5.3 does not define it. The 2.4 header names this offset SH_JTAG_CONFIG (SHub JTAG configuration), whose MD_CLK_SEL field (bits 1:0, select divide frequency of DRAMCLK) is the field the PROM reads, so the label names that field, not the register. See memory-init.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 55 | `gtl_config_re` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 54:53 | `fsb_config_aux` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52 | `fsb_config_enable_bist` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51:48 | `fsb_config_output_tristate` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47:43 | `fsb_config_clock_ratio` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 42 | `fsb_config_enable_bus_parking` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41 | `fsb_config_sample_binit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 40 | `fsb_config_ioq_depth` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 39 | `jtag_mci_override` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 38:25 | `jtag_mci_target` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24:21 | `jtag_mci_reset_delay` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 20 | `wrt90_override` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19 | `wrt90_overrider` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18:5 | `wrt90_target` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4:3 | `ii_clk_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `ni_clk_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1:0 | `sel` | inferred |  | SAL 5.04 PROM site 0xffa77e20 | Clock table index: 0 for 200 MHz, 1 for 160, 2 for 133, 3 for 100. Name is ours. |

### Register `shub_id`

SHub identification (local block, inferred). The kernel reads only the revision, to switch on its SHub 1.1 workarounds when it is 2 or lower, and in the fallback for an old PROM the nodes-per-bit field, which it reports as the region size. SHub 2's counterpart is not named in the header. The SHub 1 PROM also writes it (SAL 5.04 PROM site 0xffa95a30, reached from 0xffa5f84c): it reads the word, replaces bits 42:32 with the node id, bits 45:44 with a size code and bits 52:48 with a nodes-per-bit code, and writes the word back; the other bits are stored as read, so they may be read only. After the write the three fields must read back as written. The first read, at main start, needs any node id in bits 42:32. The header gives MASK 0x011f37ffffffffff; its INIT has bits 31:0 clear (revision 0), sharing mode 3 and nodes-per-bit 16. The header also names bit 0 FORCE1, bits 11:1 MANUFACTURER, 27:12 PART_NUMBER and bit 56 NI_PORT; the SHub 1 PROM does not read or write those. The PROM takes the part number from node offset 0x1_0000_0000, not from here, and accepts any revision (2 or lower takes one constant, above 2 another). See prom-reset.md.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 56 | `ni_port` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 52:48 | `nodes_per_bit` | established |  | Linux v5.3 SAL header (position); SAL 5.04 PROM site 0xffa95a30 (written with 1, 2, 4, 8 or 16) | Nodes per bit (the kernel's name for the region size). The positions come from macros in the SAL header; the role is the kernel's use of the value as the region size in its old-PROM fallback. |
| 45:44 | `size_code` | inferred |  | SAL 5.04 PROM site 0xffa95a30 | Written with 0, 1, 2 or 3 by thresholds 31, 63 and 127 on an argument (bits 10:9 masked, then halved); the PROM reads it in memory-presence code. The SGI 2.4 header names these bits SHARING_MODE, the coherency domain size; that the PROM's argument is a domain size is inferred. Name is ours. |
| 42:32 | `nasid` | inferred |  | SAL 5.04 PROM site 0xffa0dcf0 (read) and 0xffa95a30 (write) | Node id. Every read in the PROM forms global-window addresses from it, so the node's own global window at this id must decode to the node. The PROM replaces it once, later in boot; it must read back as written. Name is ours. Linux does not define this field (it takes the node id from firmware): the position and the PROM's replacement are what the code does, the meaning is inferred. |
| 31:28 | `revision` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | Chip revision. The kernel treats 2 or lower as SHub 1.1. |
| 27:12 | `part_number` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11:1 | `manufacturer` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `force1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `shubs_present`

Present-SHub vector words 0 to 3 in the processor interface block: the same values as md_dqlp_dir_presvec, written third in each group. Never read back. Header title: Shubs 0 - 63 Present, used for invalidate generation; header INIT 0xffffffffffffffff (macro only, no power-on claim).

Array of 4 registers, stride 128.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `present` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `vec_data`

Data word of a vector request message. The PROM stores the value to write before arming SH_VEC_PARMS for a write request (a read request stores nothing here; see SH_VEC_RDDATA). Not read back. Used only for a record that has a route (a remote node); the local node is reached through its own global window instead.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `vec_parms`

Vector request parameters and the start/busy handshake. TYPE bit 0 (0 read, 1 write), NI_PORT bit 1, ADDRESS bits 34:3 (the register offset bits 34:3), PIO_ID bits 45:35, START bit 62, BUSY bit 63 (header). The PROM first polls bit 63 until clear (at most 1024 reads), then writes (hops - 1) * 2 | offset AND 0x7fffffff8 | 0x40000e4000000000 for a read (PIO_ID 0x1c8) or | 0x400003d800000001 for a write (PIO_ID 0x7b); START (bit 62) launches the message. The PROM never reads BUSY again after the write; completion is read from SH_VEC_STATUS.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `busy` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `start` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45:35 | `pio_id` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:3 | `address` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `ni_port` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `type` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `vec_route`

Route of a vector request: the 16-nibble route word shifted down 4 bits (the first nibble goes to SH_VEC_PARMS NI_PORT instead). When the record has no remaining hops the PROM stores 0xf00000000 (a 0xf in nibble 8). Not read back.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `route` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `vec_rddata`

Data of a vector reply. Read once, after SH_VEC_STATUS shows a valid reply for a read request, and stored as the result. Before arming a read request the PROM also stores 0xdeadbeefdeadbeef here (a PROM write; the register is listed read-only because that is how the header treats it, whether the hardware accepts the store is unknown).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `vec_status`

Vector reply status. TYPE bits 2:0, ADDRESS bits 34:3, PIO_ID bits 45:35, SOURCE bits 59:46 (header), OVERRUN bit 62, STATUS_VALID bit 63. The PROM writes 0 before each request and reads it: bit 63 already set at that point makes the request fail with -1. After the request it polls (100 microseconds apart, at most 1024 times) until bit 63 is set. The reply is a success only when OVERRUN is clear, TYPE is 0 for a read or 1 for a write, PIO_ID is 0x1c8 (read) or 0x7b (write) and ADDRESS equals the request address bits; OVERRUN gives -2, TYPE 4, 5 or 6 give -4, -5, -6, anything else -3. Writing 0 must clear bit 63.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `status_valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 62 | `overrun` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59:46 | `source` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 45:35 | `pio_id` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 34:3 | `address` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2:0 | `type` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ptc`

Purge translation cache message, SHub 1 (header SH1_PTC_0 and SH1_PTC_1). To purge a virtual address range on every processor of a node the kernel writes the two registers of that node's global window back to back with interrupts and interruption collection off, the first with a type bit, the page-size exponent, the region id and a start bit, the second with the virtual address and a start bit; both stores are in one atomic assembly sequence. It does this once per page of the range, after taking a global lock, for every node that has the mm's processors, except the local node which uses the processor's own global purge instruction instead. Entry 0 is the control word and entry 1 the address word. After a batch of nodes it waits on the PIO write status.

Array of 2 registers, stride 128.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `start` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | Start. Set in the first write; entry 1 has its own start bit at the same position. |
| 31:8 | `rid` | established |  | hwr2perl register table shub_01_mmrs.pm | Region identifier and region number of entry 0: the kernel passes the mm's context shifted left by three, ORed with the region number. Entry 1 has no such field: it carries the virtual address in bits 60:12 (word PTC_1 of devices/shub/registers-extra.toml). |
| 7:2 | `ps` | inferred |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | Page size as a power of two. The field is six bits wide only by inference: the kernel passes a value below 64 and the next field starts at bit 8. |
| 0 | `type_bit` | inferred |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | Header title: type. The kernel always writes 1; no other value is known. |

### Register `ptc_parms`

Purge translation cache parameters, next to SH1_PTC_0 and SH1_PTC_1. The PROM writes a value built from a value it read and the constant 0x23c34600 (used when bit 31 of a call result is set) and reads it back; the header splits the word into PTC_TO_WRAP (bits 23:0, time-out period) and PTC_TO_VAL (bits 35:24, time-out valid); what the PROM's value means is not decoded. Neither the PROM nor the runtime stores to ptc itself.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 35:24 | `ptc_to_val` | inferred |  | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_PTC_PARMS_PTC_TO_VAL | Header field PTC_TO_VAL, described as time-out valid. Name and position are the header's; the meaning is inferred. |
| 23:0 | `ptc_to_wrap` | inferred |  | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) SH_PTC_PARMS_PTC_TO_WRAP | Header field PTC_TO_WRAP, the time-out period. Name and position are the header's; the PROM's use is not decoded. |

### Register `int_cmpa`

Compare value of RTC0 (55 bits). Never read. Whether a value already below the counter fires is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 54:0 | `real_time_cmpa` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `int_cmp`

Compare values for RTC comparators 1, 2 and 3 (header names SH_INT_CMPB, SH_INT_CMPC, SH_INT_CMPD; the header titles them 'RTC compare value for processor B, C, D'). The interrupt fires when the clock reaches the value. The comparator for RTC 0 would sit 0x80 below these and is not defined in the header (unknown).

Array of 3 registers, stride 128.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 54:0 | `compare` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |  |

### Register `rtc`

Real-time clock: a 55-bit counter, read by the kernel as its clock source (clock source rating 450, mask 55 bits) and for microsecond delays, because the CPU cycle counters are not synchronised across processors. The frequency is not in a register; the kernel asks firmware for it. The driver comment says the clock registers sit alone on a 64 KiB page, which is what lets user space map it read-only. The SHub 1 PROM (SAL 5.04) writes 0 to it at the SAL_B reset entry (0xffa94d20) and again to a node's counter in the interconnect phase, then reads it on every delay and timeout, so it must advance. Its tick period comes from rtc_ctl (SHub 1: 10 ns times the field plus one, 50 ns after the PROM's own write). See prom-reset.md. The 2.4 SHub 1 header gives INIT 0 (inferred reset for SHub 1); the reset stays unknown here because the SHub 2 overlay shares this register and cannot inherit it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 54:0 | `counter` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |  |

### Register `scratch1`

SH_SCRATCH1: 64-bit scratch word, per node, that the firmware uses for the node election and for per-node state bits. Reset 0 is the header's INIT (the early election needs a zero word, inferred); the header gives no fields. Hardware sets no bit: every bit is stored by firmware. Early election (0xffc4e970): each processor stores slice + 1 to the alias, reads this register and wins when the value equals slice + 1 exactly; 0xffc4e730 repeats the exact compare, so bits 39 to 41 must still be clear then. Read-modify-write bits (all other bits kept): 41 (0xffa0b0f0, local, only when no other processor position is flagged), 39 (0xffa0aee0, global window), 40 (0xffa4eb40, global window). The discovery path reaches the register through the vector engine at its literal address, never the alias: 0xffa5d2a0 polls it until it reads 0 or bit 39 or 41 is set (any other value is polled every 10000 microseconds for up to 300000000 microseconds, 300 s, or until the console interrupt check fires, then forced to 0x20000000000), returns at once when bits 55:54 are nonzero, then stores the word with bit 39 set and bits 55:54 replaced by the NI port-probe result; 0xffa1a6d0 test-and-sets bit 56 under a firmware lock. The node set-up method 0xffacc6e0 sets bits 57 and 40. The error and park paths (0xffaf5c80, 0xffc4e030) OR in bits 41 and 39. Bits 20, 23, 25 and 33 of 0x2_0290_0000 are written by no SHub 1 site in the image. Bit 58 and the field at 30:23 appear only in the twin routine for the other chip type (0xffa60a70 at 0x4_0901_d0080).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 57 | `bit57` | inferred |  | SAL 5.04 PROM site 0xffacc6e0 (node-object method 5, writes bits 57 and 40 through method 46) | Set by the node set-up method; no reader found. Firmware state. |
| 56 | `bit56` | inferred |  | SAL 5.04 PROM site 0xffa1a6d0 (test-and-set under a firmware lock) | One-time claim flag set by 0xffa1a6d0; firmware state. |
| 55:54 | `port_probe` | inferred |  | SAL 5.04 PROM site 0xffa5d2a0 (clears then stores the two-bit result of 0xffa5d6a0; nonzero ends the poll at once) | Result of probing NI ports 0 and 1 (bit i is port i); stored once, by firmware. |
| 41 | `bit41` | inferred |  | SAL 5.04 PROM sites 0xffa0b0f0 (set), 0xffa5d2a0 (the poll stops on it) | Set by the last processor of the node during start-up when no other position is flagged; firmware state. |
| 40 | `bit40` | inferred |  | SAL 5.04 PROM sites 0xffa4eb40 (set), 0xffa5e0b0 (tested: stores the NASID from bits 42:32 of its argument when set, 0xffff when clear) | Firmware state; role inferred from the reader. |
| 39 | `node_claimed` | inferred |  | SAL 5.04 PROM sites 0xffa0aee0 (set), 0xffa5d2a0 (set with the poll), 0xffa5e0b0 (tested: record flag 0x10000) | Set when the node is claimed during discovery; firmware state. The name is ours. |

### Register `scratch1_alias`

SH_SCRATCH1_ALIAS: the header gives the address and no description, and Linux v5.3 has no name. Established: the first stage stores slice + 1 here and then reads SH_SCRATCH1 expecting exactly that value, so the alias cannot be write-one-to-clear (a clear of a zero word would never read back equal). Inferred, from that single use: the store lands in the SH_SCRATCH1 word (either as a plain store or as an OR; a lone processor cannot tell them apart). Unknown: whether a second writer is blocked or OR-merged. A model keeps both addresses on one 64-bit cell; reads of the alias are never issued by the PROM.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `scratch1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `lb_l1_state`

L1 link state word in the local block; the name is ours. The header calls this offset SH_SCRATCH2 (one 64-bit field, MASK all ones, INIT 0); its alias SH_SCRATCH2_ALIAS is at +8 (0x1101d0108). SAL_A's election winner sets bits 41:39 to 7 by read-modify-write, keeping the other bits. The node-object builder's UART step (slot 69, site 0xffa937b0) starts the L1 console UART only if bits 41:39 read 7, so the first pass requires the read-back; plain storage satisfies it. Other bits are used by the L1 transport and are not decoded here. The PROM's node-object builder (site 0xffa8b5d0, run for the local node by main, slot 95 and slot 81) tests bits 41:39 for 7 and, if so, clears them, saves bits 49:42 from the register, rewrites bits 49:42 incremented modulo 256, then clears bit 63; so the second run finds 0 in bits 41:39.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41:39 | `link` | inferred |  | SAL 5.04 PROM site 0xffc4e7a0 (write 7); site 0xffa937b0 (slot 69, read and test for 7) | Written 7 by SAL_A's election winner; the slot-69 UART step requires 7 on the first pass. Meaning inferred; name is ours. |

### Register `lb_lock2`

Second firmware lock pair, release side. The header names this offset SH_SCRATCH3, a one-bit scratch register (mask 0x1, INIT 0) with its alias at 0x188 (lb_lock2_status); the lock use is the PROM's, and our name stays for that role. The methods of the chip object take it around read-modify-writes of fw_word_1540 by the same routines that take lb_lock (site 0xffa0ed30 on this node, 0xffa0ee90 on another): poll lb_lock2_status, do the work, write 0 here. On this node a status that does not read 0 within 1,000,000 microseconds makes the PROM write 0 here and keep polling; the other-node form gives up after its deadline and returns -9 without writing. Whether a read of the status takes the lock in hardware is unknown; a plain register pair where the status always reads 0 satisfies every access read. Linux v5.3 does not define the lock; the behaviour is as observed at the access and the meaning is inferred.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `scratch3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `lb_lock2_status`

Second firmware lock status. The header names this offset SH_SCRATCH3_ALIAS and gives no description; the other-node routine tests bit 0 only, which is the one bit of SH_SCRATCH3. The lock use is the PROM's and our name stays for that role. This-node polls proceed when the whole 64-bit value reads 0 (the same routine as lb_lock_status). The other-node routine, reading it through the node-object read, proceeds when bit 0 reads 0 and ignores the other bits, so a model must keep bit 0 at 0 when the lock is free. A status that never reads 0 times out after 1,000,000 microseconds (forced release on this node, error -9 on another). A read side effect is unknown. Linux v5.3 does not define the lock; the meaning is inferred.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `scratch3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `lb_lock`

Firmware lock pair, release side. The header names this offset SH_SCRATCH4, a one-bit scratch register (mask 0x1, INIT 0) with its alias at 0x208 (lb_lock_status); the lock use is the PROM's, and our name stays for that role. The PROM takes the lock by polling lb_lock_status until it reads 0, does a read-modify-write of cpu_bits, then writes 0 here. If the status does not read 0 within 1,000,000 microseconds it writes 0 here and polls again. Whether a read of lb_lock_status takes the lock in hardware is unknown; a plain register pair where the status always reads 0 satisfies every access read. The same lock guards the field setter of fw_debug_word (site 0xffa974d0). Linux v5.3 does not define the lock; the PROM behaviour above is as observed at the access and the meaning is inferred.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `scratch4` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `lb_lock_status`

Firmware lock status. The header names this offset SH_SCRATCH4_ALIAS and gives no description, so what a read does is unknown; the lock use is the PROM's and our name stays for that role. The bit it tests is the one bit of SH_SCRATCH4. The PROM polls it with a short delay until it reads 0; any non-zero value keeps it waiting until the 1,000,000 microsecond deadline, then it writes 0 to lb_lock and keeps polling, so a status that never reads 0 hangs the PROM. A read side effect is unknown. Linux v5.3 does not define the lock; the PROM behaviour above is as observed at the access and the meaning is inferred.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `scratch4` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `crb_message_control`

SHub 1 coherent request buffer message control: coherence and speculation enables, mismatch checks and the invalidate-acknowledge (IVACK) throttle. A SAL_B routine sets bit 24 of pi_reg_2001_0100, reads this register, ORs in 0x3b03f7 when the SHub ID revision (bits 31:28 of shub_id) is above 2 and 0x3f1 otherwise, writes it, then writes the saved value back with bit 24 cleared; 0x3f1 sets bits 0 and 9:4, and the 0x3b0000 half of the other value sets bits 21, 20, 19, 17 and 16, which the 2.4 header lists as reserved (the PROM table names fields the header lacks: SYSTEM_FLUSH_DURATION, SYSTEM_FLUSH_INTERVAL, ENABLE_PIPE_SNOOP_ERRORS; their positions are not decoded). SAL_A's error path and the SAL_B self-test failure tail (0xffaf5f20) store 0x1_0001_0000_0000 here with a plain 64-bit store, and 0xffa9fc70 (die routine, a claimed node's table walk, PROM flash) writes it through the node write routine (prom-reset.md): the value clears bits 11:0 (system coherence included) and sets IVACK stall count 1 and throttle control 1. Nothing in the header makes a bit of this register reset the node (inferred).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:48 | `ivack_throttle_control` | established |  | SGI Linux 2.4 ia64 SN2 header | IVACK throttling limit and timer control. |
| 47:32 | `ivack_stall_count` | established |  | SGI Linux 2.4 ia64 SN2 header | IVACK stall counter. |
| 23:16 | `fun` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15:13 | `revision` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `enable_pipe_snoop_errors` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `enable_ivack_consolidation` | established |  | SGI Linux 2.4 ia64 SN2 header | Enable IVACK reply consolidation. |
| 10 | `suppress_bogus_writes` | established |  | SGI Linux 2.4 ia64 SN2 header | Ignore residual write data. |
| 9 | `wrb_attribute_mismatch_xb_enable` | established |  | SGI Linux 2.4 ia64 SN2 header | Enable the crossbar write request buffer mismatch check. |
| 8 | `rrb_attribute_mismatch_xb_enable` | established |  | SGI Linux 2.4 ia64 SN2 header | Enable the crossbar read request buffer mismatch check. |
| 7 | `irb_attribute_mismatch_fsb_enable` | established |  | SGI Linux 2.4 ia64 SN2 header | Enable the front-side-bus interrupt request buffer mismatch check. |
| 6 | `wrb_attribute_mismatch_fsb_enable` | established |  | SGI Linux 2.4 ia64 SN2 header | Enable the front-side-bus write request buffer mismatch check. |
| 5 | `rrb_attribute_mismatch_fsb_enable` | established |  | SGI Linux 2.4 ia64 SN2 header | Enable the front-side-bus read request buffer attribute mismatch check. |
| 4 | `message_color_enable` | established |  | SGI Linux 2.4 ia64 SN2 header | Enable colour message processing. |
| 3 | `message_color` | established |  | SGI Linux 2.4 ia64 SN2 header | Colour of the message. |
| 2 | `remote_speculative_message_enable` | established |  | SGI Linux 2.4 ia64 SN2 header | Speculative read requests to remote memory enabled. |
| 1 | `local_speculative_message_enable` | established |  | SGI Linux 2.4 ia64 SN2 header | Speculative read requests to local memory enabled. |
| 0 | `system_coherence_enable` | established |  | SGI Linux 2.4 ia64 SN2 header, SH_CRB_MESSAGE_CONTROL_SYSTEM_COHERENCE_ENABLE | System coherence enabled. |

### Register `crb_nack_limit`

Coherent request buffer NACK limit: a 12-bit count limit, a 4-bit frequency for the priority count and an enable in bit 63. The node set-up method (slot 34 of the chip-object table, site 0xffa95c20) reads it (site 0xffa95fcc) and writes it back (0xffa9601c) with bit 63 cleared and bits 15:0 set to 0xffff: a 0xfff limit and a 0xf frequency, enable off.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `enable` | established |  | SGI Linux 2.4 ia64 SN2 header | Enable NACK limit detection. |
| 15:12 | `pri_freq` | established |  | SGI Linux 2.4 ia64 SN2 header | Frequency at which the priority count is incremented. |
| 11:0 | `limit` | established |  | SGI Linux 2.4 ia64 SN2 header | NACK count limit. |

### Register `crb_timeout_prescale`

Coherent request buffer timeout prescale: one 32-bit scaling factor in bits 31:0. The node set-up method (site 0xffa95c20) reads it (site 0xffa9608c) and rewrites bits 31:0 (store site 0xffa960cc, a mix4.l keeping bits 63:32): 0x23c34600 (600,000,000) unless the environment attribute NoTimeouts is found, in which case 0. The attribute lookup call is site 0xffa9605c.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `scaling_factor` | established |  | SGI Linux 2.4 ia64 SN2 header | CRB timeout prescale factor. |

### Register `crb_timeout_skid`

Coherent request buffer timeout skid limit: a 6-bit skid in bits 5:0 and a reset-skid-counter bit in bit 63. A routine reached through a table that also writes pi_cam_control reads this register and writes it back with bit 63 set. The node set-up method (site 0xffa95c20) (read 0xffa95d4c, write 0xffa95dcc) also clears bits 63 and 62, sets bits 11:8 and deposits 2 into bits 5:0; the 2.4 header's mask 0x800000000000003f has no bits 11:8 or 62, so those writes are outside the header's layout.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `reset_skid_count` | established |  | SGI Linux 2.4 ia64 SN2 header | Reset the skid counter. |
| 62 | `increment_icc` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11 | `prb_timeout_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 10 | `irb_timeout_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `wrb_timeout_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `rrb_timeout_enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `skid` | established |  | SGI Linux 2.4 ia64 SN2 header | CRB timeout skid. |

### Register `pi_reg_2001_0100`

FSB system agent configuration (SH_FSB_SYSTEM_AGENT_CONFIG in the SGI 2.4 SN2 header at Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5 and in the PROM's name table; the key is our earlier label). SAL_A reads it, ORs in bit 24 (serialize_fsb_en) and writes the result back, so every other bit keeps the value it read (decoded from the bundles: ld8, movl of the bit 24 constant, or, st8). The PROM sets bit 24 around the NASID change in 0xffa976e0 and around writes to 0x120000000. Any reset value is tolerated; bit 24 must be settable and read back as written.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 45:32 | `binit_event_enables` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `bit24` | established |  | SGI 2.4 SN2 header shub_mmr_t.h (serialize_fsb_en); SAL 5.04 PROM sites 0xffc4e816 and 0xffa97796 | serialize_fsb_en. Set by SAL_A; set before and cleared after the SHUB_ID write and the writes to 0x120000000 in 0xffa976e0. The name and position are the header's; what the bit does to the bus is not stated (a model needs only the read-back). |
| 23 | `tdot` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 18 | `enable_split_firmware_remap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 17 | `bit17` | established |  | SGI 2.4 SN2 header shub_mmr_t.h (xtpr_trans_rsp); SAL 5.04 PROM site 0xffaeb2bc (set) and 0xffaeb2e0 (tested on another node) | xtpr_trans_rsp, the header's name. Set by a local SAL_B routine and tested across nodes; the PROM's use of it is not decoded. |
| 16 | `io_trans_rsp` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15:8 | `inta_rsp_data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `short_hang_en` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6 | `bnr_throttling_en` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `binit_assert_en` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `berr_sampling_en` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `bit3` | established |  | SGI 2.4 SN2 header shub_mmr_t.h (berr_assert_en); SAL 5.04 PROM site 0xffa318b6 (set), 0xffa31d56 (clear), 0xffa31ab6 (read) | berr_assert_en, the header's name. Set, cleared and tested by the PROM's bus error assertion routines (read-modify-write). |
| 0 | `rcnt_scnt_en` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `fsb_vga_remap`

FSB VGA address space remap, next to pi_reg_2001_0100 in the FSB block. One PROM routine (0xffaeb1f0, called from the SAL shadow copy routine 0xfface570, after the copy) reads it, clears bits 60:49, ORs in bits 35:24 of the masked block A word at offset 0x28 moved to bit 49 (zero on the stock path, inferred), writes it back, then sets bit 17 of pi_reg_2001_0100. The read value is used only as the base of that write; nothing tests it and nothing reads the register again. Any value is tolerated; a plain write-accepting 64-bit register passes. The PROM's field 60:49 lies inside the header's reserved bits 61:49.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `vga_remapping_enabled` | established |  | SGI 2.4 SN2 header (vga_remapping_enabled) | VGA remapping enabled. Kept by the PROM's read-modify-write. |
| 60:49 | `firmware_remap_offset` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 48:38 | `nid` | established |  | SGI 2.4 SN2 header (nid) | VGA remap node id. |
| 37:36 | `asid` | established |  | SGI 2.4 SN2 header (asid) | VGA remap address space id. |
| 35:17 | `offset` | established |  | SGI 2.4 SN2 header (offset) | VGA remap node offset. |

### Register `pi_slice_present`

Per-slice flags in the processor interface; the name is ours. The local-master arbitration reads it for slices 0 and 1 other than the running one and tests bit slice; a set bit makes the PROM count that processor present and wait for it (up to 5,000,000 microseconds). On a one-processor node the bit for every other slice must read 0. The meaning (processor present) is inferred from that use. Later CPU-enumeration callers of the same word read bits 0 and 1 (first processor of slices 0 and 1) and bits 4 and 5 (second processor); the own-slice bit they expect was not traced, so a model should set it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5:4 | `present2` | inferred |  | node-bringup.md review: CPU-enumeration callers of 0xffa115e0 | Second processor of slice 0 and 1, read by the CPU enumeration callers; inferred, not re-read here. The SHub 1 IST table and 2.4 header mark bits 5:4 reserved. Name is ours. |
| 2 | `cpus_ready` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1:0 | `present` | inferred |  | SAL 5.04 PROM site 0xffa115ac | Bit n set means the first processor of slice n is present (inferred from use); the local-master arbitration tests only slices 0 and 1. Name is ours. |

### Register `pi_afi_error_mask`

PI AFI error mask (SH_PI_AFI_ERROR_MASK, valid bits 34:21). The header gives INIT as all valid bits set and describes each bit as masking detection of its source, so a set bit masks. The PROM writes it twice from lists, both at the node own NASID in the global window with an 8-byte store and no read-back: early in main (chip-object method 0xffa236f0) the same value as pi_error_mask, then from main_three (0xffa23600, called from 0xffae3160) the same value as pi_error_mask. The default lists are chosen by the environment variable AttrCheck: absent gives the first value, present the second. Bits outside the valid mask have no register bit.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 34 | `msg_len` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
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
| 8 | `fsb_shub_ce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_cam_control`

Control of CRB CAM access (header title; processor interface, inferred). The only use is a SHub 1.1 workaround: on a chip of revision 2 or lower the kernel writes 0x8000000000000010 here on every timer tick, through the address of its own node. What the value does is unknown. The SHub 1 PROM (SAL 5.04) also writes it, from two routines reached through tables (site 0xffa24510 and 0xffa245f0, order not located): the low 7 bits of an argument with bit 63 set, plus bit 8 (and bit 9 when bit 5 of the argument is set) in the first, and with bits 9:8 clear in the second; the second then reads pi_reg_2006_0100, pi_reg_2006_0180 and pi_reg_2006_0200. Meaning of the fields is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `start` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 9 | `rrb_rd_xfer_clear` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `cam_write` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 6:0 | `cam_indx` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_crbp_error_mask`

PI CRBP error mask (SH_PI_CRBP_ERROR_MASK, valid bits 20:0). The header gives INIT as all valid bits set and describes each bit as masking detection of its source, so a set bit masks. The PROM writes it twice from lists, both at the node own NASID in the global window with an 8-byte store and no read-back: early in main (chip-object method 0xffa236f0) the same value as pi_error_mask (no bit of it is in the valid range), then from main_three (0xffa23600, called from 0xffae3160) the same value as pi_error_mask (no bit of it is in the valid range). The default lists are chosen by the environment variable AttrCheck: absent gives the first value, present the second. Bits outside the valid mask have no register bit.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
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

### Register `pi_error_mask`

PI error mask (header name SH_PI_ERROR_MASK, valid bits 34:0). The header gives INIT as all valid bits set and describes each bit as masking detection of its source, so a set bit masks. The PROM writes it twice from lists, both at the node own NASID in the global window with an 8-byte store and no read-back: early in main (chip-object method 0xffa236f0) 0x1_8320_0000 (0x1_8020_0000 with AttrCheck), then from main_three (0xffa23600, called from 0xffae3160) 0x8320_0000 (0x8020_0000 with AttrCheck), which unmasks bad_snoop (bit 32); 0x8320_0000 is livelock, addr_access, req_format and hung_bus. The default lists are chosen by the environment variable AttrCheck: absent gives the first value, present the second. Bits outside the valid mask have no register bit.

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

### Register `pi_afi_first_error`

PI AFI first error (SH_PI_AFI_FIRST_ERROR, valid bits 34:21 and 8:7, INIT 0). The PROM writes it from the same lists as the PI error masks: 0x6_7cdf_ffff (0x6_7fdf_ffff with AttrCheck) early in main, 0x7_7cdf_ffff (0x7_7fdf_ffff with AttrCheck) from main_three, and the same constants as the block summary aliases in the event-clear lists (0xffbdc1d8 and the following). Written in the global window, 8-byte store, never read back by these routines. What a write does is not stated by the header; the PROM uses it like the write-one-to-clear aliases, so bit 32 (bad_snoop) in the later value clears a recorded first error (inferred).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 34 | `msg_len` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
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
| 8 | `fsb_shub_ce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `fsb_shub_uce` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_reg_2006_0100`

Processor interface register, unnamed; the name is ours. Read once, with pi_reg_2006_0180 and pi_reg_2006_0200, right after the second pi_cam_control write; the value is stored for a later report. Any value is tolerated (inferred; the consumer was not traced).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `cam_addr_val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47:0 | `cam_addr` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_reg_2006_0180`

Processor interface register, unnamed; the name is ours. See pi_reg_2006_0100.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `cam_lpra` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_reg_2006_0200`

Processor interface register, unnamed; the name is ours. See pi_reg_2006_0100.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `cam_rd_data_val` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49:32 | `cam_lpra` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `cam_state_rd_pend` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `cam_to` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `cam_state` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_crbp_first_error`

PI CRBP first error (SH_PI_CRBP_FIRST_ERROR, valid bits 20:0, INIT 0). The PROM writes it from the same lists as the PI error masks: 0x6_7cdf_ffff (0x6_7fdf_ffff with AttrCheck) early in main, 0x7_7cdf_ffff (0x7_7fdf_ffff with AttrCheck) from main_three, and the same constants as the block summary aliases in the event-clear lists (0xffbdc1d8 and the following). Written in the global window, 8-byte store, never read back by these routines. What a write does is not stated by the header; the PROM uses it like the write-one-to-clear aliases, so bit 32 (bad_snoop) in the later value clears a recorded first error (inferred).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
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

### Register `pi_error_detail_1`

Processor interface error detail 1. The PROM reads it once, after the forced PIO write error: (value & 0x1_ffff_fff8) equal to 0x1_1005_0608 sets bit 0 of the event mask handed to the error-clear routine 0xffa30b40; nothing else in the value is tested. Field layout unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `status` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pio_write_status`

PIO write status, one per processor slice (header: PIO write status for CPU 0 and 1; processor interface, inferred). The kernel's memory-mapped-I/O write barrier spins until the pending write count shows idle. The kernel stores the address of the instance for its slice (the slice is the processor's position within the node) in its per-processor data. The reset value stays unknown: the 2.4 header's INIT is 0x8000_0000_0000_0000 (WRITES_OK set, pending count 0), but the kernel waits for the count to read all ones on SHub 1 (PIO_WRITE_STATUS_IDLE), and nothing held says which an idle SHub 1 returns; a read of an idle chip would settle it.

Array of 2 registers, stride 128.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `writes_ok` | established |  | SGI Linux 2.4 ia64 SN2 header (Linux/MIPS tree, commit 8ef7d46c94d5) SH_PIO_WRITE_STATUS_0 | No pending writes or errors (header INIT 0x8000000000000000). The PROM tests neither this bit nor the count at the first poll. |
| 61:56 | `pending_write_count` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | Count of PIO writes still in flight. On SHub 1 the kernel treats all ones as idle (see PIO_WRITE_STATUS_IDLE); the header gives no reason. |
| 49:3 | `write_error_address` | established |  | SGI Linux 2.4 ia64 SN2 header (Linux/MIPS tree, commit 8ef7d46c94d5) SH_PIO_WRITE_STATUS_0 | Address associated with the error response. The PROM does not read it. |
| 2 | `write_error` | established |  | SGI Linux 2.4 ia64 SN2 header (Linux/MIPS tree, commit 8ef7d46c94d5) SH_PIO_WRITE_STATUS_0 | An error response was detected for a PIO write. The PROM provokes it with a store to 0x1_1005_0608 and spins until this bit or multi_write_error is set. |
| 1 | `write_deadlock` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | A deadlock response was detected for a PIO write. |
| 0 | `multi_write_error` | established |  | SGI Linux 2.4 ia64 SN2 header (Linux/MIPS tree, commit 8ef7d46c94d5) SH_PIO_WRITE_STATUS_0 | More than one PIO write error occurred. The PROM self test accepts it in place of write_error. |

### Register `pio_write_status_alias`

Alias of the PIO write status. The header names only the instance for slice 0. The deadlock recovery assembly adds 8 to whichever status address it was given, so the alias for slice 1 is inferred. Writing 7 clears the deadlock, write error and multiple write error bits (assembly comment); the header names only bit 1 (deadlock), so which of bits 0 and 2 is which is unknown. The kernel does this on SHub 1 and reads the alias instead on SHub 2.

Array of 2 registers, stride 128.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `writes_ok` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61:56 | `pending_write_count` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49:3 | `write_error_address` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `write_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `write_deadlock` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `multi_write_error` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni_llp_stat`

Port 0 at this offset, port 1 is the next register block, 0x2000 higher (SH_NI1_*). Network interface link state. The PROM reads it once per port in its link probe and compares the low nibble with 9, nothing else. 9 is taken as link up (inferred from the use: the probe then checks the link credit words and reports success). Any other value is a link that is not up; no PROM code separates a link that is down from a port with no cable. The INIT of zero is a not-up value, so a node with no NUMAlink cable keeps the hardware path.

Array of 2 registers, stride 8192.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3:0 | `link_reset_state` | established |  | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_NI0_LLP_STAT (mask 0xf); the SHub 1 PROM name table agrees (records 81 to 105 and 261 to 281); SAL 5.04 PROM slot 55 (0xffa5d850) and its probe 0xffa5cf40 | Status of LLP link (header). The PROM tests the value 9 only. |

### Register `ni_llp_reset`

Port 0 at this offset, port 1 is the next register block, 0x2000 higher (SH_NI1_*). Writing issues a reset to the network interface; the header says bits generate pulses. The PROM writes 1 (link reset) to each port whose probe says not up, up to three times with delays of 100, 200 and 400 microseconds. A write must not make link_reset_state read 9. Never read.

Array of 2 registers, stride 8192.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `warm` | established |  | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_NI0_LLP_RESET (mask 0x3); the SHub 1 PROM name table agrees (records 81 to 105 and 261 to 281); SAL 5.04 PROM slot 55 (0xffa5d850) and its probe 0xffa5cf40 | Send warm reset, a pulse (header). Never written by the PROM in this routine. |
| 0 | `link` | established |  | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_NI0_LLP_RESET (mask 0x3); the SHub 1 PROM name table agrees (records 81 to 105 and 261 to 281); SAL 5.04 PROM slot 55 (0xffa5d850) and its probe 0xffa5cf40 | Send link reset, a pulse (header). Written 1 by the PROM. |

### Register `ni_llp_reset_en`

Port 0 at this offset, port 1 is the next register block, 0x2000 higher (SH_NI1_*). The header calls it control of LLP warm reset propagation: bit 0 allows a warm reset received on the link to reset the SHub. The partition-fence routine writes 0 to the port of every link whose neighbour is absent or outside the node's partition, and 1 to the rest, once per boot, in port order, and never reads the register back. The port-fill method reads it only for a record whose SH_SCRATCH1 bit 40 is set, and keeps the complement of bit 0 as a per-port flag; that read is not on a lone node's path. A lone node needs one bit of storage that resets to 1 and reads back what was written. Whether a 0 stops the LLP warm reset (and nothing else) is inferred from the header text; the register does not touch the link state or LLP_RESET.

Array of 2 registers, stride 8192.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `ok` | established |  | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_NI0_LLP_RESET_EN (mask 0x1; NI1 at 0x150002010); SAL 5.04 PROM write 0xffa0e650 from the fence method 0xffa60410 (slot 62), called by intcon_pttn_erect_reset_fences 0xffa51200 at 0xffa5167c; read by the port-fill method 0xffa5e0b0 only when SH_SCRATCH1 bit 40 is set | Allow LLP warm reset to reset SHUB (header). The PROM writes 0 (fenced port) or 1 (port kept inside the partition). |

### Register `ni_llp_chan_mode`

Port 0 at this offset, port 1 is the next register block, 0x2000 higher (SH_NI1_*). Signalling mode of the LLP channel. The PROM reads it once per port and tests bit 0 (32-bit phits): clear selects test-control mode 3 and the link-retry loop, set selects mode 0 and no loop. The INIT of zero takes the loop. Never written.

Array of 2 registers, stride 8192.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `enable_clkquad` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3 | `enable_rmt_ft_upd` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 2 | `enable_tuning` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 1 | `ac_encode` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `bitmode32` | established |  | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_NI0_LLP_CHAN_MODE (mask 0x1f); the SHub 1 PROM name table agrees (records 81 to 105 and 261 to 281); SAL 5.04 PROM slot 55 (0xffa5d850) and its probe 0xffa5cf40 | Enables 32-bit (plus sideband) channel phits (header). The PROM branches on it. |

### Register `ni_llp_config`

Port 0 at this offset, port 1 is the next register block, 0x2000 higher (SH_NI1_*). LLP and channel configuration. The PROM reads it and writes it straight back with MAXBURST set to 400; no other bit changes and the value read is never tested, so a plain read/write register satisfies it. This is the read that stops a model at 0x1_5000_0020.

Array of 2 registers, stride 8192.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37:26 | `ftu_time` | established |  | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_NI0_LLP_CONFIG (mask 0x3fffffffff); the SHub 1 PROM name table agrees (records 81 to 105 and 261 to 281); SAL 5.04 PROM slot 55 (0xffa5d850) and its probe 0xffa5cf40 | Header field; kept. |
| 25:20 | `nulltimeout` | established |  | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_NI0_LLP_CONFIG (mask 0x3fffffffff); the SHub 1 PROM name table agrees (records 81 to 105 and 261 to 281); SAL 5.04 PROM slot 55 (0xffa5d850) and its probe 0xffa5cf40 | Header field; kept. |
| 19:10 | `maxretry` | established |  | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_NI0_LLP_CONFIG (mask 0x3fffffffff); the SHub 1 PROM name table agrees (records 81 to 105 and 261 to 281); SAL 5.04 PROM slot 55 (0xffa5d850) and its probe 0xffa5cf40 | Header field; kept. |
| 9:0 | `maxburst` | established |  | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_NI0_LLP_CONFIG (mask 0x3fffffffff); the SHub 1 PROM name table agrees (records 81 to 105 and 261 to 281); SAL 5.04 PROM slot 55 (0xffa5d850) and its probe 0xffa5cf40 | The PROM replaces this field with 400 (0x190). |

### Register `ni_llp_test_ctl`

Port 0 at this offset, port 1 is the next register block, 0x2000 higher (SH_NI1_*). LLP test control. The PROM reads it, clears bits 41:40 when a link retry is needed, and finally writes bits 41:40 to the mode chosen from chan_mode.bitmode32 (3 when that bit is clear, which is the INIT). Bits 41:40 are the header field SEND_TEST_MODE; why the PROM sets 3 on a link with no test running is unknown. A plain read/write register satisfies it.

Array of 2 registers, stride 8192.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 62 | `cberror` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 61 | `captured` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 60 | `fakesnerror` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59 | `sendsnerror` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 58 | `sendcberror` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 57 | `capturecbonly` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 56 | `armcapture` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 55:54 | `noise_mode` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 53:52 | `lfsr_mode` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 49:44 | `wire_sel` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 41:40 | `send_test_mode` | established |  | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_NI0_LLP_TEST_CTL (mask 0x7ff3f3ffffffffff); the SHub 1 PROM name table agrees (records 81 to 105 and 261 to 281); SAL 5.04 PROM slot 55 (0xffa5d850) and its probe 0xffa5cf40 | Enables continuous send of data (header name). The PROM sets it to 3 or 0 by chan_mode.bitmode32. |
| 39:0 | `pattern` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni_llp_err`

Port 0 at this offset, port 1 is the next register block, 0x2000 higher (SH_NI1_*). LLP error status. The PROM reads it; if bit 27 (the power_OK loss trap) is set it writes the word back with that bit clear and reads again; a bit still set makes the probe return 0 and the port counts as not ready. A model returns 0 and the probe goes on to the link state.

Array of 2 registers, stride 8192.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 52 | `wire_overflow` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51:28 | `wire_cnt` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27 | `power_not_ok` | established |  | SGI 2.4 SN2 header (Linux/MIPS tree, linux-2.4 branch, commit 8ef7d46c94d5) names the offset SH_NI0_LLP_ERR (mask 0x1fffffffffffff); the SHub 1 PROM name table agrees (records 81 to 105 and 261 to 281); SAL 5.04 PROM slot 55 (0xffa5d850) and its probe 0xffa5cf40 | Detects and traps a loss of power_OK (header). The PROM clears it by writing the word back with the bit clear. |
| 26 | `squash` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 25 | `rcv_link_reset` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `retry_timeout` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 23:16 | `retry_count` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15:8 | `rx_cb_err_count` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:0 | `rx_sn_err_count` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni0_link_flow`

Link flow words 0 to 3 of NI port 0. The PROM reads them only when ni_llp_stat reads 9 (and the CPU is not the simulator id), each up to 128 times until bits 22:16 (the dynamic vc0 credit, header CREDIT_VC0_DYN) are non-zero, and returns link-down if 128 reads do not. Not reached when the link state is not 9.

Array of 4 registers, stride 16.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30:24 | `credit_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:16 | `credit_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:8 | `credit_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `debit_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `debit_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni1_link_flow`

Link flow words 0 to 3 of NI port 1. The PROM reads them only when ni_llp_stat reads 9 (and the CPU is not the simulator id), each up to 128 times until bits 22:16 (the dynamic vc0 credit, header CREDIT_VC0_DYN) are non-zero, and returns link-down if 128 reads do not. Not reached when the link state is not 9.

Array of 4 registers, stride 16.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30:24 | `credit_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 22:16 | `credit_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 14:8 | `credit_test` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7 | `debit_force_cred` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5:0 | `debit_withhold` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `iilb_local_table`

Local routing table of the I/O-interface side local block: 128 doublewords, indexed by the low 7 bits of the destination NASID. Fields: DIR0 bits 3:0 (direction for the next chip), V0 bit 4, NI_SEL0 bit 5, VALID bit 63 (header). The PROM writes entry i as a direction nibble taken from its route table (0xf means no route) with bit 63 set for entry 0, for the entry equal to the node's own NASID modulo 128 and for any entry whose nibble is not 0xf; the tables written to IILB, PI and MD also carry a second direction in bits 13:8 (bit 13 = 0x20 when the second port has a route), which the header mask does not include. Plain storage for the PROM: it writes every entry and reads one back only when the record is flagged for read-and-compare (not the lone-node path). Entry contents for NASID 0 alone are unknown (they come from the PROM route calculation, which is not traced).

Array of 128 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `ni_sel0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `v0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `dir0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `iilb_global_table`

Global routing table of the I/O-interface side local block: 16 doublewords, same entry layout as iilb_local_table, indexed by the high NASID bits (the PROM loops 0 to 15). Written with the same rule as the local table. Plain storage for the PROM.

Array of 16 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `ni_sel0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `v0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `dir0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `iilb_over_ride_table`

Route override entry of the I/O-interface side local block; bit 63 is ENABLE (header), and when set the entry bypasses the local and global tables. The header INIT is 0x8000000000000000 (enabled). The PROM writes 0 to disable it, once per walk after the tables. Plain storage.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `ni_sel0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `v0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `dir0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_local_table`

Local routing table of the processor interface: 128 doublewords, indexed by the low 7 bits of the destination NASID. Fields: DIR0 bits 3:0 (direction for the next chip), V0 bit 4, NI_SEL0 bit 5, VALID bit 63 (header). The PROM writes entry i as a direction nibble taken from its route table (0xf means no route) with bit 63 set for entry 0, for the entry equal to the node's own NASID modulo 128 and for any entry whose nibble is not 0xf; the tables written to IILB, PI and MD also carry a second direction in bits 13:8 (bit 13 = 0x20 when the second port has a route), which the header mask does not include. Plain storage for the PROM: it writes every entry and reads one back only when the record is flagged for read-and-compare (not the lone-node path). Entry contents for NASID 0 alone are unknown (they come from the PROM route calculation, which is not traced).

Array of 128 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `ni_sel1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `v1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11:8 | `dir1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `ni_sel0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `v0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `dir0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_global_table`

Global routing table of the processor interface: 16 doublewords, same entry layout as pi_local_table, indexed by the high NASID bits (the PROM loops 0 to 15). Written with the same rule as the local table. Plain storage for the PROM.

Array of 16 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `ni_sel1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `v1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11:8 | `dir1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `ni_sel0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `v0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `dir0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `pi_over_ride_table`

Route override entry of the processor interface; bit 63 is ENABLE (header), and when set the entry bypasses the local and global tables. The header INIT is 0x8000000000000000 (enabled). The PROM writes 0 to disable it, once per walk after the tables. Plain storage.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `ni_sel1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `v1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11:8 | `dir1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `ni_sel0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `v0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `dir0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni0_local_table`

Local routing table of network interface port 0: 128 doublewords, indexed by the low 7 bits of the destination NASID. Fields: DIR0 bits 3:0 (direction for the next chip), V0 bit 4, NI_SEL0 bit 5, VALID bit 63 (header). The PROM writes entry i as a direction nibble taken from its route table (0xf means no route) with bit 63 set for entry 0, for the entry equal to the node's own NASID modulo 128 and for any entry whose nibble is not 0xf; the tables written to IILB, PI and MD also carry a second direction in bits 13:8 (bit 13 = 0x20 when the second port has a route), which the header mask does not include. Plain storage for the PROM: it writes every entry and reads one back only when the record is flagged for read-and-compare (not the lone-node path). Entry contents for NASID 0 alone are unknown (they come from the PROM route calculation, which is not traced).

Array of 128 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `v0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `dir0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni0_global_table`

Global routing table of network interface port 0: 16 doublewords, same entry layout as ni0_local_table, indexed by the high NASID bits (the PROM loops 0 to 15). Written with the same rule as the local table. Plain storage for the PROM.

Array of 16 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `v0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `dir0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni0_over_ride_table`

Route override entry of network interface port 0; bit 63 is ENABLE (header), and when set the entry bypasses the local and global tables. The header INIT is 0x8000000000000000 (enabled). The PROM writes 0 to disable it, once per walk after the tables. Plain storage.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `v0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `dir0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni1_local_table`

Local routing table of network interface port 1: 128 doublewords, indexed by the low 7 bits of the destination NASID. Fields: DIR0 bits 3:0 (direction for the next chip), V0 bit 4, NI_SEL0 bit 5, VALID bit 63 (header). The PROM writes entry i as a direction nibble taken from its route table (0xf means no route) with bit 63 set for entry 0, for the entry equal to the node's own NASID modulo 128 and for any entry whose nibble is not 0xf; the tables written to IILB, PI and MD also carry a second direction in bits 13:8 (bit 13 = 0x20 when the second port has a route), which the header mask does not include. Plain storage for the PROM: it writes every entry and reads one back only when the record is flagged for read-and-compare (not the lone-node path). Entry contents for NASID 0 alone are unknown (they come from the PROM route calculation, which is not traced).

Array of 128 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `v0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `dir0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni1_global_table`

Global routing table of network interface port 1: 16 doublewords, same entry layout as ni1_local_table, indexed by the high NASID bits (the PROM loops 0 to 15). Written with the same rule as the local table. Plain storage for the PROM.

Array of 16 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `v0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `dir0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `ni1_over_ride_table`

Route override entry of network interface port 1; bit 63 is ENABLE (header), and when set the entry bypasses the local and global tables. The header INIT is 0x8000000000000000 (enabled). The PROM writes 0 to disable it, once per walk after the tables. Plain storage.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `v0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `dir0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_local_table`

Local routing table of the memory and directory unit: 128 doublewords, indexed by the low 7 bits of the destination NASID. Fields: DIR0 bits 3:0 (direction for the next chip), V0 bit 4, NI_SEL0 bit 5, VALID bit 63 (header). The PROM writes entry i as a direction nibble taken from its route table (0xf means no route) with bit 63 set for entry 0, for the entry equal to the node's own NASID modulo 128 and for any entry whose nibble is not 0xf; the tables written to IILB, PI and MD also carry a second direction in bits 13:8 (bit 13 = 0x20 when the second port has a route), which the header mask does not include. Plain storage for the PROM: it writes every entry and reads one back only when the record is flagged for read-and-compare (not the lone-node path). Entry contents for NASID 0 alone are unknown (they come from the PROM route calculation, which is not traced).

Array of 128 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `ni_sel1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `v1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11:8 | `dir1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `ni_sel0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `v0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `dir0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_global_table`

Global routing table of the memory and directory unit: 16 doublewords, same entry layout as md_local_table, indexed by the high NASID bits (the PROM loops 0 to 15). Written with the same rule as the local table. Plain storage for the PROM.

Array of 16 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `ni_sel1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `v1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11:8 | `dir1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `ni_sel0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `v0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `dir0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `md_over_ride_table`

Route override entry of the memory and directory unit; bit 63 is ENABLE (header), and when set the entry bypasses the local and global tables. The header INIT is 0x8000000000000000 (enabled). The PROM writes 0 to disable it, once per walk after the tables. Plain storage.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 13 | `ni_sel1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 12 | `v1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11:8 | `dir1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 5 | `ni_sel0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 4 | `v0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `dir0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni_vcswitch_flow`

NI port 0 at this offset, port 1 is 0x200 higher (SH_XNNI1_*; the PROM addresses it as base + port * 0x200). Virtual-channel switch control of the crossbar-to-NI path: bit 0 NI_VCFIFO_DATELINE_SWITCH, bit 8 PI_VCFIFO_SWITCH, bit 16 MD_VCFIFO_SWITCH, bit 24 IILB_VCFIFO_SWITCH (each swaps VC0/2 with VC1/3), bits 34:32 sync-bypass and async-fifo controls (header). 0xffa5c900 reads it and writes it back with bit 24 inverted, runs the neighbour loop, and inverts it again (on a lone node the loop does nothing, so the register ends where it began). Slot 59 reads it and ORs 0x100 (0x101 when the port record has flag 0x20 set). A plain read/write register satisfies both.

Array of 2 registers, stride 512.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 34 | `async_fifoes` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 33 | `disable_sync_bypass_out` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 32 | `disable_sync_bypass_in` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 24 | `iilb_vcfifo_switch` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 16 | `md_vcfifo_switch` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 8 | `pi_vcfifo_switch` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 0 | `ni_vcfifo_dateline_switch` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni_fifo02_flow`

NI port 0 at this offset, port 1 is 0x200 higher (SH_XNNI1_*, PROM-confirmed for DEAD_FLOW at 0x1_5003_05f0). FIFO 0/2 flow limits of the crossbar-to-NI path (vc limit, dynamic and captured counters; a zero limit disables the check, header). The PROM reads it and writes it back ANDed with 0xfffffffff0fffff0, which clears the limit fields (and the vc counters shown in the same nibbles). A plain read/write register satisfies it.

Array of 2 registers, stride 512.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 43:40 | `count_vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:32 | `count_vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27:24 | `count_vc2_limit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19:16 | `count_vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11:8 | `count_vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `count_vc0_limit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni_fifo13_flow`

NI port 0 at this offset, port 1 is 0x200 higher (SH_XNNI1_*, PROM-confirmed for DEAD_FLOW at 0x1_5003_05f0). FIFO 1/3 flow limits of the crossbar-to-NI path (vc limit, dynamic and captured counters; a zero limit disables the check, header). The PROM reads it and writes it back ANDed with 0xfffffffff0fffff0, which clears the limit fields (and the vc counters shown in the same nibbles). A plain read/write register satisfies it.

Array of 2 registers, stride 512.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 43:40 | `count_vc3_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:32 | `count_vc3_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27:24 | `count_vc3_limit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19:16 | `count_vc1_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11:8 | `count_vc1_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `count_vc1_limit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni_ni_flow`

NI port 0 at this offset, port 1 is 0x200 higher (SH_XNNI1_*, PROM-confirmed for DEAD_FLOW at 0x1_5003_05f0). NI flow limits of the crossbar-to-NI path (vc limit, dynamic and captured counters; a zero limit disables the check, header). The PROM reads it and writes it back ANDed with 0xfff0fff0fff0fff0, which clears the limit fields (and the vc counters shown in the same nibbles). A plain read/write register satisfies it. Only touched when the environment variable NoTimeouts is set.

Array of 2 registers, stride 512.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:60 | `vc3_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59:56 | `vc3_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51:48 | `vc3_limit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47:44 | `vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43:40 | `vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:32 | `vc2_limit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31:28 | `vc1_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27:24 | `vc1_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19:16 | `vc1_limit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15:12 | `vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11:8 | `vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `vc0_limit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni_dead_flow`

NI port 0 at this offset, port 1 is 0x200 higher (SH_XNNI1_*, PROM-confirmed for DEAD_FLOW at 0x1_5003_05f0). dead-lock flow limits of the crossbar-to-NI path (vc limit, dynamic and captured counters; a zero limit disables the check, header). The PROM reads it and writes it back ANDed with 0xfff0fff0fff0fff0, which clears the limit fields (and the vc counters shown in the same nibbles). A plain read/write register satisfies it.

Array of 2 registers, stride 512.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:60 | `vc3_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 59:56 | `vc3_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 51:48 | `vc3_limit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 47:44 | `vc2_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 43:40 | `vc2_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 35:32 | `vc2_limit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 31:28 | `vc1_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 27:24 | `vc1_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 19:16 | `vc1_limit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 15:12 | `vc0_cap` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 11:8 | `vc0_dyn` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 3:0 | `vc0_limit` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xnni_inject_age`

NI port 0 at this offset, port 1 is 0x200 higher. Age value stamped on outgoing packets: REQUEST_INJECT bits 7:0, REPLY_INJECT bits 15:8 (header). Slot 59 reads it and writes it back with bits 15:8 set to 0xc0 (value AND 0xffffffffffff00ff OR 0xc000), only when the node has no NUMAlink 4 router entry (count 0), which is the case for a lone node. A plain read/write register satisfies it.

Array of 2 registers, stride 512.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:8 | `reply_inject` | established |  | hwr2perl register table shub_01_mmrs.pm |  |
| 7:0 | `request_inject` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_iilb_lb_cmp_exp_data1`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_iilb_lb_cmp_enable0`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_iilb_lb_cmp_enable1`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_iilb_ii_cmp_exp_data0`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_iilb_ii_cmp_exp_data1`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_iilb_ii_cmp_enable0`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_iilb_ii_cmp_enable1`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_iilb_md_cmp_exp_data0`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_iilb_md_cmp_exp_data1`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_iilb_md_cmp_enable0`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_iilb_md_cmp_enable1`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_iilb_pi_cmp_exp_data0`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_iilb_pi_cmp_exp_data1`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_iilb_pi_cmp_enable0`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_iilb_pi_cmp_enable1`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_iilb_ni0_cmp_exp_data0`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_iilb_ni0_cmp_exp_data1`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_iilb_ni0_cmp_enable0`

A debug-compare word of the node crossbar, in the block the PROM also uses for plain storage (0x1500 to 0x1560). The PROM writes 0 to it twice from a routine in the SAL_B image; no reader was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_iilb_ni0_cmp_enable1`

A debug-compare word of the node crossbar, in the block the PROM also uses for plain storage (0x1500 to 0x1560). The PROM writes 0 to it twice from a routine in the SAL_B image; no reader was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_iilb_ni1_cmp_exp_data0`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_iilb_ni1_cmp_enable0`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_iilb_ni1_cmp_enable1`

A debug-compare word of the node crossbar. The PROM writes 0 to it twice per node (first and last of the five lists), as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_pi_iilb_cmp_exp_data0`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_pi_iilb_cmp_exp_data1`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_pi_iilb_cmp_enable0`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_pi_iilb_cmp_enable1`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_pi_ni0_cmp_exp_data0`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_pi_ni0_cmp_enable0`

A debug-compare word of the node crossbar that the PROM uses as plain storage. Zeroed once per node, then read back by an error-record routine: 15a0 as a test-and-set flag word (bits 0x20, 0x40, 0x80, 0x100, 0x400), 1360 as a write-if-zero word and 1370 as an OR-accumulating word. A model must return what was written, all 64 bits. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_pi_ni0_cmp_enable1`

A debug-compare word of the node crossbar that the PROM uses as plain storage. Zeroed once per node, then read back by an error-record routine: 15a0 as a test-and-set flag word (bits 0x20, 0x40, 0x80, 0x100, 0x400), 1360 as a write-if-zero word and 1370 as an OR-accumulating word. A model must return what was written, all 64 bits. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_pi_sic_cmp_exp_hdr0`

A debug-compare word of the node crossbar, in the block the PROM also uses for plain storage (0x1500 to 0x1560). The PROM writes 0 to it twice from a routine in the SAL_B image; no reader was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_pi_sic_cmp_exp_hdr1`

A debug-compare word of the node crossbar that the PROM uses as plain storage: storage the PROM zeroes once per node; no reader was found. A model must return what was written, all 64 bits. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_pi_sic_cmp_hdr_enable0`

A debug-compare word of the node crossbar, in the block the PROM also uses for plain storage (0x1500 to 0x1560). The PROM writes 0 to it twice from a routine in the SAL_B image; no reader was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_pi_sic_cmp_hdr_enable1`

A debug-compare word of the node crossbar that the PROM uses as plain storage: storage the PROM zeroes once per node; no reader was found. A model must return what was written, all 64 bits. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `cpu_hist`

Progress history of processor slice n (n = cr.lid bits 26:23, 0 to 3), 16 bytes apart; the name is ours. Every progress code is written as: read the word, shift it left 8, put the code in the low byte, write it back. The code is never read for a decision; any reset value is tolerated and the register must return what was last written. SAL_A also reads slice 1 and slice 3 words (0x150031510, 0x150031530) and copies them, ORed with 0x60, to LED registers. The block is the network interface's by address; the PROM uses it as plain storage (inferred). The SGI 2.4 SN2 header names this offset SH_XN_MD_IILB_CMP_EXP_DATA0 at 0x1_5003_1500, SH_XN_MD_IILB_CMP_EXP_DATA1 at 1510, SH_XN_MD_IILB_CMP_ENABLE0 at 1520 and SH_XN_MD_IILB_CMP_ENABLE1 at 1530: a 64-bit debug-compare register of the node crossbar (header text: 'MD compare ... input expected data' and 'enable'; reset 0, all 64 bits implemented). The PROM uses it as plain storage (inferred from its use; a model must keep all 64 bits). Whether a non-zero compare value or enable arms a hardware debug trigger is unknown.

Array of 4 registers, stride 16.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `value` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `fw_word_1540`

Firmware flag word; the name is ours. SAL_A's election winner writes 0 to it, and a later routine writes 0 to it on another node through the node-object write (site 0xffa5d48c). No read exists on the direct-call reset path. The method tables reached through the chip object hold methods that treat it as a set of flags indexed by a bit number: claim bit n (wait until it reads clear, set it, with an optional deadline in microseconds; returns -1 on timeout), test bit n, and clear bit n, each as a read-modify-write under the lock pair lb_lock2 and lb_lock2_status, on this node (site 0xffa0efd0, 0xffa0f580) or through the global window of another (site 0xffa0f1a0, 0xffa0f3a0, 0xffa0f430, 0xffa0f650). That the flags are claims is inferred from the sequence; which bit numbers callers use was not traced, and whether any of these methods runs before the console start is unknown. The word must read back what was written. The SGI 2.4 SN2 header names this offset SH_XN_MD_NI0_CMP_EXP_DATA0: a 64-bit debug-compare register of the node crossbar (header text: 'MD compare ... input expected data' and 'enable'; reset 0, all 64 bits implemented). The PROM uses it as plain storage (inferred from its use; a model must keep all 64 bits). Whether a non-zero compare value or enable arms a hardware debug trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `cpu_bits`

Firmware per-processor state word; the name is ours. The winner of the SAL_A election zeroes it. Bits the PROM uses: 21 + slice (tested in 0xffa1d430, set in the SAL_B reset entry), 26 + slice (set by the local-master arbitration, polled until the other present processors have set theirs), 30 + slice and bit 34 (a second barrier), 35 + slice (set in the SAL_B reset entry), and a 3-bit count at bit 47 (even slice) or bit 50 (odd slice) that each present slice publishes from a PAL call and the master waits for as that many ready bits among 29:26 (inferred). Bits are set and cleared by read-modify-write under the lock pair lb_lock and lb_lock_status. The SAL_A error path clears bits 29:26. The meanings are inferred from use; the word must read back what was written. The SGI 2.4 SN2 header names this offset SH_XN_MD_NI0_CMP_EXP_DATA1: a 64-bit debug-compare register of the node crossbar (header text: 'MD compare ... input expected data' and 'enable'; reset 0, all 64 bits implemented). The PROM uses it as plain storage (inferred from its use; a model must keep all 64 bits). Whether a non-zero compare value or enable arms a hardware debug trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `fw_debug_word`

Firmware debug-switch word; the name is ours. SAL_A's election winner zeroes it; the PROM later stores the L1's reply to request 0x0001 and tests bits of it (bit 11 selects the single-node route, bit 14 skips I/O initialisation). A field setter (site 0xffa974d0, call sites 0xffa1a51c and 0xffa1a58c, both with a width of 16) replaces a bit field of it with a 16-bit value under the lb_lock and lb_lock_status lock: take the lock, read the word, clear the field, OR in the value, write, release. Plain storage. The SGI 2.4 SN2 header names this offset SH_XN_MD_NI0_CMP_ENABLE0: a 64-bit debug-compare register of the node crossbar (header text: 'MD compare ... input expected data' and 'enable'; reset 0, all 64 bits implemented). The PROM uses it as plain storage (inferred from its use; a model must keep all 64 bits). Whether a non-zero compare value or enable arms a hardware debug trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_md_ni0_cmp_enable1`

A debug-compare word of the node crossbar that the PROM uses as plain storage: storage the PROM loads, stores and zeroes; the values it keeps are not decoded. A model must return what was written, all 64 bits. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_md_ni1_cmp_exp_data0`

A debug-compare word of the node crossbar that the PROM uses as plain storage: storage the PROM uses as a counter, loading it and storing the value plus one. A model must return what was written, all 64 bits. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_md_ni1_cmp_exp_data1`

A debug-compare word of the node crossbar that the PROM uses as plain storage: storage the PROM sets to 0xff00000000 and reads back per slice. A model must return what was written, all 64 bits. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_md_ni1_cmp_enable0`

A debug-compare word of the node crossbar that the PROM uses as plain storage. Zeroed once per node, then read back by an error-record routine: 15a0 as a test-and-set flag word (bits 0x20, 0x40, 0x80, 0x100, 0x400), 1360 as a write-if-zero word and 1370 as an OR-accumulating word. A model must return what was written, all 64 bits. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_md_ni1_cmp_enable1`

A debug-compare word of the node crossbar, in the block the PROM also uses for plain storage (0x1500 to 0x1560). The PROM writes 0 to it twice from a routine in the SAL_B image; no reader was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_md_sic_cmp_exp_hdr0`

A debug-compare word of the node crossbar, in the block the PROM also uses for plain storage (0x1500 to 0x1560). The PROM writes 0 to it twice from a routine in the SAL_B image; no reader was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_md_sic_cmp_hdr_enable0`

A debug-compare word of the node crossbar that the PROM uses as plain storage: storage the PROM sets to 0xff00000000 and reads back per slice. A model must return what was written, all 64 bits. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `enable` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_md_sic_cmp_data0`

A debug-compare word of the node crossbar that the PROM uses as plain storage: a word the PROM only reads, through the global window of a NASID it is given; the value is not decoded. A model must return what was written, all 64 bits. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_md_sic_cmp_data1`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_md_sic_cmp_data2`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_md_sic_cmp_data3`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_md_sic_cmp_data_enable0`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_enable0` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_md_sic_cmp_data_enable1`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_enable1` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_md_sic_cmp_data_enable2`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_enable2` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `xn_md_sic_cmp_data_enable3`

A debug-compare word of the node crossbar. The PROM writes 0 to it once per node, as an 8-byte store through the global window, in the lists it zeroes after 15a0, 1360 and 1370. No read-back was found. Whether a non-zero value arms a hardware compare trigger is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `data_enable3` | established |  | hwr2perl register table shub_01_mmrs.pm |  |

### Register `junk_bus_led`

Junk bus LED registers, one per processor slice (header SH1_REAL_JUNK_BUS_LED0 to 3, 64 KiB apart). The kernel keeps an 8-bit LED state per processor and stores it with a 16-bit write at LED0 plus slice times 64 KiB: bit 0 is the heartbeat, toggled twice a second from the timer interrupt, bit 1 an activity flag. The junk bus also holds the UART whose interrupt is event_occurred bit 20.

Array of 4 registers, stride 65536.

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `1_1_MAX_REVISION` | 0x2 | established | Linux v5.3 SGI SN2 platform MMR header (GPL): kernel use | Revision field value at or below which the kernel enables its SHub 1.1 workarounds. |
| `IPI_BASE_VALUE` | 0xfee | established | Linux v5.3 SGI SN2 platform MMR header (GPL): kernel use | Constant the kernel puts in the base field of every IPI message: 0xfee in units of the field (2 MiB, from bit 21), which is 0x1_fdc0_0000 as an address (0xfee << 21; inferred arithmetic). It is not the 0xfee00000 of the kernel's generic interrupt base constant: that equivalence does not follow from the field position. Used with the vector in the idx field. |
| `PIO_WRITE_STATUS_ALIAS_CLEAR` | 0x7 | established | Linux v5.3 SGI SN2 platform MMR header (GPL): kernel use | Value the kernel's TLB-purge deadlock recovery writes to the alias on SHub 1 to clear the deadlock, write error and multiple write error bits (assembly comment). |
| `PIO_WRITE_STATUS_IDLE` | 0x3f00000000000000 | established | Linux v5.3 SGI SN2 platform MMR header (GPL): kernel use | What the kernel waits for the masked pending-write count to equal on SHub 1: all six bits set, not zero. The kernel comment points at a defect number for this behaviour; the defect text is not in the sources read. The SHub 2 overlay sets zero. |
| `PI_CAM_WAR_VALUE` | 0x8000000000000010 | established | Linux v5.3 SGI SN2 platform MMR header (GPL): kernel use | Value the kernel writes to the PI CAM control register from every timer tick on a SHub 1 of revision 2 or lower. Meaning not stated by the sources. |
| `RTC_CONFIG_MASK` | 0xff3ffffffefffff | established | Linux v5.3 SGI SN2 platform MMR header (GPL): kernel use | Valid bits of an RTC interrupt configuration register (header SH_RTC1_INT_CONFIG_MASK): bits 59:52 and 49:0 except bit 20. |
| `RTC_ENABLE_MASK` | 0x1 | established | Linux v5.3 SGI SN2 platform MMR header (GPL): kernel use | Valid bits of an RTC interrupt enable register. |
| `RTC_MASK` | 0x7fffffffffffff | established | Linux v5.3 SGI SN2 platform MMR header (GPL): kernel use | Valid bits of the real-time clock and of each comparator: 55 bits. The mmtimer driver reports 55 as the clock width. |
