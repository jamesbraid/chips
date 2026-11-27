// @generated from devices/r10000_secondary_cache_ecc/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 27a7ecca935c44c38fa96c7a974eae2637b410f9d46035c08aaa70aa3d34e2f3
// R10000 family CP0 CacheErr fields for secondary-cache errors
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

pub const CACHEERR_D_MASK: u32 = 0xc000000; // established
pub const CACHEERR_D_SHIFT: u32 = 0x1a; // established
pub const CACHEERR_SIDX_MASK: u32 = 0x7fffc0; // established
pub const CACHEERR_SIDX_SHIFT: u32 = 0x6; // established
pub const CACHEERR_TA_MASK: u32 = 0x3000000; // established
pub const CACHEERR_TA_SHIFT: u32 = 0x18; // established
pub const CACHEERR_UNIT_SECONDARY: u32 = 0x2; // established
pub const CACHEERR_UNIT_SHIFT: u32 = 0x1e; // established
