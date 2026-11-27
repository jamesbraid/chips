// @generated from devices/bedrock/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 79078529ee64620ab2f48db1267490d7a964dfd3b79ea39d037dc224721f8047
// Bedrock (node controller), Origin 3000 family
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// (established)
pub mod handle_cac_buserr {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x18;
}
/// (established)
pub mod sub_1bcf0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x20;
}
/// (established)
pub mod memory_iscalias {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x28;
}
/// (established)
pub mod reg_000040 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x40;
}
/// (established)
pub mod sub_20ee0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x90;
}
/// (established)
pub mod sub_200f0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x98;
}
/// (established)
pub mod sub_20250 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa0;
}
/// (established)
pub mod reg_000108 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x108;
}
/// (established)
pub mod startkgclock {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x118;
}
/// (established)
pub mod acktmoclock {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x120;
}
/// (established)
pub mod acktmoclock_128 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x128;
}
/// (established)
pub mod ackkgclock {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x130;
}
/// (established)
pub mod ackkgclock_138 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x138;
}
/// (established)
pub mod startkgclock_150 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x150;
}
/// (established)
pub mod startkgclock_158 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x158;
}
/// (established)
pub mod hubpi_eint_handler {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400;
}
/// (established)
pub mod err_int_block_mask {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x408;
}
/// (established)
pub mod err_int_block_mask_410 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x410;
}
/// (established)
pub mod hubpi_spool_get_next {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x418;
}
/// (established)
pub mod hubpi_spool_get_next_420 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x420;
}
/// (established)
pub mod hubpi_spool_get_next_430 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x430;
}
/// (established)
pub mod hubpi_spool_get_next_440 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x440;
}
/// (established)
pub mod hubpi_spool_get_next_448 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x448;
}
/// (established)
pub mod hubpi_spool_get_next_450 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x450;
}
/// (established)
pub mod hubpi_spool_get_next_460 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x460;
}
/// (established)
pub mod hubpi_spool_get_next_468 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x468;
}
/// (established)
pub mod hubpi_eint_handler_4c8 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x4c8;
}
/// (established)
pub mod hubpi_eint_handler_4d0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x4d0;
}
/// (established)
pub mod restore_hub_err {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x30100;
}
/// (established)
pub mod reg_400110 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400110;
}
/// (established)
pub mod reg_400128 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400128;
}
/// (established)
pub mod ii_llp_error_monitor {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400130;
}
/// (established)
pub mod sub_3d1d8 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x4001f8;
}
/// (established)
pub mod sub_1bcf0_600000 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x600000;
}
/// (established)
pub mod sub_1bcf0_604020 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x604020;
}
/// (established)
pub mod sub_1bcf0_604028 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x604028;
}
/// (established)
pub mod sub_28e3c {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x604200;
}
/// (established)
pub mod reg_608000 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x608000;
}
/// (established)
pub mod reg_608008 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x608008;
}
/// (established)
pub mod reg_608010 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x608010;
}
/// (established)
pub mod sub_11984 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x680000;
}
/// (established)
pub mod sub_10c0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x680008;
}
/// (established)
pub mod sub_10c0_680010 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x680010;
}
/// (established)
pub mod sub_18a24 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x680108;
}
/// (established)
pub mod sub_18a24_680110 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x680110;
}
/// (established)
pub mod sub_18a24_680118 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x680118;
}
/// (established)
pub mod ni_llp_error_monitor {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x680120;
}
/// (established)
pub mod part_discovery {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x681000;
}
/// (established)
pub mod part_discovery_681008 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x681008;
}
/// (established)
pub mod part_discovery_681010 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x681010;
}
/// (established)
pub mod part_discovery_681018 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x681018;
}
/// (established)
pub mod part_discovery_682000 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x682000;
}
/// (established)
pub mod part_discovery_682008 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x682008;
}
/// (established)
pub mod sub_1bcf0_780000 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x780000;
}
/// (established)
pub mod mdir_xlate_addr_mem {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x780008;
}
/// (established)
pub mod reg_790010 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x790010;
}
/// (established)
pub mod reg_7a0000 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x7a0000;
}
/// (established)
pub mod reg_7a0008 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x7a0008;
}
/// (established)
pub mod doacvec {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x7a0038;
}
/// (established)
pub mod reg_7c0018 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x7c0018;
}
/// (established)
pub mod reg_7e0018 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x7e0018;
}
/// (established)
pub mod intr_dumpvec {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800000;
}
/// (established)
pub mod part_init_node {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800010;
}
/// (established)
pub mod part_terminate {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800018;
}
/// (established)
pub mod save_hub_err {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800020;
}
/// (established)
pub mod mlreset {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800028;
}
/// (established)
pub mod per_hub_init {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800038;
}
/// (established)
pub mod reg_800040 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800040;
}
/// (established)
pub mod reg_800048 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800048;
}
/// (established)
pub mod hub_error_init_800050 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800050;
}
/// (established)
pub mod hub_error_init_800058 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800058;
}
/// (established)
pub mod sub_1bcf0_800090 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800090;
}
/// (established)
pub mod brl1_intr_poll {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800098;
}
/// (established)
pub mod sub_18a24_8000a0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x8000a0;
}
/// (established)
pub mod intr_clear_all {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x8000a8;
}
/// (established)
pub mod intr_clear_all_8000b0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x8000b0;
}
/// (established)
pub mod intr_clear_all_8000b8 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x8000b8;
}
/// (established)
pub mod do_intr_block_bit {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x8000c0;
}
/// (established)
pub mod part_activate {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x8000c8;
}
/// (established)
pub mod part_activate_8000d0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x8000d0;
}
/// (established)
pub mod part_init_node_8000e8 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x8000e8;
}
/// (established)
pub mod hub_error_init_8000f0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x8000f0;
}
/// (established)
pub mod set_timer_intr {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800108;
}
/// (established)
pub mod set_timer_intr_800110 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800110;
}
/// (established)
pub mod hub_rtc_init {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800140;
}
/// (established)
pub mod hub_rtc_init_800148 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800148;
}
/// (established)
pub mod hub_rtc_init_800150 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800150;
}
/// (established)
pub mod hub_rtc_init_800158 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800158;
}
/// (established)
pub mod sub_3ec6c {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800400;
}
/// (established)
pub mod hub_error_init_800408 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800408;
}
/// (established)
pub mod hub_error_init_800410 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800410;
}
/// (established)
pub mod hub_error_init_800418 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800418;
}
/// (established)
pub mod hub_error_init_800420 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800420;
}
/// (established)
pub mod show_hub_pi_err {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800428;
}
/// (established)
pub mod hub_error_clear {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800438;
}
/// (established)
pub mod hub_error_init_800448 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800448;
}
/// (established)
pub mod hub_error_clear_800458 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800458;
}
/// (established)
pub mod hub_error_init_800468 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x800468;
}
/// (established)
pub mod hub_error_clear_8004c8 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x8004c8;
}
/// (established)
pub mod hub_error_clear_8004d0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x8004d0;
}
/// (established)
pub mod part_init_node_a00000 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00000;
}
/// (established)
pub mod part_init_node_a00010 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00010;
}
/// (established)
pub mod mlreset_a00018 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00018;
}
/// (established)
pub mod mlreset_a00028 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00028;
}
/// (established)
pub mod per_hub_init_a00038 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00038;
}
/// (established)
pub mod hub_error_init_a00040 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00040;
}
/// (established)
pub mod hub_error_init_a00048 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00048;
}
/// (established)
pub mod hub_error_init_a00050 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00050;
}
/// (established)
pub mod hub_error_init_a00058 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00058;
}
/// (established)
pub mod sub_1bcf0_a00090 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00090;
}
/// (established)
pub mod intr_connect_level {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00098;
}
/// (established)
pub mod intr_clear_all_a000a8 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa000a8;
}
/// (established)
pub mod intr_clear_all_a000b0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa000b0;
}
/// (established)
pub mod intr_clear_all_a000b8 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa000b8;
}
/// (established)
pub mod do_intr_block_bit_a000c0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa000c0;
}
/// (established)
pub mod part_init_node_a000e8 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa000e8;
}
/// (established)
pub mod hub_error_init_a000f0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa000f0;
}
/// (established)
pub mod set_timer_intr_a00108 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00108;
}
/// (established)
pub mod set_timer_intr_a00110 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00110;
}
/// (established)
pub mod hub_rtc_init_a00140 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00140;
}
/// (established)
pub mod hub_rtc_init_a00148 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00148;
}
/// (established)
pub mod hub_rtc_init_a00150 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00150;
}
/// (established)
pub mod hub_rtc_init_a00158 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00158;
}
/// (established)
pub mod sub_3ec6c_a00400 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00400;
}
/// (established)
pub mod hub_error_init_a00408 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00408;
}
/// (established)
pub mod hub_error_init_a00410 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00410;
}
/// (established)
pub mod hub_error_init_a00418 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00418;
}
/// (established)
pub mod hub_error_init_a00420 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00420;
}
/// (established)
pub mod show_hub_pi_err_a00428 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00428;
}
/// (established)
pub mod hub_error_clear_a00438 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00438;
}
/// (established)
pub mod hub_error_init_a00448 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00448;
}
/// (established)
pub mod hub_error_clear_a00458 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00458;
}
/// (established)
pub mod hub_error_init_a00468 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa00468;
}
/// (established)
pub mod hub_error_clear_a004c8 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa004c8;
}
/// (established)
pub mod hub_error_clear_a004d0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa004d0;
}
/// (established)
pub mod md_perf_start_count {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa10000;
}
/// (established)
pub mod hubii_check_widget_disabled {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc00008;
}
/// (established)
pub mod hub_widget_id {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc00020;
}
/// (established)
pub mod hub_set_piomode {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc00110;
}
/// (established)
pub mod hub_device_inquiry {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc00118;
}
/// (established)
pub mod hub_widgetdev_enable {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc00120;
}
/// (established)
pub mod hubii_eint_init {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc00128;
}
/// (established)
pub mod capture_hub_stats {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc00130;
}
/// (established)
pub mod hub_error_clear_c00138 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc00138;
}
/// (established)
pub mod hub_piomap_alloc {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc00160;
}
/// (established)
pub mod mlreset_c00190 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc00190;
}
/// (established)
pub mod hub_error_clear_c00198 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc00198;
}
/// (established)
pub mod bte_error_handler {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc001e8;
}
/// (established)
pub mod bte_error_handler_c001f8 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc001f8;
}
/// (established)
pub mod sub_3dbbc {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc00200;
}
/// (established)
pub mod bte_error_handler_c00220 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc00220;
}
/// (established)
pub mod bte_error_handler_c00228 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc00228;
}
/// (established)
pub mod hub_error_devenable {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc002c8;
}
/// (established)
pub mod hub_widget_reset {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc00308;
}
/// (established)
pub mod hub_widget_reset_c00388 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc00388;
}
/// (established)
pub mod hubiio_crb_free {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc00390;
}
/// (established)
pub mod per_hub_init_c003a8 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc003a8;
}
/// (established)
pub mod bte_crb_error_handler {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc003b0;
}
/// (established)
pub mod per_hub_init_c003b8 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc003b8;
}
/// (established)
pub mod per_hub_init_c003c0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc003c0;
}
/// (established)
pub mod hubiio_crb_free_c00400 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc00400;
}
/// (established)
pub mod hubiio_crb_error_handler {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc00408;
}
/// (established)
pub mod hubiio_crb_error_handler_c00410 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc00410;
}
/// (established)
pub mod dump_crb {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc00418;
}
/// (established)
pub mod io_perf_start_count {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc30000;
}
/// (established)
pub mod io_perf_start_count_c30008 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc30008;
}
/// (established)
pub mod get_hub_chiprev {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xe00000;
}
/// (established)
pub mod part_init_node_e04000 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xe04000;
}
/// (established)
pub mod part_init_node_e04010 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xe04010;
}
/// (established)
pub mod part_init_node_e04020 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xe04020;
}
/// (established)
pub mod nic_access_hub {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xe04030;
}
/// (established)
pub mod bte_error_handler_e04040 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xe04040;
}
/// (established)
pub mod hub_error_clear_e04048 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xe04048;
}
/// (established)
pub mod hub_error_clear_e04050 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xe04050;
}
/// (established)
pub mod bte_error_handler_e04058 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xe04058;
}
/// (established)
pub mod bte_error_handler_e04060 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xe04060;
}
/// (established)
pub mod sub_10c0_e08010 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xe08010;
}
/// (established)
pub mod vector_write_node {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xe0c000;
}
/// (established)
pub mod vector_write_node_e0c008 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xe0c008;
}
/// (established)
pub mod vector_write_node_e0c010 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xe0c010;
}
/// (established)
pub mod vector_write_node_e0c020 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xe0c020;
}
/// (established)
pub mod vector_read_node {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xe0c030;
}
/// (established)
pub mod vector_write_node_e0c038 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xe0c038;
}
/// (established)
pub mod ni_port_down_reset {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xe80000;
}
/// (established)
pub mod sub_18a24_e80010 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xe80010;
}
/// (established)
pub mod sub_18a24_e80100 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xe80100;
}
/// (established)
pub mod sub_18a24_e80120 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xe80120;
}
/// (established)
pub mod hub_error_clear_f00120 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xf00120;
}
/// (established)
pub mod memory_read_accessible {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xf80000;
}
/// (established)
pub mod part_init_node_f80008 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xf80008;
}
/// (established)
pub mod fetchop_flush {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xf80020;
}
/// (established)
pub mod fetchop_flush_f80028 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xf80028;
}
/// (established)
pub mod log_md_errors {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xf80040;
}
/// (established)
pub mod hub_error_clear_f80058 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xf80058;
}
/// (established)
pub mod cpuprom_map {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xfa0008;
}
/// (established)
pub mod per_hub_init_fa0038 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xfa0038;
}
/// (established)
pub mod show_dir_state {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xfc0000;
}
/// (established)
pub mod memerror_sbe_intr {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xfc0010;
}
/// (established)
pub mod memerror_sbe_intr_fc0018 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xfc0018;
}
/// (established)
pub mod hub_error_clear_fc0028 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xfc0028;
}
/// (established)
pub mod migr_effthreshold_diff {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xfc0040;
}
/// (established)
pub mod sub_1242c {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xfc0050;
}
/// (established)
pub mod memerror_sbe_intr_fe0010 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xfe0010;
}
/// (established)
pub mod memerror_sbe_intr_fe0018 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xfe0018;
}
/// (established)
pub mod boot_space_off_000064 {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x64;
}
/// (established)
pub mod boot_space_nic_get_phase_bits {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x78;
}
/// (established)
pub mod boot_space_off_000080 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x80;
}
/// (established)
pub mod boot_space_off_00008c {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x8c;
}
/// (established)
pub mod boot_space_off_00009c {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x9c;
}
/// (established)
pub mod boot_space_cpuprom_detailed_inventory_info_add {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xa0;
}
/// (established)
pub mod boot_space_cpuprom_detailed_inventory_info_add_a4 {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xa4;
}
pub const BOOT_SPACE_OFF_000064_B_15_0: u32 = 0xffff; // inferred
pub const BOOT_SPACE_OFF_000064_B_8_0: u32 = 0x1ff; // inferred
pub const BRL1_INTR_POLL_B_4: u32 = 0x10; // inferred
pub const BTE_CRB_ERROR_HANDLER_V_800: u32 = 0x800; // inferred
pub const BTE_ERROR_HANDLER_B_0: u32 = 0x1; // inferred
pub const BTE_ERROR_HANDLER_B_4: u32 = 0x10; // inferred
pub const BTE_ERROR_HANDLER_B_4_0: u32 = 0x11; // inferred
pub const BTE_ERROR_HANDLER_B_8: u32 = 0x100; // inferred
pub const BTE_ERROR_HANDLER_C001F8_V_FF0000: u32 = 0xff0000; // inferred
pub const BTE_ERROR_HANDLER_C001F8_V_FFFF: u32 = 0xffff; // inferred
pub const BTE_ERROR_HANDLER_V_101: u32 = 0x101; // inferred
pub const CAPTURE_HUB_STATS_B_15_0: u32 = 0xffff; // inferred
pub const DOACVEC_B_0: u32 = 0x1; // inferred
pub const GET_HUB_CHIPREV_B_3_0: u32 = 0xf; // inferred
pub const HUBIIO_CRB_ERROR_HANDLER_B_1_0: u32 = 0x3; // inferred
pub const HUBIIO_CRB_FREE_B_4: u32 = 0x10; // inferred
pub const HUBIIO_CRB_FREE_C00400_B_0: u32 = 0x1; // inferred
pub const HUBIIO_CRB_FREE_C00400_B_2_0: u32 = 0x7; // inferred
pub const HUBIIO_CRB_FREE_C00400_B_3_0: u32 = 0xf; // inferred
pub const HUBIIO_CRB_FREE_C00400_B_4_0: u32 = 0x1f; // inferred
pub const HUBIIO_CRB_FREE_V_10: u32 = 0x10; // inferred
pub const HUBII_EINT_INIT_B_1: u32 = 0x2; // inferred
pub const HUBII_EINT_INIT_B_10_0: u32 = 0x7ff; // inferred
pub const HUBII_EINT_INIT_B_13: u32 = 0x2000; // inferred
pub const HUBPI_EINT_HANDLER_4C8_B_7_0: u32 = 0xff; // inferred
pub const HUB_ERROR_CLEAR_C00138_V_1000000: u32 = 0x1000000; // inferred
pub const HUB_PIOMAP_ALLOC_B_3_0: u32 = 0xf; // inferred
pub const HUB_PIOMAP_ALLOC_B_4_0: u32 = 0x1f; // inferred
pub const HUB_PIOMAP_ALLOC_B_7_0: u32 = 0xff; // inferred
pub const HUB_PIOMAP_ALLOC_V_300: u32 = 0x300; // inferred
pub const HUB_WIDGET_ID_B_3_0: u32 = 0xf; // inferred
pub const HUB_WIDGET_RESET_B_7_0: u32 = 0xff; // inferred
pub const HUB_WIDGET_RESET_C00388_B_4: u32 = 0x10; // inferred
pub const II_LLP_ERROR_MONITOR_B_15_0: u32 = 0xffff; // inferred
pub const MDIR_XLATE_ADDR_MEM_B_1_0: u32 = 0x3; // inferred
pub const MEMERROR_SBE_INTR_FE0018_B_0: u32 = 0x1; // inferred
pub const MEMORY_ISCALIAS_V_1: u32 = 0x1; // inferred
pub const NIC_ACCESS_HUB_B_0: u32 = 0x1; // inferred
pub const NIC_ACCESS_HUB_B_1: u32 = 0x2; // inferred
pub const NI_LLP_ERROR_MONITOR_B_3_0: u32 = 0xf; // inferred
pub const NI_PORT_DOWN_RESET_B_1: u32 = 0x2; // inferred
pub const NI_PORT_DOWN_RESET_B_2_1: u32 = 0x6; // inferred
pub const PER_HUB_INIT_C003A8_V_F0: u32 = 0xf0; // inferred
pub const PER_HUB_INIT_C003B8_V_FF: u32 = 0xff; // inferred
pub const PER_HUB_INIT_V_200000: u32 = 0x200000; // inferred
pub const REG_000108_V_1: u32 = 0x1; // inferred
pub const REG_000108_V_2: u32 = 0x2; // inferred
pub const REG_000108_V_2A: u32 = 0x2a; // inferred
pub const REG_000108_V_2B: u32 = 0x2b; // inferred
pub const REG_000108_V_3: u32 = 0x3; // inferred
pub const REG_000108_V_35: u32 = 0x35; // inferred
pub const REG_000108_V_36: u32 = 0x36; // inferred
pub const REG_000108_V_4: u32 = 0x4; // inferred
pub const REG_000108_V_5: u32 = 0x5; // inferred
pub const REG_000108_V_5D: u32 = 0x5d; // inferred
pub const REG_000108_V_5E: u32 = 0x5e; // inferred
pub const REG_000108_V_5F: u32 = 0x5f; // inferred
pub const REG_000108_V_60: u32 = 0x60; // inferred
pub const REG_000108_V_81: u32 = 0x81; // inferred
pub const REG_000108_V_83: u32 = 0x83; // inferred
pub const REG_000108_V_84: u32 = 0x84; // inferred
pub const REG_000108_V_A: u32 = 0xa; // inferred
pub const REG_000108_V_B: u32 = 0xb; // inferred
pub const REG_000108_V_B4: u32 = 0xb4; // inferred
pub const REG_000108_V_C: u32 = 0xc; // inferred
pub const REG_000108_V_E: u32 = 0xe; // inferred
pub const REG_000108_V_F: u32 = 0xf; // inferred
pub const REG_400110_V_FF01: u32 = 0xff01; // inferred
pub const REG_400128_B_13: u32 = 0x2000; // inferred
pub const REG_400128_V_100: u32 = 0x100; // inferred
pub const REG_608008_V_7F80000: u32 = 0x7f80000; // inferred
pub const REG_608010_B_8: u32 = 0x100; // inferred
pub const REG_608010_V_7: u32 = 0x7; // inferred
pub const REG_7A0000_B_11_0: u32 = 0xfff; // inferred
pub const SHOW_DIR_STATE_B_0: u32 = 0x1; // inferred
pub const SUB_10C0_680010_V_1: u32 = 0x1; // inferred
pub const SUB_11984_B_0: u32 = 0x1; // inferred
pub const SUB_18A24_E80120_B_7_0: u32 = 0xff; // inferred
pub const SUB_1BCF0_600000_B_1_0: u32 = 0x3; // inferred
pub const SUB_1BCF0_600000_B_6_0: u32 = 0x7f; // inferred
pub const SUB_1BCF0_600000_B_7_0: u32 = 0xff; // inferred
pub const SUB_1BCF0_800090_V_100: u32 = 0x100; // inferred
pub const SUB_1BCF0_800090_V_64: u32 = 0x64; // inferred
pub const SUB_1BCF0_A00090_V_100: u32 = 0x100; // inferred
pub const SUB_1BCF0_A00090_V_64: u32 = 0x64; // inferred
pub const SUB_1BCF0_B_0: u32 = 0x1; // inferred
pub const SUB_1BCF0_B_1: u32 = 0x2; // inferred
pub const SUB_1BCF0_V_CAFE: u32 = 0xcafe; // inferred
pub const SUB_20250_B_0: u32 = 0x1; // inferred
pub const SUB_20EE0_B_0: u32 = 0x1; // inferred
pub const SUB_20EE0_V_40: u32 = 0x40; // inferred
pub const SUB_20EE0_V_64: u32 = 0x64; // inferred
pub const SUB_20EE0_V_6B: u32 = 0x6b; // inferred
pub const SUB_20EE0_V_7: u32 = 0x7; // inferred
pub const SUB_28E3C_B_13_4: u32 = 0x3ff0; // inferred
pub const SUB_28E3C_B_9_0: u32 = 0x3ff; // inferred
pub const SUB_3D1D8_V_1: u32 = 0x1; // inferred
pub const SUB_3D1D8_V_10000: u32 = 0x10000; // inferred
pub const SUB_3D1D8_V_20000: u32 = 0x20000; // inferred
