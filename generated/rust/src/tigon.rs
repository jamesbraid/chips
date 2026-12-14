// @generated from devices/tigon/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 5ff5ec6069d90fee3ba50bd2a7115512161496b4511c99c0c562dee13adde267
// Alteon Tigon PCI/Gigabit Ethernet controller (SGI IRIS Gigabit Ethernet board)
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// Miscellaneous Host Control. The read-write bits sit in the low byte, so a host that writes a byte-wide No Swap value can copy that byte into every lan (established)
pub mod misc_host_ctl {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x40;
    pub mod gate_array_revision { // bits 31:28, established
        pub const SHIFT: u32 = 28;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod mask_pci_interrupt { // bits 6:6, established
        pub const SHIFT: u32 = 6;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod endian_word_swap { // bits 5:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod endian_byte_swap { // bits 4:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod hard_reset { // bits 3:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod clear_interrupt { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod interrupt_state { // bits 0:0, established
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
/// Miscellaneous Local Control. The IRIX eg driver sets the SRAM bank size field to 512 KB at start-up and uses the four serial EEPROM bits to clock the  (established)
pub mod misc_local_control {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x44;
    pub mod eeprom_data_in { // bits 23:23, established
        pub const SHIFT: u32 = 23;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod eeprom_data_out { // bits 22:22, established
        pub const SHIFT: u32 = 22;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod eeprom_data_out_enable { // bits 21:21, established
        pub const SHIFT: u32 = 21;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod eeprom_clock_out { // bits 20:20, established
        pub const SHIFT: u32 = 20;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod sram_bank_size { // bits 9:8, established
        pub const SHIFT: u32 = 8;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod set_interrupt { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod clear_interrupt { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod interrupt_state { // bits 0:0, established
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
/// PCI State. All bits are zero at reset. The Miscellaneous Host Control reset does not change this register. Bit 20 and the bits under it are the ones t (established)
pub mod pci_state {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x5c;
    pub mod default_pci_write_command { // bits 31:28, established
        pub const SHIFT: u32 = 28;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod default_pci_read_command { // bits 27:24, established
        pub const SHIFT: u32 = 24;
        pub const MASK: u32 = 0xf;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod assert_all_pbe_on_writes { // bits 23:23, established
        pub const SHIFT: u32 = 23;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod pci_rom_retry { // bits 22:22, established
        pub const SHIFT: u32 = 22;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod pci_rom_desired { // bits 21:21, established
        pub const SHIFT: u32 = 21;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod bus_32bit { // bits 20:20, established
        pub const SHIFT: u32 = 20;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod pci_66mhz_bus { // bits 19:19, established
        pub const SHIFT: u32 = 19;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod no_word_swap_dma { // bits 18:18, established
        pub const SHIFT: u32 = 18;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod use_mem_read_multiple { // bits 17:17, established
        pub const SHIFT: u32 = 17;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod dma_write_max { // bits 7:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod dma_read_max { // bits 4:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod force_reset { // bits 0:0, established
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
/// Window Base Address, the card-local address that the 2 KB memory window shows; the low 11 bits are ignored for window use. The eg driver parks it at t (established)
pub mod window_base {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x68;
}
/// DMA Write State, the state of the write channel that moves data from the card to the host. The manual gives no reset value. (established)
pub mod dma_write_state {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xa0;
    pub mod force_32bit_pci { // bits 3:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod dma_active { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod dma_no_swap { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod dma_reset { // bits 0:0, established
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
/// DMA Read State, the state of the read channel that moves data from the host to the card. The manual gives no reset value. (established)
pub mod dma_read_state {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xb0;
    pub mod force_32bit_pci { // bits 3:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod dma_active { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod dma_no_swap { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod dma_reset { // bits 0:0, established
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
/// CPU A State. The eg driver halts the processor before loading firmware, writes the start address to the CPU A program counter, clears halt to start it (established)
pub mod cpu_state {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x140;
    pub mod halt_cpu { // bits 16:16, established
        pub const SHIFT: u32 = 16;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod rom_fail { // bits 4:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod single_step { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod reset_cpu { // bits 0:0, established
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
/// Word of mailbox 0 that raises the mailbox event, read as the least significant word at the higher address. Inferred: the manual contradicts itself. Se (inferred)
pub mod mailbox_0_low {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x504;
}
/// Word the eg driver writes with its command ring producer index after queuing a command. The command ring has 64 entries. (established)
pub mod mailbox_1_low {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x50c;
}
/// Word the eg driver writes with its send ring producer index after posting transmit descriptors. The send ring is in host memory, 512 entries of 16 byt (established)
pub mod mailbox_2_low {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x514;
}
/// Word the eg driver writes with its standard receive ring producer index after posting buffers. The late driver build writes it directly; the earlier s (established)
pub mod mailbox_3_low {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x51c;
}
/// Word the eg driver writes with its jumbo receive ring producer index after posting buffers. The late driver build writes it directly; the earlier sour (established)
pub mod mailbox_4_low {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x524;
}
/// General communication block, station address, first word: two zero pad bytes then the first two address bytes in the byte order the host stores them ( (established)
pub mod gencom_mac_addr_high {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x600;
}
/// General communication block, 64-bit bus address of the host general information block (high word first). The firmware reads the ring control blocks an (established)
pub mod gencom_gen_info_ptr_high {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x608;
}
/// General communication block, firmware mode word. The eg driver sets fatal-error reporting, warning reporting and descriptor word swap, and in the late (established)
pub mod gencom_mode_status {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x618;
    pub mod fatal { // bits 30:30, established
        pub const SHIFT: u32 = 30;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod dont_rupt_recvs { // bits 14:14, established
        pub const SHIFT: u32 = 14;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod dont_rupt_sends { // bits 13:13, established
        pub const SHIFT: u32 = 13;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod dont_rupt_events { // bits 12:12, established
        pub const SHIFT: u32 = 12;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod dont_frag_jumbos { // bits 9:9, established
        pub const SHIFT: u32 = 9;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod byte_swap_data { // bits 4:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod warn { // bits 3:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod word_swap_bd { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod byte_swap_bd { // bits 1:1, established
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
/// General communication block, host DMA read configuration (a DMA state register image). The eg driver writes the 16-word threshold value (hex 100). (established)
pub mod gencom_dma_read_config {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x61c;
}
/// General communication block, host DMA write configuration. The eg driver writes the same 16-word threshold value as for reads. (established)
pub mod gencom_dma_write_config {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x620;
}
/// General communication block, transmit share of card buffer memory in 64ths. The eg driver writes 16, a quarter. (established)
pub mod gencom_tx_buf_ratio {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x624;
}
/// General communication block, event consumer index: the host tells the firmware how far it has read the event ring (256 entries). The eg driver writes  (established)
pub mod gencom_event_cons_index {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x628;
}
/// General communication block, command consumer index, which the firmware advances as it takes commands from the 64-entry command ring. The eg driver ne (established)
pub mod gencom_command_cons_index {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x62c;
}
/// General communication block, receive interrupt coalescing time in microseconds: how long the firmware waits after a receive completes before interrupt (established)
pub mod gencom_recv_coal_ticks {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x630;
}
/// General communication block, send interrupt coalescing time in microseconds. Default 4608 (72 times 64). (established)
pub mod gencom_send_coal_ticks {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x634;
}
/// General communication block, interval between statistics block updates in microseconds. The firmware tick is one microsecond, and the eg driver writes (established)
pub mod gencom_stat_ticks {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x638;
}
/// General communication block, send coalescing threshold in descriptors. Default 64. (established)
pub mod gencom_send_max_coalesced_bds {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x63c;
}
/// General communication block, receive coalescing threshold in descriptors. Default 130 for 1500-byte frames and 60 for 9000-byte frames in the late dri (established)
pub mod gencom_recv_max_coalesced_bds {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x640;
}
/// General communication block, link negotiation request word the driver builds from its link preference (enable, full duplex, 1000 Mb, flow control, and (established)
pub mod gencom_link_negotiation {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x648;
}
/// General communication block, interface unit number, written for the firmware's statistics. IRIX writes zero (the statistics block's ifIndex then reads (established)
pub mod gencom_if_index {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x65c;
}
/// General communication block, interface MTU plus 18 bytes of Ethernet framing (so 1518 or 9018). (established)
pub mod gencom_if_mtu {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x660;
}
/// General communication block, interrupt mask word. The eg driver writes zero once during initialization and never changes it, so firmware interrupts ar (established)
pub mod gencom_mask_rupts {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x664;
}
/// General communication block, link state word the firmware keeps. The eg driver tests its full-duplex, 1000 Mb and 100 Mb flags when a link-up event ar (established)
pub mod gencom_link_state {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x668;
}
/// General communication block, receive return ring consumer index: the host tells the firmware how many return descriptors it has taken. The eg driver w (established)
pub mod gencom_recv_return_cons_index {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x680;
}
