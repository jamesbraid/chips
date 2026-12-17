// @generated from devices/ds1742/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 021ab9d75ef46e191f89921c6e8c43be9794fb8875320844b37489ac025ca858
// Dallas DS1742W nonvolatile timekeeping RAM (3.3 V, 2 KiB; fitted on a Fuel board, where its role is disputed)
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// Battery-backed RAM below the clock bytes. The sources give no RAM count and no layout inside it. The 2,040 is inferred from the clock placement, not s (inferred)
pub mod ram {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x0;
    pub const COUNT: u32 = 2040;
    pub const STRIDE: u64 = 1;
}
/// The eight clock and calendar bytes at the top of the chip. Table 2 (p. 5) gives their order and bit meanings, which the device README transcribes; thi (established)
pub mod clock {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x7f8;
    pub const COUNT: u32 = 8;
    pub const STRIDE: u64 = 1;
}
