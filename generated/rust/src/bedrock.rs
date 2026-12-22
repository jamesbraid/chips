// @generated from devices/bedrock/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 d653116c99e92fc5bfb3ce155cefb604186c477ea33475216ea29e20ceaa1cd6
// Bedrock (node controller), Origin 3000 family
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// (established)
pub mod pi_cpu_protect {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x0;
}
/// (established)
pub mod pi_io_protect {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x10;
}
/// (established)
pub mod pi_region_present {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x18;
}
/// (established)
pub mod pi_cpu_num {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x20;
}
/// (established)
pub mod pi_calias_size {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x28;
}
/// (established)
pub mod pi_crb_scale_factor {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x38;
}
/// (established)
pub mod pi_cpu_present_a {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x40;
}
/// (established)
pub mod pi_cpu_present_b {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x48;
}
/// (established)
pub mod pi_cpu_enable_a {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x50;
}
/// (established)
pub mod pi_cpu_enable_b {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x58;
}
/// (established)
pub mod pi_int_pend_mod {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x90;
}
/// (established)
pub mod pi_int_pend0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x98;
}
/// (established)
pub mod pi_int_pend1 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa0;
}
/// (established)
pub mod pi_int_mask0_a {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xa8;
}
/// (established)
pub mod pi_int_mask1_a {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xb0;
}
/// (established)
pub mod pi_int_mask0_b {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xb8;
}
/// (established)
pub mod pi_int_mask1_b {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc0;
}
/// (established)
pub mod pi_cc_pend_set_a {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xc8;
}
/// (established)
pub mod pi_cc_pend_set_b {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xd0;
}
/// (established)
pub mod pi_cc_mask {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xe8;
}
/// (established)
pub mod pi_int_pend1_remap {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0xf0;
}
/// (established)
pub mod pi_rt_compare_a {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x108;
}
/// (established)
pub mod pi_rt_compare_b {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x110;
}
/// (established)
pub mod pi_profile_compare {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x118;
}
/// (established)
pub mod pi_rt_int_pend_a {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x120;
}
/// (established)
pub mod pi_rt_int_pend_b {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x128;
}
/// (established)
pub mod pi_prof_int_pend_a {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x130;
}
/// (established)
pub mod pi_prof_int_pend_b {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x138;
}
/// (established)
pub mod pi_rt_int_en_a {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x140;
}
/// (established)
pub mod pi_rt_int_en_b {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x148;
}
/// (established)
pub mod pi_prof_int_en_a {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x150;
}
/// (established)
pub mod pi_prof_int_en_b {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x158;
}
/// (established)
pub mod pi_err_int_pend {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400;
}
/// (established)
pub mod pi_err_int_mask_a {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x408;
}
/// (established)
pub mod pi_err_int_mask_b {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x410;
}
/// (established)
pub mod pi_err_stack_addr_a {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x418;
}
/// (established)
pub mod pi_err_stack_addr_b {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x420;
}
/// (established)
pub mod pi_err_stack_size {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x428;
}
/// (established)
pub mod pi_err_status0_a {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x430;
}
/// (established)
pub mod pi_err_status0_a_clr {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x438;
}
/// (established)
pub mod pi_err_status1_a {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x440;
}
/// (established)
pub mod pi_err_status1_a_clr {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x448;
}
/// (established)
pub mod pi_err_status0_b {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x450;
}
/// (established)
pub mod pi_err_status0_b_clr {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x458;
}
/// (established)
pub mod pi_err_status1_b {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x460;
}
/// (established)
pub mod pi_err_status1_b_clr {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x468;
}
/// (established)
pub mod pi_spurious_hdr_0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x4c8;
}
/// (established)
pub mod pi_spurious_hdr_1 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x4d0;
}
/// (established)
pub mod pi_rt_counter {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x30100;
}
/// (established)
pub mod pi1_cpu_protect {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200000;
}
/// (established)
pub mod pi1_io_protect {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200010;
}
/// (established)
pub mod pi1_region_present {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200018;
}
/// (established)
pub mod pi1_calias_size {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200028;
}
/// (established)
pub mod pi1_crb_scale_factor {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200038;
}
/// (established)
pub mod pi1_cpu_present_a {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200040;
}
/// (established)
pub mod pi1_cpu_present_b {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200048;
}
/// (established)
pub mod pi1_cpu_enable_a {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200050;
}
/// (established)
pub mod pi1_cpu_enable_b {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200058;
}
/// (established)
pub mod pi1_int_pend_mod {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200090;
}
/// (established)
pub mod pi1_int_pend0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200098;
}
/// (established)
pub mod pi1_int_mask0_a {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x2000a8;
}
/// (established)
pub mod pi1_int_mask1_a {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x2000b0;
}
/// (established)
pub mod pi1_int_mask0_b {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x2000b8;
}
/// (established)
pub mod pi1_int_mask1_b {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x2000c0;
}
/// (established)
pub mod pi1_cc_mask {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x2000e8;
}
/// (established)
pub mod pi1_int_pend1_remap {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x2000f0;
}
/// (established)
pub mod pi1_rt_compare_a {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200108;
}
/// (established)
pub mod pi1_rt_compare_b {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200110;
}
/// (established)
pub mod pi1_rt_int_en_a {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200140;
}
/// (established)
pub mod pi1_rt_int_en_b {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200148;
}
/// (established)
pub mod pi1_prof_int_en_a {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200150;
}
/// (established)
pub mod pi1_prof_int_en_b {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200158;
}
/// (established)
pub mod pi1_err_int_pend {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200400;
}
/// (established)
pub mod pi1_err_int_mask_a {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200408;
}
/// (established)
pub mod pi1_err_int_mask_b {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200410;
}
/// (established)
pub mod pi1_err_stack_addr_a {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200418;
}
/// (established)
pub mod pi1_err_stack_addr_b {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200420;
}
/// (established)
pub mod pi1_err_stack_size {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200428;
}
/// (established)
pub mod pi1_err_status0_a_clr {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200438;
}
/// (established)
pub mod pi1_err_status1_a_clr {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200448;
}
/// (established)
pub mod pi1_err_status0_b_clr {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200458;
}
/// (established)
pub mod pi1_err_status1_b_clr {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x200468;
}
/// (established)
pub mod pi1_spurious_hdr_0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x2004c8;
}
/// (established)
pub mod pi1_spurious_hdr_1 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x2004d0;
}
/// (established)
pub mod reg_210000 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x210000;
}
/// (established)
pub mod ii_widget_status {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400008;
}
/// (established)
pub mod ii_widget_control {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400020;
}
/// (established)
pub mod ii_outbound_widget_access {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400110;
}
/// (established)
pub mod ii_inbound_widget_access {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400118;
}
/// (established)
pub mod ii_inbound_device_error_mask {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400120;
}
/// (established)
pub mod ii_link_control {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400128;
}
/// (established)
pub mod ii_llp_log {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400130;
}
/// (established)
pub mod ii_interrupt_destination {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400138;
}
/// (established)
pub mod ii_translation_table_entry_1 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400160;
}
/// (established)
pub mod ii_translation_table_entry_7 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400190;
}
/// (established)
pub mod ii_pio_request_buffer_w0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400198;
}
/// (established)
pub mod ii_misc_error_mask {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x4001e8;
}
/// (established)
pub mod ii_error_clear {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x4001f8;
}
/// (established)
pub mod ii_bte_global_control {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400200;
}
/// (established)
pub mod ii_incoming_error_header_1 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400220;
}
/// (established)
pub mod ii_incoming_error_header_2 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400228;
}
/// (established)
pub mod reg_4002c8 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x4002c8;
}
/// (established)
pub mod ii_pio_read_address {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400308;
}
/// (established)
pub mod ii_pio_deallocation {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400388;
}
/// (established)
pub mod ii_crb_deallocation {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400390;
}
/// (established)
pub mod ii_request_buffer_management {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x4003a8;
}
/// (established)
pub mod ii_request_buffer_control {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x4003b0;
}
/// (established)
pub mod ii_crb_timeout {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x4003b8;
}
/// (established)
pub mod ii_crb_timeout_prescaler {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x4003c0;
}
/// (established)
pub mod ii_crb_a {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400400;
}
/// (established)
pub mod ii_crb_b {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400408;
}
/// (established)
pub mod ii_crb_c {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400410;
}
/// (established)
pub mod ii_crb_d {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400418;
}
/// (established)
pub mod ii_performance_control {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x430000;
}
/// (established)
pub mod ii_performance_profiling {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x430008;
}
/// (established)
pub mod lb_rev_id {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x600000;
}
/// (established)
pub mod lb_cpu_permission {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x604000;
}
/// (established)
pub mod lb_io_permission {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x604010;
}
/// (established)
pub mod lb_region_present {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x604020;
}
/// (established)
pub mod lb_nodes_absent {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x604028;
}
/// (established)
pub mod lb_microlan_ctl {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x604030;
}
/// (established)
pub mod lb_error_bits {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x604040;
}
/// (established)
pub mod lb_error_mask_clr {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x604048;
}
/// (established)
pub mod lb_error_hdr1 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x604050;
}
/// (established)
pub mod lb_error_hdr2 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x604058;
}
/// (established)
pub mod lb_error_data {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x604060;
}
/// (established)
pub mod lb_rt_local_ctrl {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x604200;
}
/// (established)
pub mod lb_scratch0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x608000;
}
/// (established)
pub mod lb_scratch1 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x608008;
}
/// (established)
pub mod lb_scratch2 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x608010;
}
/// (established)
pub mod lb_vector_parms {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x60c000;
}
/// (established)
pub mod lb_vector_route {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x60c008;
}
/// (established)
pub mod lb_vector_data {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x60c010;
}
/// (established)
pub mod lb_vector_status {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x60c020;
}
/// (established)
pub mod lb_vector_read_data {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x60c030;
}
/// (established)
pub mod lb_vector_status_clear {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x60c038;
}
/// (established)
pub mod ni_port_status {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x680000;
}
/// (established)
pub mod ni_port_reset {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x680008;
}
/// (established)
pub mod ni_reset_enable {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x680010;
}
/// (established)
pub mod ni_port_errors {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x680100;
}
/// (established)
pub mod ni_port_header_a {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x680108;
}
/// (established)
pub mod ni_port_header_b {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x680110;
}
/// (established)
pub mod ni_port_sideband {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x680118;
}
/// (established)
pub mod ni_port_error_clear {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x680120;
}
/// (established)
pub mod ni_local_table {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x681000;
}
/// (established)
pub mod ni_local_table_1 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x681008;
}
/// (established)
pub mod ni_local_table_2 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x681010;
}
/// (established)
pub mod ni_local_table_3 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x681018;
}
/// (established)
pub mod ni_global_table {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x682000;
}
/// (established)
pub mod reg_682008 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x682008;
}
/// (established)
pub mod xb_poq0_error_clear {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x700120;
}
/// (established)
pub mod md_current_cell {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x780000;
}
/// (established)
pub mod md_memory_config {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x780008;
}
/// (established)
pub mod md_fetchop_cache_status0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x780020;
}
/// (established)
pub mod md_fetchop_cache_status1 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x780028;
}
/// (established)
pub mod md_misc_error0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x780040;
}
/// (established)
pub mod md_misc_error1_clr {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x780058;
}
/// (established)
pub mod md_perf_counter0 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x790010;
}
/// (established)
pub mod md_refresh_control {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x7a0000;
}
/// (established)
pub mod md_junk_bus_timing {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x7a0008;
}
/// (established)
pub mod md_self_test_data {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x7a0038;
}
/// (established)
pub mod md_dir_config {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x7c0000;
}
/// (established)
pub mod md_dir_error {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x7c0010;
}
/// (established)
pub mod md_dir_error_clr {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x7c0018;
}
/// (established)
pub mod md_protocol_error_clr {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x7c0028;
}
/// (established)
pub mod md_mig_diff_thresh {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x7c0040;
}
/// (established)
pub mod md_outgoing_request_queue_size {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x7c0050;
}
/// (established)
pub mod md_mem_error {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x7e0010;
}
/// (established)
pub mod md_mem_error_clr {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x7e0018;
}
/// (established)
pub mod boot_space_off_000064 {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x64;
}
/// (established)
pub mod boot_space_off_000078 {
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
pub mod boot_space_off_0000a0 {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xa0;
}
/// (established)
pub mod boot_space_off_0000a4 {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xa4;
}
pub const BOOT_SPACE_OFF_000064_B_15_0: u32 = 0xffff; // inferred
pub const BOOT_SPACE_OFF_000064_B_8_0: u32 = 0x1ff; // inferred
pub const II_CRB_A_B_0: u32 = 0x1; // inferred
pub const II_CRB_A_B_2_0: u32 = 0x7; // inferred
pub const II_CRB_A_B_3_0: u32 = 0xf; // inferred
pub const II_CRB_A_B_4_0: u32 = 0x1f; // inferred
pub const II_CRB_B_B_1_0: u32 = 0x3; // inferred
pub const II_CRB_DEALLOCATION_B_4: u32 = 0x10; // inferred
pub const II_CRB_DEALLOCATION_V_10: u32 = 0x10; // inferred
pub const II_CRB_TIMEOUT_V_FF: u32 = 0xff; // inferred
pub const II_ERROR_CLEAR_V_1: u32 = 0x1; // inferred
pub const II_ERROR_CLEAR_V_10000: u32 = 0x10000; // inferred
pub const II_ERROR_CLEAR_V_20000: u32 = 0x20000; // inferred
pub const II_ERROR_CLEAR_V_FF0000: u32 = 0xff0000; // inferred
pub const II_ERROR_CLEAR_V_FFFF: u32 = 0xffff; // inferred
pub const II_INTERRUPT_DESTINATION_V_1000000: u32 = 0x1000000; // inferred
pub const II_LINK_CONTROL_B_1: u32 = 0x2; // inferred
pub const II_LINK_CONTROL_B_10_0: u32 = 0x7ff; // inferred
pub const II_LINK_CONTROL_B_13: u32 = 0x2000; // inferred
pub const II_LINK_CONTROL_V_100: u32 = 0x100; // inferred
pub const II_LLP_LOG_B_15_0: u32 = 0xffff; // inferred
pub const II_MISC_ERROR_MASK_B_0: u32 = 0x1; // inferred
pub const II_MISC_ERROR_MASK_B_4: u32 = 0x10; // inferred
pub const II_MISC_ERROR_MASK_B_4_0: u32 = 0x11; // inferred
pub const II_MISC_ERROR_MASK_B_8: u32 = 0x100; // inferred
pub const II_MISC_ERROR_MASK_V_101: u32 = 0x101; // inferred
pub const II_OUTBOUND_WIDGET_ACCESS_V_FF01: u32 = 0xff01; // inferred
pub const II_PIO_DEALLOCATION_B_4: u32 = 0x10; // inferred
pub const II_PIO_READ_ADDRESS_B_7_0: u32 = 0xff; // inferred
pub const II_REQUEST_BUFFER_CONTROL_V_800: u32 = 0x800; // inferred
pub const II_REQUEST_BUFFER_MANAGEMENT_V_F0: u32 = 0xf0; // inferred
pub const II_TRANSLATION_TABLE_ENTRY_1_B_3_0: u32 = 0xf; // inferred
pub const II_TRANSLATION_TABLE_ENTRY_1_B_4_0: u32 = 0x1f; // inferred
pub const II_TRANSLATION_TABLE_ENTRY_1_B_7_0: u32 = 0xff; // inferred
pub const II_TRANSLATION_TABLE_ENTRY_1_V_300: u32 = 0x300; // inferred
pub const II_WIDGET_CONTROL_B_3_0: u32 = 0xf; // inferred
pub const LB_MICROLAN_CTL_B_0: u32 = 0x1; // inferred
pub const LB_MICROLAN_CTL_B_1: u32 = 0x2; // inferred
pub const LB_REV_ID_B_1_0: u32 = 0x3; // inferred
pub const LB_REV_ID_B_3_0: u32 = 0xf; // inferred
pub const LB_REV_ID_B_6_0: u32 = 0x7f; // inferred
pub const LB_REV_ID_B_7_0: u32 = 0xff; // inferred
pub const LB_RT_LOCAL_CTRL_B_13_4: u32 = 0x3ff0; // inferred
pub const LB_RT_LOCAL_CTRL_B_9_0: u32 = 0x3ff; // inferred
pub const LB_SCRATCH1_V_7F80000: u32 = 0x7f80000; // inferred
pub const LB_SCRATCH2_B_8: u32 = 0x100; // inferred
pub const LB_SCRATCH2_V_7: u32 = 0x7; // inferred
pub const MD_DIR_CONFIG_B_0: u32 = 0x1; // inferred
pub const MD_MEMORY_CONFIG_B_1_0: u32 = 0x3; // inferred
pub const MD_MEM_ERROR_CLR_B_0: u32 = 0x1; // inferred
pub const MD_REFRESH_CONTROL_B_11_0: u32 = 0xfff; // inferred
pub const MD_SELF_TEST_DATA_B_0: u32 = 0x1; // inferred
pub const NI_PORT_ERROR_CLEAR_B_3_0: u32 = 0xf; // inferred
pub const NI_PORT_ERROR_CLEAR_B_7_0: u32 = 0xff; // inferred
pub const NI_PORT_STATUS_B_0: u32 = 0x1; // inferred
pub const NI_PORT_STATUS_B_1: u32 = 0x2; // inferred
pub const NI_PORT_STATUS_B_2_1: u32 = 0x6; // inferred
pub const NI_RESET_ENABLE_V_1: u32 = 0x1; // inferred
pub const PI1_INT_PEND_MOD_V_100: u32 = 0x100; // inferred
pub const PI1_INT_PEND_MOD_V_64: u32 = 0x64; // inferred
pub const PI_CALIAS_SIZE_V_1: u32 = 0x1; // inferred
pub const PI_CPU_NUM_B_0: u32 = 0x1; // inferred
pub const PI_CPU_NUM_B_1: u32 = 0x2; // inferred
pub const PI_CPU_NUM_V_CAFE: u32 = 0xcafe; // inferred
pub const PI_CRB_SCALE_FACTOR_V_200000: u32 = 0x200000; // inferred
pub const PI_INT_PEND0_B_4: u32 = 0x10; // inferred
pub const PI_INT_PEND1_B_0: u32 = 0x1; // inferred
pub const PI_INT_PEND_MOD_B_0: u32 = 0x1; // inferred
pub const PI_INT_PEND_MOD_V_100: u32 = 0x100; // inferred
pub const PI_INT_PEND_MOD_V_40: u32 = 0x40; // inferred
pub const PI_INT_PEND_MOD_V_64: u32 = 0x64; // inferred
pub const PI_INT_PEND_MOD_V_6B: u32 = 0x6b; // inferred
pub const PI_INT_PEND_MOD_V_7: u32 = 0x7; // inferred
pub const PI_RT_COMPARE_A_V_1: u32 = 0x1; // inferred
pub const PI_RT_COMPARE_A_V_2: u32 = 0x2; // inferred
pub const PI_RT_COMPARE_A_V_2A: u32 = 0x2a; // inferred
pub const PI_RT_COMPARE_A_V_2B: u32 = 0x2b; // inferred
pub const PI_RT_COMPARE_A_V_3: u32 = 0x3; // inferred
pub const PI_RT_COMPARE_A_V_35: u32 = 0x35; // inferred
pub const PI_RT_COMPARE_A_V_36: u32 = 0x36; // inferred
pub const PI_RT_COMPARE_A_V_4: u32 = 0x4; // inferred
pub const PI_RT_COMPARE_A_V_5: u32 = 0x5; // inferred
pub const PI_RT_COMPARE_A_V_5D: u32 = 0x5d; // inferred
pub const PI_RT_COMPARE_A_V_5E: u32 = 0x5e; // inferred
pub const PI_RT_COMPARE_A_V_5F: u32 = 0x5f; // inferred
pub const PI_RT_COMPARE_A_V_60: u32 = 0x60; // inferred
pub const PI_RT_COMPARE_A_V_81: u32 = 0x81; // inferred
pub const PI_RT_COMPARE_A_V_83: u32 = 0x83; // inferred
pub const PI_RT_COMPARE_A_V_84: u32 = 0x84; // inferred
pub const PI_RT_COMPARE_A_V_A: u32 = 0xa; // inferred
pub const PI_RT_COMPARE_A_V_B: u32 = 0xb; // inferred
pub const PI_RT_COMPARE_A_V_B4: u32 = 0xb4; // inferred
pub const PI_RT_COMPARE_A_V_C: u32 = 0xc; // inferred
pub const PI_RT_COMPARE_A_V_E: u32 = 0xe; // inferred
pub const PI_RT_COMPARE_A_V_F: u32 = 0xf; // inferred
pub const PI_SPURIOUS_HDR_0_B_7_0: u32 = 0xff; // inferred
