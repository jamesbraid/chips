<!-- generated from devices/r10000_config/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 b6538ff0193695b9a1e49a7d0e39830351333c3d2f2b426a7b4b09480b99828c -->

# R10000 family CP0 Config register field positions and hardwired primary-cache codes

Constants for the CP0 Config register as the NEC VR10000 and VR12000 user's manual lays it out: the field positions for the boot-loaded clock, endian, reset-mode and secondary-cache fields, the R12000 delayed-speculative-dirty bit, the hardwired primary-cache size codes, and the bits that a reset loads from the mode word. The secondary-cache size and line fields are in the r10000_identity unit. This unit holds constants only; the reset and write rules are in devices/r10000_config/README.md and what is unknown for the R14000 is in devices/r14000/README.md. Grades: established means the processor manual states it for the R10000 and R12000 columns it names; the R14000 is not checked against a processor manual, so its use there is inferred in the page.

Unit `r10000_config`, macro prefix `R10KCFG`.
Default source: NEC VR10000 Series 64-/32-bit Microprocessor User's Manual, U10278EJ4V0UM00, fourth edition.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `BE_BIT` | 0xf | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed pages 181 and 230 | Config bit 15, MemEnd. Set selects big-endian memory and device byte lanes; clear selects little-endian. |
| `BE_MASK` | 0x8000 | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed pages 181 and 230 | Mask for Config bit 15, MemEnd. |
| `CACHE_32K_CODE` | 0x3 | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed page 230, Table 11-15 | Binary 011 in the DC and IC fields: the primary caches are hardwired to 32 Kbytes. The manual gives this code for both fields. |
| `DC_MASK` | 0x1c000000 | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed page 230, Table 11-15 and Figure 11-16 | Mask for the three-bit DC field, bits 28:26 of Config. |
| `DC_SHIFT` | 0x1a | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed page 230, Table 11-15 and Figure 11-16 | Lowest bit of the three-bit DC field, bits 28:26, the primary data cache size. The field is hardwired, not loaded from the mode word. |
| `DSD_BIT` | 0x18 | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed pages 182 and 230 | Config bit 24. On the R10000 it is reserved and reads zero. On the R12000 it is the delayed speculative dirty (DSD) mode bit, read-only and settable only at boot. The R14000 state is unknown. |
| `DSD_MASK` | 0x1000000 | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed pages 182 and 230 | Mask for Config bit 24, the R12000 DSD bit. |
| `EC_MASK` | 0x1e00 | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed page 230, Table 11-15 | Mask for the four-bit EC field, bits 12:9 of Config. |
| `EC_SHIFT` | 0x9 | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed page 230, Table 11-15 | Lowest bit of the four-bit EC field, bits 12:9, SysClkDiv. Its value comes from the mode word at reset. |
| `IC_MASK` | 0xe0000000 | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed page 230, Table 11-15 and Figure 11-16 | Mask for the three-bit IC field, bits 31:29 of Config. |
| `IC_SHIFT` | 0x1d | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed page 230, Table 11-15 and Figure 11-16 | Lowest bit of the three-bit IC field, bits 31:29, the primary instruction cache size. The field is hardwired, not loaded from the mode word. |
| `MODE_BITS_MASK` | 0x1ffffff | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed pages 180 and 230 | Bits 24:0 of Config. A power-on or cold reset loads them from the mode bits, and the rest of the register is not loaded this way. |
| `PM_MASK` | 0x180 | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed page 230, Table 11-15 | Mask for the two-bit PM field, bits 8:7 of Config. |
| `PM_SHIFT` | 0x7 | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed page 230, Table 11-15 | Lowest bit of the two-bit PM field, bits 8:7, PrcReqMax. The R10000 and R12000 columns both name it. |
| `SC_MASK` | 0x380000 | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed page 230, Table 11-15 | Mask for the three-bit SC field, bits 21:19 of Config. |
| `SC_SHIFT` | 0x13 | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed page 230, Table 11-15 | Lowest bit of the three-bit SC field, bits 21:19, SCClkDiv. Its value comes from the mode word at reset. |
| `SK_BIT` | 0xe | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed page 230, Table 11-15 | Config bit 14, SCCorEn, the secondary-cache correction enable. |
| `SK_MASK` | 0x4000 | established | NEC VR10000 Series user's manual, U10278EJ4V0UM00, fourth edition, printed page 230, Table 11-15 | Mask for Config bit 14, SCCorEn. |
