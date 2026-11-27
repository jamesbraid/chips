// @generated from devices/r5000_identity/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 b661e19ac0f2503a69143c90953d6db07d8de73bedb16a679748668e0b9f29c6
// MIPS R5000 family processor identity, reset entries, cache geometry and TLB size
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

pub const COLD_RANDOM: u32 = 0x2f; // established
pub const COLD_WIRED: u32 = 0x0; // established
pub const FCR0_OBSERVED: u32 = 0x2310; // inferred
pub const IMP_VR5000: u32 = 0x23; // established
pub const PHYS_ADDR_BITS: u32 = 0x24; // established
pub const PRID_IMP_MASK: u32 = 0xff00; // established
pub const PRID_IMP_SHIFT: u32 = 0x8; // established
pub const PRID_OBSERVED: u32 = 0x2321; // inferred
pub const PRID_REV_MASK: u32 = 0xff; // established
pub const PRIMARY_CACHE_BYTES: u32 = 0x8000; // established
pub const PRIMARY_LINE_BYTES: u32 = 0x20; // established
pub const PRIMARY_SETS: u32 = 0x200; // established
pub const PRIMARY_WAYS: u32 = 0x2; // established
pub const RESET_VECTOR: u64 = 0xffffffffbfc00000; // established
pub const SECONDARY_LINE_BYTES: u32 = 0x20; // established
pub const SECONDARY_WAYS: u32 = 0x1; // established
pub const SYSCLK_MAX_MHZ: u32 = 0x64; // established
pub const TLB_ENTRIES: u32 = 0x30; // established
pub const USER_ADDR_BITS: u32 = 0x28; // established
pub const WARM_STATUS_SET: u32 = 0x500004; // established
