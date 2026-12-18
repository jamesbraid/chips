// @generated from devices/ds1744/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 df8e135137d1fb0c4ac31151bbb2af9563dd246859ee806c8a3e0c014e5f28b5
// Dallas DS1744 nonvolatile timekeeping SRAM (32 KiB, byte-wide, with clock)
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// Battery-backed RAM below the clock bytes. The sources give no layout inside it. The 32,760 is inferred from the clock placement, not stated by a sourc (inferred)
pub mod ram {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x0;
    pub const COUNT: u32 = 32760;
    pub const STRIDE: u64 = 1;
}
/// The eight clock and calendar bytes at the top of the chip. Table 2 (page 6) gives their order and bit meanings, which the device README transcribes; t (established)
pub mod clock {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x7ff8;
    pub const COUNT: u32 = 8;
    pub const STRIDE: u64 = 1;
}
