<!-- generated from devices/r10000_diagnostic/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 831e333703eee898cca34e297b4c40c4e9db3a9b04a56dd23babd7d042c2045e -->

# R10000 family CP0 Diagnostic register (branch diagnostic): field positions

Constants for the CP0 register 22 Diagnostic register of the MIPS R10000 family, as the NEC VR10000 and VR12000 manual lays it out: the branch-table operation and index fields, the branch state and mode fields, the branch return cache disable, the R12000 global-history and branch-target-cache bits. The R14000 and R16000 layouts are not in any cited manual; the R12000 layout is applied to them as an inferred assumption, stated in devices/r10000_diagnostic/README.md.

Unit `r10000_diagnostic`, macro prefix `R10KDIAG`.
Default source: NEC VR10000 Series 64-/32-bit Microprocessor User's Manual, U10278EJ4V0UM00, fourth edition.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `BPIDX_R10K_MASK` | 0xff8 | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed pages 235-236 | Mask for the R10000 branch-table index, bits 11:3 of the Diagnostic register (BPIdx). The manual gives the index as the virtual address bits 11:3. |
| `BPIDX_R12K_MASK` | 0x3ff8 | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed pages 235-237 | Mask for the R12000 branch-table index, bits 13:3 of the Diagnostic register (BPIdx), widened from the R10000 field. |
| `BPMODE_MASK` | 0x30000 | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed pages 235-236 | Mask for the two-bit branch mode field, bits 17:16 of the Diagnostic register (BPMode). Read-write, reset to 00. |
| `BPOP_MASK` | 0x3 | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed pages 235-236 | Mask for the two-bit branch-table operation field, bits 1:0 of the Diagnostic register (BPOp). Whether it is writable is unresolved in the manual; see the Access conflict section of devices/r10000_diagnostic/README.md. |
| `BPSTATE_MASK` | 0xc000 | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed pages 235-236 | Mask for the two-bit branch state field, bits 15:14 of the Diagnostic register (BPState). Read and written through the branch-table operation. |
| `DBRC_BIT` | 0x16 | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed pages 235-236 | Bit 22 of the Diagnostic register, DBRC: set disables the branch return cache. |
| `DBRC_MASK` | 0x400000 | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed pages 235-236 | Mask for bit 22, the branch return cache disable. |
| `R12K_BTAC_DIS_BIT` | 0x1b | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed pages 235-237 | R12000 only: bit 27 of the Diagnostic register disables the branch target address cache. The Linux header names it R10K_DIAG_D_BTAC. |
| `R12K_BTAC_DIS_MASK` | 0x8000000 | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed pages 235-237 | Mask for bit 27, the R12000 branch target address cache disable. |
| `R12K_GHIST_ALL_BIT` | 0x1a | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed pages 235-237 | R12000 only: bit 26 of the Diagnostic register selects all eight global-history bits. The Linux header names it R10K_DIAG_E_GHIST. |
| `R12K_GHIST_COUNT_MASK` | 0x3800000 | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed pages 235-237 | R12000 only: bits 25:23 give the global-history count when bit 26 is clear. |
