// @generated from devices/r10000_cp0/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 8ae135f126bd626dd9106ce4cd2feacd32a44851cb96d428351e0a3049b7e3dd
// R10000 CP0 Count and Compare timer interrupt and TLB geometry
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// The Cause register bit that carries the Count and Compare timer interrupt. (established)
pub mod cause_timer {
    pub const WIDTH: u32 = 32;
    pub mod ip7 { // bits 15:15, established
        pub const SHIFT: u32 = 15;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
pub const R10K_CP0_COMPARE: u32 = 0xb; // established
pub const R10K_CP0_COUNT: u32 = 0x9; // established
pub const R10K_TLB_ASID_BITS: u32 = 0x8; // established
pub const R10K_TLB_ENTRIES: u32 = 0x40; // established
