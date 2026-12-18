<!-- generated from devices/r10000_cp0/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 8ae135f126bd626dd9106ce4cd2feacd32a44851cb96d428351e0a3049b7e3dd -->

# R10000 CP0 Count and Compare timer interrupt and TLB geometry

Coprocessor 0 register numbers of the Count and Compare timer, the Cause bit that carries its interrupt, and the R10000 TLB geometry (64 entries, 8-bit ASID). The TLB layout is on devices/r10000_tlb/README.md. IRIX kernel code assumes the same geometry.

Unit `r10000_cp0`, macro prefix `R10KCP0`.
Default source: MIPS R10000 Microprocessor User's Manual, version 2.0, section 14.8 (Count and Compare) and Figure 14-13 (Cause).

Every item has a grade: established, observed, software expectation, inferred, approximation or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Words

| Word | Width | Grade | Source |
|---|---|---|---|
| `CAUSE_TIMER` | 32 | established | MIPS R10000 Microprocessor User's Manual, version 2.0, section 14.8 (Count and Compare) and Figure 14-13 (Cause) |

### Word `CAUSE_TIMER`

The Cause register bit that carries the Count and Compare timer interrupt.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `ip7` | established |  | MIPS R10000 Microprocessor User's Manual, version 2.0, section 14.8 (Count and Compare) and Figure 14-13 (Cause) |  |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `R10K_CP0_COMPARE` | 0xb | established | MIPS R10000 Microprocessor User's Manual, version 2.0, section 14.8 (Count and Compare) and Figure 14-13 (Cause) | Compare register number in coprocessor 0 |
| `R10K_CP0_COUNT` | 0x9 | established | MIPS R10000 Microprocessor User's Manual, version 2.0, section 14.8 (Count and Compare) and Figure 14-13 (Cause) | Count register number in coprocessor 0 |
| `R10K_TLB_ASID_BITS` | 0x8 | established | MIPS R10000 Microprocessor User's Manual, version 2.0, section 14.9 and Figure 14-10 (EntryHi ASID bits 7:0) | Width of the ASID field in the TLB entry high word |
| `R10K_TLB_ENTRIES` | 0x40 | established | MIPS R10000 Microprocessor User's Manual, version 2.0, chapter 16, printed pp. 328-330 | Dual TLB entries, each holding two pages |
