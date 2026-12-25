<!-- generated from devices/router_sn1/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 9abfb3ce0ffb5b6b7984883edf9d198daa538893b0271212ca917b7bf5d24c79 -->

# SN1 network router: port block, local routing table and remote reset mask (public header positions)

Addresses are port-relative: a port's block starts at the base the header computes from the link number L (1 to 8), ((L+1) & 0xe) << 15 | ((L+1) & 1) << 11. Field positions, entry counts and offsets come from the public Linux v2.5.0 ia64 SN router header, so they are established as header positions, following the convention for the other SN1 units. What a header macro computes is established only as arithmetic; what the hardware does with a table value is not stated by the header and is unknown. No router specification is held, so every reset is unknown. The census of the kernels does not reach the routing tables; their layout here comes from the header alone. The prose is in devices/router/README.md and devices/router_sn1/README.md.

Unit `router_sn1`, macro prefix `ROUTER_SN1`.
Default source: Linux v2.5.0 ia64 SN router header (RR_LOCAL_TABLE0, RR_LOCAL_TABLE, RR_RESET_MASK, RRM_RESETOK, RTABLE_SHFT, RTABLE_MASK, MAX_ROUTER_PORTS, RR_LOCAL_ENTRIES, RR_META_ENTRIES).

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `reset_mask` | 0x18 | rw | 64 |  |  | unknown | established | Linux v2.5.0 ia64 SN router header (RR_LOCAL_TABLE0, RR_LOCAL_TABLE, RR_RESET_MASK, RRM_RESETOK, RTABLE_SHFT, RTABLE_MASK, MAX_ROUTER_PORTS, RR_LOCAL_ENTRIES, RR_META_ENTRIES) |
| `local_table` | 0x200 | rw | 64 | 128 |  | unknown | established | Linux v2.5.0 ia64 SN router header (RR_LOCAL_TABLE0, RR_LOCAL_TABLE, RR_RESET_MASK, RRM_RESETOK, RTABLE_SHFT, RTABLE_MASK, MAX_ROUTER_PORTS, RR_LOCAL_ENTRIES, RR_META_ENTRIES) |

### Register `reset_mask`

Remote reset mask of one port (RR_RESET_MASK, 0x18 from the port base). Bit L minus 1 is the reset-allowed bit for link L (RRM_RESETOK). The header names the bit but not what a reset does with it. The kernel code that reads it is in the router census.

### Register `local_table`

Local routing table of one port: entry x sits at 0x200 plus 8 times x from the port base (RR_LOCAL_TABLE). The header defines eight 3-bit fields, one per link. SGI's router diagnostic requires bits above 11 to read zero (inferred for the silicon), so link4 to link8 are header positions the part does not store. The header gives no meaning for a field value, and the 4-bit stride leaves bits 31 to 63 unnamed. The PROM writes a whole 4-bit value into each field slot, so firmware uses bit 3 of a slot (in the unset marker 0xf) though the header names only three bits. The SHub 1 PROM's table for the same part number names only three slots (devices/router_nl3), so the link1 to link8 reading of the header macro is doubtful. Reset unknown.

Array of 128 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30:28 | `link8` | inferred |  | Linux v2.5.0 ia64 SN router header (RR_LOCAL_TABLE0, RR_LOCAL_TABLE, RR_RESET_MASK, RRM_RESETOK, RTABLE_SHFT, RTABLE_MASK, MAX_ROUTER_PORTS, RR_LOCAL_ENTRIES, RR_META_ENTRIES) | Header position for link 8, bits 30 to 28; above bit 11, which reads zero. |
| 26:24 | `link7` | inferred |  | Linux v2.5.0 ia64 SN router header (RR_LOCAL_TABLE0, RR_LOCAL_TABLE, RR_RESET_MASK, RRM_RESETOK, RTABLE_SHFT, RTABLE_MASK, MAX_ROUTER_PORTS, RR_LOCAL_ENTRIES, RR_META_ENTRIES) | Header position for link 7, bits 26 to 24; above bit 11, which reads zero. |
| 22:20 | `link6` | inferred |  | Linux v2.5.0 ia64 SN router header (RR_LOCAL_TABLE0, RR_LOCAL_TABLE, RR_RESET_MASK, RRM_RESETOK, RTABLE_SHFT, RTABLE_MASK, MAX_ROUTER_PORTS, RR_LOCAL_ENTRIES, RR_META_ENTRIES) | Header position for link 6, bits 22 to 20; above bit 11, which reads zero. |
| 18:16 | `link5` | inferred |  | Linux v2.5.0 ia64 SN router header (RR_LOCAL_TABLE0, RR_LOCAL_TABLE, RR_RESET_MASK, RRM_RESETOK, RTABLE_SHFT, RTABLE_MASK, MAX_ROUTER_PORTS, RR_LOCAL_ENTRIES, RR_META_ENTRIES) | Header position for link 5, bits 18 to 16; above bit 11, which reads zero. |
| 14:12 | `link4` | inferred |  | Linux v2.5.0 ia64 SN router header (RR_LOCAL_TABLE0, RR_LOCAL_TABLE, RR_RESET_MASK, RRM_RESETOK, RTABLE_SHFT, RTABLE_MASK, MAX_ROUTER_PORTS, RR_LOCAL_ENTRIES, RR_META_ENTRIES) | Header position for link 4, bits 14 to 12; above bit 11, which reads zero. |
| 10:8 | `link3` | inferred |  | Linux v2.5.0 ia64 SN router header (RR_LOCAL_TABLE0, RR_LOCAL_TABLE, RR_RESET_MASK, RRM_RESETOK, RTABLE_SHFT, RTABLE_MASK, MAX_ROUTER_PORTS, RR_LOCAL_ENTRIES, RR_META_ENTRIES) | Field for link 3, bits 10 to 8. |
| 6:4 | `link2` | inferred |  | Linux v2.5.0 ia64 SN router header (RR_LOCAL_TABLE0, RR_LOCAL_TABLE, RR_RESET_MASK, RRM_RESETOK, RTABLE_SHFT, RTABLE_MASK, MAX_ROUTER_PORTS, RR_LOCAL_ENTRIES, RR_META_ENTRIES) | Field for link 2, bits 6 to 4. |
| 2:0 | `link1` | inferred |  | Linux v2.5.0 ia64 SN router header (RR_LOCAL_TABLE0, RR_LOCAL_TABLE, RR_RESET_MASK, RRM_RESETOK, RTABLE_SHFT, RTABLE_MASK, MAX_ROUTER_PORTS, RR_LOCAL_ENTRIES, RR_META_ENTRIES) | Field for link 1, bits 2 to 0 (RTABLE_SHFT for L=1). |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `LOCAL_ENTRIES` | 0x80 | established | Linux v2.5.0 ia64 SN router header (RR_LOCAL_TABLE0, RR_LOCAL_TABLE, RR_RESET_MASK, RRM_RESETOK, RTABLE_SHFT, RTABLE_MASK, MAX_ROUTER_PORTS, RR_LOCAL_ENTRIES, RR_META_ENTRIES) | Entries in one port's local routing table, from RR_LOCAL_ENTRIES. |
| `MAX_PORTS` | 0x8 | established | Linux v2.5.0 ia64 SN router header (RR_LOCAL_TABLE0, RR_LOCAL_TABLE, RR_RESET_MASK, RRM_RESETOK, RTABLE_SHFT, RTABLE_MASK, MAX_ROUTER_PORTS, RR_LOCAL_ENTRIES, RR_META_ENTRIES) | Ports on one router, from MAX_ROUTER_PORTS. Port and link numbers run from 1 to 8. |
| `META_ENTRIES` | 0x10 | established | Linux v2.5.0 ia64 SN router header (RR_LOCAL_TABLE0, RR_LOCAL_TABLE, RR_RESET_MASK, RRM_RESETOK, RTABLE_SHFT, RTABLE_MASK, MAX_ROUTER_PORTS, RR_LOCAL_ENTRIES, RR_META_ENTRIES) | Entries in the meta routing table, from RR_META_ENTRIES. The header names no offset under the meta name; its global table macro sits at 0x100 from the port base and the PROM writes 16 words there, so they are inferred to be the same table. |
| `RTABLE_FIELD_BITS` | 0x3 | established | Linux v2.5.0 ia64 SN router header (RR_LOCAL_TABLE0, RR_LOCAL_TABLE, RR_RESET_MASK, RRM_RESETOK, RTABLE_SHFT, RTABLE_MASK, MAX_ROUTER_PORTS, RR_LOCAL_ENTRIES, RR_META_ENTRIES) | Width of one routing-table field, from RTABLE_MASK (0x7). The PROM writes whole 4-bit values (0xf marks an unset entry), which a 3-bit field cannot hold. A local entry reads back bits 11:0 and a global entry bits 3:0 by SGI's router diagnostic (inferred for the silicon). |
| `RTABLE_FIELD_STRIDE_BITS` | 0x4 | established | Linux v2.5.0 ia64 SN router header (RR_LOCAL_TABLE0, RR_LOCAL_TABLE, RR_RESET_MASK, RRM_RESETOK, RTABLE_SHFT, RTABLE_MASK, MAX_ROUTER_PORTS, RR_LOCAL_ENTRIES, RR_META_ENTRIES) | Bit distance between successive routing-table fields, from RTABLE_SHFT (4 times L minus 1). |
