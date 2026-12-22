// @generated from devices/hub_windows/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 bcc5d659a29662ec7e5730f2148de6abc55f3d4ff1a00b3e8cd68e2703cba80d
// Hub register arrays for the runs without a name per entry
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

pub mod enums {
    pub mod iio_prb_mode {
        pub const NORMAL: u32 = 0; // established
        pub const COLLECT_A: u32 = 1; // established
        pub const SERVICE_A: u32 = 2; // established
        pub const SERVICE_B: u32 = 3; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            Normal,
            CollectA,
            ServiceA,
            ServiceB,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::Normal,
                    1 => Self::CollectA,
                    2 => Self::ServiceA,
                    3 => Self::ServiceB,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::Normal => 0,
                    Self::CollectA => 1,
                    Self::ServiceA => 2,
                    Self::ServiceB => 3,
                    Self::Other(v) => v,
                }
            }
        }
    }
}

/// Memory/directory performance counters 1 to 5 as one array, with the layout of counter 0 (md_perf_cnt0 in the hub memory unit). The header gives no acc (inferred)
pub mod md_perf_cnt1 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x210018;
    pub const COUNT: u32 = 5;
    pub const STRIDE: u64 = 8;
}
/// Microcontroller and UART 0 registers 2 to 7 as one array; registers 0 and 1 are listed under their own names in the hub unit. The header gives no acce (inferred)
pub mod md_ureg0_2 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x220010;
    pub const COUNT: u32 = 6;
    pub const STRIDE: u64 = 8;
}
/// The I/O partial-request buffer entries 8 to f as one array, eight bytes apart. Entry 0 is iio_ioprb_0 in the hub unit and has the same layout. The hea (inferred)
pub mod iio_ioprb_8 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x4001a0;
    pub const COUNT: u32 = 8;
    pub const STRIDE: u64 = 8;
    pub mod error { // bits 48:48, established
        pub const SHIFT: u32 = 48;
        pub const MASK: u64 = 0x1;
        pub const fn get(v: u64) -> u64 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u64, x: u64) -> u64 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod ovflow { // bits 47:43, established
        pub const SHIFT: u32 = 43;
        pub const MASK: u64 = 0x1f;
        pub const fn get(v: u64) -> u64 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u64, x: u64) -> u64 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod fire_and_forget { // bits 42:42, established
        pub const SHIFT: u32 = 42;
        pub const MASK: u64 = 0x1;
        pub const fn get(v: u64) -> u64 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u64, x: u64) -> u64 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod mode { // bits 41:40, established
        pub const SHIFT: u32 = 40;
        pub const MASK: u64 = 0x3;
        pub const fn get(v: u64) -> u64 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u64, x: u64) -> u64 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        #[allow(unused_imports)]
        pub use super::super::enums::iio_prb_mode::Value;
    }
    pub mod bnakctr { // bits 37:24, established
        pub const SHIFT: u32 = 24;
        pub const MASK: u64 = 0x3fff;
        pub const fn get(v: u64) -> u64 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u64, x: u64) -> u64 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod anakctr { // bits 21:8, established
        pub const SHIFT: u32 = 8;
        pub const MASK: u64 = 0x3fff;
        pub const fn get(v: u64) -> u64 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u64, x: u64) -> u64 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod xtalkctr { // bits 7:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u64 = 0xff;
        pub const fn get(v: u64) -> u64 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u64, x: u64) -> u64 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// PIO read address table entries 1 to 7 as one array. Entry 0 is iio_prte_0 in the hub unit and has the same layout. The header gives no access type, so (inferred)
pub mod iio_prte_1 {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x400310;
    pub const COUNT: u32 = 7;
    pub const STRIDE: u64 = 8;
    pub mod valid { // bits 56:56, established
        pub const SHIFT: u32 = 56;
        pub const MASK: u64 = 0x1;
        pub const fn get(v: u64) -> u64 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u64, x: u64) -> u64 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod srcnode { // bits 54:46, established
        pub const SHIFT: u32 = 46;
        pub const MASK: u64 = 0x1ff;
        pub const fn get(v: u64) -> u64 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u64, x: u64) -> u64 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod initiator { // bits 45:44, established
        pub const SHIFT: u32 = 44;
        pub const MASK: u64 = 0x3;
        pub const fn get(v: u64) -> u64 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u64, x: u64) -> u64 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod addr { // bits 40:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u64 = 0x3fffffffff;
        pub const fn get(v: u64) -> u64 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u64, x: u64) -> u64 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
pub const BWIN_INDEX_BITS: u32 = 0x3; // established
pub const BWIN_SIZE_BITS_M_MODE: u32 = 0x1d; // established
pub const BWIN_SIZE_BITS_N_MODE: u32 = 0x1c; // established
pub const HUB_REGISTER_WIDGET: u32 = 0x1; // established
pub const HUB_REGISTER_WINDOW_SIZE: u32 = 0x800000; // established
pub const NASID_BITS_M_MODE: u32 = 0x8; // established
pub const NASID_BITS_N_MODE: u32 = 0x9; // established
pub const NASID_LOCAL_BITS: u32 = 0x4; // established
pub const NASID_SHIFT_M_MODE: u32 = 0x20; // established
pub const NASID_SHIFT_N_MODE: u32 = 0x1f; // established
pub const NODE_SIZE_BITS_M_MODE: u32 = 0x20; // established
pub const NODE_SIZE_BITS_N_MODE: u32 = 0x1f; // established
pub const SWIN_SIZE_BITS: u32 = 0x18; // established
