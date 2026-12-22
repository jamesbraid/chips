// @generated from devices/bedrock/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 42fffc78d6b2a47998b14d024a01558a6ec4737cb10155f5b1418b07a3d764d9
// Bedrock (node controller), Origin 3000 family
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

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
pub mod reg_4002c8 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x4002c8;
}
/// (established)
pub mod reg_682008 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x682008;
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
pub const PI1_INT_PEND_MOD_V_100: u32 = 0x100; // inferred
pub const PI1_INT_PEND_MOD_V_64: u32 = 0x64; // inferred
