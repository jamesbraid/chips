// @generated from devices/r10000_fpu/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 0eb8df2d49de84f3256f34ac030b2591ff1ffce3fe3694c30515373b78198591
// R10000 family floating-point control register (FCSR) fields
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

pub const FCSR_CAUSE_E_BIT: u32 = 0x11; // established
pub const FCSR_CAUSE_E_MASK: u32 = 0x20000; // established
pub const FCSR_CAUSE_MASK: u32 = 0x3f000; // established
pub const FCSR_ENABLE_MASK: u32 = 0xf80; // established
pub const FCSR_FLAG_MASK: u32 = 0x7c; // established
pub const FCSR_FS_BIT: u32 = 0x18; // established
pub const FCSR_FS_MASK: u32 = 0x1000000; // established
pub const FCSR_RM_MASK: u32 = 0x3; // established
pub const FCSR_UNIMPL_MASK: u32 = 0x7c0000; // established
