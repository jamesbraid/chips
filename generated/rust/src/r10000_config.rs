// @generated from devices/r10000_config/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 362dcb7df00a43068f61a7a68c09c0919ae82e712b4e06d619267bedd01d0bee
// R10000 family CP0 Config register field positions and hardwired primary-cache codes
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

pub const R10KCFG_BE_BIT: u32 = 0xf; // established
pub const R10KCFG_BE_MASK: u32 = 0x8000; // established
pub const R10KCFG_CACHE_32K_CODE: u32 = 0x3; // established
pub const R10KCFG_DC_MASK: u32 = 0x1c000000; // established
pub const R10KCFG_DC_SHIFT: u32 = 0x1a; // established
pub const R10KCFG_DSD_BIT: u32 = 0x18; // established
pub const R10KCFG_DSD_MASK: u32 = 0x1000000; // established
pub const R10KCFG_EC_MASK: u32 = 0x1e00; // established
pub const R10KCFG_EC_SHIFT: u32 = 0x9; // established
pub const R10KCFG_IC_MASK: u32 = 0xe0000000; // established
pub const R10KCFG_IC_SHIFT: u32 = 0x1d; // established
pub const R10KCFG_MODE_BITS_MASK: u32 = 0x1ffffff; // established
pub const R10KCFG_PM_MASK: u32 = 0x180; // established
pub const R10KCFG_PM_SHIFT: u32 = 0x7; // established
pub const R10KCFG_SC_MASK: u32 = 0x380000; // established
pub const R10KCFG_SC_SHIFT: u32 = 0x13; // established
pub const R10KCFG_SK_BIT: u32 = 0xe; // established
pub const R10KCFG_SK_MASK: u32 = 0x4000; // established
