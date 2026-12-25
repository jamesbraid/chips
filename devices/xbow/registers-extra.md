<!-- generated from devices/xbow/registers-extra.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 1d4c425c4d09c27168a03a32438aa8c852e1792e515bfcec17b8eda23514c755 -->

# Xbow registers outside the census

Unit `xbow_extra`, macro prefix `XBOW`.
Default source: shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `perf_a` | 0x60 | rw | 32 |  |  | unknown | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran |
| `perf_b` | 0x68 | rw | 32 |  |  | unknown | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran |
| `link_f_arb_upper` | 0x2d8 | rw | 32 |  |  | unknown | inferred | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran |

### Register `perf_a`

### Register `perf_b`

### Register `link_f_arb_upper`

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `FENCE_LINK_8` | 0x80 | inferred | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | offsets 0x80 to 0xb8 step 8 are the reset fences for links 8 to F; xbow.h carries the same slots as XBOW_RESERVED_* with write sites [E] |
| `FENCE_LINK_9` | 0x88 | inferred | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | as above |
| `FENCE_LINK_A` | 0x90 | inferred | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | as above |
| `FENCE_LINK_B` | 0x98 | inferred | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | as above |
| `FENCE_LINK_C` | 0xa0 | inferred | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | as above |
| `FENCE_LINK_D` | 0xa8 | inferred | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | as above |
| `FENCE_LINK_E` | 0xb0 | inferred | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | as above |
| `FENCE_LINK_F` | 0xb8 | inferred | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | as above |
| `FENCE_WIDGET_0` | 0x78 | inferred | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | read value 0xf7 observed on one Octane2 after its PROM ran, as were the other fences (0xf7 at links 8 and F, 0xff at links 9 to E); role inferred; reset value inferred 0xff from the XBridge specification, not read |
| `FLUSH_LINK_8` | 0x100 | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | offset and read-only access from the specification; width 4 byte(s) [I] |
| `FLUSH_LINK_9` | 0x140 | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | offset and read-only access from the specification; width 4 byte(s) [I] |
| `FLUSH_LINK_A` | 0x180 | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | offset and read-only access from the specification; width 4 byte(s) [I] |
| `FLUSH_LINK_B` | 0x1c0 | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | offset and read-only access from the specification; width 4 byte(s) [I] |
| `FLUSH_LINK_C` | 0x200 | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | offset and read-only access from the specification; width 4 byte(s) [I] |
| `FLUSH_LINK_D` | 0x240 | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | offset and read-only access from the specification; width 4 byte(s) [I] |
| `FLUSH_LINK_E` | 0x280 | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | offset and read-only access from the specification; width 4 byte(s) [I] |
| `FLUSH_LINK_F` | 0x2c0 | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | offset and read-only access from the specification; width 4 byte(s) [I] |
| `ID_MFR_MASK` | 0xffe | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | manufacturer field, bits 11:1 |
| `ID_PART_MASK` | 0xffff000 | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | part field, bits 27:12 |
| `ID_REV_MASK` | 0xf0000000 | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | revision field, bits 31:28 |
| `PART_PXBOW` | 0xd100 | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | part value in the same three sources; "the crossbar face of the PIC" is [I] |
| `PART_XBOW` | 0x0 | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | Crossbow; manufacturer 0 |
| `PART_XXBOW` | 0xd000 | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | part value in the shipped crossbar header, the public Linux crossbar probe file and OpenBSD; "the crossbar of the Xbridge" is [I] (Linux comment only) |
| `PERF_A_B_19_0` | 0xfffff | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | count field |
| `PERF_A_B_22_20` | 0x700000 | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | link select field |
| `PERF_B_B_19_0` | 0xfffff | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | count field |
| `PERF_B_B_22_20` | 0x700000 | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | link select field |
| `PROM_CROSSBAR_LOCK_BIT` | 0x2 | inferred | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | bit 1 of the link F arbitration-upper word, the crossbar lock the stock PROM takes on every revision; the PROM uses it as a lock, not as bandwidth |
| `RESOURCE_LOCK` | 0xc0 | inferred | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | read value 0 measured on one Octane2 after the PROM ran; acquire and release behaviour [I]; reset value [U] |
| `RESOURCE_LOCK_CLEAR` | 0xc8 | inferred | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | lock clear, as above |
| `REV_CODE_1` | 0x1 | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | header name 1.0 |
| `REV_CODE_2` | 0x2 | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | header name 1.1; no name-table entry in the kernel object. Origin 300 and Fuel captures print revision 2 beside part 0xd000 [E] |
| `REV_CODE_3` | 0x3 | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | header name 1.2. Origin 350 captures print "XBOW Rev 3" [E]; which part that unit reports is [I] (captures do not print it) |
| `REV_CODE_4` | 0x4 | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | header name 1.3 |
| `REV_CODE_5` | 0x5 | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | header name 2.0; the Octane2 PROM labels it 1.4 |
| `XB_ARB_RELOAD_RESET` | 0x2 | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | arbitration reload, bits 5:0, 1.28 us per tick; spec p. 88 |
| `XB_FENCE_RESET` | 0xff | inferred | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | reset fence default: all masks enabled; only source is XBridge spec rev 0.5 p. 57 (Crossbow 2.0 lineage); not read back before PROM writes |
| `XB_INT_UPPER_RESET` | 0x80000 | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | interrupt destination upper: target 8 in 19:16, bit 19 always 1, vector and address 0; spec p. 87 |
| `XB_INT_UPPER_VARIABLE_MASK` | 0xff07ffff | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | writable bits of interrupt destination upper (bit 19 fixed at 1, bits 23:20 reserved); spec p. 87 |
| `XB_LINK_CTRL_CREDIT_RESET` | 0x2 | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | link control widget credit field, bits 22:18; spec p. 78 |
| `XB_LLP_CTRL_RESET` | 0x3ff1810 | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | LLP control: retry 0x3ff in 25:16, null time-out 0x06 in 15:10, burst 0x010 in 9:0; spec pp. 90 and 91 |
| `XB_NIC_RESET` | 0x2 | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | NIC register: data-valid 1, everything else 0; spec p. 92. The one-wire controller is non-functional (spec p. 93) |
| `XB_PKT_TO_RESET` | 0xfffff | established | shipped kernel counter routines; Crossbow ASIC specification rev 12.0 register map; shipped crossbar driver tables; one measurement on an Octane2 after its PROM ran | packet time-out, bits 19:0, 1.28 us per tick; Crossbow ASIC Specification rev 12.0 p. 88 (the table; the prose gives six digits, which cannot fit) |
