// @generated from devices/r14000_perf_counters/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 821d8816270fbd343fae1b7cbaa700d0477bc222cf5328d588e37a0324a1a5e9
// R14000 CP0 performance counters: selectors, control fields and event numbers
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

pub const CNT_BITS: u32 = 0x20; // inferred
pub const CNT_OVERFLOW_BIT: u32 = 0x1f; // inferred
pub const CP0_REG: u32 = 0x19; // inferred
pub const CTL_EVENT_MASK: u32 = 0x3e0; // inferred
pub const CTL_EVENT_SHIFT: u32 = 0x5; // inferred
pub const CTL_EXL: u32 = 0x1; // inferred
pub const CTL_IE: u32 = 0x10; // inferred
pub const CTL_K: u32 = 0x2; // inferred
pub const CTL_S: u32 = 0x4; // inferred
pub const CTL_U: u32 = 0x8; // inferred
pub const EV_CYCLES: u32 = 0x0; // established
pub const EV_DECODED_INSTR: u32 = 0x1; // established
pub const EV_FAILED_SC: u32 = 0x5; // established
pub const EV_MISPREDICT: u32 = 0x18; // established
pub const EV_PREFETCH_EXEC: u32 = 0x10; // established
pub const EV_RETIRED_FP: u32 = 0x15; // established
pub const EV_RETIRED_INSTR: u32 = 0xf; // established
pub const EV_SCACHE_ECC_CORRECTABLE: u32 = 0x8; // established
pub const EV_TLB_MISS: u32 = 0x17; // established
pub const EV_UNIMPLEMENTED: u32 = 0xe; // established
pub const PAIR0_CNT_SEL: u32 = 0x1; // inferred
pub const PAIR0_CTL_SEL: u32 = 0x0; // inferred
pub const PAIR1_CNT_SEL: u32 = 0x3; // inferred
pub const PAIR1_CTL_SEL: u32 = 0x2; // inferred
pub const PAIR2_CNT_SEL: u32 = 0x5; // inferred
pub const PAIR2_CTL_SEL: u32 = 0x4; // inferred
pub const PAIR3_CNT_SEL: u32 = 0x7; // inferred
pub const PAIR3_CTL_SEL: u32 = 0x6; // inferred
pub const PAIRS: u32 = 0x4; // inferred
pub const R12K_CTL0_TRIGGER_MASK: u32 = 0x18000; // unknown
pub const R12K_CTL3_LEVEL_BIT: u32 = 0x8000; // unknown
pub const R12K_CTL_COND_MASK: u32 = 0x7c00; // unknown
