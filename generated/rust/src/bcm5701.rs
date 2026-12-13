// @generated from devices/bcm5701/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 b505277bf91da98c3b5174e924accd9c4234842e5e3da184120556696c330f6d
// Broadcom BCM5701 gigabit Ethernet controller (PCI 14e4:1645), identity and the values IRIX's driver programs
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

pub const CHIP_ID_A0: u32 = 0x0; // established
pub const CHIP_ID_B0: u32 = 0x100; // established
pub const CHIP_ID_B2: u32 = 0x102; // established
pub const CHIP_ID_B5: u32 = 0x105; // established
pub const FIRMWARE_MAILBOX_DONE: u32 = 0xb49a89ab; // established
pub const FIRMWARE_MAILBOX_MAGIC: u32 = 0x4b657654; // established
pub const FIRMWARE_MAILBOX_NIC_ADDRESS: u32 = 0xb50; // established
pub const FIRMWARE_PROGRESS_REGISTER: u32 = 0x5034; // established
pub const INTERRUPT_MAILBOX_0_LOW: u32 = 0x204; // established
pub const IRIX_DMA_FLAG_BYTE_STREAM: u32 = 0x1000; // established
pub const IRIX_DMA_RW_CTRL_5704_PCI: u32 = 0x769b0480; // established
pub const IRIX_DMA_RW_CTRL_5704_PCIX: u32 = 0x769b1280; // established
pub const IRIX_DMA_RW_CTRL_PCI: u32 = 0x765b0480; // established
pub const IRIX_DMA_RW_CTRL_PCIX: u32 = 0x764b0080; // established
pub const IRIX_FIRMWARE_POLL_PASSES: u32 = 0x2ee; // established
pub const IRIX_GRC_MODE_CLEAR: u32 = 0x36; // established
pub const IRIX_GRC_MODE_SET: u32 = 0x10030000; // established
pub const IRIX_HOSTCC_MODE: u32 = 0x502; // established
pub const IRIX_MBUF_POOL_BASE: u32 = 0x8000; // established
pub const IRIX_MBUF_POOL_LENGTH: u32 = 0x18000; // established
pub const IRIX_MISC_HOST_CTRL: u32 = 0xba; // established
pub const IRIX_RECEIVE_MAX_FRAME: u32 = 0x5ee; // established
pub const IRIX_RETURN_RING_ENTRIES: u32 = 0x800; // established
pub const IRIX_RX_COAL_TICKS: u32 = 0x384; // established
pub const IRIX_RX_MAX_FRAMES: u32 = 0x82; // established
pub const IRIX_SEND_RING_ENTRIES: u32 = 0x200; // established
pub const IRIX_SUBSYSTEM_DEVICE_A: u32 = 0x8010; // established
pub const IRIX_SUBSYSTEM_DEVICE_B: u32 = 0x8011; // established
pub const IRIX_SUBSYSTEM_DEVICE_C: u32 = 0x8012; // established
pub const IRIX_SUBSYSTEM_VENDOR: u32 = 0x10a9; // established
pub const IRIX_TX_COAL_TICKS: u32 = 0x1194; // established
pub const IRIX_TX_MAX_FRAMES: u32 = 0x40; // established
pub const MAC_ADDRESS_0_OFFSET: u32 = 0x410; // established
pub const PCISTATE_CONV_PCI_MODE: u32 = 0x4; // established
pub const PCI_DEVICE_ID: u32 = 0x1645; // established
pub const PCI_VENDOR_ID: u32 = 0x14e4; // established
pub const PHY_MII_ADDRESS: u32 = 0x1; // established
