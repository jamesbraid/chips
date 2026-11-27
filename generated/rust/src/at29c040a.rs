// @generated from devices/at29c040a/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 b579a850c58bc05686fec1b9296982607d8c3a5d3888146f832100b4f86abb89
// Atmel AT29C040A 4-megabit 5-volt flash (512K x 8, 256-byte sectors): command cycles, product identification, polling and timing (O2 system ROM)
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

pub mod enums {
    pub mod boot_lock_state {
        pub const PROGRAMMABLE: u32 = 254; // established
        pub const LOCKED: u32 = 255; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            Programmable,
            Locked,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    254 => Self::Programmable,
                    255 => Self::Locked,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::Programmable => 254,
                    Self::Locked => 255,
                    Self::Other(v) => v,
                }
            }
        }
    }
    pub mod command_byte {
        pub const SDP_DISABLE: u32 = 32; // established
        pub const BOOT_LOCKOUT: u32 = 64; // established
        pub const ERASE_PREFIX: u32 = 128; // established
        pub const ID_ENTER: u32 = 144; // established
        pub const SDP_ENABLE: u32 = 160; // established
        pub const UNLOCK: u32 = 170; // established
        pub const ID_EXIT: u32 = 240; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            SdpDisable,
            BootLockout,
            ErasePrefix,
            IdEnter,
            SdpEnable,
            Unlock,
            IdExit,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    32 => Self::SdpDisable,
                    64 => Self::BootLockout,
                    128 => Self::ErasePrefix,
                    144 => Self::IdEnter,
                    160 => Self::SdpEnable,
                    170 => Self::Unlock,
                    240 => Self::IdExit,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::SdpDisable => 32,
                    Self::BootLockout => 64,
                    Self::ErasePrefix => 128,
                    Self::IdEnter => 144,
                    Self::SdpEnable => 160,
                    Self::Unlock => 170,
                    Self::IdExit => 240,
                    Self::Other(v) => v,
                }
            }
        }
    }
}

/// The second and fifth cycle address of every software command, A14 to A0 = 2aaa, always written 0x55. (established)
pub mod cmd_2aaa {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x2aaa;
    pub mod data { // bits 7:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0xff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// The first, third, fourth and sixth cycle address of every software command, A14 to A0 = 5555. The cycle's data byte is the command. Each sequence star (established)
pub mod cmd_5555 {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x5555;
    pub mod data { // bits 7:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0xff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        #[allow(unused_imports)]
        pub use super::super::enums::command_byte::Value;
    }
}
/// Manufacturer code read at address 0x00000 (A0 low, other address pins low) in product identification mode: 0x1f, Atmel. The same code is read in the h (established)
pub mod manufacturer_code {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x0;
}
/// Device code read at address 0x00001 (A0 high) in product identification mode: 0xa4. Software can use it to select the sector size for program operatio (established)
pub mod device_code {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x1;
}
/// Lockout state of the lower boot block (the first 16 KiB), read from address 0x00002 in product identification mode: 0xfe means the block can be progra (established)
pub mod boot_lock_lower {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x2;
    pub mod state { // bits 7:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0xff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        #[allow(unused_imports)]
        pub use super::super::enums::boot_lock_state::Value;
    }
}
/// Lockout state of the upper boot block (the last 16 KiB), read from address 0x7fff2 in product identification mode: 0xfe programmable, 0xff locked. (established)
pub mod boot_lock_upper {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x7fff2;
    pub mod state { // bits 7:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0xff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        #[allow(unused_imports)]
        pub use super::super::enums::boot_lock_state::Value;
    }
}
/// What a read returns while a program cycle runs. I/O7 reads back complemented at the last byte loaded (DATA polling), true data once the cycle ends; I/ (established)
pub mod poll {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x0;
    pub mod io7_data_poll { // bits 7:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod io6_toggle { // bits 6:6, established
        pub const SHIFT: u32 = 6;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
pub const AT29C040A_ADDRESS_BITS: u32 = 0x13; // established
pub const AT29C040A_ARRAY_BYTES: u32 = 0x80000; // established
pub const AT29C040A_BOOT_BLOCK_BYTES: u32 = 0x4000; // established
pub const AT29C040A_BOOT_BLOCK_LOWER_BASE: u32 = 0x0; // established
pub const AT29C040A_BOOT_BLOCK_UPPER_BASE: u32 = 0x7c000; // inferred
pub const AT29C040A_CMD_ADDR_FIRST: u32 = 0x5555; // established
pub const AT29C040A_CMD_ADDR_MASK: u32 = 0x7fff; // established
pub const AT29C040A_CMD_ADDR_SECOND: u32 = 0x2aaa; // established
pub const AT29C040A_CMD_UNLOCK_FIRST: u32 = 0xaa; // established
pub const AT29C040A_CMD_UNLOCK_SECOND: u32 = 0x55; // established
pub const AT29C040A_DEVICE_CODE: u32 = 0xa4; // established
pub const AT29C040A_ENDURANCE_TYP_CYCLES: u32 = 0x2710; // established
pub const AT29C040A_HW_ID_VH_MV: u32 = 0x2ee0; // established
pub const AT29C040A_LOCKOUT_LOWER_ADDR: u32 = 0x0; // established
pub const AT29C040A_LOCKOUT_LOWER_DATA: u32 = 0x0; // established
pub const AT29C040A_LOCKOUT_LOWER_ID_ADDR: u32 = 0x2; // established
pub const AT29C040A_LOCKOUT_UPPER_ADDR: u32 = 0x7ffff; // established
pub const AT29C040A_LOCKOUT_UPPER_DATA: u32 = 0xff; // established
pub const AT29C040A_LOCKOUT_UPPER_ID_ADDR: u32 = 0x7fff2; // established
pub const AT29C040A_MANUFACTURER_CODE: u32 = 0x1f; // established
pub const AT29C040A_NOISE_FILTER_TYP_NS: u32 = 0xf; // established
pub const AT29C040A_PROGRAM_SEQUENCE_CYCLES: u32 = 0x3; // established
pub const AT29C040A_SECTOR_BYTES: u32 = 0x100; // established
pub const AT29C040A_SECTOR_COUNT: u32 = 0x800; // established
pub const AT29C040A_T_ACC_120_MAX_NS: u32 = 0x78; // established
pub const AT29C040A_T_ACC_150_MAX_NS: u32 = 0x96; // established
pub const AT29C040A_T_ACC_200_MAX_NS: u32 = 0xc8; // established
pub const AT29C040A_T_ACC_90_MAX_NS: u32 = 0x5a; // established
pub const AT29C040A_T_AH_MIN_NS: u32 = 0x32; // established
pub const AT29C040A_T_AS_MIN_NS: u32 = 0xa; // established
pub const AT29C040A_T_BLC_MAX_US: u32 = 0x96; // established
pub const AT29C040A_T_DH_MIN_NS: u32 = 0xa; // established
pub const AT29C040A_T_DS_MIN_NS: u32 = 0x32; // established
pub const AT29C040A_T_ID_PAUSE_US: u32 = 0x2710; // established
pub const AT29C040A_T_OEHP_MIN_NS: u32 = 0x96; // established
pub const AT29C040A_T_WC_MAX_US: u32 = 0x2710; // established
pub const AT29C040A_T_WPH_MIN_NS: u32 = 0x64; // established
pub const AT29C040A_T_WP_MIN_NS: u32 = 0x5a; // established
pub const AT29C040A_VCC_POWER_ON_DELAY_TYP_US: u32 = 0x1388; // established
pub const AT29C040A_VCC_SENSE_TYP_MV: u32 = 0xed8; // established
