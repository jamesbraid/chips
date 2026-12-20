// @generated from devices/tvo/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 2bd8ed33f2f1627fb2dfb907b24d93497bfed3abb355a9cddc0f74abd0014721
// TVO option board (HD GVO) of the InfiniteReality DG5-2: the display-bus words and the serial controller the shipped firmware uses for it
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// TVO pixel mux word. The format loader reads it, replaces the low bits from the format's pixels-per-clock divisor and writes it back, for the channels  (software expectation)
pub mod pixel_mux {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x6300;
    pub mod bit6 { // bits 6:6, software expectation
        pub const SHIFT: u32 = 6;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod mux { // bits 5:0, software expectation
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x3f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Option mode word. The TVO path keeps a saved copy of it in the firmware's display state, clears bits 12-11, sets the field to 1 and stores the word, i (software expectation)
pub mod option_mode {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x8400;
    pub mod board_type { // bits 12:11, software expectation
        pub const SHIFT: u32 = 11;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Serial-bus controller data word. A byte to send, including the slave address after a start, is stored here; the controller reset stores 0x50 here afte (software expectation)
pub mod i2c_data {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xa000;
}
/// Serial-bus controller control and status word. Written with 0x80 (reset), 0xc1 (enable), 0xc5 (start) and 0xc3 (stop); read as the status, bit 7 busy  (software expectation)
pub mod i2c_ctl {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xa001;
}
pub const BOARD_TYPE: u32 = 0x3; // software expectation
pub const I2C_CTRL_ENABLE: u32 = 0xc1; // software expectation
pub const I2C_CTRL_RESET: u32 = 0x80; // software expectation
pub const I2C_CTRL_START: u32 = 0xc5; // software expectation
pub const I2C_CTRL_STOP: u32 = 0xc3; // software expectation
pub const I2C_STATUS_BUSY: u32 = 0x80; // software expectation
pub const I2C_STATUS_NOACK: u32 = 0x8; // software expectation
pub const SLAVE_READ: u32 = 0xef; // software expectation
pub const SLAVE_WRITE: u32 = 0xee; // software expectation
pub const VOC_ID_0: u32 = 0x5e; // software expectation
pub const VOC_ID_1: u32 = 0x5f; // software expectation
pub const VOC_ID_2: u32 = 0x60; // software expectation
