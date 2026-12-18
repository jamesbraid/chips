// @generated from devices/isp12160/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 77368501a92aa1e0a4d6c28cfe729c34ba66e5a7fe561dd4f2210af739291496
// QLogic ISP12160 dual-channel Ultra3 SCSI host adapter (PCI 1077:1216), host registers, mailbox protocol and queue entry formats
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// Low half of the identity word. Reset value and contents are not stated by any source read; no driver uses it. (inferred)
pub mod id_l {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0x0;
}
/// High half of the identity word. Same footing as the low half. (inferred)
pub mod id_h {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0x2;
}
/// Configuration 0. For the ISP1040 family its low four bits are a revision. No source says what they hold on the ISP12160, and no driver reads them ther (inferred)
pub mod cfg_0 {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0x4;
}
/// Configuration 1: burst enable, PCI FIFO threshold and the register bank select. IRIX writes 0x44 here (burst and the 128-byte threshold) with the RISC (established)
pub mod cfg_1 {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0x6;
    pub mod bank_select { // bits 9:8, inferred
        pub const SHIFT: u32 = 8;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod fifo_threshold { // bits 6:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod burst_enable { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Bus interface control: soft reset and interrupt enables. (established)
pub mod ictrl {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0x8;
    pub mod risc_int_enable { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod int_enable { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod soft_reset { // bits 0:0, established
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
/// Bus interface status: pending interrupt sources. (established)
pub mod istatus {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0xa;
    pub mod pci_64bit_slot { // bits 14:14, inferred
        pub const SHIFT: u32 = 14;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod risc_int { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod pci_int { // bits 1:1, established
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
/// Mailbox semaphore. The RISC sets bit 0 when it owns the mailbox registers for a completion or asynchronous event; the host reads it in the interrupt h (established)
pub mod semaphore {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0xc;
    pub mod status { // bits 1:1, inferred
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod lock { // bits 0:0, established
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
/// Serial NVRAM bit-bang interface: clock bit 0, chip select bit 1, data out bit 2 (host to NVRAM), data in bit 3. OpenBSD reads a 256-byte image with th (established)
pub mod nvram {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0xe;
}
/// Flash BIOS data (named by Linux and OpenBSD). The firmware-less host driver here does not use it. (inferred)
pub mod flash_data {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0x10;
}
/// Flash BIOS address. Same footing as the data word. (inferred)
pub mod flash_address {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0x12;
}
/// Eight 16-bit mailbox registers at 0x70 to 0x7e. Mailbox 0 carries the opcode in and the status out. Mailbox 4 doubles as the request queue in-pointer  (established)
pub mod mailbox {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0x70;
    pub const COUNT: u32 = 8;
    pub const STRIDE: u64 = 2;
}
/// Host command and control register in the default bank. A write carries a command in bits 15:12 (see the HC_ constants) and, for some, a data bit in bi (established)
pub mod hccr {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0xc0;
    pub mod host_int { // bits 7:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod risc_reset { // bits 6:6, established
        pub const SHIFT: u32 = 6;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod risc_paused { // bits 5:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod bios_enable { // bits 0:0, inferred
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
/// General purpose I/O data. Named by Linux and OpenBSD. Linux writes the SCSI termination controls here on the parts after the ISP1040 (bus 0 control in (inferred)
pub mod gpio_data {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0xcc;
}
/// General purpose I/O output enable. Linux writes 0x8f here (bit 7 and bits 3:0) before setting the termination controls. Same footing. (inferred)
pub mod gpio_enable {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0xce;
}
/// Command DMA channel configuration, visible only with cfg_1 bank select 3. Bit 1 enables bus bursts (OpenBSD and IRIX set it); bit 0 is the direction,  (established)
pub mod cdma_cfg {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0x80;
}
/// Command DMA channel control. IRIX writes 0xe (clear channel 8, clear FIFO 4, reset interrupt 2) to it during reset; bit 0 starts a transfer and bit 4  (established)
pub mod cdma_control {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0x82;
}
/// Data DMA channel 0 configuration, bank 3 only. Same bits as the command channel. Inferred because only the two public drivers, which share ancestry, t (inferred)
pub mod ddma0_cfg {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0xa0;
}
/// Data DMA channel 0 control, bank 3 only. IRIX writes 0xe during reset. (established)
pub mod ddma0_control {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0xa2;
}
/// Data DMA channel 1 configuration, bank 3 only. Neither OpenBSD nor NetBSD touches it; IRIX does. That it is the second data channel (one per SCSI bus) (inferred)
pub mod ddma1_cfg {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0xc0;
}
/// Data DMA channel 1 control, bank 3 only. IRIX writes 0xe during reset. (inferred)
pub mod ddma1_control {
    pub const WIDTH: u32 = 16;
    pub const OFFSET: u64 = 0xc2;
}
pub const BUSES: u32 = 0x2; // established
pub const BUS_RESET_DELAY_DEFAULT_S: u32 = 0x5; // established
pub const BUS_RESET_DELAY_MAX_S: u32 = 0xf; // established
pub const CMD_CDB_LENGTH_OFFSET: u32 = 0xa; // established
pub const CMD_CDB_OFFSET: u32 = 0x14; // established
pub const CMD_CONTROL_FLAGS_OFFSET: u32 = 0xc; // established
pub const CMD_LUN_OFFSET: u32 = 0x8; // established
pub const CMD_SEGMENTS_OFFSET: u32 = 0x20; // established
pub const CMD_SEGMENT_COUNT_OFFSET: u32 = 0x12; // established
pub const CMD_TIMEOUT_OFFSET: u32 = 0x10; // established
pub const CONTROLLER_PROGRAM_WORDS: u32 = 0x361d; // inferred
pub const CONT_SEGMENTS_OFFSET: u32 = 0x4; // established
pub const DRIVER_SELECTION_TIMEOUT_DEFAULT: u32 = 0xfa; // inferred
pub const ENTRY_HANDLE_OFFSET: u32 = 0x4; // established
pub const ENTRY_HDR_COUNT_OFFSET: u32 = 0x1; // established
pub const ENTRY_SIZE: u32 = 0x40; // established
pub const ENTRY_TYPE_COMMAND: u32 = 0x1; // established
pub const ENTRY_TYPE_COMMAND_A64: u32 = 0x9; // established
pub const ENTRY_TYPE_CONTINUATION: u32 = 0x2; // established
pub const ENTRY_TYPE_CONTINUATION_A64: u32 = 0xa; // established
pub const ENTRY_TYPE_MARKER: u32 = 0x4; // established
pub const ENTRY_TYPE_STATUS: u32 = 0x3; // established
pub const FIRMWARE_LOAD_ADDRESS: u32 = 0x1000; // established
pub const HC_BIOS: u32 = 0x9000; // established
pub const HC_CLR_HOST_INT: u32 = 0x6000; // established
pub const HC_CLR_RISC_INT: u32 = 0x7000; // established
pub const HC_PAUSE_RISC: u32 = 0x2000; // established
pub const HC_RELEASE_RISC: u32 = 0x3000; // established
pub const HC_RESET_RISC: u32 = 0x1000; // established
pub const HC_SET_HOST_INT: u32 = 0x5000; // established
pub const MARKER_MODIFIER_OFFSET: u32 = 0xa; // established
pub const MBA_BUS_MODE_CHANGE: u32 = 0x800e; // established
pub const MBA_BUS_RESET: u32 = 0x8001; // established
pub const MBA_EXEC_TIMEOUT_RESET: u32 = 0x8006; // established
pub const MBA_FAST_POST: u32 = 0x8020; // established
pub const MBA_REQ_QUEUE_WAKEUP: u32 = 0x8005; // established
pub const MBA_REQ_TRANSFER_ERROR: u32 = 0x8003; // established
pub const MBA_RSP_TRANSFER_ERROR: u32 = 0x8004; // established
pub const MBA_SYSTEM_ERROR: u32 = 0x8002; // established
pub const MBS_BUSY: u32 = 0x4; // established
pub const MBS_CMD_ERROR: u32 = 0x4005; // established
pub const MBS_COMPLETE: u32 = 0x4000; // established
pub const MBS_HOST_IF_ERROR: u32 = 0x4002; // established
pub const MBS_INVALID: u32 = 0x4001; // established
pub const MBS_PARAM_ERROR: u32 = 0x4006; // established
pub const MBS_TEST_FAILED: u32 = 0x4003; // established
pub const OP_ABORT_DEVICE: u32 = 0x16; // inferred
pub const OP_ABOUT_FIRMWARE: u32 = 0x8; // established
pub const OP_BUS_RESET: u32 = 0x18; // inferred
pub const OP_DUMP_RAM: u32 = 0x3; // established
pub const OP_DUMP_RAM_A64: u32 = 0xa; // inferred
pub const OP_EXEC_FIRMWARE: u32 = 0x2; // established
pub const OP_GET_FIRMWARE_STATUS: u32 = 0x1f; // established
pub const OP_INIT_REQ_QUEUE: u32 = 0x10; // established
pub const OP_INIT_REQ_QUEUE_A64: u32 = 0x52; // established
pub const OP_INIT_RSP_QUEUE: u32 = 0x11; // established
pub const OP_INIT_RSP_QUEUE_A64: u32 = 0x53; // established
pub const OP_LOAD_RAM: u32 = 0x1; // established
pub const OP_LOAD_RAM_A64: u32 = 0x9; // established
pub const OP_NOP: u32 = 0x0; // established
pub const OP_READ_RAM_WORD: u32 = 0x5; // established
pub const OP_REGISTER_TEST: u32 = 0x6; // established
pub const OP_SET_CLOCK_RATE: u32 = 0x34; // established
pub const OP_SET_DATA_OVERRUN_RECOVERY: u32 = 0x5a; // inferred
pub const OP_SET_FIRMWARE_FEATURES: u32 = 0x4a; // established
pub const OP_SET_INITIATOR_ID: u32 = 0x30; // established
pub const OP_SET_PCI_CONTROL: u32 = 0x37; // inferred
pub const OP_SET_SELECTION_TIMEOUT: u32 = 0x31; // inferred
pub const OP_SET_SYSTEM_PARAMETER: u32 = 0x45; // inferred
pub const OP_VERIFY_CHECKSUM: u32 = 0x7; // established
pub const OP_WRITE_RAM_WORD: u32 = 0x4; // established
pub const PCI_BUS_WIDTH_BITS: u32 = 0x40; // established
pub const PCI_CLOCK_MHZ: u32 = 0x42; // established
pub const PCI_DEVICE_ID: u32 = 0x1216; // established
pub const QUEUE_ENTRIES_IRIX: u32 = 0x100; // established
pub const STATUS_COMPLETION_OFFSET: u32 = 0xa; // established
pub const STATUS_FLAGS_OFFSET: u32 = 0xe; // established
pub const STATUS_RESIDUAL_OFFSET: u32 = 0x14; // established
pub const STATUS_SCSI_STATUS_OFFSET: u32 = 0x8; // established
pub const STATUS_SENSE_LENGTH_OFFSET: u32 = 0x12; // established
pub const STATUS_SENSE_OFFSET: u32 = 0x20; // established
pub const STATUS_STATE_FLAGS_OFFSET: u32 = 0xc; // established
