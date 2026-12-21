// @generated from devices/r10000_identity/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 9aa4c5162c0075084dc11975c90f789f1dde328407f69a8884cf9cb451091dbf
// R10000 family processor identity and secondary-cache configuration fields
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

pub const CONF_SB_BIT: u32 = 0xd; // established
pub const CONF_SB_MASK: u32 = 0x2000; // established
pub const CONF_SS_MASK: u32 = 0x70000; // established
pub const CONF_SS_SHIFT: u32 = 0x10; // established
pub const IMP_R10000: u32 = 0x9; // established
pub const IMP_R12000: u32 = 0xe; // established
pub const IMP_R14000: u32 = 0xf; // established
pub const PRID_IMP_MASK: u32 = 0xff00; // established
pub const PRID_IMP_SHIFT: u32 = 0x8; // established
pub const PRID_REV_MASK: u32 = 0xff; // established
pub const R16000_DISPLAY_MAJOR_OFFSET: u32 = 0x2; // inferred
pub const R16000_PRID_1GHZ: u32 = 0xf50; // inferred
pub const R16000_REV_MAJOR_MIN: u32 = 0x3; // established
pub const R16000_TLB_ENTRIES: u32 = 0x40; // established
pub const SCACHE_LINE_BASE_BYTES: u32 = 0x40; // established
pub const SCACHE_SIZE_UNIT: u32 = 0x80000; // established
pub const SCACHE_WAYS: u32 = 0x2; // established
