// @generated from devices/ds2502/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 867fad32182b83e7fed4265948039a3a35d91743874aac594f0fc2a93160f188
// Maxim DS2502 1 Kbit add-only 1-Wire memory: ROM, commands, memory layout and timing
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// One byte of the 128-byte EPROM data field, four pages of 32 bytes (page 0 at 0x00, page 1 at 0x20, page 2 at 0x40, page 3 at 0x60). Programming can on (established)
pub mod data_byte {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x0;
    pub const COUNT: u32 = 128;
    pub const STRIDE: u64 = 1;
    pub mod value { // bits 7:0, established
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
/// ROM byte 0, the 1-Wire family code, factory-lasered to 09h and first on the wire in a Read ROM reply. Linux's w1_ds250x driver binds family 0x09 to th (established)
pub mod rom_family_code {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x0;
}
/// ROM bytes 1 to 6, the unique 48-bit serial number, least significant byte first. Unique per part, so no reset value exists; which serial a given board (established)
pub mod rom_serial {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x1;
    pub const COUNT: u32 = 6;
    pub const STRIDE: u64 = 1;
}
/// ROM byte 7, the CRC-8 of ROM bytes 0 to 6, polynomial x^8 + x^5 + x^4 + 1, accumulator started at zero. Shifting the CRC byte into the generator after (established)
pub mod rom_crc {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x7;
}
/// The 8-bit scratchpad. Write Memory and Write Status load the byte here, the part returns a CRC over what it received, and the 12 V program pulse then  (established)
pub mod scratchpad {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x0;
}
/// Status byte 0. Bits 3:0 are the write-protect bits of pages 3:0: once a page's bit is programmed to 0, the whole 32-byte page can no longer be altered (established)
pub mod status_write_protect {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x0;
    pub mod used_pages { // bits 7:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod protect_page3 { // bits 3:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod protect_page2 { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod protect_page1 { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod protect_page0 { // bits 0:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Status bytes 1 to 4: the page address redirection bytes of pages 0 to 3, in that order. 0xff means the page's data is valid. Any other value means the (established)
pub mod status_redirect {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x1;
    pub const COUNT: u32 = 4;
    pub const STRIDE: u64 = 1;
    pub mod new_page_complement { // bits 7:0, established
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
/// Status bytes 5 and 6, which Figure 5 labels reserved for future expansion. The datasheet says nothing else about them, so their blank value is inferre (established)
pub mod status_reserved {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x5;
    pub const COUNT: u32 = 2;
    pub const STRIDE: u64 = 1;
}
/// Status byte 7: factory-programmed to 0x00 and the last byte of the status field, ahead of the CRC that Read Status returns. Write Status programs only (established)
pub mod status_factory {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x7;
}
/// The two address bytes after a memory command byte, low byte TA1 (T7:T0) first, then TA2 (T15:T8). For Write Memory the part keeps the low seven bits a (established)
pub mod address {
    pub const WIDTH: u32 = 16;
    pub mod forced_zero { // bits 15:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x1ff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod byte_address { // bits 6:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x7f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
pub const DS2502_ADDRESS_MAX: u32 = 0x7f; // established
pub const DS2502_BLANK_BYTE: u32 = 0xff; // established
pub const DS2502_BUS_LOW_RESET_US: u32 = 0x78; // established
pub const DS2502_BUS_RATE_MAX_BPS: u32 = 0x3fac; // established
pub const DS2502_CMD_MATCH_ROM: u32 = 0x55; // established
pub const DS2502_CMD_READ_DATA_CRC: u32 = 0xc3; // established
pub const DS2502_CMD_READ_MEMORY: u32 = 0xf0; // established
pub const DS2502_CMD_READ_ROM: u32 = 0x33; // established
pub const DS2502_CMD_READ_STATUS: u32 = 0xaa; // established
pub const DS2502_CMD_SEARCH_ROM: u32 = 0xf0; // established
pub const DS2502_CMD_SKIP_ROM: u32 = 0xcc; // established
pub const DS2502_CMD_WRITE_MEMORY: u32 = 0xf; // established
pub const DS2502_CMD_WRITE_STATUS: u32 = 0x55; // established
pub const DS2502_CRC16_POLY: u32 = 0x8005; // inferred
pub const DS2502_CRC16_VALID: u32 = 0xb001; // inferred
pub const DS2502_CRC8_HEADER_BYTES: u32 = 0x3; // established
pub const DS2502_CRC8_POLY_REFLECTED: u32 = 0x8c; // inferred
pub const DS2502_CRC8_ROM_BYTES: u32 = 0x7; // established
pub const DS2502_CRC8_STATUS_BYTES: u32 = 0x8; // established
pub const DS2502_CRC_INIT: u32 = 0x0; // established
pub const DS2502_CRC_POLY: u32 = 0x31; // inferred
pub const DS2502_EPROM_BYTES: u32 = 0x80; // established
pub const DS2502_FAMILY_CODE: u32 = 0x9; // established
pub const DS2502_FAMILY_CODE_UNW: u32 = 0x89; // inferred
pub const DS2502_PAGE0_BASE: u32 = 0x0; // established
pub const DS2502_PAGE1_BASE: u32 = 0x20; // established
pub const DS2502_PAGE2_BASE: u32 = 0x40; // established
pub const DS2502_PAGE3_BASE: u32 = 0x60; // established
pub const DS2502_PAGE_BYTES: u32 = 0x20; // established
pub const DS2502_PAGE_COUNT: u32 = 0x4; // established
pub const DS2502_PROGRAM_CURRENT_MIN_MA: u32 = 0xa; // established
pub const DS2502_PROGRAM_PULSE_US: u32 = 0x1e0; // established
pub const DS2502_REDIRECT_NONE: u32 = 0xff; // established
pub const DS2502_ROM_BITS: u32 = 0x40; // established
pub const DS2502_SERIAL_BITS: u32 = 0x30; // established
pub const DS2502_STATUS_BYTES: u32 = 0x8; // established
pub const DS2502_STATUS_FACTORY_LAST: u32 = 0x0; // established
pub const DS2502_STATUS_PROGRAMMABLE_BYTES: u32 = 0x7; // established
pub const DS2502_STATUS_WP_MASK: u32 = 0xf; // established
pub const DS2502_T_DP_MIN_US: u32 = 0x5; // established
pub const DS2502_T_DV_MIN_US: u32 = 0x5; // established
pub const DS2502_T_FP_MAX_NS: u32 = 0x1388; // established
pub const DS2502_T_FP_MIN_NS: u32 = 0x1f4; // established
pub const DS2502_T_LOW0_MIN_US: u32 = 0x3c; // established
pub const DS2502_T_LOW1_MAX_US: u32 = 0xf; // established
pub const DS2502_T_LOW1_MIN_US: u32 = 0x1; // established
pub const DS2502_T_LOWR_MAX_US: u32 = 0xf; // established
pub const DS2502_T_LOWR_MIN_US: u32 = 0x1; // established
pub const DS2502_T_PDH_MAX_US: u32 = 0x3c; // established
pub const DS2502_T_PDH_MIN_US: u32 = 0xf; // established
pub const DS2502_T_PDL_MAX_US: u32 = 0xf0; // established
pub const DS2502_T_PDL_MIN_US: u32 = 0x3c; // established
pub const DS2502_T_PP_MAX_US: u32 = 0x1388; // established
pub const DS2502_T_PP_MIN_US: u32 = 0x1e0; // established
pub const DS2502_T_RDV_US: u32 = 0xf; // established
pub const DS2502_T_REC_MIN_US: u32 = 0x1; // established
pub const DS2502_T_RELEASE_MAX_US: u32 = 0x2d; // established
pub const DS2502_T_RELEASE_MIN_US: u32 = 0x0; // established
pub const DS2502_T_RELEASE_TYP_US: u32 = 0xf; // established
pub const DS2502_T_RP_MAX_NS: u32 = 0x1388; // established
pub const DS2502_T_RP_MIN_NS: u32 = 0x1f4; // established
pub const DS2502_T_RSTH_MIN_US: u32 = 0x1e0; // established
pub const DS2502_T_RSTL_MAX_US: u32 = 0x3c0; // established
pub const DS2502_T_RSTL_MIN_US: u32 = 0x1e0; // established
pub const DS2502_T_SLOT_MAX_US: u32 = 0x78; // established
pub const DS2502_T_SLOT_MIN_US: u32 = 0x3c; // established
pub const DS2502_T_SU_MAX_US: u32 = 0x1; // established
pub const DS2502_VPP_MAX_MV: u32 = 0x2ee0; // established
pub const DS2502_VPP_MIN_MV: u32 = 0x2cec; // established
pub const DS2502_VPUP_MAX_MV: u32 = 0x1770; // established
pub const DS2502_VPUP_MIN_MV: u32 = 0xaf0; // established
