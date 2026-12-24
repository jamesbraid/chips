// @generated from devices/dm5/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 67b203561ec67059790b74480c2ec9c48d30696d66237624e57403e5f9d15f80
// DMediaPro DM5 graphics-to-video-out option (VBOB daughterboard): the command set of its control chip, reached over the VPro option port's two-wire bus
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// Presence probe: sent with no payload (the bytes 2, 0, 0x40) and followed by polling for a status of 10. After a 300 microsecond wait the kernel reads  (established)
pub mod probe {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x40;
}
/// Payload 14 bytes. Format info block, sent last of the ten requests. 14 bytes: the high and low byte of each of the six raster words at combination blo (established)
pub mod format_info {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x98;
}
/// One byte, the colour-space code from combination block word 0x1488 (dmconf colorspace: 1 CCIR601 10-bit, 2 CCIR601 8-bit, 3 Rec. 709 10-bit, 4 Rec. 70 (established)
pub mod format_select {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x99;
}
/// Blanking: 1 when the screen control asks for blanking, 0 otherwise. (established)
pub mod blank {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x9b;
}
/// One byte, the decimation filter choice from combination block word 0x14c8 (dmconf decimationfilter: 0 off, 1 narrow, 2 SMPTE). What the box does with  (established)
pub mod reg_9d {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x9d;
}
/// Payload 2 bytes. Two bytes: an index and a value. The loader sends the index 3 and then the index 2, each with the value 1 for high definition and 2 f (established)
pub mod reg_a0 {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0xa0;
}
/// One byte, sent fourth of the ten requests: the value depends on the sync source (combination block word 0x300: 1 external, 0 internal). High definitio (established)
pub mod reg_a1 {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0xa1;
}
/// Payload 16 bytes. Sixteen bytes: a leading 5 (6 for standard definition), the same fourteen-byte timing block as the format info command, then a trail (established)
pub mod reg_a2 {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0xa2;
}
/// Payload 2 bytes. Two bytes: a value and an index. The loader sends (1, 7) and (3, 10) for high definition and (3, 7) and (1, 9) for standard definitio (established)
pub mod reg_a4 {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0xa4;
}
/// Payload 4 bytes. Input rectangle origin: the high and low byte of the x position, then of the y position. Sent by the loader and again whenever the in (established)
pub mod input_rect {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0xa9;
}
/// Clock part register 0: unless the board record says a DM5 was found by the direct probe, the kernel writes 0x10 (0x20 for channel 1) before a message  (established)
pub mod clock_ctl {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x0;
}
/// Clock part register 5: before a message to the control chip the kernel reads it and writes it back with bit 5 cleared for channel 0 and set for channe (established)
pub mod clock_route {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x5;
}
pub const CLOCK_ADDR_BYTE: u32 = 0x1f; // established
pub const IOCTL_I2C_CMD: u32 = 0x6f640021; // established
pub const MSG_OVERHEAD: u32 = 0x2; // established
pub const PORT: u32 = 0x1; // established
pub const REPLY_LEN_FIVE: u32 = 0x5; // established
pub const SLAVE_ADDR: u32 = 0x77; // established
pub const SLAVE_READ: u32 = 0xef; // established
pub const SLAVE_WRITE: u32 = 0xee; // established
