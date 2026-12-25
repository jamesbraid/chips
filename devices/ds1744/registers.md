<!-- generated from devices/ds1744/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 df8e135137d1fb0c4ac31151bbb2af9563dd246859ee806c8a3e0c014e5f28b5 -->

# Dallas DS1744 nonvolatile timekeeping SRAM (32 KiB, byte-wide, with clock)

The 32 KiB battery-backed SRAM with a clock in its top eight bytes. The register contract here covers what the sources state: the clock bytes at the top of the address range and the remaining bytes as RAM. Grades say how each item was derived: established means the manufacturer specification as the source records it, inferred means arithmetic on an established fact. The clock byte order and bit meanings are in Table 2 of the datasheet (page 6) and transcribed in the device README; the reset state and the RAM layout are not stated by the sources and are not listed.

Unit `ds1744`, macro prefix `DS1744`.
Default source: Analog Devices/Maxim DS1744 nonvolatile timekeeping SRAM datasheet, document 19-5502, revision 6/13.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| chip1744 | byte | The whole 32 KiB chip. Fifteen address inputs select a byte, so offsets run from 0x0000 to 0x7fff. |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `ram` | 0x0 | rw | 8 | 32760 | chip1744 | unknown | inferred | Arithmetic on the clock placement below: the clock occupies the top eight bytes, so the rest of the range is read as RAM |
| `clock` | 0x7ff8 | rw | 8 | 8 | chip1744 | unknown | established | Analog Devices/Maxim DS1744 datasheet, document 19-5502 revision 6/13, description of the clock placement (the clock occupies the top eight bytes of the array) |

### Register `ram`

Battery-backed RAM below the clock bytes. The sources give no layout inside it. The 32,760 is inferred from the clock placement, not stated by a source.

Array of 32760 registers, stride 1.

### Register `clock`

The eight clock and calendar bytes at the top of the chip. Table 2 (page 6) gives their order and bit meanings, which the device README transcribes; this entry names each byte by position only.

Array of 8 registers, stride 1.
