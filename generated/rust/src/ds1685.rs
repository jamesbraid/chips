// @generated from devices/ds1685/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 df432fab692da216d6c46b00168a3fec8c199093e0a3e24201e31b28dc192b1d
// Dallas DS1685/DS1687 real-time clock and battery-backed RAM (Octane and Octane2 system boards)
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

pub mod enums {
    pub mod rate_select {
        pub const NONE: u32 = 0; // established
        pub const HZ_256_ALIAS: u32 = 1; // established
        pub const HZ_128_ALIAS: u32 = 2; // established
        pub const HZ_8192: u32 = 3; // established
        pub const HZ_4096: u32 = 4; // established
        pub const HZ_2048: u32 = 5; // established
        pub const HZ_1024: u32 = 6; // established
        pub const HZ_512: u32 = 7; // established
        pub const HZ_256: u32 = 8; // established
        pub const HZ_128: u32 = 9; // established
        pub const HZ_64: u32 = 10; // established
        pub const HZ_32: u32 = 11; // established
        pub const HZ_16: u32 = 12; // established
        pub const HZ_8: u32 = 13; // established
        pub const HZ_4: u32 = 14; // established
        pub const HZ_2: u32 = 15; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            None,
            Hz256Alias,
            Hz128Alias,
            Hz8192,
            Hz4096,
            Hz2048,
            Hz1024,
            Hz512,
            Hz256,
            Hz128,
            Hz64,
            Hz32,
            Hz16,
            Hz8,
            Hz4,
            Hz2,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::None,
                    1 => Self::Hz256Alias,
                    2 => Self::Hz128Alias,
                    3 => Self::Hz8192,
                    4 => Self::Hz4096,
                    5 => Self::Hz2048,
                    6 => Self::Hz1024,
                    7 => Self::Hz512,
                    8 => Self::Hz256,
                    9 => Self::Hz128,
                    10 => Self::Hz64,
                    11 => Self::Hz32,
                    12 => Self::Hz16,
                    13 => Self::Hz8,
                    14 => Self::Hz4,
                    15 => Self::Hz2,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::None => 0,
                    Self::Hz256Alias => 1,
                    Self::Hz128Alias => 2,
                    Self::Hz8192 => 3,
                    Self::Hz4096 => 4,
                    Self::Hz2048 => 5,
                    Self::Hz1024 => 6,
                    Self::Hz512 => 7,
                    Self::Hz256 => 8,
                    Self::Hz128 => 9,
                    Self::Hz64 => 10,
                    Self::Hz32 => 11,
                    Self::Hz16 => 12,
                    Self::Hz8 => 13,
                    Self::Hz4 => 14,
                    Self::Hz2 => 15,
                    Self::Other(v) => v,
                }
            }
        }
    }
}

/// User RAM, 64 bytes from 40h to 7Fh, present only while bank 0 is selected. With the 50 bytes below it, bank 0 holds 114 bytes of user RAM. A RAM clear (established)
pub mod user_ram_bank0 {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x40;
    pub const COUNT: u32 = 64;
    pub const STRIDE: u64 = 1;
}
/// Model number byte, the first of the eight silicon-serial-number bytes. The DS1685 and DS1687 carry 71h. Read-only. (established)
pub mod model_number {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x40;
}
/// Six serial-number bytes, a unique laser-programmed binary number: no two devices share the value in 41h to 47h. Read-only. (established)
pub mod serial_number {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x41;
    pub const COUNT: u32 = 6;
    pub const STRIDE: u64 = 1;
}
/// CRC byte validating 40h to 46h. Read-only. The datasheet gives no polynomial, and no driver consulted checks it. (established)
pub mod crc_byte {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x47;
}
/// Century counter, 00 to 99 (binary 00 to 63h), read in the format Control B DM selects. Bank 1 only. Linux computes the year as the year byte plus the  (established)
pub mod century {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x48;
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
/// Date alarm, 01 to 31. Only the wake-up alarm uses it: the wake-up fires when this byte and the hours, minutes and seconds alarm bytes all match while  (established)
pub mod date_alarm {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x49;
    pub mod value { // bits 5:0, established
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
/// Extended Control 4A: battery and update status, the power-pin control and the three wake flags. The flags RF, WF and KF are not cleared by a read: eac (established)
pub mod ext_ctrl_4a {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x4a;
    pub mod vrt2 { // bits 7:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod incr { // bits 6:6, established
        pub const SHIFT: u32 = 6;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod reserved { // bits 5:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod pab { // bits 3:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod rf { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod wf { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod kf { // bits 0:0, established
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
/// Extended Control 4B: the auxiliary-battery and pin enables and the three extended interrupt enables. Bank 1 only. E32K is set when VCC is applied; the (established)
pub mod ext_ctrl_4b {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x4b;
    pub mod abe { // bits 7:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod e32k { // bits 6:6, established
        pub const SHIFT: u32 = 6;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod cs { // bits 5:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod rce { // bits 4:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod prs { // bits 3:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod rie { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod wie { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod kse { // bits 0:0, established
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
/// Two reserved bytes, 4Ch and 4Dh. The datasheet says bits in reserved bank-1 locations cannot be written and read 0. (established)
pub mod reserved_4c {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x4c;
    pub const COUNT: u32 = 2;
    pub const STRIDE: u64 = 1;
}
/// SMI recovery stack: RTC ADDRESS-2 at 4Eh and RTC ADDRESS-3 at 4Fh. The chip pushes the address of every access it latches (the falling edge of ALE) in (established)
pub mod smi_stack {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x4e;
    pub const COUNT: u32 = 2;
    pub const STRIDE: u64 = 1;
    pub mod dv0 { // bits 7:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod address { // bits 6:0, established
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
/// Extended-RAM address: 7 bits, 00h to 7Fh, selecting the byte the data port reaches. It does not advance by itself; the byte can be read or written rep (established)
pub mod extended_ram_address {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x50;
    pub mod address { // bits 6:0, established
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
/// Two reserved bytes, 51h and 52h, between the extended-RAM address and data port. (established)
pub mod reserved_51 {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x51;
    pub const COUNT: u32 = 2;
    pub const STRIDE: u64 = 1;
}
/// Data port for the extended RAM: a read or write here reads or writes the byte at the address in the extended-RAM address register. (established)
pub mod extended_ram_data_port {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x53;
}
/// Reserved bytes 54h to 7Fh. (established)
pub mod reserved_54 {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x54;
    pub const COUNT: u32 = 44;
    pub const STRIDE: u64 = 1;
}
/// Seconds, 00 to 59. BCD: tens in bits 6:4, units in bits 3:0. Binary: bits 5:0. Bit 7 is read-only and reads 0. Both banks. Software sets SET in Contro (established)
pub mod seconds {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x0;
    pub mod value { // bits 6:0, established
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
/// Seconds alarm. Same layout as seconds. A value from C0h to FFh (both top bits set) is a don't-care that matches every second. (established)
pub mod seconds_alarm {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x1;
    pub mod dont_care { // bits 7:6, established
        pub const SHIFT: u32 = 6;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod value { // bits 5:0, established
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
/// Minutes, 00 to 59, in the DM format. Both banks. (established)
pub mod minutes {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x2;
    pub mod value { // bits 6:0, established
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
/// Minutes alarm, same layout as minutes; C0h to FFh is a don't-care. (established)
pub mod minutes_alarm {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x3;
    pub mod dont_care { // bits 7:6, established
        pub const SHIFT: u32 = 6;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod value { // bits 5:0, established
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
/// Hours. 12-hour mode (Control B 24/12 clear): 1 to 12 with the PM flag in bit 7; BCD keeps the tens in bit 4. 24-hour mode: 00 to 23, BCD tens in bits  (established)
pub mod hours {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x4;
    pub mod pm { // bits 7:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod value { // bits 6:0, established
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
/// Hours alarm, same layout as hours. C0h to FFh is a don't-care; in 12-hour mode bit 7 is also the PM flag, so a value with both top bits set is read as (established)
pub mod hours_alarm {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x5;
    pub mod dont_care { // bits 7:6, established
        pub const SHIFT: u32 = 6;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod value { // bits 5:0, established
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
/// Day of the week, 01 to 07. The datasheet does not say which value is Sunday. (established)
pub mod day {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x6;
    pub mod value { // bits 2:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Date of the month, 01 to 31. BCD tens in bits 5:4; binary bits 4:0. (established)
pub mod date {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x7;
    pub mod value { // bits 5:0, established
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
/// Month, 01 to 12. (established)
pub mod month {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x8;
    pub mod value { // bits 4:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x1f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Year within the century, 00 to 99 (binary 00 to 63h). The century is a separate byte in bank 1. (established)
pub mod year {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x9;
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
/// Control A. Present in both banks and readable at all times, including during an update. Bit 7 is read-only. DV2:DV1:DV0 reset the countdown chain and  (established)
pub mod control_a {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0xa;
    pub mod uip { // bits 7:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod dv2 { // bits 6:6, established
        pub const SHIFT: u32 = 6;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        pub const ENABLED: u32 = 0; // established
        pub const RESET: u32 = 1; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            Enabled,
            Reset,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::Enabled,
                    1 => Self::Reset,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::Enabled => 0,
                    Self::Reset => 1,
                    Self::Other(v) => v,
                }
            }
        }
    }
    pub mod dv1 { // bits 5:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        pub const OFF: u32 = 0; // established
        pub const ON: u32 = 1; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            Off,
            On,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::Off,
                    1 => Self::On,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::Off => 0,
                    Self::On => 1,
                    Self::Other(v) => v,
                }
            }
        }
    }
    pub mod dv0 { // bits 4:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        pub const BANK0: u32 = 0; // established
        pub const BANK1: u32 = 1; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            Bank0,
            Bank1,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::Bank0,
                    1 => Self::Bank1,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::Bank0 => 0,
                    Self::Bank1 => 1,
                    Self::Other(v) => v,
                }
            }
        }
    }
    pub mod rs { // bits 3:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        #[allow(unused_imports)]
        pub use super::super::enums::rate_select::Value;
    }
}
/// Control B. Present in both banks. Every bit is read/write and no internal function changes it, except that SET going high clears UIE. The data mode an (established)
pub mod control_b {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0xb;
    pub mod set { // bits 7:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod pie { // bits 6:6, established
        pub const SHIFT: u32 = 6;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod aie { // bits 5:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod uie { // bits 4:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod sqwe { // bits 3:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod dm { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        pub const BCD: u32 = 0; // established
        pub const BINARY: u32 = 1; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            Bcd,
            Binary,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::Bcd,
                    1 => Self::Binary,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::Bcd => 0,
                    Self::Binary => 1,
                    Self::Other(v) => v,
                }
            }
        }
    }
    pub mod mode_24_12 { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        pub const HOURS_12: u32 = 0; // established
        pub const HOURS_24: u32 = 1; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            Hours12,
            Hours24,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::Hours12,
                    1 => Self::Hours24,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::Hours12 => 0,
                    Self::Hours24 => 1,
                    Self::Other(v) => v,
                }
            }
        }
    }
    pub mod dse { // bits 0:0, established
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
/// Control C. Present in both banks, read-only. PF, AF and UF are cleared when the register is read; a flag that sets during the read is held until after (established)
pub mod control_c {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0xc;
    pub mod irqf { // bits 7:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod pf { // bits 6:6, established
        pub const SHIFT: u32 = 6;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod af { // bits 5:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod uf { // bits 4:4, established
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
/// Control D. Present in both banks, read-only. Bits 6:0 read 0 and cannot be written. (established)
pub mod control_d {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0xd;
    pub mod vrt { // bits 7:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// User RAM, 50 bytes from 0Eh to 3Fh, the same in both banks. General purpose; the chip gives it no function. (established)
pub mod user_ram_common {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0xe;
    pub const COUNT: u32 = 50;
    pub const STRIDE: u64 = 1;
}
/// The 128 bytes of extended RAM, battery-backed and reached only through the address and data ports in bank 1. It is distinct from the 114 bytes in bank (established)
pub mod extended_ram {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x0;
    pub const COUNT: u32 = 128;
    pub const STRIDE: u64 = 1;
}
pub const ALARM_DONT_CARE_MIN: u32 = 0xc0; // established
pub const BANK0_RAM_BYTES: u32 = 0x72; // established
pub const BANK_WINDOW_BYTES: u32 = 0x40; // established
pub const COMMON_BYTES: u32 = 0x40; // established
pub const COUNTDOWN_START_DELAY_MS: u32 = 0x1f4; // established
pub const EXT_4A_FLAG_MASK: u32 = 0x7; // established
pub const EXT_RAM_BYTES: u32 = 0x80; // established
pub const INCR_LEAD_US: u32 = 0x7a; // established
pub const KICKSTART_MIN_PULSE_US: u32 = 0x2; // established
pub const MODEL_NUMBER_DS1685: u32 = 0x71; // established
pub const POWER_ON_TIMEOUT_MIN_S: u32 = 0x2; // established
pub const RAM_CLEAR_RECOVERY_MS: u32 = 0x96; // established
pub const RAM_TOTAL_BYTES: u32 = 0xf2; // established
pub const UPDATE_LEAD_US: u32 = 0xf4; // established

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn control_a_30() {
        assert_eq!(control_a::dv2::get(0x30), 0);
        assert_eq!(control_a::dv1::get(0x30), 1);
        assert_eq!(control_a::dv0::get(0x30), 1);
        assert_eq!(control_a::rs::get(0x30), 0);
    }

    #[test]
    fn control_b_6() {
        assert_eq!(control_b::set::get(0x6), 0);
        assert_eq!(control_b::dm::get(0x6), 1);
        assert_eq!(control_b::mode_24_12::get(0x6), 1);
    }

    #[test]
    fn control_b_86() {
        assert_eq!(control_b::set::get(0x86), 1);
        assert_eq!(control_b::dm::get(0x86), 1);
        assert_eq!(control_b::mode_24_12::get(0x86), 1);
        assert_eq!(control_b::dse::get(0x86), 0);
    }
}
