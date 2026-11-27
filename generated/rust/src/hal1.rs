// @generated from devices/hal1/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 07aae9f5104ca4802b815a119bfe33d4af5f74a47ad083960bb61bc5245242cf
// HAL1 audio gate array behind the Indigo's DSP56001 (R3000 and R4000 boards)
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// Left analogue input: input select in bits 1:0 and a gain field above it. The diagnostics build the byte as the host's gain value shifted left two bits (inferred)
pub mod adc_left {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x0;
    pub mod gain { // bits 7:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x3f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod input_select { // bits 1:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Right analogue input gain; the diagnostics write the host gain shifted left two, with no select bits (0xfc then 0xfe in the calibrate sequence, see ad (inferred)
pub mod adc_right {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x1;
    pub mod gain { // bits 7:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x3f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Digital audio (AES/EBU or S/PDIF class) receiver control. Values stored: 0x00 and 0x01 (called 'reset' by the two programs, which disagree on which on (inferred)
pub mod aes_ctl {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x2;
    pub mod go { // bits 4:4, inferred
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Read-only. After a receive non-audio interrupt the DSP reads this register thirteen times to collect the received channel-status bytes; the diagnostic (established)
pub mod rx_nonaudio_data {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x3;
}
/// Read-only revision key. Both programs read it with the read strobe low and register field 5. The PROM's host loader comments call it register 7 of the (inferred)
#[allow(clippy::module_inception)]
pub mod revision {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x5;
    pub mod absent { // bits 7:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod revision { // bits 6:0, inferred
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
/// Written once with 0x00 early in the PROM's boot-tune program, first of its register initialisations; its own comment calls it a simulation register. A (inferred)
pub mod sim {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x6;
}
/// Interrupt enable, one bit per interrupt source with the sense inverted: 0x0e enables the receive block interrupt (status bit 0), 0x0d the receive non- (inferred)
pub mod int_enable {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x7;
}
/// Interrupt status, bits 4:0 as the INT_STATUS constants. The handler reads with register field 8, then stores 0x1f ('clear interrupts'); a store of 0x0 (inferred)
pub mod int_status {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x8;
    pub mod soft { // bits 4:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod tx_nonaudio { // bits 3:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod tx_block { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod rx_nonaudio { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod rx_block { // bits 0:0, established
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
/// Analogue-to-digital converter control. Both programs store 0x00 to disable the converter before configuration (the PROM's comment and the diagnostics  (inferred)
pub mod adc_ctl {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x9;
    pub mod rate { // bits 6:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x3f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod enable { // bits 0:0, established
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
/// Transmit control: the digital-to-analogue and digital-output side. The PROM stores 0x8d (binary, both builds; its comment: no diagnostic mode, use the (inferred)
pub mod tx_ctl {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0xa;
    pub mod no_diag { // bits 7:7, unknown
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod divide { // bits 6:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod clock_source { // bits 3:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod ratio { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod go { // bits 0:0, established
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
/// Transmit non-audio data byte. The DSP writes four bytes in a row for each block of channel-status (type 0), user (type 1) or general-purpose control ( (inferred)
pub mod nonaudio_data {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0xb;
}
/// Transmit non-audio data type and reset. The PROM stores 0x00 as part of initialisation. The diagnostics store 0x00, 0x01 or 0x02 to select channel-sta (inferred)
pub mod nonaudio_type {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0xc;
    pub mod reset_address_clock { // bits 6:6, inferred
        pub const SHIFT: u32 = 6;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod r#type { // bits 1:0, inferred
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
pub const INT_CLEAR_ALL: u32 = 0x1f; // established
pub const INT_STATUS_RX_BLOCK: u32 = 0x1; // established
pub const INT_STATUS_RX_NONAUDIO: u32 = 0x2; // established
pub const INT_STATUS_SOFT: u32 = 0x10; // established
pub const INT_STATUS_TX_BLOCK: u32 = 0x4; // established
pub const INT_STATUS_TX_NONAUDIO: u32 = 0x8; // established
pub const PORTB_DDR_READ: u32 = 0x7f00; // established
pub const PORTB_DDR_WRITE: u32 = 0x7fff; // established
pub const PORTB_IDLE: u32 = 0x6000; // established
pub const PORTB_RD_STROBE: u32 = 0x2000; // established
pub const PORTB_REG_SHIFT: u32 = 0x8; // established
pub const PORTB_WR_STROBE: u32 = 0x4000; // established
pub const REVISION_ABSENT_BIT: u32 = 0x80; // established
