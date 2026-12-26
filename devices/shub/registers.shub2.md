<!-- generated from devices/shub/registers.shub2.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 59f0f420e5988dc20e6ac3b15de66f10d8fa29c516843cf0938c3d75f38f0b49 -->

# SHub 2 registers outside the I/O interface, differences from SHub 1

SHub 2 offsets the SGI Linux ia64 platform header defines (SH2_ names) cite it; the rest are read from the SHub 2 PROM and cite no published source. Registers the header defines only for SHub 1 are removed; for those, SHub 2's address is not in the sources read (unknown). Field layouts not patched here are the SHub 1 ones: the header gives one set of field macros for both chips. Registers added from the SHub 2 firmware (grade and site named on each) give the 32-bit offset in the local window; add 0x2_0000_0000 for the address the firmware uses.

Unit `shub2`, macro prefix `SHUB2`.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `mmrbist_err` | 0x80 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name SH2_MMRBIST_ERR), routine 0xff47b270 (write 0 at site 0xff47b4fc), routine 0xff4809e0 (read at site 0xff480b1c, extract of bits 34:0; bit 36 test at site 0xff480c66) |
| `mem_error_summary` | 0xb8 | r | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name SH2_MEM_ERROR_SUMMARY, 39 named fields in 45 entries), routine 0xff4809e0 (read at site 0xff480d6c, offset 0xb8) |
| `mem_error_summary_alias` | 0xc0 | w | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name SH2_MEM_ERROR_SUMMARY_ALIAS), routine 0xff47b270 (write of all ones at site 0xff47b61c), routine 0xff47b7a0 (write of 0x80_0000_0000 at site 0xff47bb1c) |
| `x_dimm_cfg` | 0x10000 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) stores at sites 0xff483400 (X), 0xff483520 (Y), 0xff483640 (JNR) |
| `y_dimm_cfg` | 0x10008 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) store at site 0xff483520, read at site 0xff482d60 |
| `jnr_dimm_cfg` | 0x10010 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) store at site 0xff483640 |
| `x_odt_cfg` | 0x10018 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) store at site 0xff48548c (value read from Y_ODT_CFG at site 0xff48536c, bits 23:20 set) |
| `x_cfg` | 0x10020 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) store at site 0xff4839a0, read-modify-writes at sites 0xff48c38c, 0xff48c4ac, 0xff48c6ec |
| `x_dqct_cfg` | 0x10028 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) store at site 0xff483760 (value 0x254215 in bits 24:0, upper bits preserved) |
| `x_refresh_control` | 0x10030 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) store at site 0xff4863c0 |
| `y_odt_cfg` | 0x10048 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) read at site 0xff48536c, store at site 0xff4855ac |
| `y_cfg` | 0x10050 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) read at site 0xff482f9c, store at site 0xff483abc |
| `y_dqct_cfg` | 0x10058 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) read at site 0xff482e80, store at site 0xff483880 |
| `y_refresh_control` | 0x10060 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) reads at sites 0xff485c40 and 0xff4864dc |
| `mem_red_black` | 0x10078 | w | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) store at site 0xff4841f0 (value 0x4e20_0400) |
| `misc_mem_cfg` | 0x10080 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) stores at sites 0xff4814bc and 0xff48176c (read-modify-write), 0xff483e90 (value 0x0fc4_0000_000c_4c4c) |
| `pio_rq_crd_ctl` | 0x100d8 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff674726 (write of 2), routine 0xff48b420 (read-modify-write) |
| `pi_md_rq_crd_ctl` | 0x100e0 | w | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) store at site 0xff484f6c (value 0xc) |
| `pi_md_rp_crd_ctl` | 0x100e8 | w | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) store at site 0xff484e50 (value 0x4) |
| `xn_md_rq_crd_ctl` | 0x100f0 | w | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) store at site 0xff484d30 (value 0xb) |
| `xn_md_rp_crd_ctl` | 0x100f8 | w | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) store at site 0xff484c10 (value 0x3) |
| `mmrbist_base` | 0x20080 | w | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name SH2_MMRBIST_BASE, field DWORD_ADDR 49:3), routine 0xff47b270 (write at site 0xff47b3dc, first of the four stores of a command), builder 0xff485620 |
| `mmrbist_ctl` | 0x20088 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name, field names and ranges), routine 0xff47b270 (command word 0xff47b626 to 0xff47b680, write 0xff47b77c), routine 0xff47b7a0 (poll mask 0xff47b896, value 0xff47b8a6, compare 0xff47b980, deadline 0xff47b81c and 0xff47b990, timeout status 0xff47b9bc), routine 0xff47bb70 (bit 41 test 0xff47bd96), caller 0xff47727c (bit 41 test 0xff4773b6), early path sites 0xff41cc66 (write of 0x110_0000_0010) and 0xff41ce96 (test of bit 40) |
| `dir_config_dqlp` | 0x30000 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff481280 (sites 0xff4813a0 read, 0xff4818d6 deposit), routine 0xff486c40 (site 0xff487100), routine 0xff482c60 (sites 0xff4848b0, 0xff4849d0) |
| `dir_presvec_dqlp` | 0x30100 | w | 64 | 4 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4886c0 (group loop at 0xff488f00, store call 0xff488fec), store of the word that also goes to NODE_PRESENT_TABLE |
| `dir_locvec_dqlp` | 0x30200 | w | 64 | 8 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) loop of eight stores in routine 0xff482c60 (site 0xff483c80), value 0xffff_ffff_ffff_ffff |
| `dir_privec_dqlp` | 0x30300 | w | 64 | 8 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4891c0 (site 0xff4892bc) |
| `dir_timer_dqlp` | 0x30400 | w | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) store at site 0xff483fb0 (value 0x1000) |
| `amo_cfg_0` | 0x34800 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff482c60 (sites 0xff484310 (read), 0xff484380 (or of 0xc), then stores at 0xff484430, 0xff484550, 0xff484670 and the next) |
| `x_bist_h` | 0x38000 | w | 64 | 4 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47bf60 (site 0xff47c0ac) |
| `x_bist_l` | 0x38010 | w | 64 | 4 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47bf60 (site 0xff47c1cc) |
| `x_bist_err_h` | 0x38020 | r | 64 | 4 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47d260 (read at site 0xff47d66c) |
| `x_bist_err_l` | 0x38030 | r | 64 | 4 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47d260 (read at site 0xff47db6c) |
| `y_bist_h` | 0x38800 | w | 64 | 4 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47bf60 (site 0xff47c2ec) |
| `y_bist_l` | 0x38810 | w | 64 | 4 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47bf60 (site 0xff47c40c) |
| `y_bist_err_h` | 0x38820 | r | 64 | 4 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47d260 (read at site 0xff47e06c) |
| `y_bist_err_l` | 0x38830 | r | 64 | 4 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47d260 (read at site 0xff47e56c) |
| `amo_cfg_1` | 0x4b000 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff482c60 (sites 0xff484310 (read), 0xff484380 (or of 0xc), then stores at 0xff484430, 0xff484550, 0xff484670 and the next) |
| `dir_config_dqrp` | 0x50000 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) same routines as DIR_CONFIG_DQLP |
| `dir_presvec_dqrp` | 0x50100 | w | 64 | 4 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4886c0 (store call 0xff4890dc) |
| `dir_locvec_dqrp` | 0x50200 | w | 64 | 8 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) same loop as DIR_LOCVEC_DQLP |
| `dir_privec_dqrp` | 0x50300 | w | 64 | 8 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4891c0 (same values) |
| `dir_timer_dqrp` | 0x50400 | w | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff482c60 (value 0x1000) |
| `amo_cfg_2` | 0x54800 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff482c60 (sites 0xff484310 (read), 0xff484380 (or of 0xc), then stores at 0xff484430, 0xff484550, 0xff484670 and the next) |
| `amo_cfg_3` | 0x6b000 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff482c60 (sites 0xff484310 (read), 0xff484380 (or of 0xc), then stores at 0xff484430, 0xff484550, 0xff484670 and the next) |
| `ipi_int` | 0x10000380 | w | 64 |  |  | unknown | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |
| `rtc_int_config` | 0x10001480 | rw | 64 | 3 |  | 0x0 (inferred; the header's SH_RTC1_INT_CONFIG_INIT macro, value zero; the macro name says initial value, no source states a power-on default) | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |
| `rtc_int_enable` | 0x10001500 | rw | 64 | 3 |  | 0x0 (inferred; the header's SH_RTC1_INT_ENABLE_INIT macro, value zero) | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |
| `event_occurred` | 0x10010000 | rw | 64 |  |  | unknown | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |
| `event_occurred_alias` | 0x10010008 | w | 64 |  |  | unknown | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |
| `junk_bus_time` | 0x10020000 | w | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff6745d0 (write) |
| `junk_bus_led_data` | 0x10030000 | r | 64 | 4 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routines 0xff420420, 0xff420760 (R64 of 0x1003_0000 \| slice << 7) |
| `asic_to_l1_data` | 0x10038000 | w | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4a29a0 (W64 of 8 bytes, first byte in bits 7:0) |
| `asic_to_l1_status` | 0x10038080 | r | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4a2d20 (poll), routine 0xff4a71c0 |
| `l1_to_asic_data` | 0x10038100 | r | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routines 0xff4a30b0, 0xff4a3930 (R64, bytes taken from bit 0 upward) |
| `l1_to_asic_status` | 0x10038180 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routines 0xff4a30b0 (read bit 0, write 0 after the eighth byte), 0xff4a7a20 (write 0), routine 0xff4a71c0 |
| `rack_slot_data` | 0x10038200 | r | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff674d16 (reason 3 tests bit 39), routine 0xff4a9010 (decodes bits 0, 3:1, 15:4 and 23:16) |
| `gc_src_ctrl` | 0x10060700 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4a9810 (writes 0x1_0000_0000 then 0x1_0000_0041), helper 0xff41ffa0 (reads bits 13:4) |
| `lb_pi_gclk_sel` | 0x10060800 | w | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name), routine 0xff425680 (movl 0xff4259e6, zero store 0xff425a5c) |
| `ipi_access` | 0x10060c00 | rw | 64 | 4 |  | unknown | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |
| `node_id` | 0x10060f00 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff420290 (read), routine 0xff4a9880 (write), routine 0xff5838b0 (bit 54), routine 0xff4aeaa0 (bits 53:49), routine 0xff4adaf0 (bits 31:28) |
| `node_present_table` | 0x10061400 | rw | 64 | 128 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name, one record with field NODES), routine 0xff4886c0 (store call 0xff488dcc; the 128-entry count is the outer loop bound at 0xff488df0 (four registers per step) and the 1024-byte buffer, inferred), reader loop in routine 0xff48a480 (site 0xff48a69c) |
| `vec_data` | 0x10067000 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) vector read 0xff419e80 and vector write 0xff41ad30; sequence on devices/shub/shub2-numalink-neighbour.md |
| `vec_parms` | 0x10067080 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) vector read 0xff419e80 and vector write 0xff41ad30; sequence on devices/shub/shub2-numalink-neighbour.md |
| `vec_route` | 0x10067100 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) vector read 0xff419e80 and vector write 0xff41ad30; sequence on devices/shub/shub2-numalink-neighbour.md |
| `mcast_inv_config` | 0x10068200 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name SH2_MCAST_INV_CONFIG), routine 0xff46a910 (write of 0 at one of the sites 0xff46b6cc to 0xff46b84c) |
| `mcast_mask` | 0x10068300 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name SH2_MCAST_MASK), routine 0xff46a910 (read-modify-write at one of the sites 0xff46b6cc to 0xff46b84c) |
| `vec_rddata` | 0x10074000 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) vector read 0xff419e80 and vector write 0xff41ad30; sequence on devices/shub/shub2-numalink-neighbour.md |
| `vec_status` | 0x10074100 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) vector read 0xff419e80 and vector write 0xff41ad30; sequence on devices/shub/shub2-numalink-neighbour.md |
| `int_cmp` | 0x101b0080 | rw | 64 | 3 |  | 0x0 (inferred; the header's SH_INT_CMPB_INIT, SH_INT_CMPC_INIT and SH_INT_CMPD_INIT macros, value zero) | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |
| `scratch1` | 0x101d0080 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) sites 0xff6746a0 (acquire read), 0xff674540 (second check, plain ld8) |
| `scratch1_alias` | 0x101d0088 | w | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff674696 (release write) |
| `scratch2` | 0x101d0100 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) sites 0xff674570 and 0xff674580 (SAL_A sets bits 41:39), routines 0xff49ef20, 0xff49a130, 0xff4a7a20, 0xff4a30b0 |
| `scratch3` | 0x101d0180 | w | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routines 0xff4221b0, 0xff422d70 (release writes of 0) |
| `scratch3_alias` | 0x101d0188 | r | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routines 0xff4221b0, 0xff422d70 (read until 0) |
| `scratch4` | 0x101d0200 | w | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routines 0xff421f10 (deadline write), 0xff422020 (release write of 0) |
| `scratch4_alias` | 0x101d0208 | r | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff421f10 (read until 0, 1,000,000 microsecond deadline) |
| `scratch5` | 0x101d0280 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routines 0xff4221b0 (claim), 0xff422d70 (release), 0xff422800 (test) |
| `scratch6` | 0x101d0300 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routines 0xff421430 (set or clear a bit), 0xff421ad0 (set a field), 0xff421c30, 0xff421e30 (read), 0xff4b2850, 0xff4b2c90 |
| `scratch7` | 0x101d0380 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff674700 (write of 0), routine 0xff4ae770 (same lock shape as SCRATCH6) |
| `scratch8` | 0x101d0400 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name), routine 0xff450eb0 (write of 0, call 0xff45100c), routine 0xff44b420 (poll 0xff44b86c, stored round value 0xff44bfbc), offset table 0xff601300 |
| `scratch9` | 0x101d0480 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name), routine 0xff450eb0 (write of 0, call 0xff45102c), routine 0xff44b420 (poll 0xff44b86c, stored round value 0xff44bfbc), offset table 0xff601300 |
| `scratch24` | 0x101d0c00 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff674650 (write), routine 0xff420290 (read) |
| `crb_message_control` | 0x20000000 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name), routine 0xff425680 (read 0xff4257ec, deposits 0xff42591c and 0xff425986, write 0xff425b6c), routine 0xff4a9aa0 (read-modify-write), routine 0xff4ae880 (read-modify-write in the node id change), SAL_A fatal path (write of 0x1_0001_0000_0000) |
| `crb_timeout_skid` | 0x20000180 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) node set-up method 0xff4a9aa0 (read at 0xff4a9c3c, write at 0xff4a9dbc); name SH2_CRB_TIMEOUT_SKID is record 835 of the register-name table at 0xff61bd38 (name pool offset in each record; 1274 records, Linux v5.3 shub_mmr.h agrees on 24 of the 25 SH2_ names it shares with the table, among them SH2_RTC, SH2_IPI_INT, SH2_EVENT_OCCURRED, SH2_EVENT_OCCURRED_ALIAS and SH2_BT_ENG_CSR_0; SH2_PTC differs) |
| `fsb_power_on_config` | 0x20010008 | r | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) clock helper 0xff420ce0 (read; bits 63:60 decoded), called from the node set-up method 0xff4a9aa0 at 0xff4ab3fc |
| `fsb_symmetric_agent_status` | 0x20020010 | r | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff425bb0 (read twice until equal and non-zero, then bit k) |
| `pi_error_summary` | 0x20060680 | r | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name), routine 0xff415df0 (movl 0xff415e06, read 0xff415e2c, bit test 0xff415e46) |
| `pi_uncorrected_detail_4` | 0x20060c00 | r | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name), routine 0xff415df0 (movl 0xff415e36, read 0xff415e7c, extraction 0xff415e96, compare 0xff415e9c) |
| `pio_write_status` | 0x20070200 | r | 64 | 4 |  | unknown | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |
| `pio_write_status_alias` | 0x20070208 | w | 64 | 4 |  | unknown | inferred | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |
| `address_mode` | 0x20110000 | r | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff6745e0 (read); every node-addressed access in the PROM reads it again |
| `firmware_remap` | 0x20110008 | w | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff420910 (write of (arg & 0x1ff000000) \| 1 << 60) |
| `processor_type` | 0x20110010 | r | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff674800 (read) |
| `bt_eng_csr` | 0x30040000 | rw | 64 | 4 |  | unknown | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |
| `bt_eng_src` | 0x30040080 | rw | 64 | 4 |  | unknown | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |
| `bt_eng_dest` | 0x30040100 | rw | 64 | 4 |  | unknown | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |
| `bt_eng_notify` | 0x30040180 | rw | 64 | 4 |  | unknown | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |
| `ni_llp_stat` | 0x50000000 | rw | 64 | 2 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) port test 0xff4690b0, object set-up 0xff46a120, counter read 0xff469760; sequence on devices/shub/shub2-numalink-neighbour.md |
| `ni_llp_reset_en` | 0x50000010 | rw | 64 | 2 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) fence method 0xff46cdf0, object set-up 0xff46a120; sequences on devices/shub/shub2-to-shell.md and shub2-numalink-neighbour.md |
| `ni_llp_err` | 0x50000048 | rw | 64 | 2 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) port test 0xff4690b0, object set-up 0xff46a120, counter read 0xff469760; sequence on devices/shub/shub2-numalink-neighbour.md |
| `ni_llp_err1` | 0x50000050 | rw | 64 | 2 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) port test 0xff4690b0, object set-up 0xff46a120, counter read 0xff469760; sequence on devices/shub/shub2-numalink-neighbour.md |
| `ni_llp_err2` | 0x50000058 | rw | 64 | 2 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) port test 0xff4690b0, object set-up 0xff46a120, counter read 0xff469760; sequence on devices/shub/shub2-numalink-neighbour.md |
| `ni0_link_probe` | 0x50001040 | r | 64 | 4 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) port test 0xff4690b0, object set-up 0xff46a120, counter read 0xff469760; sequence on devices/shub/shub2-numalink-neighbour.md |
| `ni1_link_probe` | 0x50003040 | r | 64 | 4 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) port test 0xff4690b0, object set-up 0xff46a120, counter read 0xff469760; sequence on devices/shub/shub2-numalink-neighbour.md |
| `iilb_local_table` | 0x50020000 | rw | 64 | 256 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) |
| `iilb_global_table` | 0x50020800 | rw | 64 | 256 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) |
| `iilb_over_ride_table` | 0x50021000 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255); routines 0xff46c26c (NI0), 0xff46b6cc to 0xff46b84c (IILB, PI, MD) (writes of 0) |
| `pi_local_table` | 0x50022000 | rw | 64 | 256 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) |
| `pi_global_table` | 0x50022800 | rw | 64 | 256 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) |
| `pi_over_ride_table` | 0x50023000 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255); routines 0xff46c26c (NI0), 0xff46b6cc to 0xff46b84c (IILB, PI, MD) (writes of 0) |
| `ni0_local_table` | 0x50024000 | rw | 64 | 256 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) |
| `ni0_global_table` | 0x50024800 | rw | 64 | 256 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) |
| `ni0_over_ride_table` | 0x50025000 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255); routines 0xff46c26c (NI0), 0xff46b6cc to 0xff46b84c (IILB, PI, MD) (writes of 0) |
| `ni1_local_table` | 0x50026000 | rw | 64 | 256 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) |
| `ni1_global_table` | 0x50026800 | rw | 64 | 256 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) |
| `ni1_over_ride_table` | 0x50027000 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255); routines 0xff46c26c (NI0), 0xff46b6cc to 0xff46b84c (IILB, PI, MD) (writes of 0) |
| `md_local_table` | 0x50028000 | rw | 64 | 256 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) |
| `md_global_table` | 0x50028800 | rw | 64 | 256 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) |
| `md_over_ride_table` | 0x50029000 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255); routines 0xff46c26c (NI0), 0xff46b6cc to 0xff46b84c (IILB, PI, MD) (writes of 0) |
| `xnni0_vcswitch_flow` | 0x50030490 | rw | 64 | 2 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (names), routine 0xff468640 (read 0xff46879c, write 0xff4687bc, two passes 0x200 apart), caller 0xff44d500 (call 0xff44d6ec) |
| `xnni_reg_5003_0520` | 0x50030520 | rw | 64 | 2 |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff46a910 (read-modify-write at 0xff46c30c and 0xff46c36c for port 0, the same with +0x200 for port 1) |
| `xn_iilb_pi_cmp_exp_data0` | 0x50031240 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name), access sites in software/firmware/snprom/prom-scratch.md, routine 0xff4824e0 (write call 0xff48271c; check of the stack copy 0xff48273c, 0xff482766), routine 0xff43fe30 (read 0xff43fe6c, compare 0xff43fe86); SGI 2.4 SN2 header names the SHub 1 block of the same family |
| `xn_iilb_ni0_cmp_exp_data0` | 0x50031280 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name), access sites in software/firmware/snprom/prom-scratch.md; SGI 2.4 SN2 header names the SHub 1 block of the same family |
| `xn_iilb_ni0_cmp_exp_data1` | 0x50031290 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name), access sites in software/firmware/snprom/prom-scratch.md; SGI 2.4 SN2 header names the SHub 1 block of the same family |
| `xn_iilb_ni1_cmp_exp_data0` | 0x500312c0 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name), access sites in software/firmware/snprom/prom-scratch.md; SGI 2.4 SN2 header names the SHub 1 block of the same family |
| `xn_iilb_ni1_cmp_exp_data1` | 0x500312d0 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name), access sites in software/firmware/snprom/prom-scratch.md; SGI 2.4 SN2 header names the SHub 1 block of the same family |
| `xn_md_ni0_cmp_enable1` | 0x50031570 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name), routine 0xff450eb0 (write of 0, call 0xff450fec), routine 0xff44b420 (read 0xff44b6ec, writes 0xff44bf8c and, through the vector write 0xff41ad30, 0xff44beec; poll 0xff44bcac) |
| `xn_md_ni1_cmp_exp_data0` | 0x50031580 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name), routine 0xff44f470 (read call 0xff44f49c, write call 0xff44f4bc), routine 0xff44f4e0 (remote read), routine 0xff450350 (peer compare 0xff450c90) |
| `xn_md_ni1_cmp_exp_data1` | 0x50031590 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name), access sites in software/firmware/snprom/prom-scratch.md; SGI 2.4 SN2 header names the SHub 1 block of the same family |
| `xn_md_ni1_cmp_enable1` | 0x500315b0 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name), access sites in software/firmware/snprom/prom-scratch.md; SGI 2.4 SN2 header names the SHub 1 block of the same family |
| `xn_md_sic_cmp_exp_hdr0` | 0x500315c0 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name), access sites in software/firmware/snprom/prom-scratch.md; SGI 2.4 SN2 header names the SHub 1 block of the same family |
| `xn_md_sic_cmp_exp_hdr1` | 0x500315d0 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name), access sites in software/firmware/snprom/prom-scratch.md; SGI 2.4 SN2 header names the SHub 1 block of the same family |
| `xn_md_sic_cmp_hdr_enable0` | 0x500315e0 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name), access sites in software/firmware/snprom/prom-scratch.md; SGI 2.4 SN2 header names the SHub 1 block of the same family |
| `xn_md_sic_cmp_hdr_enable1` | 0x500315f0 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name), access sites in software/firmware/snprom/prom-scratch.md; SGI 2.4 SN2 header names the SHub 1 block of the same family |
| `xn_ni0_iilb_cmp_exp_data0` | 0x50031700 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name), access sites in software/firmware/snprom/prom-scratch.md; SGI 2.4 SN2 header names the SHub 1 block of the same family |
| `xn_ni0_iilb_cmp_exp_data1` | 0x50031710 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name), access sites in software/firmware/snprom/prom-scratch.md; SGI 2.4 SN2 header names the SHub 1 block of the same family |
| `xn_ni0_llp_cmp_exp_data0` | 0x50031800 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name), access sites in software/firmware/snprom/prom-scratch.md; SGI 2.4 SN2 header names the SHub 1 block of the same family |
| `xn_ni0_llp_cmp_exp_data1` | 0x50031810 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name), access sites in software/firmware/snprom/prom-scratch.md; SGI 2.4 SN2 header names the SHub 1 block of the same family |
| `xn_ni0_md_cmp_exp_hdr0` | 0x50031b40 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name), access sites in software/firmware/snprom/prom-scratch.md; SGI 2.4 SN2 header names the SHub 1 block of the same family |
| `xn_ni0_md_cmp_exp_hdr1` | 0x50031b50 | rw | 64 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (name), access sites in software/firmware/snprom/prom-scratch.md; SGI 2.4 SN2 header names the SHub 1 block of the same family |
| `junk_bus_led` | 0xf0000000 | w | 16 | 4 |  | unknown | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |
| `lbi_control` | 0xf0040000 | rw | 8 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routines 0xff4de1f0 (read, write back with bit 0 set) and 0xff4de490 (read, write back with bit 0 clear) |
| `lbi_status` | 0xf0040008 | r | 8 |  |  | unknown | established | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routines 0xff4dcde0 (one ld1 at 0xff420800, bit 3 tested) and 0xff4de8a0 (bits 2:0 tested) |
| `ptc` | 0x170000000 | w | 64 |  |  | unknown | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset; Linux v5.3 arch/ia64/include/asm/sn/shub_mmr.h:197-221; arch/ia64/sn/kernel/sn2/sn2_smp.c:217, 227-233, 262, 270-276 |
| `rtc` | 0x2101c0000 | rw | 64 |  |  | unknown | established | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |

### Register `mmrbist_err`

Memory BIST error word; the name and the fields are the PROM's own table, not Linux. The PROM writes 0 before every command and reads it only in the failure report (the address in bits 34:0 and the detect flag, bit 36). A model keeps the value and returns 0 on a pass. Offset in the local window (add 0x2_0000_0000); no source defines the reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 38 | `cancelled` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field CANCELLED, 38:38) | Name and position from the PROM table; no code reads it. |
| 37 | `multiple_detected` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field MULTIPLE_DETECTED, 37:37) | Name and position from the PROM table; no code reads it. |
| 36 | `detected` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field DETECTED, 36:36) | Bit 36 is tested by the failure report to tell a compare error from another failure. |
| 34:0 | `addr` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field ADDR, 34:0) | Doubleword address of the error, read as 35 bits and printed as a byte address (times 8) in the failure report. |

### Register `mem_error_summary`

Memory controller error summary, one bit per source; the name and the fields are the PROM's own table, not Linux. The PROM clears it through the alias before every memory BIST command and reads it only in the failure report. Bit 39 (BIST_DONE) is the one the alias write after a completed command names. A model reads 0 on a pass. Offset in the local window (add 0x2_0000_0000); no source defines the reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 43 | `incoming_xn_request_overflow` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field INCOMING_XN_REQUEST_OVERFLOW, 43:43) | Name and position from the PROM table; no code reads it separately. |
| 42 | `incoming_pi_request_overflow` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field INCOMING_PI_REQUEST_OVERFLOW, 42:42) | Name and position from the PROM table; no code reads it separately. |
| 41 | `incoming_xn_reply_overflow` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field INCOMING_XN_REPLY_OVERFLOW, 41:41) | Name and position from the PROM table; no code reads it separately. |
| 40 | `incoming_pi_reply_overflow` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field INCOMING_PI_REPLY_OVERFLOW, 40:40) | Name and position from the PROM table; no code reads it separately. |
| 39 | `bist_done` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field BIST_DONE, 39:39) | Name and position from the PROM table; the alias write after a completed command clears this bit (inferred); no code reads it. |
| 38 | `acy_pty_err_r` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field ACY_PTY_ERR_R, 38:38) | Name and position from the PROM table; no code reads it separately. |
| 37 | `acy_pty_err_l` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field ACY_PTY_ERR_L, 37:37) | Name and position from the PROM table; no code reads it separately. |
| 36 | `acx_pty_err_r` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field ACX_PTY_ERR_R, 36:36) | Name and position from the PROM table; no code reads it separately. |
| 35 | `acx_pty_err_l` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field ACX_PTY_ERR_L, 35:35) | Name and position from the PROM table; no code reads it separately. |
| 34 | `xn_pkt_size` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field XN_PKT_SIZE, 34:34) | Name and position from the PROM table; no code reads it separately. |
| 33 | `pi_pkt_size` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field PI_PKT_SIZE, 33:33) | Name and position from the PROM table; no code reads it separately. |
| 32 | `red_black_err_timeout` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field RED_BLACK_ERR_TIMEOUT, 32:32) | Name and position from the PROM table; no code reads it separately. |
| 31 | `xn_request_overflow` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field XN_REQUEST_OVERFLOW, 31:31) | Name and position from the PROM table; no code reads it separately. |
| 30 | `pi_request_overflow` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field PI_REQUEST_OVERFLOW, 30:30) | Name and position from the PROM table; no code reads it separately. |
| 29 | `xn_reply_overflow` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field XN_REPLY_OVERFLOW, 29:29) | Name and position from the PROM table; no code reads it separately. |
| 28 | `pi_reply_overflow` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field PI_REPLY_OVERFLOW, 28:28) | Name and position from the PROM table; no code reads it separately. |
| 26 | `dqrs_int_hw` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field DQRS_INT_HW, 26:26) | Name and position from the PROM table; no code reads it separately. |
| 25 | `dqrs_int_cor` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field DQRS_INT_COR, 25:25) | Name and position from the PROM table; no code reads it separately. |
| 24 | `dqrs_int_uc` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field DQRS_INT_UC, 24:24) | Name and position from the PROM table; no code reads it separately. |
| 22 | `dqrp_int_hw` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field DQRP_INT_HW, 22:22) | Name and position from the PROM table; no code reads it separately. |
| 21 | `dqrp_int_cor` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field DQRP_INT_COR, 21:21) | Name and position from the PROM table; no code reads it separately. |
| 20 | `dqrp_int_uc` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field DQRP_INT_UC, 20:20) | Name and position from the PROM table; no code reads it separately. |
| 18 | `dqls_int_hw` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field DQLS_INT_HW, 18:18) | Name and position from the PROM table; no code reads it separately. |
| 17 | `dqls_int_cor` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field DQLS_INT_COR, 17:17) | Name and position from the PROM table; no code reads it separately. |
| 16 | `dqls_int_uc` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field DQLS_INT_UC, 16:16) | Name and position from the PROM table; no code reads it separately. |
| 14 | `dqlp_int_hw` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field DQLP_INT_HW, 14:14) | Name and position from the PROM table; no code reads it separately. |
| 13 | `dqlp_int_cor` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field DQLP_INT_COR, 13:13) | Name and position from the PROM table; no code reads it separately. |
| 12 | `dqlp_int_uc` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field DQLP_INT_UC, 12:12) | Name and position from the PROM table; no code reads it separately. |
| 10 | `dir_acc` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field DIR_ACC, 10:10) | Name and position from the PROM table; no code reads it separately. |
| 9 | `acy_int_hw` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field ACY_INT_HW, 9:9) | Name and position from the PROM table; no code reads it separately. |
| 8 | `acx_int_hw` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field ACX_INT_HW, 8:8) | Name and position from the PROM table; no code reads it separately. |
| 7 | `dqrp_dir_cor` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field DQRP_DIR_COR, 7:7) | Name and position from the PROM table; no code reads it separately. |
| 6 | `dqrp_dir_uc` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field DQRP_DIR_UC, 6:6) | Name and position from the PROM table; no code reads it separately. |
| 5 | `dqlp_dir_cor` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field DQLP_DIR_COR, 5:5) | Name and position from the PROM table; no code reads it separately. |
| 4 | `dqlp_dir_uc` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field DQLP_DIR_UC, 4:4) | Name and position from the PROM table; no code reads it separately. |
| 3 | `dqrp_dir_perr` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field DQRP_DIR_PERR, 3:3) | Name and position from the PROM table; no code reads it separately. |
| 2 | `dqlp_dir_perr` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field DQLP_DIR_PERR, 2:2) | Name and position from the PROM table; no code reads it separately. |
| 1 | `nonexist_addr` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field NONEXIST_ADDR, 1:1) | Name and position from the PROM table; no code reads it separately. |
| 0 | `illegal_cmd` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field ILLEGAL_CMD, 0:0) | Name and position from the PROM table; no code reads it separately. |

### Register `mem_error_summary_alias`

Clear alias of the memory error summary (inferred from the name, from the field access codes of the PROM table, and from the writes). The PROM writes all ones before every memory BIST command and 0x80_0000_0000 (bit 39, BIST_DONE) after a completed one, and never reads it. Accepting the write is enough; a model may clear the matching summary bits. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own table; no source defines the reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 39 | `bist_done` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field BIST_DONE, 39:39) | Bit 39: the write that follows a completed command names this bit. Name from the PROM table. |

### Register `x_dimm_cfg`

DIMM population word. One routine (0xff482c60) merges the discovered DIMM layout into the old value: the preserved bits are 38 and above and bits 7, 15, 23 and 31, so bits 37:32 are rewritten, and the same value is written to all three registers (X, Y and JNR); bits 37:36 are then set by 0xff4856b0, which reads the Y register first. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37:36 | `clk_en` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) sites 0xff485816 and 0xff485836 (both bits set in one pass over the three registers) | Two clock-enable bits the firmware sets together after the initial write cleared them. |
| 35:32 | `freq` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48321c (deposit, width 4 at bit 32) | Memory clock code, 4 bits. |
| 30:29 | `dimm3_cs` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff483346 (deposit, width 2 at bit 29) | DIMM 3 chip-select code, 2 bits. |
| 28 | `dimm3_rev` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48333c (deposit, width 1 at bit 28) | DIMM 3 revision flag. |
| 27 | `dimm3_2bk` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff483336 (deposit, width 1 at bit 27) | DIMM 3 bank-count flag. |
| 26:24 | `dimm3_size` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48332c (deposit, width 3 at bit 24) | DIMM 3 size code, 3 bits (the firmware tests 7 in the size fields, so 7 is probably an empty slot; inferred). |
| 22:21 | `dimm2_cs` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff483326 (deposit, width 2 at bit 21) | DIMM 2 chip-select code, 2 bits. |
| 20 | `dimm2_rev` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48331c (deposit, width 1 at bit 20) | DIMM 2 revision flag. |
| 19 | `dimm2_2bk` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff483316 (deposit, width 1 at bit 19) | DIMM 2 bank-count flag. |
| 18:16 | `dimm2_size` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48330c (deposit, width 3 at bit 16) | DIMM 2 size code, 3 bits (the firmware tests 7 in the size fields, so 7 is probably an empty slot; inferred). |
| 14:13 | `dimm1_cs` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff4832fc (deposit, width 2 at bit 13) | DIMM 1 chip-select code, 2 bits. |
| 12 | `dimm1_rev` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff4832ec (deposit, width 1 at bit 12) | DIMM 1 revision flag. |
| 11 | `dimm1_2bk` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff4832d6 (deposit, width 1 at bit 11) | DIMM 1 bank-count flag. |
| 10:8 | `dimm1_size` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff4832b6 (deposit, width 3 at bit 8) | DIMM 1 size code, 3 bits (the firmware tests 7 in the size fields, so 7 is probably an empty slot; inferred). |
| 6:5 | `dimm0_cs` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff483296 (deposit, width 2 at bit 5) | DIMM 0 chip-select code, 2 bits. |
| 4 | `dimm0_rev` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff483276 (deposit, width 1 at bit 4) | DIMM 0 revision flag. |
| 3 | `dimm0_2bk` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48325c (deposit, width 1 at bit 3) | DIMM 0 bank-count flag. |
| 2:0 | `dimm0_size` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48324c (deposit, width 3 at bit 0) | DIMM 0 size code, 3 bits (the firmware tests 7 in the size fields, so 7 is probably an empty slot; inferred). |

### Register `y_dimm_cfg`

Same layout and value as X_DIMM_CFG. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37:36 | `clk_en` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) sites 0xff485816 and 0xff485836 (both bits set in one pass over the three registers) | Two clock-enable bits the firmware sets together after the initial write cleared them. |
| 35:32 | `freq` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48321c (deposit, width 4 at bit 32) | Memory clock code, 4 bits. |
| 30:29 | `dimm3_cs` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff483346 (deposit, width 2 at bit 29) | DIMM 3 chip-select code, 2 bits. |
| 28 | `dimm3_rev` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48333c (deposit, width 1 at bit 28) | DIMM 3 revision flag. |
| 27 | `dimm3_2bk` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff483336 (deposit, width 1 at bit 27) | DIMM 3 bank-count flag. |
| 26:24 | `dimm3_size` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48332c (deposit, width 3 at bit 24) | DIMM 3 size code, 3 bits (the firmware tests 7 in the size fields, so 7 is probably an empty slot; inferred). |
| 22:21 | `dimm2_cs` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff483326 (deposit, width 2 at bit 21) | DIMM 2 chip-select code, 2 bits. |
| 20 | `dimm2_rev` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48331c (deposit, width 1 at bit 20) | DIMM 2 revision flag. |
| 19 | `dimm2_2bk` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff483316 (deposit, width 1 at bit 19) | DIMM 2 bank-count flag. |
| 18:16 | `dimm2_size` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48330c (deposit, width 3 at bit 16) | DIMM 2 size code, 3 bits (the firmware tests 7 in the size fields, so 7 is probably an empty slot; inferred). |
| 14:13 | `dimm1_cs` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff4832fc (deposit, width 2 at bit 13) | DIMM 1 chip-select code, 2 bits. |
| 12 | `dimm1_rev` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff4832ec (deposit, width 1 at bit 12) | DIMM 1 revision flag. |
| 11 | `dimm1_2bk` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff4832d6 (deposit, width 1 at bit 11) | DIMM 1 bank-count flag. |
| 10:8 | `dimm1_size` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff4832b6 (deposit, width 3 at bit 8) | DIMM 1 size code, 3 bits (the firmware tests 7 in the size fields, so 7 is probably an empty slot; inferred). |
| 6:5 | `dimm0_cs` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff483296 (deposit, width 2 at bit 5) | DIMM 0 chip-select code, 2 bits. |
| 4 | `dimm0_rev` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff483276 (deposit, width 1 at bit 4) | DIMM 0 revision flag. |
| 3 | `dimm0_2bk` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48325c (deposit, width 1 at bit 3) | DIMM 0 bank-count flag. |
| 2:0 | `dimm0_size` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48324c (deposit, width 3 at bit 0) | DIMM 0 size code, 3 bits (the firmware tests 7 in the size fields, so 7 is probably an empty slot; inferred). |

### Register `jnr_dimm_cfg`

Same layout and value as X_DIMM_CFG. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 37:36 | `clk_en` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) sites 0xff485816 and 0xff485836 (both bits set in one pass over the three registers) | Two clock-enable bits the firmware sets together after the initial write cleared them. |
| 35:32 | `freq` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48321c (deposit, width 4 at bit 32) | Memory clock code, 4 bits. |
| 30:29 | `dimm3_cs` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff483346 (deposit, width 2 at bit 29) | DIMM 3 chip-select code, 2 bits. |
| 28 | `dimm3_rev` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48333c (deposit, width 1 at bit 28) | DIMM 3 revision flag. |
| 27 | `dimm3_2bk` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff483336 (deposit, width 1 at bit 27) | DIMM 3 bank-count flag. |
| 26:24 | `dimm3_size` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48332c (deposit, width 3 at bit 24) | DIMM 3 size code, 3 bits (the firmware tests 7 in the size fields, so 7 is probably an empty slot; inferred). |
| 22:21 | `dimm2_cs` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff483326 (deposit, width 2 at bit 21) | DIMM 2 chip-select code, 2 bits. |
| 20 | `dimm2_rev` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48331c (deposit, width 1 at bit 20) | DIMM 2 revision flag. |
| 19 | `dimm2_2bk` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff483316 (deposit, width 1 at bit 19) | DIMM 2 bank-count flag. |
| 18:16 | `dimm2_size` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48330c (deposit, width 3 at bit 16) | DIMM 2 size code, 3 bits (the firmware tests 7 in the size fields, so 7 is probably an empty slot; inferred). |
| 14:13 | `dimm1_cs` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff4832fc (deposit, width 2 at bit 13) | DIMM 1 chip-select code, 2 bits. |
| 12 | `dimm1_rev` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff4832ec (deposit, width 1 at bit 12) | DIMM 1 revision flag. |
| 11 | `dimm1_2bk` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff4832d6 (deposit, width 1 at bit 11) | DIMM 1 bank-count flag. |
| 10:8 | `dimm1_size` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff4832b6 (deposit, width 3 at bit 8) | DIMM 1 size code, 3 bits (the firmware tests 7 in the size fields, so 7 is probably an empty slot; inferred). |
| 6:5 | `dimm0_cs` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff483296 (deposit, width 2 at bit 5) | DIMM 0 chip-select code, 2 bits. |
| 4 | `dimm0_rev` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff483276 (deposit, width 1 at bit 4) | DIMM 0 revision flag. |
| 3 | `dimm0_2bk` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48325c (deposit, width 1 at bit 3) | DIMM 0 bank-count flag. |
| 2:0 | `dimm0_size` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48324c (deposit, width 3 at bit 0) | DIMM 0 size code, 3 bits (the firmware tests 7 in the size fields, so 7 is probably an empty slot; inferred). |

### Register `x_odt_cfg`

On-die-termination configuration. Only the one field below is written by the memory bring-up read; it is copied from the Y register. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:20 | `bits_23_20` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff4853f6 (deposit of 0xf, width 4 at bit 20) | Four bits the firmware sets to 0xf when only DIMM 0 of the three is populated (DIMM 0 size not 7, DIMMs 1 to 3 size 7); the other bits are preserved. Name unknown. |

### Register `x_cfg`

Memory controller timing word. The firmware writes the same value to X and Y: 0x4856_5320_3324_110e, built from the old Y value by clearing bit 0, setting bit 1, depositing 3 at bits 7:2, replacing bits 39:8, depositing 3, 5, 6 at bits 43:40, 47:44, 51:48, setting bits 52 and 54, clearing bit 53 (set instead when the DIMM record's word at offset 8 equals 4), depositing 0x10 at bit 55 (width 7) and setting bit 62 (sites 0xff483016 to 0xff4831a0). Only bits 39:8 have a name here; the other positions are as written. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 39:8 | `ta_dlys` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) sites 0xff483026 (mask) and 0xff483090 (or of 0x20_3324_1100) | Timing delays: the firmware replaces the whole field with 0x20332411; the name is the PROM's. |
| 0 | `bit_0` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48c416 (deposit of one bit at bit 0, routine 0xff48c290) | Replaced by a one-bit argument in a separate routine that rewrites both registers; the PROM name for bit 0 is a serial-mode flag. |

### Register `x_dqct_cfg`

Read and write select delays. The firmware keeps bits 63:25 and sets bits 24:0 to 0x254215 (fields below). Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 24:20 | `bits_24_20` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48317c (deposit at bit 20) | Delay or select field; written 5, 1, 2, 4, 5, 2 in this order from the low field up. Name unknown. |
| 19:16 | `bits_19_16` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48314c (deposit at bit 16) | Delay or select field; written 5, 1, 2, 4, 5, 2 in this order from the low field up. Name unknown. |
| 15:12 | `bits_15_12` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff483126 (deposit at bit 12) | Delay or select field; written 5, 1, 2, 4, 5, 2 in this order from the low field up. Name unknown. |
| 11:8 | `bits_11_8` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff483106 (deposit at bit 8) | Delay or select field; written 5, 1, 2, 4, 5, 2 in this order from the low field up. Name unknown. |
| 7:4 | `bits_7_4` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48309c (deposit at bit 4) | Delay or select field; written 5, 1, 2, 4, 5, 2 in this order from the low field up. Name unknown. |
| 3:0 | `bits_3_0` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48303c (deposit at bit 0) | Delay or select field; written 5, 1, 2, 4, 5, 2 in this order from the low field up. Name unknown. |

### Register `x_refresh_control`

Refresh control. The firmware reads the Y register, replaces bits 27:8 (and clears bits 27:24 at site 0xff485d0c), merges the enable byte and writes the result to both registers. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 22:17 | `hold` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff485d06 (deposit, width 6 at bit 17) | Six-bit hold count from the DIMM data. |
| 16:8 | `interval` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) sites 0xff485d16 and 0xff485d5c (deposit, width 9 at bit 8) | Refresh interval, 9 bits, from the DIMM data. |
| 7:0 | `enable` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff4862fc (deposit, width 8 at bit 0) | Enable bits; the firmware sets the field from a mask it builds. |

### Register `y_odt_cfg`

Same layout as X_ODT_CFG. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:20 | `bits_23_20` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff4853f6 (deposit of 0xf, width 4 at bit 20) | Four bits the firmware sets to 0xf when only DIMM 0 of the three is populated (DIMM 0 size not 7, DIMMs 1 to 3 size 7); the other bits are preserved. Name unknown. |

### Register `y_cfg`

Same layout as X_CFG. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 39:8 | `ta_dlys` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) sites 0xff483026 (mask) and 0xff483090 (or of 0x20_3324_1100) | Timing delays: the firmware replaces the whole field with 0x20332411; the name is the PROM's. |
| 0 | `bit_0` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48c416 (deposit of one bit at bit 0, routine 0xff48c290) | Replaced by a one-bit argument in a separate routine that rewrites both registers; the PROM name for bit 0 is a serial-mode flag. |

### Register `y_dqct_cfg`

Same layout and value as X_DQCT_CFG. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 24:20 | `bits_24_20` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48317c (deposit at bit 20) | Delay or select field; written 5, 1, 2, 4, 5, 2 in this order from the low field up. Name unknown. |
| 19:16 | `bits_19_16` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48314c (deposit at bit 16) | Delay or select field; written 5, 1, 2, 4, 5, 2 in this order from the low field up. Name unknown. |
| 15:12 | `bits_15_12` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff483126 (deposit at bit 12) | Delay or select field; written 5, 1, 2, 4, 5, 2 in this order from the low field up. Name unknown. |
| 11:8 | `bits_11_8` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff483106 (deposit at bit 8) | Delay or select field; written 5, 1, 2, 4, 5, 2 in this order from the low field up. Name unknown. |
| 7:4 | `bits_7_4` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48309c (deposit at bit 4) | Delay or select field; written 5, 1, 2, 4, 5, 2 in this order from the low field up. Name unknown. |
| 3:0 | `bits_3_0` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff48303c (deposit at bit 0) | Delay or select field; written 5, 1, 2, 4, 5, 2 in this order from the low field up. Name unknown. |

### Register `y_refresh_control`

Same layout as X_REFRESH_CONTROL. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 22:17 | `hold` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff485d06 (deposit, width 6 at bit 17) | Six-bit hold count from the DIMM data. |
| 16:8 | `interval` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) sites 0xff485d16 and 0xff485d5c (deposit, width 9 at bit 8) | Refresh interval, 9 bits, from the DIMM data. |
| 7:0 | `enable` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff4862fc (deposit, width 8 at bit 0) | Enable bits; the firmware sets the field from a mask it builds. |

### Register `mem_red_black`

Written once with 0x4e20_0400. The PROM name suggests two time fields (bits 15:0 and 51:16); the code does not split the value. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

### Register `misc_mem_cfg`

Miscellaneous memory controller word. The firmware writes 0x0fc4_0000_000c_4c4c once, then clears bit 58 when a masked size argument exceeds 0x3ff and bit 59 when it exceeds 0x1ff (routine 0xff481280, sites 0xff481696 and 0xff4816c6). Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 59 | `bit_59` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff4816c6 (mask -0x800000000000001) | Cleared by a size test. |
| 58 | `bit_58` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff481696 (mask -0x400000000000001) | Cleared by a size test. |

### Register `pio_rq_crd_ctl`

PIO request credit control. The first-stage firmware writes 2; the node set-up table writes 0xf9_0000_0000 to register 0xd8, a different register. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

### Register `pi_md_rq_crd_ctl`

Credit depth register; the firmware writes 0xc. The PROM name gives a 6-bit depth field. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

### Register `pi_md_rp_crd_ctl`

Credit depth register; the firmware writes 0x4. The PROM name gives a 6-bit depth field. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

### Register `xn_md_rq_crd_ctl`

Credit depth register; the firmware writes 0xb. The PROM name gives a 6-bit depth field. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

### Register `xn_md_rp_crd_ctl`

Credit depth register; the firmware writes 0x3. The PROM name gives a 6-bit depth field. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

### Register `mmrbist_base`

Address word of a memory BIST command, written first. For the twelve DRAM set-up commands the PROM builds it with bit 12 the DIMM half, bits 9:8 bank bits, bits 11:10 and 23:13 the low 13 bits of a DRAM address value, bits 26, 28 and 29 address bits 13 to 15 and bits 37:36 a DIMM record word; bit 21 (0x20_0000) is address bit 10, set for the first no-operation and every precharge-all command. For the memory test proper it is a byte address. Every bit the PROM sets lies in 49:3. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value. A model keeps the 64-bit value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 49:3 | `dword_addr` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field DWORD_ADDR, 49:3); every word the PROM writes has bits 2:0 clear and nothing above bit 37 | Doubleword address of the command. Name and range are the PROM's table; its use as a raw DRAM command address for the set-up commands is inferred. |

### Register `mmrbist_ctl`

Memory BIST control word. The firmware writes the command word (block length in bits 30:0, command in bits 38:32, bits 40 and 50 set), then polls: it keeps waiting while bit 40 is set and bit 41 is clear, and stops waiting when bit 40 reads clear or bit 41 reads set. The wait ends after the caller's deadline (20,000,000 microseconds at every call found, the routine's own default) with status -3. After the wait the caller reads the register once more and tests bit 41. The twelve DRAM set-up commands (command 7, 2, 0, 0, 0, 0, 2, 1, 1, 0, 0, 0, block length 0, word 0x4_0100_0000_0000 plus command << 32) ignore the status and the bit; the memory test treats -3 and a set bit 41 as failures. A plain 64-bit register keeps bit 40 set after the command write, so the poll runs to its deadline once per command; a model needs bit 40 (and bit 41) to read clear right after the write. The early path writes 0x110_0000_0010 and polls bit 40 clear for up to 2,000,000 microseconds. Offset in the local window (add 0x2_0000_0000) or the node's global window; the name is the PROM's own register-name table, not Linux; no source defines the reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 50 | `pio_mode_stop_on_err` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47b270 (movl 0x4_0000_0000_0000, site 0xff47b646); name from the PROM's field list | Set by every command write found. The position is read from the code, the name by its place in the PROM's field list (inferred). |
| 49:46 | `pio_mode_stride_order` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field PIO_MODE_STRIDE_ORDER, 49:46); the PROM's command word has it clear | Name and position are the PROM's table; clear in every word the PROM writes. |
| 45 | `pio_mode_addr_dec` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field PIO_MODE_ADDR_DEC, 45); the PROM's command word has it clear | Name and position are the PROM's table. Clear in every word the PROM writes; a set bit presumably asks the engine to decode the address word (inferred from the name only). |
| 44 | `reset_state` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field RESET_STATE, 44); no code reads or writes it | Name and position are the PROM's table; the command word the PROM writes has it clear. |
| 42 | `mem_idle` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field MEM_IDLE, 42); no code reads it | Name and position are the PROM's table; no firmware code reads it and a model may return any value. |
| 41 | `fail` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47b7a0 (mask 0x300_0000_0000), routine 0xff47bb70 (mask 0x200_0000_0000, sites 0xff47bbf6 and 0xff47bd96), caller 0xff47727c (tbit.z 41, site 0xff4773b6); name from the PROM's field list | Ends the wait when set; the caller then runs the failure report. The position is read from the code, the name FAIL from the PROM's field list order (inferred). |
| 40 | `in_progress` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47b270 (set, site 0xff47b676), routine 0xff47b7a0 (mask 0x300_0000_0000 against 0x100_0000_0000), site 0xff41ce96 (extr.u 0x28, 1); name from the PROM's field list | Set by every command write; polled until clear. The position is read from the code, the meaning from the name. |
| 38:32 | `cmd` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table (field CMD, 38:32), routine 0xff47b270 (dep 7 bits at 32, site 0xff47b666) | Seven-bit command the firmware deposits. The position and the name CMD are the PROM table's and agree with the code; what a command does is inferred. |
| 30:0 | `block_length` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47b270 (and with 0x7fffffff, site 0xff47b626); name BLOCK_LENGTH from the PROM's field list | Length of the block the command covers; the position is read from the mask the firmware applies, the name is the PROM's. |

### Register `dir_config_dqlp`

Directory configuration. The firmware reads it and merges: bits 2:0 from the node count, clears bits 11 and 10 by size tests, sets bit 3 and bit 15. The DQRP twin, 0x5_0000, receives the same value. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `bit_15` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff482c60 (or of 0x8000) | Set by the firmware. |
| 11 | `bit_11` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff4816a6 (mask -0x801) | Cleared by a size test. |
| 10 | `bit_10` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff4816dc (mask -0x401) | Cleared by a size test. |
| 3 | `bit_3` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff486c40 (or of 8) | Set by the firmware. |
| 2:0 | `sys_size` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) sites 0xff4817fc, 0xff4818c6 and 0xff4818d6 (deposit, width 3 at bit 0; value 0 below 0x40, 1 below 0x80, 2 below 0x100, 3 below 0x200, 4 below 0x400, 5 below 0x800, 6 below 0x1000, else 7) | System size class derived from a 16-bit count the routine extracts from bits 16:1 of its argument. |

### Register `dir_presvec_dqlp`

Four presence-vector registers 0x10 apart. The firmware writes entry i with the same word it writes to entry i of the node-present table; for a one-node system word 0 is 1 (inferred) and the others 0. Only the group of four that holds the node's own number is written here. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

Array of 4 registers, stride 16.

### Register `dir_locvec_dqlp`

Eight local-vector registers 0x10 apart, all set to ones at initialisation. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

Array of 8 registers, stride 16.

### Register `dir_privec_dqlp`

Eight registers 0x10 apart written with constants in order: 0x4bfff, 0xc96f25b, 0xfffffff, 0x96ffff, 0, 0, 0x4803f, 0x48000. Not all ones, so the writes do not simply open access to every node; the field layout is not read. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

Array of 8 registers, stride 16.

### Register `dir_timer_dqlp`

Written once with 0x1000 (bit 12). Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

### Register `amo_cfg_0`

AMO cache configuration: the firmware reads it and sets bits 3:2. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3:2 | `bits_3_2` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff482c60 (or of 0xc) | Set by the firmware; the PROM name suggests the two little-endian enables. |

### Register `x_bist_h`

Memory test pattern register, high half; written with the arm bit. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value. Four ports 0x1_0000 apart (offsets 0x3_8xxx, 0x4_8xxx, 0x5_8xxx, 0x6_8xxx).

Array of 4 registers, stride 65536.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 43 | `arm` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff47bfa6 (or of 0x80000000000, the high registers only) | Set on the high registers to start that port. |
| 41 | `bit_41` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47bf60 (a byte shifted left by 0x29) | One byte of the test description, in bit 41. |
| 40 | `bit_40` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47bf60 (a byte shifted left by 0x28) | One byte of the test description, in bit 40. |
| 39:0 | `pattern` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47bf60 (mask 0xffffffffff) | Test data pattern from the test description. |

### Register `x_bist_l`

Memory test pattern register, low half; same value without the arm bit. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value. Four ports 0x1_0000 apart (offsets 0x3_8xxx, 0x4_8xxx, 0x5_8xxx, 0x6_8xxx).

Array of 4 registers, stride 65536.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41 | `bit_41` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47bf60 (a byte shifted left by 0x29) | One byte of the test description, in bit 41. |
| 40 | `bit_40` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47bf60 (a byte shifted left by 0x28) | One byte of the test description, in bit 40. |
| 39:0 | `pattern` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47bf60 (mask 0xffffffffff) | Test data pattern from the test description. |

### Register `x_bist_err_h`

Memory test error register, high half, read after a failure; reads 0 on a pass. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value. Four ports 0x1_0000 apart (offsets 0x3_8xxx, 0x4_8xxx, 0x5_8xxx, 0x6_8xxx).

Array of 4 registers, stride 65536.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 40 | `val` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47d260 (extr.u 0x28, 1 after each read, sites such as 0xff47d6bc) | Set when the port recorded an error; the firmware reads the pattern only then. |
| 39:0 | `pat` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47d260 (mask 0xffffffffff on the value, compared with the expected pattern) | Pattern bits the port saw; 40 bits. |

### Register `x_bist_err_l`

Memory test error register, low half, read after a failure; reads 0 on a pass. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value. Four ports 0x1_0000 apart (offsets 0x3_8xxx, 0x4_8xxx, 0x5_8xxx, 0x6_8xxx).

Array of 4 registers, stride 65536.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 40 | `val` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47d260 (extr.u 0x28, 1 after each read, sites such as 0xff47d6bc) | Set when the port recorded an error; the firmware reads the pattern only then. |
| 39:0 | `pat` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47d260 (mask 0xffffffffff on the value, compared with the expected pattern) | Pattern bits the port saw; 40 bits. |

### Register `y_bist_h`

Y-side twin of X_BIST_H. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value. Four ports 0x1_0000 apart (offsets 0x3_8xxx, 0x4_8xxx, 0x5_8xxx, 0x6_8xxx).

Array of 4 registers, stride 65536.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 43 | `arm` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff47bfa6 (or of 0x80000000000, the high registers only) | Set on the high registers to start that port. |
| 41 | `bit_41` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47bf60 (a byte shifted left by 0x29) | One byte of the test description, in bit 41. |
| 40 | `bit_40` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47bf60 (a byte shifted left by 0x28) | One byte of the test description, in bit 40. |
| 39:0 | `pattern` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47bf60 (mask 0xffffffffff) | Test data pattern from the test description. |

### Register `y_bist_l`

Y-side twin of X_BIST_L. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value. Four ports 0x1_0000 apart (offsets 0x3_8xxx, 0x4_8xxx, 0x5_8xxx, 0x6_8xxx).

Array of 4 registers, stride 65536.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41 | `bit_41` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47bf60 (a byte shifted left by 0x29) | One byte of the test description, in bit 41. |
| 40 | `bit_40` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47bf60 (a byte shifted left by 0x28) | One byte of the test description, in bit 40. |
| 39:0 | `pattern` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47bf60 (mask 0xffffffffff) | Test data pattern from the test description. |

### Register `y_bist_err_h`

Memory test error register, high half, read after a failure; reads 0 on a pass. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value. Four ports 0x1_0000 apart (offsets 0x3_8xxx, 0x4_8xxx, 0x5_8xxx, 0x6_8xxx).

Array of 4 registers, stride 65536.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 40 | `val` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47d260 (extr.u 0x28, 1 after each read, sites such as 0xff47d6bc) | Set when the port recorded an error; the firmware reads the pattern only then. |
| 39:0 | `pat` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47d260 (mask 0xffffffffff on the value, compared with the expected pattern) | Pattern bits the port saw; 40 bits. |

### Register `y_bist_err_l`

Memory test error register, low half, read after a failure; reads 0 on a pass. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value. Four ports 0x1_0000 apart (offsets 0x3_8xxx, 0x4_8xxx, 0x5_8xxx, 0x6_8xxx).

Array of 4 registers, stride 65536.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 40 | `val` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47d260 (extr.u 0x28, 1 after each read, sites such as 0xff47d6bc) | Set when the port recorded an error; the firmware reads the pattern only then. |
| 39:0 | `pat` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff47d260 (mask 0xffffffffff on the value, compared with the expected pattern) | Pattern bits the port saw; 40 bits. |

### Register `amo_cfg_1`

AMO cache configuration: the firmware reads it and sets bits 3:2. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3:2 | `bits_3_2` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff482c60 (or of 0xc) | Set by the firmware; the PROM name suggests the two little-endian enables. |

### Register `dir_config_dqrp`

Twin of DIR_CONFIG_DQLP; the firmware writes the same value. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

### Register `dir_presvec_dqrp`

Twin of DIR_PRESVEC_DQLP in the right-hand block, same values, written right after each left-hand entry. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

Array of 4 registers, stride 16.

### Register `dir_locvec_dqrp`

Eight registers 0x10 apart, all set to ones. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

Array of 8 registers, stride 16.

### Register `dir_privec_dqrp`

Twin of DIR_PRIVEC_DQLP, same values. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

Array of 8 registers, stride 16.

### Register `dir_timer_dqrp`

Twin of DIR_TIMER_DQLP. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

### Register `amo_cfg_2`

AMO cache configuration: the firmware reads it and sets bits 3:2. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3:2 | `bits_3_2` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff482c60 (or of 0xc) | Set by the firmware; the PROM name suggests the two little-endian enables. |

### Register `amo_cfg_3`

AMO cache configuration: the firmware reads it and sets bits 3:2. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3:2 | `bits_3_2` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff482c60 (or of 0xc) | Set by the firmware; the PROM name suggests the two little-endian enables. |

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
| 26 | `rtc3_int` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | Pending RTC comparator 3 interrupt. |
| 25 | `rtc2_int` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | Pending RTC comparator 2 interrupt. |
| 24 | `rtc1_int` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | Pending RTC comparator 1 interrupt. |
| 23 | `rtc0_int` | inferred |  | SAL 5.04 PROM site 0xffa31d96 (alias write 0x800000 right after RTC0's enable is cleared) | Pending RTC comparator 0 interrupt, from the sequence and from Linux numbering comparators 1 to 3 as bits 24 to 26. Name is ours. |
| 21 | `bit21` | inferred |  | SAL 5.04 PROM site 0xffa31506 (read), 0xffa31566 (clear through the alias, 0x200000) | Read by the PROM's INIT handling before it forwards INIT to the other processors, cleared through the alias. Meaning unknown; name is ours. |
| 20 | `uart_int` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | Pending junk-bus UART interrupt. |
| 8 | `bit8` | inferred |  | SAL 5.04 PROM site 0xffa32816 (write to the register), 0xffa23a20 (mask 0x7ef) | As bit 5. Name is ours. |
| 5 | `bit5` | inferred |  | SAL 5.04 PROM site 0xffa32996 (write to the register), 0xffa23a20 (mask 0x7ef) | In the PROM's error mask 0x7ef; the PROM also writes this bit to the register itself in its express-path workaround. Name is ours. |
| 3 | `bit3` | inferred |  | SAL 5.04 PROM site 0xffa0bb16 and 0xffa0bb46 | The PROM writes 8 to the alias (and to the overflow alias) of another node when it clears a processor-interface error before a remote access. Role inferred; name is ours. |

### Register `event_occurred_alias`

Clears pending events: the kernel writes the bits it wants cleared here and never reads it. That a one clears and a zero leaves a bit alone is inferred from the kernel writing back exactly the bits it read as set (interrupt acknowledge) and a single bit to clear one RTC event (the mmtimer driver). Neither the kernel nor the header says what a read returns.

### Register `junk_bus_time`

Junk-bus access timing, written once by the first-stage firmware with 0xffff_ffff_0003. Meaning of the value is inferred from the PROM name; the hardware accepts the store. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

### Register `junk_bus_led_data`

Four registers, one per slice, 0x80 apart, that the firmware reads only to remember the progress code it last wrote while it waits on a lock. Any value is accepted. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

Array of 4 registers, stride 128.

### Register `asic_to_l1_data`

L1 UART transmit data: eight packet bytes per write, padded with 0x7e after the frame. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

### Register `asic_to_l1_status`

L1 UART transmit status: bit 0 set means busy; the firmware polls it clear before each write, 10 microseconds apart, for up to 5,000,000 microseconds. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `busy` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff4a2d20 (poll loop) | Set while the previous word is still being sent. |

### Register `l1_to_asic_data`

L1 UART receive data: eight bytes per word, the first byte in bits 7:0. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

### Register `l1_to_asic_status`

L1 UART receive status: bit 0 set means a word is waiting; the firmware writes 0 to release it. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `data_ready` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4a30b0 | A received word is waiting. |

### Register `rack_slot_data`

Rack and slot data provided by the L1 controller; the firmware reads it only on paths this page does not reach on a normal boot. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:16 | `byte` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4a9010 | Copied to an output word. |
| 15:4 | `number` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4a9010 (value + 1) | Value plus one is stored. |
| 3:1 | `code` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4a9010 (index into an eight-entry table) | Index into the table 7, 10, 13, 20, 23, 30, 33, 36. |
| 0 | `bit0` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4a9010 | Copied to an output word. |

### Register `gc_src_ctrl`

Clock source control for the real-time clock. The PROM converts counter ticks to microseconds as counter * (max_count * 10 + 10) / 1000, so with max_count 4 the counter advances 20 ticks per microsecond. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 33:32 | `source_sel` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4a9810 (writes 1 << 32) | The firmware writes 1 at bit 32; the two-bit width comes from the PROM name table. |
| 13:4 | `max_count` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) helper 0xff41ffa0 (extr.u 4, 10) | The firmware writes 4 and reads it back for every time conversion. |
| 0 | `enable_counter` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4a9810 (value 0x1_0000_0041) | Set to start the counter. |

### Register `lb_pi_gclk_sel`

The firmware writes 0 to it once, in the routine that prepares the CRB message control word during the revision check of the third stage, before it writes that word. Plain 64-bit storage satisfies it. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

### Register `ipi_access`

Which processors may send interprocessor interrupts to this one: four registers, one per processor slice (SH2_IPI_ACCESS0 to 3). Defined by the header; the kernel files read never touch them, so the layout is unknown.

Array of 4 registers, stride 128.

### Register `node_id`

The node's identification word. Read by the firmware to find its own node number (bits 45:32) and the sharing parameters; written during the interconnect phase, and once by the memory controller set-up, which writes back the value it read with bits 47:46 cleared. Linux v5.3 does not define it for SHub 2. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 55 | `range_check` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4a9880 (set) | Set by the firmware in the interconnect phase. |
| 54 | `sharers_1k` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff5838b0, routine 0xff481280 | Clear selects a sharing domain of 512 nodes, set 2048. |
| 53:48 | `nodes_per_bit` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4aeaa0 (reads bits 53:49), routine 0xff4a9880 (writes 1, 2, 4, 8, 16 or 32) | Nodes per sharing-vector bit. |
| 47:46 | `sharing_mode` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4a9880 (written 0, 1, 2 or 3 by node count) | Sharing mode, set from the node count. The memory controller set-up also reads the word and writes it back with these two bits cleared (routine 0xff482c60, read 0xff48513c, deposit 0xff4851b6, write 0xff48526c). |
| 45:32 | `node_id` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff420290 (shift 0x20, mask from the table row), routine 0xff4a9880 (write, & 0x3fff) | This node's number. |
| 31:28 | `revision` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4adaf0 (returns bits 31:28) | Chip revision, returned by a method of the node table and stored; no test of its value found. |

### Register `node_present_table`

Present-node table: 128 consecutive 8-byte registers, each holding the presence word for a group of nodes in the node's sharing mode. The memory-controller set-up writes all of them once, in four-register groups, never reads them back, and does not poll; a one-node system has word 0 equal to 1 and the rest 0 (inferred). A later routine reads them. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux; no source defines the reset value.

Array of 128 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:0 | `nodes` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table, field-table entry for NODES (high bit 63, low bit 0); the meaning is the name, not read from code | Presence bits for the group of nodes: the whole 64-bit word. The bit layout depends on the sharing mode and is not decoded. |

### Register `vec_data`

Vector request data: the PROM stores the value to write here before a vector write. Plain storage satisfies it. The PROM reaches it only through the node's global window (even node id 0x3_0000_0000 | id << (40 - V), odd id the TIO form) and never forms the 0x2_ address; the offset is relative to that window. The name is the PROM's own register-name table, not Linux.

### Register `vec_parms`

Vector request command. The PROM polls bit 63 (busy) until it reads 0, up to 1024 reads, then stores the command: start bit 62, PIO id in bits 45:35 (0x1c8 for a read, 0x7b for a write), the remote register's byte offset in bits 34:3 (mask 0x7_ffff_fff8), the local network port in bit 1 (first route nibble minus one) and the request type in bit 0 (0 read, 1 write). A read command word is 0x4000_0e40_0000_0000 and a write command word 0x4000_03d8_0000_0001, ORed with the offset and port. The PROM reaches it only through the node's global window (even node id 0x3_0000_0000 | id << (40 - V), odd id the TIO form) and never forms the 0x2_ address; the offset is relative to that window. The name is the PROM's own register-name table, not Linux.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `busy` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) vector read 0xff419e80 (poll, branch on sign) | Reads 0 when the engine is idle; the PROM waits for 0 before it sends. |
| 62 | `start` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) command constants 0x4000_0e40_0000_0000 and 0x4000_03d8_0000_0001 | Set in every command the PROM stores. |
| 45:35 | `pio_id` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) status check (extr.u 35,11 compared with 456 at 0xff41ab06; 0x7b for a write) | Request tag; the reply repeats it. 0x1c8 for a read, 0x7b for a write. |
| 34:3 | `address` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) address mask 0x7_ffff_fff8 | The remote register's byte offset. |
| 1 | `ni_port` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) low bits (first route nibble - 1) * 2 | Local network port the request leaves by (0 = NI0, 1 = NI1); the field's name is from the PROM's register table, the bit from the value the PROM stores. |
| 0 | `type` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) command constants (write ends in 1, read in 0) | Request type: 0 read, 1 write. |

### Register `vec_route`

Vector request route: the PROM stores the route with its first nibble dropped (route >> 4), or 0xf_0000_0000 when nothing is left. The PROM reaches it only through the node's global window (even node id 0x3_0000_0000 | id << (40 - V), odd id the TIO form) and never forms the 0x2_ address; the offset is relative to that window. The name is the PROM's own register-name table, not Linux.

### Register `mcast_inv_config`

Written with 0 in the routing-table writer, after SH2_MCAST_MASK, when the record halfword at +8 has bits 0 and 3 clear. Plain 64-bit storage satisfies it; reached through the node's global window. Offset in the local window (add 0x2_0000_0000).

### Register `mcast_mask`

Read and written back with its byte fields cleared in the routing-table writer, under the same condition as SH2_MCAST_INV_CONFIG. Plain 64-bit storage satisfies it; reached through the node's global window. The field positions are not decoded. Offset in the local window (add 0x2_0000_0000).

### Register `vec_rddata`

Vector reply data. The PROM stores 0xdeadbeefdeadbeef here before a read request and reads the answer when the status turns valid. The PROM reaches it only through the node's global window (even node id 0x3_0000_0000 | id << (40 - V), odd id the TIO form) and never forms the 0x2_ address; the offset is relative to that window. The name is the PROM's own register-name table, not Linux.

### Register `vec_status`

Vector reply status. The PROM stores 0 (clears valid) and requires bit 63 to read 0, then polls it up to 1024 times, waiting 100 before each read (unit of the delay routine inferred as microseconds); on a valid reply it checks bit 62, the type in bits 2:0, the PIO id in bits 45:35 and the address echo in bits 34:3. The PROM reaches it only through the node's global window (even node id 0x3_0000_0000 | id << (40 - V), odd id the TIO form) and never forms the 0x2_ address; the offset is relative to that window. The name is the PROM's own register-name table, not Linux.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) vector read 0xff419e80 (sign test) | Reply received; cleared by a store of 0. |
| 62 | `overrun` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) tbit 62 at 0xff41aa96 | Set means the PROM returns -2. |
| 45:35 | `pio_id` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) extr.u 35,11 at 0xff41ab06 | The request's tag repeated: 0x1c8 for a read reply, 0x7b for a write reply. |
| 34:3 | `address` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) xor and mask 0x7_ffff_fff8 at 0xff41ab20 | The request's address repeated. |
| 2:0 | `type` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) and 7 at 0xff41aab0 | Reply type: 0 for a read reply, 1 for a write reply; 4, 5 and 6 are errors the PROM maps to -4, -5, -6; every other value is -3. What hardware means by 4 to 6 is unknown. |

### Register `int_cmp`

Compare values for RTC comparators 1, 2 and 3 (header names SH_INT_CMPB, SH_INT_CMPC, SH_INT_CMPD; the header titles them 'RTC compare value for processor B, C, D'). The interrupt fires when the clock reaches the value. The comparator for RTC 0 would sit 0x80 below these and is not defined in the header (unknown).

Array of 3 registers, stride 128.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 54:0 | `compare` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |  |

### Register `scratch1`

Node election word: each slice stores slice + 1 through the alias and loads this word; it wins if it reads its own value, and a loser carries on without the winner's set-up. The code needs the first store to stick, so plain storage behind both addresses lets every slice win. How the alias does that (a store that lands only on a zero word, or an OR) is unknown. This address is plain read-write storage for the later bit-41 and fatal-path updates. Neither load (ld8.acq at the first check, plain ld8 at the second) is a read-to-set instruction; that the chip does not treat a read of this address as read-to-set is inferred from the PROM using the alias for its writes. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

### Register `scratch1_alias`

Write path onto the SCRATCH1 word; the relation is inferred from the use. The PROM only stores here (slice + 1), never loads it; a model should make the first store stick. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

### Register `scratch2`

Firmware mailbox word for the L1 console link. Plain storage satisfies the code; the fields are how the 10.54 firmware uses it, names are ours. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `clear_bit` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff49ef20 (cleared), routine 0xff499650 (tested) | Cleared once by the firmware's handshake; the send routine 0xff499650 tests it and only when it is set toggles bit 16 of 0x1000_0e00 around a transmit. |
| 62:58 | `rx_index` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4a7a20 (set to 7), routine 0xff4a30b0 (read, decrement) | Index of the next byte to take from the current 8-byte receive word; 7 after reset of the link. |
| 54:50 | `channel` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff49a130 | Index of the channel with a pending packet. |
| 49:42 | `sequence` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff49ef20 (read, increment modulo 256), routine 0xff49a130 (compare) | Receive sequence byte. |
| 41:39 | `state` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) sites 0xff674570 (SAL_A sets 7), routine 0xff49ef20 (tests for 7, clears), routine 0xff49a130 (tests for at least 2) | Mailbox state. |

### Register `scratch3`

Release side of the second firmware lock; the alias 0x08 above is the take side. Whether a read of the alias takes the lock in hardware is unknown; a plain pair that always reads 0 satisfies every access. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

### Register `scratch3_alias`

Take side of the second firmware lock. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

### Register `scratch4`

Release side of the node lock that guards SCRATCH6 and SCRATCH7. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

### Register `scratch4_alias`

Take side of the node lock; a plain register that always reads 0 satisfies every access. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

### Register `scratch5`

Claim bits of the second firmware lock: the firmware sets a bit to claim a resource (bit 0 for the barrier, bit 2 for the flash PROM, bit 7 for the console link, bit 0xf for a packet exchange). Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

### Register `scratch6`

Shared firmware word guarded by the node lock: slice present and arrival bits, the barrier flag and a per-slice-pair field. Plain storage; names of the fields are ours. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 52:50 | `pair1_state` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4b2850 (field starting at bit 0x32, width 3) | Three-bit field for odd slices. |
| 49:47 | `pair0_state` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4b2850 (field starting at bit 0x2f, width 3) | Three-bit field for even slices, set from a PAL-supplied value. |
| 34 | `barrier_busy` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4b2c90 (bit 0x22) | Barrier in progress. |
| 33:30 | `slice_arrived` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4b2c90 (sets bit 0x1e + slice) | Slice n has reached the barrier. |
| 29:26 | `slice_present` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4b2850 (sets bit 0x1a + slice), routine 0xff423920 (tests lower slices) | Slice n has started. |
| 24:21 | `pal_flags` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff42f4e0 (test of bit 21 + slice, called through 0xff4b3580) | Four bits assume slices 0 to 3; the code extracts a three-bit slice. Slice n's bit decides whether the PAL entry point is translated through RAM tables (bit set) or used unchanged. |

### Register `scratch7`

Second shared firmware word with the same lock cycle as SCRATCH6. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

### Register `scratch8`

Arrival flag of the first child in the firmware's tree barrier. The lowest present slice writes 0 before the first barrier. The barrier polls bit 0 until it equals the round value, or stores the round value itself when the child does not exist. Plain 64-bit storage satisfies every access found. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

### Register `scratch9`

Arrival flag of the second child in the firmware's tree barrier; used exactly like the first child's flag. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

### Register `scratch24`

Holds the address of the firmware's node-addressing table row (the low 32 bits of the row address with bit 63 set); every later node-number read loads the row through it. The firmware reads it back, so it must store all 64 bits. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

### Register `crb_message_control`

The CRB message control word. The firmware reaches it several ways: the node set-up method clears bits 2:1, the node id change replaces bits 23:16 with 0x3b and ORs in 0x17, the fatal reset path writes 0x1_0001_0000_0000, and the revision check of the third stage reads it and, unless bits 47:32 are non-zero and equal to bits 63:48, deposits a 16-bit value into each of those two fields (an argument, 40000 and 400 when it is -1, divided by a clock period) and writes it back. Plain 64-bit storage satisfies every access found. Offset in the local window (add 0x2_0000_0000) or the node's global window; the name is the PROM's own register-name table, not Linux.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:48 | `flush_duration` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff425680 (dep 16 bits at 48, site 0xff425986); register-name table (field SYSTEM_FLUSH_DURATION, 63:48) | A 16-bit field the third-stage revision check sets like the interval field; the argument is 400 when none is given. Position and name are the PROM table's and agree with the code; the meaning is inferred from the name. |
| 47:32 | `flush_interval` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff425680 (dep 16 bits at 32, site 0xff42591c); register-name table (field SYSTEM_FLUSH_INTERVAL, 47:32) | A 16-bit field the third-stage revision check sets from an argument divided by a clock period, rounded and limited to 1 to 65535; the argument is 40000 when none is given. Position and name are the PROM table's and agree with the code; the meaning is inferred from the name. |

### Register `crb_timeout_skid`

Coherent request buffer timeout skid, the SHub 2 counterpart of SHub 1's register of the same name (0x1_2000_0180). The node set-up method reads it once, ignores the value, and writes back (value with bits 63, 62 and 5:0 cleared) | 0xf00 | 6: bits 11:8 set, 6 in bits 5:0. Nothing reads it back. Any 64-bit value lets the PROM continue; plain storage satisfies it. The reset value is unknown (SHub 1's 7 comes from a different chip's header). The PROM reaches it through the node's global window (0x3_0000_0000 | nasid << (40 - V) for an even NASID: 0x3_2000_0180 for node 0). The PROM name table lists nine fields after the register name: RESET_SKID_COUNT, INCREMENT_ICC, DECREMENT_ICC, SKID_COUNT, the four timeout enables and SKID; the bit ranges of INCREMENT_ICC, DECREMENT_ICC and SKID_COUNT are in the name table's field table (record 835) and were not looked up for this register (bit 62, which the PROM clears, may belong to one of them; reading those field entries would settle it).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `reset_skid_count` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff4a9c60 (and with 0x7fff...; bit 62 at 0xff4a9c7c) | The PROM clears it; the name RESET_SKID_COUNT is in the PROM name table and SHub 1's header has the same bit. |
| 11:8 | `timeout_enables` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) sites 0xff4a9c80 to 0xff4a9ca6 (or of 0x800, 0x400, 0x200, 0x100) | Four bits the PROM sets. The name table lists PRB, IRB, WRB and RRB_TIMEOUT_ENABLE after the register name; that these are these bits, and their order, were not looked up in the field table (the entries of record 835 would settle it). |
| 5:0 | `skid` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff4a9cb6 (dep of 6 into bits 5:0); field name SKID is in the PROM name table after SH2_CRB_TIMEOUT_SKID | Skid limit; the PROM deposits 6. |

### Register `fsb_power_on_config`

Front-side-bus power-on configuration; the name is the PROM's register-name table. The node set-up method's clock helper reads it and takes the bus clock from bits 63:60: 0 gives 200,000,000 Hz, 2 gives 266,000,000, 4 gives 333,500,000, 6 gives 400,000,000, and any other value prints a message and gives 200,000,000. The method then picks the PI_CRB_STALL_SKID value (0x2005_1100) from the clock. A model returns 0 in bits 63:60. The meaning of the other bits is unknown. Offset in the local window (add 0x2_0000_0000).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:60 | `clock` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) clock helper 0xff420ce0 (the decode of 0, 2, 4 and 6); field name not read from the name table's field list | Bus clock code the PROM decodes to 200, 266, 333.5 or 400 MHz. The position is read from the code; the meaning is inferred from the use. |

### Register `fsb_symmetric_agent_status`

Which processor slices of the node are present. The firmware tests bit 0 and bit 1 for slices 0 and 1 and wants two equal non-zero reads in a row. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `cpu_1_active` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff425bb0 (k = 1) | Slice 1 present (meaning from the PROM name). |
| 0 | `cpu_0_active` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff425bb0 (k = 0) | Slice 0 present (meaning from the PROM name). |

### Register `pi_error_summary`

Read once on the PAL error-record path of the third stage, which is reached only when PAL procedure 25 reports an error record; the firmware tests bit 21 and stops there when it is clear. Reading 0 satisfies it. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

### Register `pi_uncorrected_detail_4`

Read only when bit 21 of the PI error summary word is set, on the PAL error-record path of the third stage. Bits 55:48 are compared with 3; a match stores bits 47:0 shifted left by 3 through the routine's pointer argument. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

### Register `pio_write_status`

PIO write status, four instances (SHub 2 nodes carry up to four processor slices). Note the kernel indexes them out of order: slices 0, 1, 2, 3 use instances 0, 2, 1, 3, in the setup code's table. The idle value is zero, not all ones. The write_error, multi_write_error, write_error_address and writes_ok fields are the SHub 1 header's; the SHub 2 layout was not read.

Array of 4 registers, stride 128.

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

Array of 4 registers, stride 128.

### Register `address_mode`

V, the node-addressing selector: the PROM reads it before forming any global or TIO address and uses it unmasked as an index into a five-entry table, so it must read 0 to 4 (devices/shub/shub2.md section 1 gives the shifts for each value). Real value unknown. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

### Register `firmware_remap`

Remote flash remap: the PROM writes the enable bit and a 9-bit field it takes from bits 32:24 of its argument. Meaning of the fields is inferred from the PROM name. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 60 | `enable` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff420910 (bit 60 set by the write) | Set by the PROM's write. |
| 32:24 | `offset` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff420910 (mask 0x1ff000000) | Bits 32:24 of the remap argument; meaning inferred from the PROM name. |

### Register `processor_type`

The first-stage firmware reads it and compares the whole word with zero to choose which bit pair of the PAL argument becomes the slice number in cr.lid (zero: bits 2:1, else bits 3:2). Meaning of the bit is inferred from the PROM name. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `code` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) site 0xff674806 (cmp.eq of the whole word with 0, no mask) | Zero selects argument bits 2:1, non-zero bits 3:2. The code does not isolate bit 0; the position comes from the PROM name table. |

### Register `bt_eng_csr`

Block transfer engine control and status, one per engine, SHub 2 (four engines, SH2_BT_ENG_CSR_0 to 3). Unlike SHub 1 the kernel starts a transfer with one store here: busy, the mode shifted left by 24, and the length in cache lines in the low bits. The kernel reads it for busy and error; the engine's error code sits in bits 41:36 (kernel's BTE_ERR_BITS).

Array of 4 registers, stride 65536.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 41:36 | `error_code` | inferred |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | Six-bit error code; non-zero means error. Bits: 1 short response, 2 long response, 4 (RESP_DSP), 8 access, 0x10 CRB timeout, 0x20 NACK limit (kernel BTEFAIL_SH2_* names). Whether the hardware also sets the error flag at bit 16 when this field is non-zero is unknown: the kernel's SHub 2 status decode ORs the flag in itself when the code is non-zero. |
| 28 | `notify` | inferred |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | The kernel's notify mode bit is bit 4, so it lands at bit 28. The kernel always sets it. |
| 24 | `zero_fill` | inferred |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | The kernel shifts its mode word left by 24; its zero-fill mode bit is bit 0, so it lands here. |
| 20 | `busy` | inferred |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | Busy: same position as SHub 1's status register in the kernel's macros. |
| 16 | `error` | inferred |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | Error flag: the kernel tests the same IBLS_ERROR bit position on both chips. |
| 15:0 | `length` | inferred |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset | Length in cache lines, as in the SHub 1 status register. The kernel keeps one length width for both chips (BTE_LEN_MASK, 16 bits). |

### Register `bt_eng_src`

BTE source address, per engine. The kernel converts the physical address to the network address form first (nasid moved to bit 40 upward, the bank-select bits moved to bit 36).

Array of 4 registers, stride 65536.

### Register `bt_eng_dest`

BTE destination address, per engine; same conversion as the source.

Array of 4 registers, stride 65536.

### Register `bt_eng_notify`

BTE notification address, per engine; same conversion.

Array of 4 registers, stride 65536.

### Register `ni_llp_stat`

Link status. The PROM treats a low nibble of 0xe as a link that is up and any other value as down. One register per network port, NI0 at this offset and NI1 0x2000 further on. The PROM reaches it through the vector routines (a plain access at the node's global window for the local node, a vector request for a remote one), never at the 0x2_ address; the name is the PROM's own register-name table, not Linux.

Array of 2 registers, stride 8192.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3:0 | `link_state` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) port test 0xff4690b0 | 0xe: up. The SHub 1 and the TIO's link block use 9 for the same test. |

### Register `ni_llp_reset_en`

Link reset enable. The partition fences write 0 to a port with no neighbour or a foreign one and 1 to the others, and never read it back. The PROM reads bit 0 of it for each port of a node whose SCRATCH1 bit 40 is set (0xff46a120) and records the inverse; the local node's word has bit 40 clear in the first crawl, so it is read only for a neighbour that was already numbered. A model returns bit 0 set. One register per network port, NI0 at this offset and NI1 0x2000 further on. Reached through the vector routines, never at the 0x2_ address; the name is the PROM's own register-name table, not Linux.

Array of 2 registers, stride 8192.

### Register `ni_llp_err`

Link error register. The PROM reads it; when bit 35 is set it stores the value back with bit 35 cleared and reads again, and a bit that stays set means the port is down. One register per network port, NI0 at this offset and NI1 0x2000 further on. Reached through the vector routines, never at the 0x2_ address; the name is the PROM's own register-name table, not Linux.

Array of 2 registers, stride 8192.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 60 | `wire_overflow` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 845 (SH2_NI0_LLP_ERR), field table entries read from the image | Field WIRE_OVERFLOW. Name only: the table gives the name and the bit range, not the meaning. |
| 59:36 | `wire_cnt` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 845 (SH2_NI0_LLP_ERR), field table entries read from the image | Field WIRE_CNT. Name only: the table gives the name and the bit range, not the meaning. |
| 35 | `power_not_ok` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 845 (SH2_NI0_LLP_ERR), field table entries read from the image | Field POWER_NOT_OK. The bit the PROM tests, clears by writing back and re-reads (a bit that stays set means the port is down). Name only: the table gives the name and the bit range, not the meaning. |
| 34 | `squash` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 845 (SH2_NI0_LLP_ERR), field table entries read from the image | Field SQUASH. Name only: the table gives the name and the bit range, not the meaning. |
| 33 | `rcv_link_reset` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 845 (SH2_NI0_LLP_ERR), field table entries read from the image | Field RCV_LINK_RESET. Name only: the table gives the name and the bit range, not the meaning. |
| 32 | `retry_timeout` | established |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 845 (SH2_NI0_LLP_ERR), field table entries read from the image | Field RETRY_TIMEOUT. Name only: the table gives the name and the bit range, not the meaning. |

### Register `ni_llp_err1`

Link error counter word 1, read by the link-quality check (0xff469760); a rise of more than 50 between two reads fails the link. Low 32 bits kept. One register per network port, NI0 at this offset and NI1 0x2000 further on. Reached through the vector routines, never at the 0x2_ address; the name is the PROM's own register-name table, not Linux.

Array of 2 registers, stride 8192.

### Register `ni_llp_err2`

Link error counter word 2, read by the link-quality check; as ni_llp_err1. One register per network port, NI0 at this offset and NI1 0x2000 further on. Reached through the vector routines, never at the 0x2_ address; the name is the PROM's own register-name table, not Linux.

Array of 2 registers, stride 8192.

### Register `ni0_link_probe`

Four 64-bit words the port test reads, each up to 128 times until bits 22:16 are non-zero (skipped when CPU ID register 2 holds the simulator marker). Their meaning is unknown; the name is ours. Offset in the local window (add 0x2_0000_0000).

Array of 4 registers, stride 16.

### Register `ni1_link_probe`

Four 64-bit words the port test reads, each up to 128 times until bits 22:16 are non-zero (skipped when CPU ID register 2 holds the simulator marker). Their meaning is unknown; the name is ours. Offset in the local window (add 0x2_0000_0000).

Array of 4 registers, stride 16.

### Register `iilb_local_table`

Local routing table of the IILB unit (SH2_IILB_LOCAL_TABLE in the PROM's table): 256 doublewords; entry j is the direction nibble for destination node j (low 8 bits of the node number) with VALID (bit 63) set. The PROM stores 0x800000000000000f at entry 0 and writes the other entries from per-port route arrays it builds before this step; which route values a lone node gets is unknown. Plain 64-bit storage satisfies every access found; reached through the node's global window, route 0. Offset in the local window (add 0x2_0000_0000). Layout: DIR0 bits 3:0, V0 bit 4 (NI_SEL0 bit 5); positions are from the PROM's field table, which was not traced. Details: devices/shub/shub2-ni-routing-tables.md.

Array of 256 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | VALID. The PROM sets it in every entry it stores; the position is from the PROM's field table, not traced. |
| 4 | `v0` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | V0. The PROM never sets it in the NI tables; meaning unknown. |
| 3:0 | `dir0` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | Direction for the next chip. 0xf, the value the PROM compares with, is read as no outgoing port (inferred). |

### Register `iilb_global_table`

Global routing table of the IILB unit (SH2_IILB_GLOBAL_TABLE in the PROM's table): 256 doublewords; entry j comes from the j-th byte of the second per-port route array, with VALID (bit 63) set when the nibble is not 0xf (global store rule not independently checked). What j indexes is unknown (SHub 1 indexes its global table by the high node-number bits); which route values a lone node gets is unknown. Plain 64-bit storage satisfies every access found; reached through the node's global window, route 0. Offset in the local window (add 0x2_0000_0000). Layout: DIR0 bits 3:0, V0 bit 4 (NI_SEL0 bit 5); positions are from the PROM's field table, which was not traced. Details: devices/shub/shub2-ni-routing-tables.md.

Array of 256 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | VALID. The PROM sets it in every entry it stores; the position is from the PROM's field table, not traced. |
| 4 | `v0` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | V0. The PROM never sets it in the NI tables; meaning unknown. |
| 3:0 | `dir0` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | Direction for the next chip. 0xf, the value the PROM compares with, is read as no outgoing port (inferred). |

### Register `iilb_over_ride_table`

Override entry of the IILB unit (SH2_IILB_OVER_RIDE_TABLE in the PROM's table). The PROM writes 0 to it after the tables, and again after the multicast words when the record halfword at +8 has bits 0 and 3 clear. Plain 64-bit storage satisfies it. Offset in the local window (add 0x2_0000_0000); field layout not traced.

### Register `pi_local_table`

Local routing table of the PI unit (SH2_PI_LOCAL_TABLE in the PROM's table): 256 doublewords; entry j is the direction nibble for destination node j (low 8 bits of the node number) with VALID (bit 63) set. The PROM stores 0x800000000000000f at entry 0 and writes the other entries from per-port route arrays it builds before this step; which route values a lone node gets is unknown. Plain 64-bit storage satisfies every access found; reached through the node's global window, route 0. Offset in the local window (add 0x2_0000_0000). Layout: DIR0 bits 3:0, V0 bit 4 (NI_SEL0 bit 5, DIR1 bits 11:8, V1 bit 12, NI_SEL1 bit 13); positions are from the PROM's field table, which was not traced. Details: devices/shub/shub2-ni-routing-tables.md.

Array of 256 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | VALID. The PROM sets it in every entry it stores; the position is from the PROM's field table, not traced. |
| 4 | `v0` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | V0. The PROM never sets it in the NI tables; meaning unknown. |
| 3:0 | `dir0` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | Direction for the next chip. 0xf, the value the PROM compares with, is read as no outgoing port (inferred). |

### Register `pi_global_table`

Global routing table of the PI unit (SH2_PI_GLOBAL_TABLE in the PROM's table): 256 doublewords; entry j comes from the j-th byte of the second per-port route array, with VALID (bit 63) set when the nibble is not 0xf (global store rule not independently checked). What j indexes is unknown (SHub 1 indexes its global table by the high node-number bits); which route values a lone node gets is unknown. Plain 64-bit storage satisfies every access found; reached through the node's global window, route 0. Offset in the local window (add 0x2_0000_0000). Layout: DIR0 bits 3:0, V0 bit 4 (NI_SEL0 bit 5, DIR1 bits 11:8, V1 bit 12, NI_SEL1 bit 13); positions are from the PROM's field table, which was not traced. Details: devices/shub/shub2-ni-routing-tables.md.

Array of 256 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | VALID. The PROM sets it in every entry it stores; the position is from the PROM's field table, not traced. |
| 4 | `v0` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | V0. The PROM never sets it in the NI tables; meaning unknown. |
| 3:0 | `dir0` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | Direction for the next chip. 0xf, the value the PROM compares with, is read as no outgoing port (inferred). |

### Register `pi_over_ride_table`

Override entry of the PI unit (SH2_PI_OVER_RIDE_TABLE in the PROM's table). The PROM writes 0 to it after the tables, and again after the multicast words when the record halfword at +8 has bits 0 and 3 clear. Plain 64-bit storage satisfies it. Offset in the local window (add 0x2_0000_0000); field layout not traced.

### Register `ni0_local_table`

Local routing table of the NI0 unit (SH2_NI0_LOCAL_TABLE in the PROM's table): 256 doublewords; entry j is the direction nibble for destination node j (low 8 bits of the node number) with VALID (bit 63) set. The PROM stores 0x800000000000000f at entry 0 and writes the other entries from per-port route arrays it builds before this step; which route values a lone node gets is unknown. Plain 64-bit storage satisfies every access found; reached through the node's global window, route 0. Offset in the local window (add 0x2_0000_0000). Layout: DIR0 bits 3:0, V0 bit 4 (no other field); positions are from the PROM's field table, which was not traced. Details: devices/shub/shub2-ni-routing-tables.md.

Array of 256 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | VALID. The PROM sets it in every entry it stores; the position is from the PROM's field table, not traced. |
| 4 | `v0` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | V0. The PROM never sets it in the NI tables; meaning unknown. |
| 3:0 | `dir0` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | Direction for the next chip. 0xf, the value the PROM compares with, is read as no outgoing port (inferred). |

### Register `ni0_global_table`

Global routing table of the NI0 unit (SH2_NI0_GLOBAL_TABLE in the PROM's table): 256 doublewords; entry j comes from the j-th byte of the second per-port route array, with VALID (bit 63) set when the nibble is not 0xf (global store rule not independently checked). What j indexes is unknown (SHub 1 indexes its global table by the high node-number bits); which route values a lone node gets is unknown. Plain 64-bit storage satisfies every access found; reached through the node's global window, route 0. Offset in the local window (add 0x2_0000_0000). Layout: DIR0 bits 3:0, V0 bit 4 (no other field); positions are from the PROM's field table, which was not traced. Details: devices/shub/shub2-ni-routing-tables.md.

Array of 256 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | VALID. The PROM sets it in every entry it stores; the position is from the PROM's field table, not traced. |
| 4 | `v0` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | V0. The PROM never sets it in the NI tables; meaning unknown. |
| 3:0 | `dir0` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | Direction for the next chip. 0xf, the value the PROM compares with, is read as no outgoing port (inferred). |

### Register `ni0_over_ride_table`

Override entry of the NI0 unit (SH2_NI0_OVER_RIDE_TABLE in the PROM's table). The PROM writes 0 to it after the tables, and again after the multicast words when the record halfword at +8 has bits 0 and 3 clear. Plain 64-bit storage satisfies it. Offset in the local window (add 0x2_0000_0000); field layout not traced.

### Register `ni1_local_table`

Local routing table of the NI1 unit (SH2_NI1_LOCAL_TABLE in the PROM's table): 256 doublewords; entry j is the direction nibble for destination node j (low 8 bits of the node number) with VALID (bit 63) set. The PROM stores 0x800000000000000f at entry 0 and writes the other entries from per-port route arrays it builds before this step; which route values a lone node gets is unknown. Plain 64-bit storage satisfies every access found; reached through the node's global window, route 0. Offset in the local window (add 0x2_0000_0000). Layout: DIR0 bits 3:0, V0 bit 4 (no other field); positions are from the PROM's field table, which was not traced. Details: devices/shub/shub2-ni-routing-tables.md.

Array of 256 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | VALID. The PROM sets it in every entry it stores; the position is from the PROM's field table, not traced. |
| 4 | `v0` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | V0. The PROM never sets it in the NI tables; meaning unknown. |
| 3:0 | `dir0` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | Direction for the next chip. 0xf, the value the PROM compares with, is read as no outgoing port (inferred). |

### Register `ni1_global_table`

Global routing table of the NI1 unit (SH2_NI1_GLOBAL_TABLE in the PROM's table): 256 doublewords; entry j comes from the j-th byte of the second per-port route array, with VALID (bit 63) set when the nibble is not 0xf (global store rule not independently checked). What j indexes is unknown (SHub 1 indexes its global table by the high node-number bits); which route values a lone node gets is unknown. Plain 64-bit storage satisfies every access found; reached through the node's global window, route 0. Offset in the local window (add 0x2_0000_0000). Layout: DIR0 bits 3:0, V0 bit 4 (no other field); positions are from the PROM's field table, which was not traced. Details: devices/shub/shub2-ni-routing-tables.md.

Array of 256 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | VALID. The PROM sets it in every entry it stores; the position is from the PROM's field table, not traced. |
| 4 | `v0` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | V0. The PROM never sets it in the NI tables; meaning unknown. |
| 3:0 | `dir0` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | Direction for the next chip. 0xf, the value the PROM compares with, is read as no outgoing port (inferred). |

### Register `ni1_over_ride_table`

Override entry of the NI1 unit (SH2_NI1_OVER_RIDE_TABLE in the PROM's table). The PROM writes 0 to it after the tables, and again after the multicast words when the record halfword at +8 has bits 0 and 3 clear. Plain 64-bit storage satisfies it. Offset in the local window (add 0x2_0000_0000); field layout not traced.

### Register `md_local_table`

Local routing table of the MD unit (SH2_MD_LOCAL_TABLE in the PROM's table): 256 doublewords; entry j is the direction nibble for destination node j (low 8 bits of the node number) with VALID (bit 63) set. The PROM stores 0x800000000000000f at entry 0 and writes the other entries from per-port route arrays it builds before this step; which route values a lone node gets is unknown. Plain 64-bit storage satisfies every access found; reached through the node's global window, route 0. Offset in the local window (add 0x2_0000_0000). Layout: DIR0 bits 3:0, V0 bit 4 (NI_SEL0 bit 5, DIR1 bits 11:8, V1 bit 12, NI_SEL1 bit 13); positions are from the PROM's field table, which was not traced. Details: devices/shub/shub2-ni-routing-tables.md.

Array of 256 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | VALID. The PROM sets it in every entry it stores; the position is from the PROM's field table, not traced. |
| 4 | `v0` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | V0. The PROM never sets it in the NI tables; meaning unknown. |
| 3:0 | `dir0` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | Direction for the next chip. 0xf, the value the PROM compares with, is read as no outgoing port (inferred). |

### Register `md_global_table`

Global routing table of the MD unit (SH2_MD_GLOBAL_TABLE in the PROM's table): 256 doublewords; entry j comes from the j-th byte of the second per-port route array, with VALID (bit 63) set when the nibble is not 0xf (global store rule not independently checked). What j indexes is unknown (SHub 1 indexes its global table by the high node-number bits); which route values a lone node gets is unknown. Plain 64-bit storage satisfies every access found; reached through the node's global window, route 0. Offset in the local window (add 0x2_0000_0000). Layout: DIR0 bits 3:0, V0 bit 4 (NI_SEL0 bit 5, DIR1 bits 11:8, V1 bit 12, NI_SEL1 bit 13); positions are from the PROM's field table, which was not traced. Details: devices/shub/shub2-ni-routing-tables.md.

Array of 256 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `valid` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | VALID. The PROM sets it in every entry it stores; the position is from the PROM's field table, not traced. |
| 4 | `v0` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | V0. The PROM never sets it in the NI tables; meaning unknown. |
| 3:0 | `dir0` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) register-name table record 879 and its neighbours (names), routines 0xff46a910 (slot 0x1d8, the writer), 0xff46ae30 and 0xff46afc6 (loops 0 to 255) | Direction for the next chip. 0xf, the value the PROM compares with, is read as no outgoing port (inferred). |

### Register `md_over_ride_table`

Override entry of the MD unit (SH2_MD_OVER_RIDE_TABLE in the PROM's table). The PROM writes 0 to it after the tables, and again after the multicast words when the record halfword at +8 has bits 0 and 3 clear. Plain 64-bit storage satisfies it. Offset in the local window (add 0x2_0000_0000); field layout not traced.

### Register `xnni0_vcswitch_flow`

Crossbar network-interface virtual-channel switch flow word, one per port (the second is SH2_XNNI1_VCSWITCH_FLOW in the PROM's table). The firmware reads each and writes it back XORed with 0x100_0000 (bit 24) on the lowest present slice during the router clear before the barrier. The routing-table writer (routine 0xff46a910, site 0xff46c3dc) also reads and writes each back with bit 0 set, when bit 5 of its port block's byte +3 is set. The PROM names the fields CREDIT_MGR_ENABLE, IILB_VCFIFO_SWITCH, MD_VCFIFO_SWITCH, PI_VCFIFO_SWITCH and NI_VCFIFO_DATELINE_SWITCH; their positions are not decoded. Plain 64-bit storage satisfies every access found. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux.

Array of 2 registers, stride 512.

### Register `xnni_reg_5003_0520`

Crossbar network-interface word the routing-table writer reads and writes back with bits 15:8 cleared and bits 15:14 set, when bit 5 of its port block's byte +3 is clear and the routine's argument r33 is 0. The register name is not read (the PROM's name table was not searched for it) and the fields are not decoded. Plain 64-bit storage satisfies it. Offset in the local window (add 0x2_0000_0000).

Array of 2 registers, stride 512.

### Register `xn_iilb_pi_cmp_exp_data0`

Board type word. The PROM stores the board type here once and then checks its stack copy, not the register (accepted values 0x7b, 0x200, 0xa00, 0xe00; any other prints "unknown board type" and returns, after the store) and eight later sites call the 64-bit read helper on it (one ninth site was not classified); one of them is a predicate that returns whether it equals 0xe00. Nothing zeroes it before the store. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux. A node crossbar debug-compare register by name; the PROM uses it as 64-bit storage (inferred).

### Register `xn_iilb_ni0_cmp_exp_data0`

Firmware scratch word, slot 3 of the group-a list the node set-up zeroes (three lists of four, indexed by slice). Its use after the zeroing was not traced. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux. A node crossbar debug-compare register by name; the PROM uses it as 64-bit storage (inferred).

### Register `xn_iilb_ni0_cmp_exp_data1`

Firmware scratch word, slot 3 of the group-b list the node set-up zeroes (three lists of four, indexed by slice). Its use after the zeroing was not traced. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux. A node crossbar debug-compare register by name; the PROM uses it as 64-bit storage (inferred).

### Register `xn_iilb_ni1_cmp_exp_data0`

Firmware scratch word, slot 2 of the group-a list the node set-up zeroes (three lists of four, indexed by slice). Its use after the zeroing was not traced. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux. A node crossbar debug-compare register by name; the PROM uses it as 64-bit storage (inferred).

### Register `xn_iilb_ni1_cmp_exp_data1`

Firmware scratch word, slot 2 of the group-b list the node set-up zeroes (three lists of four, indexed by slice). Its use after the zeroing was not traced. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux. A node crossbar debug-compare register by name; the PROM uses it as 64-bit storage (inferred).

### Register `xn_md_ni0_cmp_enable1`

Round flag of the firmware's tree barrier. The lowest present slice writes 0 at progress 0x14. The barrier reads it once and takes the inverse of bit 0 as the round value. The root writes the round value to it, a parent writes it into each child's copy through the vector write, and any other node polls bit 0 until it equals the round value. Plain 64-bit storage satisfies every access found. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux. A node crossbar debug-compare register by name; the PROM uses it as 64-bit storage (inferred).

### Register `xn_md_ni1_cmp_exp_data0`

Progress dot counter. The firmware reads it, adds one and writes it back at each of ten call sites, and never tests the value. A node waiting for its peers reads the peers' copies through the vector read and compares successive reads to see that a peer is alive. Plain 64-bit storage satisfies every access found. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux. A node crossbar debug-compare register by name; the PROM uses it as 64-bit storage (inferred).

### Register `xn_md_ni1_cmp_exp_data1`

Per-slice word 2 of the four read by the processor lookup (the compact-id lookup picks it by bits 9:7 of the id; a second routine reads it by table). One routine (0xff414ca0) stores the constant 0xff_0000_0000 to all four; the node set-up write list does not zero them. What the word holds is unknown beyond the caller keeping bits 51:50 of the value read. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux. A node crossbar debug-compare register by name; the PROM uses it as 64-bit storage (inferred).

### Register `xn_md_ni1_cmp_enable1`

Per-slice word 3 of the four read by the processor lookup (the compact-id lookup picks it by bits 9:7 of the id; a second routine reads it by table). One routine (0xff414ca0) stores the constant 0xff_0000_0000 to all four; the node set-up write list does not zero them. What the word holds is unknown beyond the caller keeping bits 51:50 of the value read. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux. A node crossbar debug-compare register by name; the PROM uses it as 64-bit storage (inferred).

### Register `xn_md_sic_cmp_exp_hdr0`

Firmware scratch word, slot 0 of the group-a list the node set-up zeroes (three lists of four, indexed by slice). Its use after the zeroing was not traced. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux. A node crossbar debug-compare register by name; the PROM uses it as 64-bit storage (inferred).

### Register `xn_md_sic_cmp_exp_hdr1`

Firmware scratch word, slot 0 of the group-b list the node set-up zeroes (three lists of four, indexed by slice). Its use after the zeroing was not traced. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux. A node crossbar debug-compare register by name; the PROM uses it as 64-bit storage (inferred). SHub 1's equivalent (SH_XN_MD_SIC_CMP_EXP_HDR1) implements bits 41:0 only; the SHub 2 width is not known and a model should keep 64 bits.

### Register `xn_md_sic_cmp_hdr_enable0`

Per-slice word 0 of the four read by the processor lookup (the compact-id lookup picks it by bits 9:7 of the id; a second routine reads it by table). One routine (0xff414ca0) stores the constant 0xff_0000_0000 to all four; the node set-up write list does not zero them. What the word holds is unknown beyond the caller keeping bits 51:50 of the value read. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux. A node crossbar debug-compare register by name; the PROM uses it as 64-bit storage (inferred).

### Register `xn_md_sic_cmp_hdr_enable1`

Per-slice word 1 of the four read by the processor lookup (the compact-id lookup picks it by bits 9:7 of the id; a second routine reads it by table). One routine (0xff414ca0) stores the constant 0xff_0000_0000 to all four; the node set-up write list does not zero them. What the word holds is unknown beyond the caller keeping bits 51:50 of the value read. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux. A node crossbar debug-compare register by name; the PROM uses it as 64-bit storage (inferred). SHub 1's equivalent (SH_XN_MD_SIC_CMP_HDR_ENABLE1) implements bits 41:0 only; the SHub 2 width is not known and a model should keep 64 bits.

### Register `xn_ni0_iilb_cmp_exp_data0`

Firmware scratch word, slot 0 of the group-c list the node set-up zeroes (three lists of four, indexed by slice). Its use after the zeroing was not traced. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux. A node crossbar debug-compare register by name; the PROM uses it as 64-bit storage (inferred).

### Register `xn_ni0_iilb_cmp_exp_data1`

Firmware scratch word, slot 1 of the group-c list the node set-up zeroes (three lists of four, indexed by slice). Its use after the zeroing was not traced. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux. A node crossbar debug-compare register by name; the PROM uses it as 64-bit storage (inferred).

### Register `xn_ni0_llp_cmp_exp_data0`

Firmware scratch word, slot 2 of the group-c list the node set-up zeroes (three lists of four, indexed by slice). Its use after the zeroing was not traced. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux. A node crossbar debug-compare register by name; the PROM uses it as 64-bit storage (inferred).

### Register `xn_ni0_llp_cmp_exp_data1`

Firmware scratch word, slot 3 of the group-c list the node set-up zeroes (three lists of four, indexed by slice). Its use after the zeroing was not traced. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux. A node crossbar debug-compare register by name; the PROM uses it as 64-bit storage (inferred).

### Register `xn_ni0_md_cmp_exp_hdr0`

Firmware scratch word, slot 1 of the group-b list the node set-up zeroes (three lists of four, indexed by slice). Its use after the zeroing was not traced. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux. A node crossbar debug-compare register by name; the PROM uses it as 64-bit storage (inferred).

### Register `xn_ni0_md_cmp_exp_hdr1`

Firmware scratch word, slot 1 of the group-a list the node set-up zeroes (three lists of four, indexed by slice). Its use after the zeroing was not traced. Offset in the local window (add 0x2_0000_0000); the name is the PROM's own register-name table, not Linux. A node crossbar debug-compare register by name; the PROM uses it as 64-bit storage (inferred).

### Register `junk_bus_led`

Junk bus LED registers, one per processor slice (header SH1_REAL_JUNK_BUS_LED0 to 3, 64 KiB apart). The kernel keeps an 8-bit LED state per processor and stores it with a 16-bit write at LED0 plus slice times 64 KiB: bit 0 is the heartbeat, toggled twice a second from the timer interrupt, bit 1 an activity flag. The junk bus also holds the UART whose interrupt is event_occurred bit 20.

Array of 4 registers, stride 65536.

### Register `lbi_control`

LBI control byte, in the node's global window (0x3_0000_0000 form, or the TIO form for an odd node). The flash driver of the PROM's "SHub2 LBI Device" class sets bit 0 before its erase and write stores to the flash window and clears it afterwards. The PROM's variable-read core (0xff4e69b0, through method slot 0x48) also reads and clears bit 0 on every getenv that reaches the open, not the open itself. Both accesses are single bytes; the other bits are written back as read. Name and meaning of bit 0 are inferred from that use; the name LBI is the PROM's string. Offset in the window (add 0x3_0000_0000 for node 0).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `write_enable` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routines 0xff4de1f0, 0xff4de490, 0xff4dea10 (erase) and 0xff4deb10 (write) call the set and clear routines around their stores | Set around stores to the flash window, clear otherwise. |

### Register `lbi_status`

LBI status byte. The node's flash open reads it once, with no poll or timeout, and picks the flash driver from bit 3: clear gives the PROM's "SHub2 LBI Device" class, set a CFI flash class. The LBI class's status method reads it again and returns an error ("A LBI hardware error was detected") when bits 2:0 are not all clear. Any byte with bit 3 clear lets the PROM continue (the status method is not called on the getenv path); with bit 3 set the CFI class is used and its accesses were not followed for a model. 0x00 selects the LBI class. Field meanings are inferred from those two tests. The real value on an Altix 4700 is unknown. Offset in the window (add 0x3_0000_0000 for node 0).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3 | `device_class` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4dcde0 (returns (byte & 8) == 0 as the class index) | Clear selects the LBI flash class, set a CFI flash class. |
| 2:0 | `error` | inferred |  | SAL 1.54 PROM (shub2snprom.bin, snprom 10.54) routine 0xff4de8a0 (returns -1 unless the three bits are clear; the error text of -1 is 'A LBI hardware error was detected', 0xff4deea0) | Any set bit is a hardware error of the LBI class. |

### Register `ptc`

Purge translation cache message, SHub 2 (header SH2_PTC). One 64-bit store per target node replaces SHub 1's two. The kernel adds the 24-bit region identifier, shifted left by four, to the register's address, so the register is a window of PTC_WINDOW_SIZE bytes, one 8-byte slot every 16 bytes; the region number is the identifier's low three bits and is not repeated in the data. Bits 62:61, 11:8 and 1 of the data are reserved. What the chip does with a message is read from the kernel and is inferred (shub2.md, TLB purge).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63 | `start` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset; Linux v5.3 arch/ia64/include/asm/sn/shub_mmr.h:214-216; arch/ia64/sn/kernel/sn2/sn2_smp.c:230 | Set in every message. That the store starts the purge is inferred from the name; a store with it clear is unknown. |
| 60:12 | `address` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset; Linux v5.3 arch/ia64/include/asm/sn/shub_mmr.h:221; arch/ia64/sn/kernel/sn2/sn2_smp.c:262 | Bits 60:12 of the virtual address to purge (header SH2_PTC_ADDR_MASK 0x1ffffffffffff000; the PROM's table calls it VPN). |
| 7:2 | `ps` | inferred |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset; snprom 10.54 shub2snprom.bin field table 0xff614cd0; Linux v5.3 arch/ia64/include/asm/sn/shub_mmr.h:208 | Log2 of the purge size in bytes, the same bits as the size operand of the processor's global purge instruction. The header gives only the low bit; the width is from the SHub 2 PROM's field table, which lists SH2_PTC at another offset. |
| 0 | `type_bit` | inferred |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset; Linux v5.3 arch/ia64/include/asm/sn/shub_mmr.h:202-204; snprom 10.54 shub2snprom.bin field table 0xff614ce0 | Field A (header title: type). The kernel always writes 1. Inferred to mark the purge as a global purge that also invalidates the ALAT (the ptc.ga form), from the name and from the kernel using ptc.ga for the same job without a SHub. |

### Register `rtc`

Real-time clock: a 55-bit counter, read by the kernel as its clock source (clock source rating 450, mask 55 bits) and for microsecond delays, because the CPU cycle counters are not synchronised across processors. The frequency is not in a register; the kernel asks firmware for it. The driver comment says the clock registers sit alone on a 64 KiB page, which is what lets user space map it read-only. The SHub 1 PROM (SAL 5.04) writes 0 to it at the SAL_B reset entry (0xffa94d20) and again to a node's counter in the interconnect phase, then reads it on every delay and timeout, so it must advance. Its tick period comes from rtc_ctl (SHub 1: 10 ns times the field plus one, 50 ns after the PROM's own write). See prom-reset.md. The 2.4 SHub 1 header gives INIT 0 (inferred reset for SHub 1); the reset stays unknown here because the SHub 2 overlay shares this register and cannot inherit it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 54:0 | `counter` | established |  | Linux v5.3 SGI SN2 platform MMR header (GPL): name and offset |  |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `1_1_MAX_REVISION` | 0x2 | established | Linux v5.3 SGI SN2 platform MMR header (GPL): kernel use | Revision field value at or below which the kernel enables its SHub 1.1 workarounds. |
| `EVENT_OCCURRED_EXTIO_INT2` | 0x200000000 | established | Linux v5.3 SGI SN2 platform MMR header (GPL): field mask | Bit 33 of the event register: pending SHub 2 external I/O interrupt 2 (header SH2_EVENT_OCCURRED_EXTIO_INT2). The base unit's field table has no entry for it because overlays cannot add fields. |
| `EVENT_OCCURRED_EXTIO_INT3` | 0x400000000 | established | Linux v5.3 SGI SN2 platform MMR header (GPL): field mask | Bit 34 of the event register: pending SHub 2 external I/O interrupt 3. |
| `IPI_BASE_VALUE` | 0xfee | established | Linux v5.3 SGI SN2 platform MMR header (GPL): kernel use | Constant the kernel puts in the base field of every IPI message: 0xfee in units of the field (2 MiB, from bit 21), which is 0x1_fdc0_0000 as an address (0xfee << 21; inferred arithmetic). It is not the 0xfee00000 of the kernel's generic interrupt base constant: that equivalence does not follow from the field position. Used with the vector in the idx field. |
| `PIO_WRITE_STATUS_ALIAS_CLEAR` | 0x7 | established | Linux v5.3 SGI SN2 platform MMR header (GPL): kernel use | Value the kernel's TLB-purge deadlock recovery writes to the alias on SHub 1 to clear the deadlock, write error and multiple write error bits (assembly comment). |
| `PIO_WRITE_STATUS_IDLE` | 0x0 | established | Linux v5.3 SGI SN2 platform MMR header (GPL): kernel use | What the kernel waits for the masked pending-write count to equal on SHub 2: zero. |
| `PI_CAM_WAR_VALUE` | 0x8000000000000010 | established | Linux v5.3 SGI SN2 platform MMR header (GPL): kernel use | Value the kernel writes to the PI CAM control register from every timer tick on a SHub 1 of revision 2 or lower. Meaning not stated by the sources. |
| `PTC_RID_SHIFT` | 0x4 | established | Linux v5.3 SGI SN2 platform MMR header (GPL): field shift; Linux v5.3 arch/ia64/include/asm/sn/shub_mmr.h:212; arch/ia64/sn/kernel/sn2/sn2_smp.c:231-232 | Position of the region identifier in the store address of a PTC message: identifier = (address offset in the PTC window) >> 4. |
| `PTC_WINDOW_SIZE` | 0x10000000 | inferred | Linux v5.3 sn2 TLB purge routine and the 24-bit region identifier of the Itanium architecture; Linux v5.3 arch/ia64/sn/kernel/sn2/sn2_smp.c:217, 231-232; Intel 245318 rev 2.3 p. 2:45 | Bytes of address space the PTC message occupies: 24 region identifier bits shifted left by four. |
| `RTC_CONFIG_MASK` | 0xff3ffffffefffff | established | Linux v5.3 SGI SN2 platform MMR header (GPL): kernel use | Valid bits of an RTC interrupt configuration register (header SH_RTC1_INT_CONFIG_MASK): bits 59:52 and 49:0 except bit 20. |
| `RTC_ENABLE_MASK` | 0x1 | established | Linux v5.3 SGI SN2 platform MMR header (GPL): kernel use | Valid bits of an RTC interrupt enable register. |
| `RTC_MASK` | 0x7fffffffffffff | established | Linux v5.3 SGI SN2 platform MMR header (GPL): kernel use | Valid bits of the real-time clock and of each comparator: 55 bits. The mmtimer driver reports 55 as the clock width. |
