<!-- generated from devices/r5000_identity/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 a5d38446caf37c5236bd4db29d6d341ce52b983867e5ab51ad28531f5509dde5 -->

# MIPS R5000 family processor identity, reset entries, cache geometry and TLB size

Constants for the R5000 processor line as the NEC VR5000 user's manual and the MIPS R5000 overview describe it: the PRId and FCR0 identity words, the reset vector and the register values a cold reset and a warm entry set, the primary and secondary cache geometry, the joint TLB size and the physical and user address widths. This unit holds constants only; the CP0 and FCR31 field layouts are in the r5000_cp0 unit and the prose is in devices/r5000/README.md. Grades: established means the cited manual or overview states it; inferred means a value taken from public owner reports rather than a manual; unknown items are listed in the page.

Unit `r5000_identity`, macro prefix `R5K`.
Default source: NEC VR5000/VR5000A 64-/32-bit Microprocessor User's Manual, U11761EJ6V0UM00, sixth edition, April 2001.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `COLD_RANDOM` | 0x2f | established | NEC VR5000/VR5000A 64-/32-bit Microprocessor User's Manual, U11761EJ6V0UM00, sixth edition, April 2001, reset description (pages 161-163) | Random is initialised to its upper bound, 47, by a cold reset. This is the 48-entry TLB's last index. |
| `COLD_WIRED` | 0x0 | established | NEC VR5000/VR5000A 64-/32-bit Microprocessor User's Manual, U11761EJ6V0UM00, sixth edition, April 2001, reset description (pages 161-163) | Wired is initialised to zero by a cold reset. |
| `FCR0_OBSERVED` | 0x2310 | inferred | Public hinv capture of an O2 (R5000 180 MHz): CPU Chip Revision 2.1, FPU Revision 1.0 | Complete FCR0 word for the O2 capture, composed the same way as the PRId word from the printed FPU revision and the manual's implementation byte. FCR0 is the read-only floating-point identity register. No field layout for FCR0 is taken from this source. |
| `IMP_VR5000` | 0x23 | established | NEC VR5000/VR5000A 64-/32-bit Microprocessor User's Manual, U11761EJ6V0UM00, sixth edition, April 2001, CP0 PRId description | Implementation byte the manual gives for this processor line, bits 15:8 of PRId. It names the line, not a revision. |
| `PHYS_ADDR_BITS` | 0x24 | established | NEC VR5000/VR5000A 64-/32-bit Microprocessor User's Manual, U11761EJ6V0UM00, sixth edition, April 2001, address space description | Physical address width of the NEC part. |
| `PRID_IMP_MASK` | 0xff00 | established | NEC VR5000/VR5000A 64-/32-bit Microprocessor User's Manual, U11761EJ6V0UM00, sixth edition, April 2001, CP0 PRId description | Mask for the implementation byte of PRId, bits 15:8. |
| `PRID_IMP_SHIFT` | 0x8 | established | NEC VR5000/VR5000A 64-/32-bit Microprocessor User's Manual, U11761EJ6V0UM00, sixth edition, April 2001, CP0 PRId description | The implementation byte of PRId is bits 15:8. The revision byte is bits 7:0, read as a major nibble in bits 7:4 and a minor nibble in bits 3:0. The manual reserves the high halfword, bits 31:16, and this unit defines nothing there. |
| `PRID_OBSERVED` | 0x2321 | inferred | Public hinv capture of an O2 (R5000 180 MHz): CPU Chip Revision 2.1, FPU Revision 1.0 | Complete PRId word for the O2 capture: the capture prints only the revision byte, and the implementation byte is the manual's, so the word is composed, not read. It is graded inferred. Bits 15:8 are the manual's implementation byte. This is one capture, not a promise for every part. |
| `PRID_REV_MASK` | 0xff | established | NEC VR5000/VR5000A 64-/32-bit Microprocessor User's Manual, U11761EJ6V0UM00, sixth edition, April 2001, CP0 PRId description | Mask for the revision byte of PRId, bits 7:0. |
| `PRIMARY_CACHE_BYTES` | 0x8000 | established | NEC VR5000/VR5000A user's manual, U11761EJ6V0UM00, sixth edition; MIPS R5000 overview | Size of each primary cache, instruction and data. The manual and the overview agree. |
| `PRIMARY_LINE_BYTES` | 0x20 | established | NEC VR5000/VR5000A user's manual, U11761EJ6V0UM00, sixth edition; MIPS R5000 overview | Line size of each primary cache. |
| `PRIMARY_SETS` | 0x200 | established | Derived from the primary cache size, ways and line size | Sets per primary cache: 32768 bytes divided by two ways and 32-byte lines. |
| `PRIMARY_WAYS` | 0x2 | established | NEC VR5000/VR5000A user's manual, U11761EJ6V0UM00, sixth edition; MIPS R5000 overview | Associativity of each primary cache. |
| `RESET_VECTOR` | 0xffffffffbfc00000 | established | NEC VR5000/VR5000A 64-/32-bit Microprocessor User's Manual, U11761EJ6V0UM00, sixth edition, April 2001, reset description (pages 161-163) | Cold reset address. It is unmapped and uncached. Soft reset and NMI also enter at this vector. |
| `SECONDARY_LINE_BYTES` | 0x20 | established | NEC VR5000/VR5000A 64-/32-bit Microprocessor User's Manual, U11761EJ6V0UM00, sixth edition, April 2001, Config SB field | Secondary block size: eight words, or 32 bytes, for SB code 1. That is the only SB code the manual defines for this part. |
| `SECONDARY_WAYS` | 0x1 | established | NEC VR5000/VR5000A 64-/32-bit Microprocessor User's Manual, U11761EJ6V0UM00, sixth edition, April 2001, secondary cache description | The secondary cache is direct-mapped. |
| `SYSCLK_MAX_MHZ` | 0x64 | established | MIPS R5000 Microprocessor Technical Backgrounder (undated overview) | Maximum system interface clock the overview gives. The overview describes a 200 MHz core. This is a processor interface limit, not an O2 bus clock. |
| `TLB_ENTRIES` | 0x30 | established | NEC VR5000/VR5000A user's manual, U11761EJ6V0UM00, sixth edition; MIPS R5000 overview | Entries in the joint TLB. Each entry maps an even and an odd page. |
| `USER_ADDR_BITS` | 0x28 | established | NEC VR5000/VR5000A 64-/32-bit Microprocessor User's Manual, U11761EJ6V0UM00, sixth edition, April 2001, address space description | Extended user address width. With extended addressing off, the 32-bit segment view applies. |
| `WARM_STATUS_SET` | 0x500004 | established | NEC VR5000/VR5000A 64-/32-bit Microprocessor User's Manual, U11761EJ6V0UM00, sixth edition, April 2001, reset description (pages 162-163) | Status bits that a soft reset or NMI sets: ERL (bit 2), BEV (bit 22) and SR (bit 20). Those are the only Status bits a warm entry changes. The warm entry ORs this mask into the previous Status value. |
