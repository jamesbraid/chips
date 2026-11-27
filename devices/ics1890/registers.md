<!-- generated from devices/ics1890/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 52545871a4e54a1aca0f24f7514741921bd377cec31fddd0bdc8372addafab54 -->

# ICS1890 10Base-T/100Base-TX PHYceiver, MII management registers (Octane base I/O)

The MII management registers of the ICS1890 Integrated PHYceiver, the Ethernet transceiver on the Octane and Octane2 base I/O board. The IOC3 Ethernet controller reaches the part through its MII port. Only the registers and bits the ICS1890 revision G datasheet describes here are transcribed: the identifier registers 2 and 3, and bits of the extended control register 16. Offsets are MII register numbers, one per 16-bit register. Grades say how each item was derived from the datasheet; none of it was measured on a board. Reset values are the datasheet's default column.

Unit `ics1890`, macro prefix `ICS1890`.
Default source: ICS1890 revision G datasheet.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| mii | register index | MII management registers, addressed by register number through the controller's MII port. |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `physid1` | 0x2 | rw | 16 |  | mii | 0x15 (ICS1890 revision G datasheet, PHY identifier register (register 2), PDF p. 23 (printed p. 23)) | established | ICS1890 revision G datasheet, PHY identifier register (register 2), PDF p. 23 (printed p. 23) |
| `physid2` | 0x3 | rw | 16 |  | mii | 0xf423 (ICS1890 revision G datasheet, PHY identifier register (register 3), PDF p. 24 (printed p. 24)) | established | ICS1890 revision G datasheet, PHY identifier register (register 3), PDF p. 24 (printed p. 24) |
| `extended_control` | 0x10 | rw | 16 |  | mii | unknown | established | ICS1890 revision G datasheet, extended control register (register 16), PDF p. 29 (printed p. 29) |

### Register `physid1`

PHY identifier, first word: the low 16 bits of the 24-bit OUI. The part resets to the Integrated Circuit Systems OUI. Writes take effect only after the command override bit of register 16 is set, so each write needs that bit set first.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `oui_bits_3_18` | established |  | ICS1890 revision G datasheet, PDF p. 23 (printed p. 23) | OUI bits 3 to 18, in the order the datasheet's bit map gives them. The datasheet shows the full OUI as octets 00 A0 BE. |

### Register `physid2`

PHY identifier, second word: OUI bits 19 to 24, the model number and the revision number. Reset value is the ICS1890 identity. Writes need the command override bit of register 16, as for register 2.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:10 | `oui_bits_19_24` | established |  | ICS1890 revision G datasheet, PDF p. 24 (printed p. 24) | OUI bits 19 to 24. Bit 19 of the OUI is bit 15 of the register. |
| 9:4 | `model_number` | established | model_number (ics1889=1, ics1890=2) | ICS1890 revision G datasheet, PDF p. 24 (printed p. 24) | Manufacturer's model number. Value 2 is the ICS1890 and value 1 is the ICS1889, a different part. |
| 3:0 | `revision_number` | established | revision_number (ics_internal_release=0, first_alpha_customer_samples=1, first_general_release=2, ics1890_j_release_and_above=3) | ICS1890 revision G datasheet, PDF p. 24 (printed p. 24) | Revision number, incremented on each significant silicon revision. |

### Register `extended_control`

Extended control. Pre-programs the part; reset loads the defaults from the datasheet's table. Only the bits below are transcribed here. Other bits (for example the stream cipher and scrambler controls) are in the datasheet's full table and are not part of this unit yet, so the reset value of the whole register is unknown here.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `command_override` | established |  | ICS1890 revision G datasheet, PDF p. 29 (printed p. 29) | Command override. Set to one, it lets the next write to any command-writeable bit in any register take effect. Any later write to any register clears it, so each command-writeable write needs the bit set again. |
| 10:6 | `phy_address` | established |  | ICS1890 revision G datasheet, PDF p. 29 (printed p. 29) | Read only: the five-bit MII address of the part (0 to 31). The LED pin connections set it. A write is ignored. |
| 4 | `reserved_for_ics_4` | established |  | ICS1890 revision G datasheet, PDF p. 29 (printed p. 29), reserved bits note | Reserved for ICS use. Read value unspecified: the datasheet says it may be zero or one. Write zero; writing one may stop the part operating correctly. |

## Enums

### Enum `model_number`

| Label | Value | Grade | Source |
|---|---|---|---|
| `ics1889` | 1 | established | ICS1890 revision G datasheet |
| `ics1890` | 2 | established | ICS1890 revision G datasheet |

### Enum `revision_number`

| Label | Value | Grade | Source |
|---|---|---|---|
| `ics_internal_release` | 0 | established | ICS1890 revision G datasheet |
| `first_alpha_customer_samples` | 1 | established | ICS1890 revision G datasheet |
| `first_general_release` | 2 | established | ICS1890 revision G datasheet |
| `ics1890_j_release_and_above` | 3 | established | ICS1890 revision G datasheet |
