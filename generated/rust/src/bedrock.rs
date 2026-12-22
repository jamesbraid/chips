// @generated from devices/bedrock/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 73b9ed9aa8abcb421078976fc4c3d73c6e7d00c57f5fcdea732c47c6b91ffe71
// Bedrock (node controller), Origin 3000 family
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// (established)
pub mod intr_dumpvec {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x0;
}
/// (established)
pub mod part_init_node {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x10;
}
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
pub mod per_hub_init {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x38;
}
/// (established)
pub mod reg_000040 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x40;
}
/// (established)
pub mod reg_000048 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x48;
}
/// (established)
pub mod hub_error_init {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x50;
}
/// (established)
pub mod hub_error_init_58 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x58;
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
pub mod intr_clear_all {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa8;
}
/// (established)
pub mod intr_clear_all_b0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xb0;
}
/// (established)
pub mod intr_clear_all_b8 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xb8;
}
/// (established)
pub mod do_intr_block_bit {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc0;
}
/// (established)
pub mod part_activate {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc8;
}
/// (established)
pub mod part_activate_d0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xd0;
}
/// (established)
pub mod part_init_node_e8 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xe8;
}
/// (established)
pub mod hub_error_init_f0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xf0;
}
/// (established)
pub mod set_timer_intr {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x108;
}
/// (established)
pub mod set_timer_intr_110 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x110;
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
pub mod hub_rtc_init {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x140;
}
/// (established)
pub mod hub_rtc_init_148 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x148;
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
pub mod show_hub_pi_err {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x428;
}
/// (established)
pub mod hubpi_spool_get_next_430 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x430;
}
/// (established)
pub mod hub_error_clear {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x438;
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
pub mod hub_error_clear_458 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x458;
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
pub mod part_init_node_200000 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200000;
}
/// (established)
pub mod part_init_node_200010 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200010;
}
/// (established)
pub mod mlreset {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200018;
}
/// (established)
pub mod mlreset_200028 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200028;
}
/// (established)
pub mod per_hub_init_200038 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200038;
}
/// (established)
pub mod hub_error_init_200040 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200040;
}
/// (established)
pub mod hub_error_init_200048 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200048;
}
/// (established)
pub mod hub_error_init_200050 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200050;
}
/// (established)
pub mod hub_error_init_200058 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200058;
}
/// (established)
pub mod sub_1bcf0_200090 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200090;
}
/// (established)
pub mod intr_connect_level {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200098;
}
/// (established)
pub mod intr_clear_all_2000a8 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x2000a8;
}
/// (established)
pub mod intr_clear_all_2000b0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x2000b0;
}
/// (established)
pub mod intr_clear_all_2000b8 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x2000b8;
}
/// (established)
pub mod do_intr_block_bit_2000c0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x2000c0;
}
/// (established)
pub mod part_init_node_2000e8 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x2000e8;
}
/// (established)
pub mod hub_error_init_2000f0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x2000f0;
}
/// (established)
pub mod set_timer_intr_200108 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200108;
}
/// (established)
pub mod set_timer_intr_200110 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200110;
}
/// (established)
pub mod hub_rtc_init_200140 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200140;
}
/// (established)
pub mod hub_rtc_init_200148 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200148;
}
/// (established)
pub mod hub_rtc_init_200150 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200150;
}
/// (established)
pub mod hub_rtc_init_200158 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200158;
}
/// (established)
pub mod sub_3ec6c {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200400;
}
/// (established)
pub mod hub_error_init_200408 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200408;
}
/// (established)
pub mod hub_error_init_200410 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200410;
}
/// (established)
pub mod hub_error_init_200418 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200418;
}
/// (established)
pub mod hub_error_init_200420 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200420;
}
/// (established)
pub mod show_hub_pi_err_200428 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200428;
}
/// (established)
pub mod hub_error_clear_200438 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200438;
}
/// (established)
pub mod hub_error_init_200448 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200448;
}
/// (established)
pub mod hub_error_clear_200458 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200458;
}
/// (established)
pub mod hub_error_init_200468 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200468;
}
/// (established)
pub mod hub_error_clear_2004c8 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x2004c8;
}
/// (established)
pub mod hub_error_clear_2004d0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x2004d0;
}
/// (established)
pub mod md_perf_start_count {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x210000;
}
/// (established)
pub mod hubii_check_widget_disabled {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400008;
}
/// (established)
pub mod hub_widget_id {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400020;
}
/// (established)
pub mod reg_400110 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400110;
}
/// (established)
pub mod hub_device_inquiry {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400118;
}
/// (established)
pub mod hub_widgetdev_enable {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400120;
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
pub mod hub_error_clear_400138 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400138;
}
/// (established)
pub mod hub_piomap_alloc {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400160;
}
/// (established)
pub mod mlreset_400190 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400190;
}
/// (established)
pub mod hub_error_clear_400198 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400198;
}
/// (established)
pub mod bte_error_handler {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x4001e8;
}
/// (established)
pub mod sub_3d1d8 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x4001f8;
}
/// (established)
pub mod sub_3dbbc {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400200;
}
/// (established)
pub mod bte_error_handler_400220 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400220;
}
/// (established)
pub mod bte_error_handler_400228 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400228;
}
/// (established)
pub mod hub_error_devenable {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x4002c8;
}
/// (established)
pub mod hub_widget_reset {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400308;
}
/// (established)
pub mod hub_widget_reset_400388 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400388;
}
/// (established)
pub mod hubiio_crb_free {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400390;
}
/// (established)
pub mod per_hub_init_4003a8 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x4003a8;
}
/// (established)
pub mod bte_crb_error_handler {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x4003b0;
}
/// (established)
pub mod per_hub_init_4003b8 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x4003b8;
}
/// (established)
pub mod per_hub_init_4003c0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x4003c0;
}
/// (established)
pub mod hubiio_crb_free_400400 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400400;
}
/// (established)
pub mod hubiio_crb_error_handler {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400408;
}
/// (established)
pub mod hubiio_crb_error_handler_400410 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400410;
}
/// (established)
pub mod dump_crb {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400418;
}
/// (established)
pub mod io_perf_start_count {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x430000;
}
/// (established)
pub mod io_perf_start_count_430008 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x430008;
}
/// (established)
pub mod sub_1bcf0_600000 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x600000;
}
/// (established)
pub mod part_init_node_604000 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x604000;
}
/// (established)
pub mod part_init_node_604010 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x604010;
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
pub mod nic_access_hub {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x604030;
}
/// (established)
pub mod bte_error_handler_604040 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x604040;
}
/// (established)
pub mod hub_error_clear_604048 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x604048;
}
/// (established)
pub mod hub_error_clear_604050 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x604050;
}
/// (established)
pub mod bte_error_handler_604058 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x604058;
}
/// (established)
pub mod bte_error_handler_604060 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x604060;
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
pub mod vector_write_node {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x60c000;
}
/// (established)
pub mod vector_write_node_60c008 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x60c008;
}
/// (established)
pub mod vector_write_node_60c010 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x60c010;
}
/// (established)
pub mod vector_write_node_60c020 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x60c020;
}
/// (established)
pub mod vector_read_node {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x60c030;
}
/// (established)
pub mod vector_write_node_60c038 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x60c038;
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
    pub const OFFSET: u64 = 0x680100;
}
/// (established)
pub mod sub_18a24_680108 {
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
pub mod hub_error_clear_700120 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x700120;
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
pub mod fetchop_flush {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x780020;
}
/// (established)
pub mod fetchop_flush_780028 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x780028;
}
/// (established)
pub mod log_md_errors {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x780040;
}
/// (established)
pub mod hub_error_clear_780058 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x780058;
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
pub mod show_dir_state {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x7c0000;
}
/// (established)
pub mod memerror_sbe_intr {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x7c0010;
}
/// (established)
pub mod reg_7c0018 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x7c0018;
}
/// (established)
pub mod hub_error_clear_7c0028 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x7c0028;
}
/// (established)
pub mod migr_effthreshold_diff {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x7c0040;
}
/// (established)
pub mod sub_1242c {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x7c0050;
}
/// (established)
pub mod memerror_sbe_intr_7e0010 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x7e0010;
}
/// (established)
pub mod reg_7e0018 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x7e0018;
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
pub const BTE_CRB_ERROR_HANDLER_V_800: u32 = 0x800; // inferred
pub const BTE_ERROR_HANDLER_B_0: u32 = 0x1; // inferred
pub const BTE_ERROR_HANDLER_B_4: u32 = 0x10; // inferred
pub const BTE_ERROR_HANDLER_B_4_0: u32 = 0x11; // inferred
pub const BTE_ERROR_HANDLER_B_8: u32 = 0x100; // inferred
pub const BTE_ERROR_HANDLER_V_101: u32 = 0x101; // inferred
pub const DOACVEC_B_0: u32 = 0x1; // inferred
pub const HUBIIO_CRB_ERROR_HANDLER_B_1_0: u32 = 0x3; // inferred
pub const HUBIIO_CRB_FREE_400400_B_0: u32 = 0x1; // inferred
pub const HUBIIO_CRB_FREE_400400_B_2_0: u32 = 0x7; // inferred
pub const HUBIIO_CRB_FREE_400400_B_3_0: u32 = 0xf; // inferred
pub const HUBIIO_CRB_FREE_400400_B_4_0: u32 = 0x1f; // inferred
pub const HUBIIO_CRB_FREE_B_4: u32 = 0x10; // inferred
pub const HUBIIO_CRB_FREE_V_10: u32 = 0x10; // inferred
pub const HUBPI_EINT_HANDLER_4C8_B_7_0: u32 = 0xff; // inferred
pub const HUB_ERROR_CLEAR_400138_V_1000000: u32 = 0x1000000; // inferred
pub const HUB_PIOMAP_ALLOC_B_3_0: u32 = 0xf; // inferred
pub const HUB_PIOMAP_ALLOC_B_4_0: u32 = 0x1f; // inferred
pub const HUB_PIOMAP_ALLOC_B_7_0: u32 = 0xff; // inferred
pub const HUB_PIOMAP_ALLOC_V_300: u32 = 0x300; // inferred
pub const HUB_WIDGET_ID_B_3_0: u32 = 0xf; // inferred
pub const HUB_WIDGET_RESET_400388_B_4: u32 = 0x10; // inferred
pub const HUB_WIDGET_RESET_B_7_0: u32 = 0xff; // inferred
pub const II_LLP_ERROR_MONITOR_B_15_0: u32 = 0xffff; // inferred
pub const MDIR_XLATE_ADDR_MEM_B_1_0: u32 = 0x3; // inferred
pub const MEMORY_ISCALIAS_V_1: u32 = 0x1; // inferred
pub const NIC_ACCESS_HUB_B_0: u32 = 0x1; // inferred
pub const NIC_ACCESS_HUB_B_1: u32 = 0x2; // inferred
pub const NI_LLP_ERROR_MONITOR_B_3_0: u32 = 0xf; // inferred
pub const NI_LLP_ERROR_MONITOR_B_7_0: u32 = 0xff; // inferred
pub const PER_HUB_INIT_4003A8_V_F0: u32 = 0xf0; // inferred
pub const PER_HUB_INIT_4003B8_V_FF: u32 = 0xff; // inferred
pub const PER_HUB_INIT_V_200000: u32 = 0x200000; // inferred
pub const REG_400110_V_FF01: u32 = 0xff01; // inferred
pub const REG_400128_B_1: u32 = 0x2; // inferred
pub const REG_400128_B_10_0: u32 = 0x7ff; // inferred
pub const REG_400128_B_13: u32 = 0x2000; // inferred
pub const REG_400128_V_100: u32 = 0x100; // inferred
pub const REG_608008_V_7F80000: u32 = 0x7f80000; // inferred
pub const REG_608010_B_8: u32 = 0x100; // inferred
pub const REG_608010_V_7: u32 = 0x7; // inferred
pub const REG_7A0000_B_11_0: u32 = 0xfff; // inferred
pub const REG_7E0018_B_0: u32 = 0x1; // inferred
pub const SET_TIMER_INTR_V_1: u32 = 0x1; // inferred
pub const SET_TIMER_INTR_V_2: u32 = 0x2; // inferred
pub const SET_TIMER_INTR_V_2A: u32 = 0x2a; // inferred
pub const SET_TIMER_INTR_V_2B: u32 = 0x2b; // inferred
pub const SET_TIMER_INTR_V_3: u32 = 0x3; // inferred
pub const SET_TIMER_INTR_V_35: u32 = 0x35; // inferred
pub const SET_TIMER_INTR_V_36: u32 = 0x36; // inferred
pub const SET_TIMER_INTR_V_4: u32 = 0x4; // inferred
pub const SET_TIMER_INTR_V_5: u32 = 0x5; // inferred
pub const SET_TIMER_INTR_V_5D: u32 = 0x5d; // inferred
pub const SET_TIMER_INTR_V_5E: u32 = 0x5e; // inferred
pub const SET_TIMER_INTR_V_5F: u32 = 0x5f; // inferred
pub const SET_TIMER_INTR_V_60: u32 = 0x60; // inferred
pub const SET_TIMER_INTR_V_81: u32 = 0x81; // inferred
pub const SET_TIMER_INTR_V_83: u32 = 0x83; // inferred
pub const SET_TIMER_INTR_V_84: u32 = 0x84; // inferred
pub const SET_TIMER_INTR_V_A: u32 = 0xa; // inferred
pub const SET_TIMER_INTR_V_B: u32 = 0xb; // inferred
pub const SET_TIMER_INTR_V_B4: u32 = 0xb4; // inferred
pub const SET_TIMER_INTR_V_C: u32 = 0xc; // inferred
pub const SET_TIMER_INTR_V_E: u32 = 0xe; // inferred
pub const SET_TIMER_INTR_V_F: u32 = 0xf; // inferred
pub const SHOW_DIR_STATE_B_0: u32 = 0x1; // inferred
pub const SUB_10C0_680010_V_1: u32 = 0x1; // inferred
pub const SUB_11984_B_0: u32 = 0x1; // inferred
pub const SUB_11984_B_1: u32 = 0x2; // inferred
pub const SUB_11984_B_2_1: u32 = 0x6; // inferred
pub const SUB_1BCF0_200090_V_100: u32 = 0x100; // inferred
pub const SUB_1BCF0_200090_V_64: u32 = 0x64; // inferred
pub const SUB_1BCF0_600000_B_1_0: u32 = 0x3; // inferred
pub const SUB_1BCF0_600000_B_3_0: u32 = 0xf; // inferred
pub const SUB_1BCF0_600000_B_6_0: u32 = 0x7f; // inferred
pub const SUB_1BCF0_600000_B_7_0: u32 = 0xff; // inferred
pub const SUB_1BCF0_B_0: u32 = 0x1; // inferred
pub const SUB_1BCF0_B_1: u32 = 0x2; // inferred
pub const SUB_1BCF0_V_CAFE: u32 = 0xcafe; // inferred
pub const SUB_200F0_B_4: u32 = 0x10; // inferred
pub const SUB_20250_B_0: u32 = 0x1; // inferred
pub const SUB_20EE0_B_0: u32 = 0x1; // inferred
pub const SUB_20EE0_V_100: u32 = 0x100; // inferred
pub const SUB_20EE0_V_40: u32 = 0x40; // inferred
pub const SUB_20EE0_V_64: u32 = 0x64; // inferred
pub const SUB_20EE0_V_6B: u32 = 0x6b; // inferred
pub const SUB_20EE0_V_7: u32 = 0x7; // inferred
pub const SUB_28E3C_B_13_4: u32 = 0x3ff0; // inferred
pub const SUB_28E3C_B_9_0: u32 = 0x3ff; // inferred
pub const SUB_3D1D8_V_1: u32 = 0x1; // inferred
pub const SUB_3D1D8_V_10000: u32 = 0x10000; // inferred
pub const SUB_3D1D8_V_20000: u32 = 0x20000; // inferred
pub const SUB_3D1D8_V_FF0000: u32 = 0xff0000; // inferred
pub const SUB_3D1D8_V_FFFF: u32 = 0xffff; // inferred
