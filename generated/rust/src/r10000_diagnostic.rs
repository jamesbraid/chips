// @generated from devices/r10000_diagnostic/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 fa80db430a99d901768519e86606dce97b11e93633c0704d3fda1090d19d0567
// R10000 family CP0 Diagnostic register (branch diagnostic): field positions
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

pub const BPIDX_R10K_MASK: u32 = 0xff8; // established
pub const BPIDX_R12K_MASK: u32 = 0x3ff8; // established
pub const BPMODE_MASK: u32 = 0x30000; // established
pub const BPOP_MASK: u32 = 0x3; // established
pub const BPSTATE_MASK: u32 = 0xc000; // established
pub const DBRC_BIT: u32 = 0x16; // established
pub const DBRC_MASK: u32 = 0x400000; // established
pub const R12K_BTAC_DIS_BIT: u32 = 0x1b; // established
pub const R12K_BTAC_DIS_MASK: u32 = 0x8000000; // established
pub const R12K_GHIST_ALL_BIT: u32 = 0x1a; // established
pub const R12K_GHIST_COUNT_MASK: u32 = 0x3800000; // established
