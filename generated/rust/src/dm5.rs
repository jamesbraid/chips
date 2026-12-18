// @generated from devices/dm5/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 ade48ad6eef6ce51734376eb2ff3122c0d910f3ea20d3c149e2a0ae12e05f98c
// DMediaPro DM5 graphics-to-video-out option (VBOB daughterboard): the command set of its control chip, reached over the VPro option port's two-wire bus
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// Presence probe: sent with no payload (the bytes 2, 0, 0x40) and followed by polling for a status of 10. After a 300 microsecond wait the kernel reads  (software expectation)
pub mod probe {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x40;
}
/// Payload 14 bytes. Format info block, sent last of the ten requests. 14 bytes: the high and low byte of seven words of the combination block (the timin (software expectation)
pub mod format_info {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x98;
}
/// Format selector, one byte, taken from the combination block. (software expectation)
pub mod format_select {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x99;
}
/// Blanking: 1 when the screen control asks for blanking, 0 otherwise. (software expectation)
pub mod blank {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x9b;
}
/// One byte taken from the combination block. Role unknown. (software expectation)
pub mod reg_9d {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x9d;
}
/// Payload 2 bytes. Two bytes: an index and a value. The loader sends the index 3 and then the index 2, each with the value 1 for high definition and 2 f (software expectation)
pub mod reg_a0 {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0xa0;
}
/// One byte, sent fourth of the ten requests: 176 for high definition when the combination block word the X module tests (named on the VPro repository DM (software expectation)
pub mod reg_a1 {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0xa1;
}
/// Payload 16 bytes. Sixteen bytes: a leading 5 (6 for standard definition), the same fourteen-byte timing block as the format info command, then a trail (software expectation)
pub mod reg_a2 {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0xa2;
}
/// Payload 2 bytes. Two bytes: a value and an index. The loader sends (1, 7) and (3, 10) for high definition and (3, 7) and (1, 9) for standard definitio (software expectation)
pub mod reg_a4 {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0xa4;
}
/// Payload 4 bytes. Input rectangle origin: the high and low byte of the x position, then of the y position. Sent by the loader and again whenever the in (software expectation)
pub mod input_rect {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0xa9;
}
/// Clock part register 0: the kernel writes 16 before a message to the control chip (and 0 or 0x30 around other option-port transfers); the presence prob (software expectation)
pub mod clock_ctl {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x0;
}
/// Clock part register 5: the kernel reads it and writes it back with bit 5 cleared before a message to the control chip; the presence probe clears it fo (software expectation)
pub mod clock_route {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x5;
}
pub const CLOCK_ADDR_BYTE: u32 = 0x1f; // software expectation
pub const IOCTL_I2C_CMD: u32 = 0x6f640021; // software expectation
pub const MSG_OVERHEAD: u32 = 0x2; // software expectation
pub const PORT: u32 = 0x1; // software expectation
pub const REPLY_LEN_FIVE: u32 = 0x5; // software expectation
pub const SLAVE_ADDR: u32 = 0x77; // software expectation
pub const SLAVE_READ: u32 = 0xef; // software expectation
pub const SLAVE_WRITE: u32 = 0xee; // software expectation
