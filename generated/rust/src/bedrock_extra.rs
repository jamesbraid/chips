// @generated from devices/bedrock/registers-extra.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 4f476c9d53087fc646a182b3e0884316e87c78fcf93ff42d11e43f7a0164850a
// Hub and Bedrock network-controller registers outside the census
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// (established)
pub mod node_region_mask {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x18;
}
/// (established)
pub mod mem_bank_config {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x780008;
}
pub const II_CREDIT_TIMEOUT: u32 = 0x4001e0; // established
pub const II_READ_RESP_PRESCALE_B_54_32: u64 = 0x7fffff00000000; // established
pub const II_READ_RESP_TIMEOUT_B_59_55: u64 = 0xf80000000000000; // established
pub const II_TAIL_TIMEOUT: u32 = 0x4001f0; // established
pub const MEM_BANK_CONFIG_BANK_SELECT: u64 = 0x300000000; // established
pub const MEM_BANK_CONFIG_B_58_56: u64 = 0x700000000000000; // established
pub const MEM_BANK_CONFIG_LANE_ENABLE: u32 = 0x3; // established
pub const MEM_BANK_CONFIG_LANE_SIZE: u32 = 0xf0; // established
pub const NIC_ACCESS_HUB_PHYS_LOW: u32 = 0x1e04030; // established
pub const NODE_SHIFT: u32 = 0x21; // established
pub const PI_ERROR_SPOOL_SIZE_BASE: u32 = 0x1000; // established
