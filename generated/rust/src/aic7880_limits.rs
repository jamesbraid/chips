// @generated from devices/aic7880/registers-extra.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 d2baac2f4b6229c1dfc7b353eacdcc0acd2154e71c369ddd5f13d89f936922d1
// Adaptec AIC-7880 SCSI controller on the O2: identity and storage sizes
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

pub const DATA_FIFO_BYTES: u32 = 0x100; // inferred
pub const PCI_DEVICE_ID: u32 = 0x8078; // established
pub const PCI_VENDOR_ID: u32 = 0x9004; // established
pub const QUEUE_ENTRIES_EXTERNAL: u32 = 0xff; // inferred
pub const QUEUE_ENTRIES_INTERNAL: u32 = 0x10; // inferred
pub const QUEUE_IN_EMPTY_FILL: u32 = 0xff; // established
pub const REGISTER_BLOCK_BYTES: u32 = 0x100; // inferred
pub const RESET_DELAY_ROUNDS: u32 = 0xfa0; // established
pub const SCB_DOORBELL_SCRATCH_OFFSET: u32 = 0x41; // established
pub const SCB_PAGES_EXTERNAL_MAX: u32 = 0x100; // inferred
pub const SCB_PAGES_INTERNAL: u32 = 0x10; // inferred
pub const SCB_PAGE_BYTES: u32 = 0x20; // inferred
pub const SCRATCH_RAM_BYTES: u32 = 0x40; // inferred
pub const SCSI_FIFO_BYTES: u32 = 0x10; // inferred
pub const SEQUENCER_WORDS: u32 = 0x200; // inferred
pub const SEQUENCER_WORD_BITS: u32 = 0x1d; // inferred
pub const SEQUENCER_WORD_BYTES: u32 = 0x4; // inferred
