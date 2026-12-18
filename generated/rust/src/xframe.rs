// @generated from devices/xframe/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 99b431dda9d2341685a03d2ad0aeecf36425873a44d908c8d705d13299e75760
// Neterion Xframe 10-Gigabit Ethernet controller (SGI 10-Gigabit Ethernet card), the offsets, bits and layouts the held sources establish
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

pub const ADAPTER_STATUS_OFFSET: u32 = 0x108; // inferred
pub const ADAPTER_STATUS_RMAC_LOCAL_FAULT: u64 = 0x100000000000000; // inferred
pub const ADAPTER_STATUS_RMAC_REMOTE_FAULT: u64 = 0x200000000000000; // inferred
pub const DESCRIPTOR_PAGE_BYTES: u32 = 0x1000; // inferred
pub const DMA_CHANNELS: u32 = 0x10; // established
pub const DTX_CONTROL_OFFSET: u32 = 0x9e8; // established
pub const GENERAL_INT_MASK_ENABLE: u32 = 0x0; // inferred
pub const GENERAL_INT_MASK_OFFSET: u32 = 0x8; // established
pub const GENERAL_INT_STATUS_OFFSET: u32 = 0x0; // established
pub const GPIO_CONTROL_OFFSET: u32 = 0x9f8; // established
pub const GPIO_INT_MASK_OFFSET: u32 = 0x898; // inferred
pub const GPIO_INT_STATUS_OFFSET: u32 = 0x890; // inferred
pub const MAC_ADDR_TABLE_ENTRIES: u32 = 0x40; // inferred
pub const MAC_LINK_UTIL_OFFSET: u32 = 0x2170; // established
pub const MAC_RMAC_ERR_REG_OFFSET: u32 = 0x2028; // inferred
pub const MAC_RMAC_LINK_STATE_CHANGE: u64 = 0x100000000; // inferred
pub const MDIO_CONTROL_OFFSET: u32 = 0x9e0; // established
pub const PCI_DEVICE_XFRAME_I: u32 = 0x5831; // inferred
pub const PCI_DEVICE_XFRAME_II: u32 = 0x5832; // inferred
pub const PCI_VENDOR_NETERION: u32 = 0x17d5; // inferred
pub const PIC_INT_GPIO: u64 = 0x800000000000000; // inferred
pub const PIC_INT_MASK_OFFSET: u32 = 0x808; // inferred
pub const PIC_INT_STATUS_OFFSET: u32 = 0x800; // inferred
pub const PIC_INT_TX: u64 = 0x8000000000000000; // inferred
pub const RING_MODE_1: u32 = 0x0; // inferred
pub const RING_MODE_3: u32 = 0x1; // inferred
pub const RING_MODE_5: u32 = 0x2; // inferred
pub const RTI_COMMAND_MEM_OFFSET: u32 = 0x19b8; // established
pub const RTI_DATA1_MEM_OFFSET: u32 = 0x19c0; // established
pub const RTI_DATA2_MEM_OFFSET: u32 = 0x19c8; // established
pub const RXD_FIVE_BUFFER_BYTES: u32 = 0x40; // inferred
pub const RXD_FIVE_BUFFER_CONTROL_WORDS: u32 = 0x3; // inferred
pub const RXD_FIVE_BUFFER_POINTERS: u32 = 0x5; // inferred
pub const RX_COALESCE_COUNT_A_MAX: u32 = 0x10; // established
pub const RX_COALESCE_RANGE_A_DEFAULT: u32 = 0x1; // established
pub const RX_COALESCE_TIMER_DEFAULT: u32 = 0x14a; // established
pub const RX_TRAFFIC_INT_OFFSET: u32 = 0x8f0; // established
pub const SCHEDULED_INT_CTRL_OFFSET: u32 = 0x918; // inferred
pub const SCHED_INT_CTRL_TIMER_EN: u64 = 0x8000000000000000; // inferred
pub const STAT_ADDR_OFFSET: u32 = 0x9d8; // inferred
pub const STAT_CFG_OFFSET: u32 = 0x9d0; // inferred
pub const SWAPPER_CTRL_HIGH_OFFSET: u32 = 0x90c; // established
pub const SWAPPER_CTRL_HIGH_VALUE: u32 = 0xffffeaff; // established
pub const SWAPPER_CTRL_LOW_OFFSET: u32 = 0x908; // established
pub const SWAPPER_CTRL_LOW_VALUE: u32 = 0xabffbfff; // established
pub const SWAPPER_STATS_FE: u32 = 0x8000; // inferred
pub const TXD_CTRL1_BUFFER0_SIZE_MASK: u32 = 0xffff; // inferred
pub const TXD_CTRL1_GATHER_FIRST: u64 = 0x20000000000; // inferred
pub const TXD_CTRL1_GATHER_LAST: u64 = 0x10000000000; // inferred
pub const TXD_CTRL1_OWN_BIT: u64 = 0x100000000000000; // inferred
pub const TXD_WORDS: u32 = 0x4; // inferred
pub const TXPIC_INT_MASK_OFFSET: u32 = 0x818; // inferred
pub const TXPIC_INT_REG_OFFSET: u32 = 0x810; // inferred
pub const TXPIC_INT_SCHEDULED: u32 = 0x200000; // inferred
pub const TX_TRAFFIC_INT_OFFSET: u32 = 0x8e0; // established
pub const WATCHDOG_CHECK_SECONDS: u32 = 0x1; // inferred
pub const WATCHDOG_RESET_COUNT: u32 = 0xf; // inferred
