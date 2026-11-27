// @generated from devices/r12000a_variant/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 019c253194952249dda2835ac68a2da35d33264a94d145f92e77c60fe0e8a304
// R12000A mode-bit fields and performance control 0 syndrome field
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

pub const MODE_HSTL_MASK: u32 = 0x60000000; // established
pub const MODE_HSTL_SHIFT: u32 = 0x1d; // established
pub const MODE_SCCLKDIV_MASK: u32 = 0x380000; // established
pub const MODE_SCCLKDIV_SHIFT: u32 = 0x13; // established
pub const MODE_SCCLKDIV_TEST_CODE: u32 = 0x7; // established
pub const MODE_SYSCLKDIV_CODE_A_ONLY: u32 = 0xc; // established
pub const MODE_SYSCLKDIV_MASK: u32 = 0x1e00; // established
pub const MODE_SYSCLKDIV_SHIFT: u32 = 0x9; // established
pub const PERF_CTL0_SYNDROME_MASK: u32 = 0xff800000; // established
pub const PERF_CTL0_SYNDROME_SHIFT: u32 = 0x17; // established
