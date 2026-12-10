// @generated from devices/hal2/registers-extra.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 7d039d01ae4a8db32398dd353e1961ff6beb3ddc7b376df8d9e454c03cb939db
// HPC3 registers used by the HAL2 audio path (peripheral-bus DMA, PIO timing, interrupt status)
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// Current buffer pointer of peripheral-bus channel n (channels 0 to 7 are 0x2000 apart). The audio drivers of Linux read it to track the DMA position. (established)
pub mod pbus_bp {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x0;
    pub const COUNT: u32 = 8;
    pub const STRIDE: u64 = 8192;
}
/// Descriptor pointer of channel n: the physical address of the first descriptor. Software writes it, then writes the control register to start the chann (established)
pub mod pbus_dp {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4;
    pub const COUNT: u32 = 8;
    pub const STRIDE: u64 = 8192;
}
/// Channel n control. The layout below is the write layout. A read returns a different layout (word PBUS_CTRL_READ): the interrupt flag in bit 0, which c (established)
pub mod pbus_ctrl {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x1000;
    pub const COUNT: u32 = 8;
    pub const STRIDE: u64 = 8192;
    pub mod fifo_end { // bits 29:24, established
        pub const SHIFT: u32 = 24;
        pub const MASK: u32 = 0x3f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod fifo_beg { // bits 21:16, established
        pub const SHIFT: u32 = 16;
        pub const MASK: u32 = 0x3f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod highwater { // bits 15:8, established
        pub const SHIFT: u32 = 8;
        pub const MASK: u32 = 0xff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod real_time { // bits 6:6, established
        pub const SHIFT: u32 = 6;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod ch_act_ld { // bits 5:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod ch_act { // bits 4:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod flush { // bits 3:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod receive { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod little { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// DMA interrupt status of every channel except Ethernet: bits 7:0 the peripheral-bus channels, bit 8 and 9 the two SCSI channels. Reading it changes not (established)
pub mod intstat {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x30000;
    pub mod pbus { // bits 4:0, established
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
/// Miscellaneous bits. The PROM sets en_real_time and clears des_endian at start. The reset value is not stated by the specification. (established)
pub mod misc {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x30004;
    pub mod des_endian { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod en_real_time { // bits 0:0, established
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
/// Second read window of the DMA interrupt status: bits 9:5 are valid here (peripheral-bus channels 5 to 7 and the two SCSI channels), the rest indetermi (established)
pub mod intstat_hi {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x3000c;
    pub mod upper { // bits 9:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0x1f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Timing and data format of the device behind each DMA channel, a whole word per channel at a 0x200 stride. A cycle count of zero in a four-bit field me (established)
pub mod cfgdma {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x5c000;
    pub const COUNT: u32 = 8;
    pub const STRIDE: u64 = 512;
    pub mod drq_live { // bits 27:27, established
        pub const SHIFT: u32 = 27;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod burst_count { // bits 26:22, established
        pub const SHIFT: u32 = 22;
        pub const MASK: u32 = 0x1f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod real_time { // bits 21:21, established
        pub const SHIFT: u32 = 21;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod even_high { // bits 19:19, established
        pub const SHIFT: u32 = 19;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod ds_16 { // bits 18:18, established
        pub const SHIFT: u32 = 18;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod wr_d5 { // bits 17:14, established
        pub const SHIFT: u32 = 14;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod wr_d4 { // bits 13:10, established
        pub const SHIFT: u32 = 10;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod wr_d3 { // bits 9:9, established
        pub const SHIFT: u32 = 9;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod rd_d5 { // bits 8:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod rd_d4 { // bits 4:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod rd_d3 { // bits 0:0, established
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
/// PIO timing and data format of each of the ten peripheral-bus PIO windows, a word per window at a 0x100 stride. The audio windows are 0 (HAL2 control,  (established)
pub mod cfgpio {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x5d000;
    pub const COUNT: u32 = 10;
    pub const STRIDE: u64 = 256;
    pub mod even_high { // bits 19:19, established
        pub const SHIFT: u32 = 19;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod ds_16 { // bits 18:18, established
        pub const SHIFT: u32 = 18;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod wr_p4 { // bits 17:14, established
        pub const SHIFT: u32 = 14;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod wr_p3 { // bits 13:10, established
        pub const SHIFT: u32 = 10;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod wr_p2 { // bits 9:9, established
        pub const SHIFT: u32 = 9;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod rd_p4 { // bits 8:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod rd_p3 { // bits 4:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod rd_p2 { // bits 0:0, established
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
/// Second word of a DMA descriptor (the first is the buffer address, the third the next-descriptor address, the fourth padding to 16 bytes). The kernel d (established)
pub mod dma_desc_count {
    pub const WIDTH: u32 = 32;
    pub mod eox { // bits 31:31, established
        pub const SHIFT: u32 = 31;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod xie { // bits 29:29, established
        pub const SHIFT: u32 = 29;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod byte_count { // bits 13:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x3fff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// What a read of pbus_ctrl returns. The interrupt flag clears after the read, which is the only acknowledgement the audio path has: the Linux and NetBSD (established)
pub mod pbus_ctrl_read {
    pub const WIDTH: u32 = 32;
    pub mod active { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod interrupt { // bits 0:0, established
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
pub const AUDIO_FIFO_ROWS: u32 = 0x30; // established
pub const CFGDMA_AUDIO_PUBLIC_DRIVERS: u32 = 0x8208844; // established
pub const CFGDMA_AUDIO_SPEC: u32 = 0x8248844; // established
pub const HPC3_IO_BASE: u32 = 0x1fb80000; // established
pub const INT3_LOCAL1_HPC3_BIT: u32 = 0x10; // established

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn cfgdma_8208844() {
        assert_eq!(cfgdma::rd_d3::get(0x8208844), 0);
        assert_eq!(cfgdma::rd_d4::get(0x8208844), 2);
        assert_eq!(cfgdma::rd_d5::get(0x8208844), 2);
        assert_eq!(cfgdma::wr_d3::get(0x8208844), 0);
        assert_eq!(cfgdma::wr_d4::get(0x8208844), 2);
        assert_eq!(cfgdma::wr_d5::get(0x8208844), 2);
        assert_eq!(cfgdma::ds_16::get(0x8208844), 0);
        assert_eq!(cfgdma::even_high::get(0x8208844), 0);
        assert_eq!(cfgdma::real_time::get(0x8208844), 1);
        assert_eq!(cfgdma::burst_count::get(0x8208844), 0);
        assert_eq!(cfgdma::drq_live::get(0x8208844), 1);
    }

    #[test]
    fn cfgdma_8248844() {
        assert_eq!(cfgdma::rd_d3::get(0x8248844), 0);
        assert_eq!(cfgdma::rd_d4::get(0x8248844), 2);
        assert_eq!(cfgdma::rd_d5::get(0x8248844), 2);
        assert_eq!(cfgdma::wr_d3::get(0x8248844), 0);
        assert_eq!(cfgdma::wr_d4::get(0x8248844), 2);
        assert_eq!(cfgdma::wr_d5::get(0x8248844), 2);
        assert_eq!(cfgdma::ds_16::get(0x8248844), 1);
        assert_eq!(cfgdma::even_high::get(0x8248844), 0);
        assert_eq!(cfgdma::real_time::get(0x8248844), 1);
        assert_eq!(cfgdma::burst_count::get(0x8248844), 0);
        assert_eq!(cfgdma::drq_live::get(0x8248844), 1);
    }
}
