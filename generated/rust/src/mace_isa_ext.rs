// @generated from devices/mace_isa_ext/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 0492c01116b988804a150b9ced6f69004851d15107c3c262332d48d6e5bc874d
// O2 MACE external ISA space: parallel port, ECP registers and calendar clock
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// (established)
pub mod parallel {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x0;
}
/// (established)
pub mod parallel_100 {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x100;
}
/// (established)
pub mod parallel_200 {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x200;
}
/// (established)
pub mod parallel_300 {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x300;
}
/// (established)
pub mod parallel_400 {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x400;
}
/// (established)
pub mod ecp1284_8200 {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x8200;
}
/// (established)
pub mod rtc_secs {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x20000;
}
/// (established)
pub mod rtc_secs_alarm {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x20100;
}
/// (established)
pub mod rtc_mins {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x20200;
}
/// (established)
pub mod rtc_mins_alarm {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x20300;
}
/// (established)
pub mod rtc_hrs {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x20400;
}
/// (established)
pub mod rtc_hrs_alarm {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x20500;
}
/// (established)
pub mod rtc_wday {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x20600;
}
/// (established)
pub mod rtc_mday {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x20700;
}
/// (established)
pub mod rtc_month {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x20800;
}
/// (established)
pub mod rtc_year {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x20900;
}
/// (established)
pub mod rtc_ctrl_a {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x20a00;
}
/// (established)
pub mod rtc_ctrl_b {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x20b00;
}
/// (established)
pub mod rtc_ctrl_c {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x20c00;
}
/// (established)
pub mod rtc {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x20e00;
}
/// (established)
pub mod rtc_century {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x24800;
}
/// (established)
pub mod rtc_mday_alarm {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x24900;
}
/// (established)
pub mod rtc_ext_ctrl_4a {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x24a00;
}
/// (established)
pub mod rtc_ext_ctrl_4b {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x24b00;
}
pub const BASE: u32 = 0x1f380000; // established
pub const ECP_BASE: u32 = 0x1f388000; // established
pub const REG_STRIDE: u32 = 0x100; // established
pub const RTC_BASE: u32 = 0x1f3a0000; // established
