<!-- generated from devices/at29c040a/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 be7be5a3c9355542789633e66f32117def2bd5749b10b080c819738e292bca4a -->

# Atmel AT29C040A 4-megabit 5-volt flash (512K x 8, 256-byte sectors): command cycles, product identification, polling and timing (O2 system ROM)

The AT29C040A is a byte-wide parallel flash with no register file: its control surface is a set of unlock cycles written to two array addresses, one byte-load program cycle that erases and programs a 256-byte sector, a software product identification mode that overlays the identity bytes on the array, and two read-only status bits that report a running program cycle. This unit holds those as four byte spaces. The array space is the 19-bit address of the part, the command space is the 15-bit address (A14 to A0) that the unlock cycles decode, the id space is the array address seen while product identification mode is on, and the poll space is any address read during a program cycle. Grades: established means the Atmel data sheet states the value on the cited page; inferred means arithmetic on a stated value or the shipped IRIX O2 kernel's use of the part; unknown means no source read states it. The O2 flash controller bit and the flash window in the CPU's ROM region are in the MACE ISA unit, not here. Chip erase is an optional six-byte command whose sequence the data sheet defers to an application note that is not held, so no chip erase command is recorded.

Unit `at29c040a`, macro prefix `AT29C040A`.
Default source: Atmel AT29C040A 4-megabit (512K x 8) 5-volt Only 256-Byte Sector Flash Memory datasheet, revision 0333I-FLASH-05/02.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| array | byte | The 524,288-byte flash array, address pins A0 to A18 (datasheet pages 1 and 2). |
| command | byte | The 15-bit address A14 to A0 that the unlock and command cycles decode (the algorithm flow charts give the address format as A14 to A0, datasheet pages 10 and 12). Address bits A15 to A18 of a command cycle are not stated by the data sheet to matter. |
| id | byte | The array address seen while software product identification mode is on: A0 selects the manufacturer or the device code, and two further locations report the boot block lockout state (datasheet pages 4, 5 and 12). Which of the other addresses repeat the identity is not stated. |
| poll | byte | A read during a program cycle. DATA polling reads the address of the last byte loaded; toggle bit polling reads any one fixed address (datasheet pages 3 and 11). |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `cmd_2aaa` | 0x2aaa | w | 8 |  | command | unknown | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, pages 10 and 12 |
| `cmd_5555` | 0x5555 | w | 8 |  | command | unknown | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, pages 10 and 12 (software data protection, product identification and boot block lockout algorithms) |
| `manufacturer_code` | 0x0 | r | 8 |  | id | 0x1f (Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 5 (operating modes table, note 4: Manufacturer Code 1F) and page 12 (note 5)) | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, pages 3, 5 and 12 |
| `device_code` | 0x1 | r | 8 |  | id | 0xa4 (Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 5 (operating modes table, note 4: Device Code A4) and page 12 (note 5)) | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, pages 3, 5 and 12 |
| `boot_lock_lower` | 0x2 | r | 8 |  | id | unknown | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 4 |
| `boot_lock_upper` | 0x7fff2 | r | 8 |  | id | unknown | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 4 |
| `poll` | 0x0 | r | 8 |  | poll | unknown | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, pages 3 and 11 |

### Register `cmd_2aaa`

The second and fifth cycle address of every software command, A14 to A0 = 2aaa, always written 0x55.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established |  | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, pages 10 and 12 | Always 0x55 in the published sequences. |

### Register `cmd_5555`

The first, third, fourth and sixth cycle address of every software command, A14 to A0 = 5555. The cycle's data byte is the command. Each sequence starts with 0xaa here, then 0x55 to address 0x2aaa, then the third-cycle byte here. Enable software data protection is aa 55 a0 followed by a sector load; disable is aa 55 80 aa 55 20 followed by a sector load; product identification entry is aa 55 90 and exit is aa 55 f0; boot block lockout is aa 55 80 aa 55 40, then data 00 at address 0x00000 (lower block) or ff to address 0x7ffff (upper block), then 10 ms. All software program commands obey the sector program timing (datasheet page 3).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `data` | established | command_byte (sdp_disable=32, boot_lockout=64, erase_prefix=128, id_enter=144, sdp_enable=160, unlock=170, id_exit=240) | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, pages 10 and 12 | The command byte written in a command cycle. |

### Register `manufacturer_code`

Manufacturer code read at address 0x00000 (A0 low, other address pins low) in product identification mode: 0x1f, Atmel. The same code is read in the hardware mode, which needs A9 at 12 V. Software entry is the 0x5555 and 0x2aaa unlock followed by 0x90 and a 10 ms wait, exit is 0xf0 and a 10 ms wait. The device does not stay in identification mode if powered down (page 12).

### Register `device_code`

Device code read at address 0x00001 (A0 high) in product identification mode: 0xa4. Software can use it to select the sector size for program operations.

### Register `boot_lock_lower`

Lockout state of the lower boot block (the first 16 KiB), read from address 0x00002 in product identification mode: 0xfe means the block can be programmed, 0xff means lockout is active. The state a part ships in is not stated.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `state` | established | boot_lock_state (programmable=254, locked=255) | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 4 | Lower boot block lockout state. |

### Register `boot_lock_upper`

Lockout state of the upper boot block (the last 16 KiB), read from address 0x7fff2 in product identification mode: 0xfe programmable, 0xff locked.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `state` | established | boot_lock_state (programmable=254, locked=255) | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 4 | Upper boot block lockout state. |

### Register `poll`

What a read returns while a program cycle runs. I/O7 reads back complemented at the last byte loaded (DATA polling), true data once the cycle ends; I/O6 toggles between one and zero on successive reads of a fixed address until the cycle completes (toggle bit). Polling may begin at any time during the cycle. A software-protected write without the unlock prefix starts the write timers without changing the array, so it also polls. During a cycle every read is a poll, and the level of the first and last toggle is not fixed. The address is an array address, not a register offset.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7 | `io7_data_poll` | established |  | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 3 | DATA polling: the complement of bit 7 of the last loaded byte while the cycle runs, true data once it completes. |
| 6 | `io6_toggle` | established |  | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, pages 3 and 11 | Toggle bit: successive reads of one address alternate between one and zero until the cycle completes. The first and last level vary. |

## Enums

### Enum `boot_lock_state`

Boot block lockout detection read from a product identification location (datasheet page 4).

| Label | Value | Grade | Source |
|---|---|---|---|
| `programmable` | 254 | established | Atmel AT29C040A 4-megabit (512K x 8) 5-volt Only 256-Byte Sector Flash Memory datasheet, revision 0333I-FLASH-05/02 |
| `locked` | 255 | established | Atmel AT29C040A 4-megabit (512K x 8) 5-volt Only 256-Byte Sector Flash Memory datasheet, revision 0333I-FLASH-05/02 |

### Enum `command_byte`

Data bytes written to the command address 0x5555 in the software command sequences. The unlock sequences use cycle 1 = 0xaa to address 0x5555, cycle 2 = 0x55 to address 0x2aaa and then the third and later cycles below (datasheet pages 10 and 12).

| Label | Value | Grade | Source |
|---|---|---|---|
| `sdp_disable` | 32 | established | Atmel AT29C040A 4-megabit (512K x 8) 5-volt Only 256-Byte Sector Flash Memory datasheet, revision 0333I-FLASH-05/02 |
| `boot_lockout` | 64 | established | Atmel AT29C040A 4-megabit (512K x 8) 5-volt Only 256-Byte Sector Flash Memory datasheet, revision 0333I-FLASH-05/02 |
| `erase_prefix` | 128 | established | Atmel AT29C040A 4-megabit (512K x 8) 5-volt Only 256-Byte Sector Flash Memory datasheet, revision 0333I-FLASH-05/02 |
| `id_enter` | 144 | established | Atmel AT29C040A 4-megabit (512K x 8) 5-volt Only 256-Byte Sector Flash Memory datasheet, revision 0333I-FLASH-05/02 |
| `sdp_enable` | 160 | established | Atmel AT29C040A 4-megabit (512K x 8) 5-volt Only 256-Byte Sector Flash Memory datasheet, revision 0333I-FLASH-05/02 |
| `unlock` | 170 | established | Atmel AT29C040A 4-megabit (512K x 8) 5-volt Only 256-Byte Sector Flash Memory datasheet, revision 0333I-FLASH-05/02 |
| `id_exit` | 240 | established | Atmel AT29C040A 4-megabit (512K x 8) 5-volt Only 256-Byte Sector Flash Memory datasheet, revision 0333I-FLASH-05/02 |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `ADDRESS_BITS` | 0x13 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 1 (A0 to A18) | Address pins. |
| `ARRAY_BYTES` | 0x80000 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 1 (524,288 words by 8 bits) | Flash array size, 512 KiB. |
| `BOOT_BLOCK_BYTES` | 0x4000 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 4 | Size of each of the two boot blocks, 16 KiB, each with its own programming lockout. |
| `BOOT_BLOCK_LOWER_BASE` | 0x0 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 4 (first 16K bytes of memory) | Start of the lower boot block. |
| `BOOT_BLOCK_UPPER_BASE` | 0x7c000 | inferred | arithmetic on the data sheet's last 16K bytes of a 512 KiB array (page 4) | Start of the upper boot block. |
| `CMD_ADDR_FIRST` | 0x5555 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, pages 10 and 12 | Address of the first, third, fourth and sixth command cycles. |
| `CMD_ADDR_MASK` | 0x7fff | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, pages 10 and 12 (address format A14 to A0) | Address bits the command cycles are given in. |
| `CMD_ADDR_SECOND` | 0x2aaa | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, pages 10 and 12 | Address of the second and fifth command cycles. |
| `CMD_UNLOCK_FIRST` | 0xaa | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, pages 10 and 12 | Data of the first command cycle (and the fourth in two-prefix sequences). |
| `CMD_UNLOCK_SECOND` | 0x55 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, pages 10 and 12 | Data of the second command cycle (and the fifth in two-prefix sequences). |
| `DEVICE_CODE` | 0xa4 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 5 (note 4) | Device code of the AT29C040A. |
| `ENDURANCE_TYP_CYCLES` | 0x2710 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, pages 1 and 2 | Typical endurance: a sector can be written in excess of this many times. |
| `HW_ID_VH_MV` | 0x2ee0 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 5 (note 3: VH 12.0 V +/- 0.5 V) | Voltage on A9 that selects the hardware product identification mode; an external programmer uses it. |
| `LOCKOUT_LOWER_ADDR` | 0x0 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 12 (note 2) | Address written with data 0x00 after the lockout command to lock the lower boot block. |
| `LOCKOUT_LOWER_DATA` | 0x0 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 12 | Data written to the lower boot block address to lock it. |
| `LOCKOUT_LOWER_ID_ADDR` | 0x2 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 4 | Product-identification address that reports the lower boot block lockout state. |
| `LOCKOUT_UPPER_ADDR` | 0x7ffff | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 12 (note 3) | Address written with data 0xff after the lockout command to lock the upper boot block. |
| `LOCKOUT_UPPER_DATA` | 0xff | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 12 | Data written to the upper boot block address to lock it. |
| `LOCKOUT_UPPER_ID_ADDR` | 0x7fff2 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 4 | Product-identification address that reports the upper boot block lockout state. |
| `MANUFACTURER_CODE` | 0x1f | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 5 (note 4) | Manufacturer code, Atmel. |
| `NOISE_FILTER_TYP_NS` | 0xf | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 3 | Pulses shorter than this (typical) on WE or CE do not start a program cycle. |
| `PROGRAM_SEQUENCE_CYCLES` | 0x3 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, pages 3 and 10 | Program commands that begin every program cycle once software data protection is enabled: aa at 5555, 55 at 2aaa, a0 at 5555. |
| `SECTOR_BYTES` | 0x100 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, pages 1 and 2 | Program sector: 256 bytes, the unit that is erased and reprogrammed together; A0 to A7 select the byte inside it, A8 to A18 the sector. |
| `SECTOR_COUNT` | 0x800 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 1 | Sectors in the array. |
| `T_ACC_120_MAX_NS` | 0x78 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 6 | Address to output delay, -12 grade. |
| `T_ACC_150_MAX_NS` | 0x96 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 6 | Address to output delay, -15 grade. |
| `T_ACC_200_MAX_NS` | 0xc8 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 6 | Address to output delay, -20 grade. |
| `T_ACC_90_MAX_NS` | 0x5a | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 6 | Address to output delay, -90 grade. |
| `T_AH_MIN_NS` | 0x32 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, pages 8 and 9 | Address hold, at least 50 ns. |
| `T_AS_MIN_NS` | 0xa | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, pages 8 and 9 | Address and OE setup, at least 10 ns. |
| `T_BLC_MAX_US` | 0x96 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, pages 2 and 9 | Byte load cycle time: each byte must have its write-low edge within 150 us of the previous byte's write-high edge, or the load period ends and the internal programming period starts. |
| `T_DH_MIN_NS` | 0xa | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, pages 8, 9 and 11 | Data and OE hold, at least 10 ns. |
| `T_DS_MIN_NS` | 0x32 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, pages 8 and 9 | Data setup, at least 50 ns. |
| `T_ID_PAUSE_US` | 0x2710 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 12 | Pause after the product identification entry or exit sequence, and after each lockout write: 10 ms. |
| `T_OEHP_MIN_NS` | 0x96 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 11 | OE high pulse for toggle bit polling, at least 150 ns, met by the toggling input. |
| `T_WC_MAX_US` | 0x2710 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, pages 1 and 9 | Write cycle time: the sector erase and program completes within 10 ms of the last byte load (page 9 waveform). Reads during the cycle are polls. |
| `T_WPH_MIN_NS` | 0x64 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, pages 8 and 9 | Write pulse width high, at least 100 ns. |
| `T_WP_MIN_NS` | 0x5a | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, pages 8 and 9 | Write pulse width (WE or CE), at least 90 ns. |
| `VCC_POWER_ON_DELAY_TYP_US` | 0x1388 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 3 (hardware data protection) | After VCC reaches the sense level the part times out about 5 ms (typical) before programming. |
| `VCC_SENSE_TYP_MV` | 0xed8 | established | Atmel AT29C040A datasheet, revision 0333I-FLASH-05/02, page 3 | Below this VCC (typical) the program function is inhibited. |
