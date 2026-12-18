// @generated from devices/hal2/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 7351beb4687d84d6e47371b82692d8166139fbb06cf6bb435736b2e07c8aa7b2
// HAL2 audio chip (Indy and Indigo2): direct window and indirect registers
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

pub mod enums {
    pub mod bres_master {
        pub const MASTER_48K: u32 = 0; // established
        pub const MASTER_44K1: u32 = 1; // established
        pub const AES_RX: u32 = 2; // established
        #[derive(Debug, Clone, Copy, PartialEq, Eq)]
        pub enum Value {
            Master48k,
            Master44k1,
            AesRx,
            Other(u32),
        }
        impl Value {
            pub const fn from_raw(v: u32) -> Self {
                match v {
                    0 => Self::Master48k,
                    1 => Self::Master44k1,
                    2 => Self::AesRx,
                    _ => Self::Other(v),
                }
            }
            pub const fn raw(self) -> u32 {
                match self {
                    Self::Master48k => 0,
                    Self::Master44k1 => 1,
                    Self::AesRx => 2,
                    Self::Other(v) => v,
                }
            }
        }
    }
}

/// Synth DMA control. The kernel driver never touches it; a stand-alone diagnostic writes 0 to 7 and reads each back, so it is a 3-bit read-write field ( (inferred)
pub mod synth_c {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0x1104;
}
/// AES receiver DMA control. Bits 5, 6 and 7 are timestamp enable, timestamp format and sign extension (Linux); the diagnostics write 0x28 plus the chann (established)
pub mod aesrx_c {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0x1204;
}
/// AES transmitter DMA control: the DMA channel in bits 2:0, the clock generator id in bits 4:3 and the data type in bits 9:8 (1 mono, 2 stereo). The ker (established)
pub mod aestx_c {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0x1304;
    pub mod data_type { // bits 9:8, established
        pub const SHIFT: u32 = 8;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod clock_id { // bits 4:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod dma_channel { // bits 2:0, inferred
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
/// Codec A (DAC) control one: the PBUS channel in bits 2:0, the clock generator id in bits 4:3 and the data type in bits 9:8. In the Indigo arrangement c (established)
pub mod dac_c1 {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0x1404;
    pub mod data_type { // bits 9:8, established
        pub const SHIFT: u32 = 8;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod clock_id { // bits 4:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod dma_channel { // bits 2:0, established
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
/// Codec A (DAC) control two, written as two data words. Left and right output attenuation (zero is loudest, 31 quietest), a mute bit and two digital out (established)
pub mod dac_c2 {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x1408;
    pub mod att_left { // bits 27:23, established
        pub const SHIFT: u32 = 23;
        pub const MASK: u32 = 0x1f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod att_right { // bits 22:18, established
        pub const SHIFT: u32 = 18;
        pub const MASK: u32 = 0x1f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod digital_out { // bits 17:16, established
        pub const SHIFT: u32 = 16;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod mute { // bits 10:10, established
        pub const SHIFT: u32 = 10;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Codec B (ADC) control one, same layout as dac_c1. The read address is 0x1584. (established)
pub mod adc_c1 {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0x1504;
    pub mod data_type { // bits 9:8, established
        pub const SHIFT: u32 = 8;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod clock_id { // bits 4:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod dma_channel { // bits 2:0, established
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
/// Codec B (ADC) control two, written as two data words: left and right input gain, left and right input select and a mute bit. The read address is 0x158 (established)
pub mod adc_c2 {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x1508;
    pub mod mute { // bits 10:10, established
        pub const SHIFT: u32 = 10;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod select_left { // bits 9:9, established
        pub const SHIFT: u32 = 9;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod select_right { // bits 8:8, established
        pub const SHIFT: u32 = 8;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod gain_left { // bits 7:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod gain_right { // bits 3:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Synth DMA handshake control. No shipped software here writes it, so its access is not shown by any source. The read address is 0x1684. (inferred)
pub mod synth_map_c {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0x1604;
}
/// Clock generator 1 to 3 control one (the three generators sit 0x100 apart): the master clock select. 0 selects the 48 kHz master, 1 the 44.1 kHz master (established)
pub mod bres_c1 {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0x2104;
    pub const COUNT: u32 = 3;
    pub const STRIDE: u64 = 256;
    pub mod master { // bits 1:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
        #[allow(unused_imports)]
        pub use super::super::enums::bres_master::Value;
    }
}
/// Clock generator 1 to 3 control two, a Bresenham rate generator. The output rate is the master rate times the increment divided by the modulus. The dri (established)
pub mod bres_c2 {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x2108;
    pub const COUNT: u32 = 3;
    pub const STRIDE: u64 = 256;
    pub mod mod_control { // bits 31:16, established
        pub const SHIFT: u32 = 16;
        pub const MASK: u32 = 0xffff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod increment { // bits 15:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0xffff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Unix timer, four data words: microseconds (word 0, and the low four bits of word 1), tenths of a microsecond (high four bits of word 1) and seconds (w (inferred)
pub mod utime {
    pub const WIDTH: u32 = 64;
    pub const OFFSET: u64 = 0x3104;
}
/// State of the relay pin. Written 1 at start by every driver; the diagnostic comment calls it headphone mode. The read address is 0x9180. (established)
pub mod relay_c {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0x9100;
}
/// Global DMA port enable, one bit per port. The kernel driver writes 0x1e at start (everything but the synth input) and Linux and NetBSD set and clear s (established)
pub mod dma_port_en {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0x9104;
    pub mod codec_rx { // bits 4:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod codec_tx { // bits 3:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod aes_tx { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod aes_rx { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod synth_in { // bits 0:0, established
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
/// Global DMA endian select, one bit per port with the same bit numbers as dma_port_en. 0 is big endian and 1 little endian. Every shipped sequence runs  (established)
pub mod dma_end {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0x9108;
    pub mod codec_rx { // bits 4:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod codec_tx { // bits 3:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod aes_tx { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod aes_rx { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod synth_in { // bits 0:0, established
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
/// Global PBUS DMA enable: one bit per HPC3 peripheral-bus channel, bit n lets the chip drive its request line for channel n. The kernel driver writes 0x (established)
pub mod dma_drv {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0x910c;
}
/// Status and reset. Software writes 0x18 to release the chip and the codec from reset (Linux and the diagnostics first write 0 to assert both; the IRIX  (established)
pub mod isr {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x10;
    pub mod codec_reset_n { // bits 4:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod global_reset_n { // bits 3:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod quad_mode { // bits 2:2, inferred
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod ustatus { // bits 1:1, inferred
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod tstatus { // bits 0:0, established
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
/// Presence and revision. The inventory state is the low 15 bits, which hinv prints as board.major.minor. Indy captures print 4.1.0 and Indigo2 captures  (established)
pub mod rev {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x20;
    pub mod audio_absent { // bits 15:15, established
        pub const SHIFT: u32 = 15;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod board { // bits 14:12, established
        pub const SHIFT: u32 = 12;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod chip_major { // bits 7:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod chip_minor { // bits 3:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Indirect address. Writing it starts the access: with bit 7 clear the four data registers are written into the indirect register, with bit 7 set the in (established)
pub mod iar {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x30;
    pub mod block { // bits 15:12, established
        pub const SHIFT: u32 = 12;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod instance { // bits 11:8, established
        pub const SHIFT: u32 = 8;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod read { // bits 7:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod param { // bits 3:2, inferred
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod read_word { // bits 1:0, established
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
/// The four indirect data registers, 16 bits each (only the low 16 bits count: Linux masks reads with 0xffff). The first holds the low word of an indirec (established)
pub mod idr {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x40;
    pub const COUNT: u32 = 4;
    pub const STRIDE: u64 = 16;
    pub mod data { // bits 15:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0xffff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// AES receiver status words 1 and 2 (the second is at the next word). The kernel driver never reads them; two shipped diagnostics do. A field diagnostic (inferred)
pub mod aesrx_sr {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x400;
    pub const COUNT: u32 = 2;
    pub const STRIDE: u64 = 4;
}
/// AES receiver control words 1 and 2. The probe in the shipped driver writes 0xab and 1 and expects them back; if either differs it prints 'AES receiver (established)
pub mod aesrx_cr {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x408;
    pub const COUNT: u32 = 2;
    pub const STRIDE: u64 = 4;
}
/// AES receiver user-data window, four words. (inferred)
pub mod aesrx_ud {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x410;
    pub const COUNT: u32 = 4;
    pub const STRIDE: u64 = 4;
}
/// AES receiver channel-status bytes, one byte per word, 24 words. The driver reads them to build the received subcode. (inferred)
pub mod aesrx_cs {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x420;
    pub const COUNT: u32 = 24;
    pub const STRIDE: u64 = 4;
}
/// AES transmitter status word. (inferred)
pub mod aestx_sr {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x480;
}
/// AES transmitter control words 1 to 3, at the next three words. The shipped driver and the PROM write 0, 0x83 and 9 to words 1, 2 and 3 (the driver in  (established)
pub mod aestx_cr {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x484;
    pub const COUNT: u32 = 3;
    pub const STRIDE: u64 = 4;
}
/// AES transmitter user-data window, four words. The driver clears all four at start. (established)
pub mod aestx_ud {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x490;
    pub const COUNT: u32 = 4;
    pub const STRIDE: u64 = 4;
}
/// AES transmitter channel-status bytes, one byte per word, 24 words. The PROM writes 4 to the first and zero to the rest. (established)
pub mod aestx_cs {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4a0;
    pub const COUNT: u32 = 24;
    pub const STRIDE: u64 = 4;
}
/// Headphone and speaker output volume, right then left. NetBSD stores 0 to both at attach and treats 0 as the quiet end. The value range is not given by (established)
pub mod volume {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x800;
    pub const COUNT: u32 = 2;
    pub const STRIDE: u64 = 4;
}
/// Synth block registers (the header calls the part a DOC): page, register select, data low, data high, interrupt status and DRAM access, in that order f (inferred)
pub mod synth {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xc08;
    pub const COUNT: u32 = 6;
    pub const STRIDE: u64 = 4;
}
pub const AESRX_BASE: u32 = 0x400; // established
pub const AESTX_BASE: u32 = 0x480; // established
pub const BRES_FIELD_MAX: u32 = 0xffff; // established
pub const MASTER_44K1: u32 = 0xac44; // established
pub const MASTER_48K: u32 = 0xbb80; // established
pub const PBUS_CHANNELS: u32 = 0x4; // established
pub const PIO_BASE: u32 = 0x1fbd8000; // established
pub const RESET_ASSERT_US: u32 = 0x3de; // established
pub const RESET_RELEASE_US: u32 = 0x46; // established
pub const REV_SERVER: u32 = 0xffff; // inferred

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn bres_c2_fffd0004() {
        assert_eq!(bres_c2::increment::get(0xfffd0004), 4);
        assert_eq!(bres_c2::mod_control::get(0xfffd0004), 65533);
    }

    #[test]
    fn isr_18() {
        assert_eq!(isr::tstatus::get(0x18), 0);
        assert_eq!(isr::ustatus::get(0x18), 0);
        assert_eq!(isr::quad_mode::get(0x18), 0);
        assert_eq!(isr::global_reset_n::get(0x18), 1);
        assert_eq!(isr::codec_reset_n::get(0x18), 1);
    }
}
