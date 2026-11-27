// @generated from devices/pic1/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 48ca2de40dc74f82fae2cbd2f39eaaa12697856665a755c49c848b1a401d13a5
// PIC1 processor interface controller (R3000 Indigo and Personal IRIS 4D/3x)
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// Board control word. Software changes single bits by read-modify-write and follows every store with a dummy read of this register (the PROM, kernel and (established)
pub mod cpuctrl {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x0;
    pub mod gfx_reset_n { // bits 15:15, established
        pub const SHIFT: u32 = 15;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod wdog { // bits 14:14, established
        pub const SHIFT: u32 = 14;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod wpr { // bits 13:13, established
        pub const SHIFT: u32 = 13;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod vmearb { // bits 12:12, established
        pub const SHIFT: u32 = 12;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod slave { // bits 11:11, established
        pub const SHIFT: u32 = 11;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod mpr { // bits 10:10, established
        pub const SHIFT: u32 = 10;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod sysreset { // bits 9:9, established
        pub const SHIFT: u32 = 9;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod gr2_mode { // bits 8:8, established
        pub const SHIFT: u32 = 8;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod fast_refresh_old { // bits 7:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod fast_refresh { // bits 6:6, established
        pub const SHIFT: u32 = 6;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod gdma_sync { // bits 5:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod gdma_intr { // bits 4:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod ibrefill { // bits 3:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod dbrefill { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod bigendian { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod refresh { // bits 0:0, established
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
/// System mode, which the header calls the reset configuration register and marks read-only: block sizes and cache options of the R3000, presumably strap (established)
pub mod mode {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4;
    pub mod busdrive { // bits 7:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod storepartial { // bits 6:6, established
        pub const SHIFT: u32 = 6;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod nocache { // bits 5:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod istream { // bits 4:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod ibsiz { // bits 3:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod dbsiz { // bits 1:0, established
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
/// Status and chip identity. Bit 0 is the R3010's FPPRES- pin level (set means no FPU); bit 2 flags a graphics DMA error; bit 3 is the graphics DMA done  (established)
pub mod sysid {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x8;
    pub mod rev { // bits 8:6, established
        pub const SHIFT: u32 = 6;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod vme_rmw { // bits 5:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod gdma_done { // bits 3:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod gdma_err { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod fp_pin { // bits 0:0, established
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
/// Configuration of banks 0 and 1. The high half is bank 0 and the low half bank 1 (kernel helper 0x240c: for bank n it reads memcfg0 for n < 2, memcfg1  (established)
pub mod memcfg0 {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x10000;
    pub mod bank0_size { // bits 27:24, established
        pub const SHIFT: u32 = 24;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod bank0_addr { // bits 21:16, established
        pub const SHIFT: u32 = 16;
        pub const MASK: u32 = 0x3f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod bank1_size { // bits 11:8, established
        pub const SHIFT: u32 = 8;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod bank1_addr { // bits 5:0, established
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
/// Configuration of banks 2 (high half) and 3 (low half), same layout as memcfg0. The HP-1 board wires only three banks (schematic sheets 10 to 12; the b (established)
pub mod memcfg1 {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x10004;
    pub mod bank2_size { // bits 27:24, established
        pub const SHIFT: u32 = 24;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod bank2_addr { // bits 21:16, established
        pub const SHIFT: u32 = 16;
        pub const MASK: u32 = 0x3f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod bank3_size { // bits 11:8, established
        pub const SHIFT: u32 = 8;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod bank3_addr { // bits 5:0, established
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
/// A write-only refresh timer, in the header and NetBSD. No held PROM, kernel or diagnostic writes it, so the value and effect are unknown; software reli (inferred)
pub mod refresh_timer {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x10100;
}
/// Latched cause of a memory parity or bus error. Only the low byte is used (the header's mask is 0xff; the PROM stores it with a byte store). Bits 3:0 s (established)
pub mod parity_error {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x10200;
    pub mod byte0 { // bits 7:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod byte1 { // bits 6:6, established
        pub const SHIFT: u32 = 6;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod byte2 { // bits 5:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod byte3 { // bits 4:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod vme { // bits 3:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod cpu { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod dma { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod gdma { // bits 0:0, established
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
/// Address latched with a CPU error. IRIX treats the word as the physical address of a 4 MiB unit: it shifts it left 22 bits to find the bank, prints the (inferred)
pub mod parity_addr_cpu {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x10204;
}
/// Address latched with a DMA error. For the HPC1 case the PROM prints bits 27:0 as the address and bits 31:28 as the 'device' number. IRIX instead shift (inferred)
pub mod parity_addr_dma {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x10208;
}
/// Any write clears parity_error and the latched addresses (the header calls the address a write strobe). Both a word store of zero and a byte store of z (established)
pub mod parity_clear {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x10210;
}
/// GIO slot 0 arbitration configuration (the register the GIO specification names as Slot 0's, physical 0x1FA20000). The kernel's setgioconfig stores its (established)
pub mod gio_slot0 {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x20000;
    pub mod long_burst { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod slave_only { // bits 0:0, established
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
/// GIO slot 1 arbitration configuration, same two bits as gio_slot0. (established)
pub mod gio_slot1 {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x20004;
    pub mod long_burst { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod slave_only { // bits 0:0, established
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
/// GIO arbiter burst register: the length of a long-burst bus tenure. The header gives the period as the complement of the register value times 150 ns an (established)
pub mod gio_burst {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x20008;
}
/// GIO arbiter delay register: the period for which the bus is granted back to real-time devices (the header's 'bus grant period', 2 microseconds for the (established)
pub mod gio_delay {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x2000c;
}
/// Trigger data for the 'three-way' transfer, a facility the header lists beside the graphics DMA and no held code uses; schematic sheet 8 has the pins C (inferred)
pub mod tw_trig {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x70000;
}
/// Three-way transfer status, read-only. The header defines bit 31 as arm (active high) and bit 29 as start address valid, without saying which register  (inferred)
pub mod tw_status {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x80000;
}
/// Three-way transfer start address, read-only. (inferred)
pub mod tw_start {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x80004;
}
/// Three-way transfer address mask. The diagnostic writes word patterns to it and reads them back in full. Meaning beyond the header's name unknown. (inferred)
pub mod tw_mask {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x80008;
}
/// Three-way transfer address substitute; tested like tw_mask. (inferred)
pub mod tw_subs {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x8000c;
}
/// An access here makes the chip turn the next read and write into one locked read-modify-write cycle (the header's wording). The header's legend calls t (established)
pub mod vme_rmw {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x90000;
}
/// Physical address of the first graphics-DMA descriptor, masked with 0x1fffffff by every caller and stored as a whole word (the diagnostic reads it back (established)
pub mod dabr {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xa0000;
}
/// The current descriptor's memory address as loaded by the chip: the first word of a descriptor. Software never reads it; the header lists it read-only. (inferred)
pub mod gdma_bufadr {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xa0004;
}
/// The current descriptor's length-and-control word, the second word of a descriptor. Bits 13:12 select the mode (00 host to graphics, 10 graphics to hos (inferred)
pub mod gdma_buflen {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xa0008;
}
/// The current descriptor's graphics-side address, the third word of a descriptor. (inferred)
pub mod gdma_dest {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xa000c;
}
/// The current descriptor's stride and line count, the fourth word of a descriptor: the shipped header's descriptor structure puts the stride in the uppe (inferred)
pub mod gdma_stride {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xa0010;
}
/// The next-descriptor pointer, the fifth word of a descriptor: the physical address of the following entry of the chain. (inferred)
pub mod gdma_nextdesc {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xa0014;
}
/// Starting the graphics DMA: a store of zero here (right after dabr) makes the chip fetch the descriptor chain. The value written is zero in the PROM, t (established)
pub mod gdma_start {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xa0100;
}
pub const ADDR_MASK: u32 = 0x1fffffff; // established
pub const BANK_UNIT: u32 = 0x400000; // established
pub const BASE: u32 = 0x1fa00000; // established
pub const DESC_SIZE: u32 = 0x14; // established
pub const GDMA_ACCUM: u32 = 0x1000; // established
pub const GDMA_COUNT_MASK: u32 = 0xfff; // established
pub const GDMA_FULLPG: u32 = 0x40000000; // established
pub const GDMA_GTOH: u32 = 0x2000; // established
pub const GDMA_LAST: u32 = 0x8000; // established
pub const GDMA_LINC: u32 = 0x4000; // established
pub const GDMA_MODE_MASK: u32 = 0x3000; // established
pub const GDMA_SINC: u32 = 0x80000000; // established
pub const GIO_BURST_DEFAULT: u32 = 0x1; // established
pub const GIO_CONFIG_LONG: u32 = 0x2; // established
pub const GIO_CONFIG_SLAVE: u32 = 0x1; // established
pub const GIO_DELAY_DEFAULT: u32 = 0xf2; // established
pub const GIO_PERIOD_STEP_NS: u32 = 0x96; // inferred
pub const MEMCFG_INIT0: u32 = 0xf000f10; // established
pub const MEMCFG_INIT1: u32 = 0xf200f30; // established
pub const MEMCFG_NONE: u32 = 0x3f; // established
pub const TW_ARM: u32 = 0x80000000; // established
pub const TW_STVALID: u32 = 0x20000000; // established

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn memcfg0_f000f10() {
        assert_eq!(memcfg0::bank0_addr::get(0xf000f10), 0);
        assert_eq!(memcfg0::bank0_size::get(0xf000f10), 15);
        assert_eq!(memcfg0::bank1_addr::get(0xf000f10), 16);
        assert_eq!(memcfg0::bank1_size::get(0xf000f10), 15);
    }

    #[test]
    fn memcfg1_f200f30() {
        assert_eq!(memcfg1::bank2_addr::get(0xf200f30), 32);
        assert_eq!(memcfg1::bank2_size::get(0xf200f30), 15);
        assert_eq!(memcfg1::bank3_addr::get(0xf200f30), 48);
        assert_eq!(memcfg1::bank3_size::get(0xf200f30), 15);
    }
}
