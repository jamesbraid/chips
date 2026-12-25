<!-- generated from devices/r10000_fpu/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 0eb8df2d49de84f3256f34ac030b2591ff1ffce3fe3694c30515373b78198591 -->

# R10000 family floating-point control register (FCSR) fields

Constants for the floating-point control register (FCSR, the NEC manual's FSR, control register 31) of the MIPS R10000 family: the flush-to-zero FS bit, the Cause, Enable and Flag fields, the rounding mode and the unimplemented bits. The rules that set Cause E, and the denormal and conversion rules, are in devices/r10000_fpu/README.md. Grades: established means the processor manual states it; inferred means a reasoned reading of the manual; unknown items are listed in the page.

Unit `r10000_fpu`, macro prefix `R10K`.
Default source: NEC VR10000 user's manual, U10278EJ4V0UM00.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `FCSR_CAUSE_E_BIT` | 0x11 | established | NEC VR10000 user's manual, U10278EJ4V0UM00, printed page 283 | Bit 17 of the floating-point control register, the Cause E bit for an unimplemented operation. The Cause field is bits 17:12, and E is its first listed bit. E has no enable bit and is always enabled. |
| `FCSR_CAUSE_E_MASK` | 0x20000 | established | NEC VR10000 user's manual, U10278EJ4V0UM00, printed page 283 | Mask for the Cause E bit, bit 17 of the floating-point control register. |
| `FCSR_CAUSE_MASK` | 0x3f000 | established | NEC VR10000 user's manual, U10278EJ4V0UM, printed pages 282-283, Figure 12-7 | Mask for the Cause field, bits 17:12, in order E, V, Z, O, U, I from bit 17. |
| `FCSR_ENABLE_MASK` | 0xf80 | established | NEC VR10000 user's manual, U10278EJ4V0UM, printed pages 282-283, Figure 12-7 | Mask for the Enable field, bits 11:7 (V, Z, O, U, I). E has no enable bit. |
| `FCSR_FLAG_MASK` | 0x7c | established | NEC VR10000 user's manual, U10278EJ4V0UM, printed pages 282-283, Figure 12-7 | Mask for the sticky Flag field, bits 6:2 (V, Z, O, U, I). |
| `FCSR_FS_BIT` | 0x18 | established | NEC VR10000 user's manual, U10278EJ4V0UM, printed pages 282-283, Figure 12-7 | Bit 24 of the floating-point control register, FS (flush to zero). Clear: a denormalized result raises Unimplemented Operation. Set: it is replaced with zero and nothing is flagged. |
| `FCSR_FS_MASK` | 0x1000000 | established | NEC VR10000 user's manual, U10278EJ4V0UM, printed pages 282-283, Figure 12-7 | Mask for the FS bit, bit 24. |
| `FCSR_RM_MASK` | 0x3 | established | NEC VR10000 user's manual, U10278EJ4V0UM, printed pages 282-283, Figure 12-7 | Mask for the rounding mode, bits 1:0: 0 nearest, 1 toward zero, 2 toward plus infinity, 3 toward minus infinity. |
| `FCSR_UNIMPL_MASK` | 0x7c0000 | established | NEC VR10000 user's manual, U10278EJ4V0UM, printed pages 282-283, Figure 12-7 | Mask for the unimplemented bits 22:18, which must be written as zero. |
