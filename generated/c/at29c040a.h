/* generated from devices/at29c040a/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 b579a850c58bc05686fec1b9296982607d8c3a5d3888146f832100b4f86abb89 */
/* Atmel AT29C040A 4-megabit 5-volt flash (512K x 8, 256-byte sectors): command
 * cycles, product identification, polling and timing (O2 system ROM) */
#ifndef AT29C040A_GEN_H
#define AT29C040A_GEN_H

#include <stdint.h>


/* enum boot_lock_state: Boot block lockout detection read from a product
 * identification location (datasheet page 4). */
#define AT29C040A_BOOT_LOCK_STATE_PROGRAMMABLE       254 /* established */
#define AT29C040A_BOOT_LOCK_STATE_LOCKED             255 /* established */

/* enum command_byte: Data bytes written to the command address 0x5555 in the
 * software command sequences. The unlock sequences use cycle 1 = 0xaa to
 * address 0x5555, cycle 2 = 0x55 to address 0x2aaa and then the third and later
 * cycles below (datasheet pages 10 and 12). */
#define AT29C040A_COMMAND_BYTE_SDP_DISABLE           32 /* established */
#define AT29C040A_COMMAND_BYTE_BOOT_LOCKOUT          64 /* established */
#define AT29C040A_COMMAND_BYTE_ERASE_PREFIX          128 /* established */
#define AT29C040A_COMMAND_BYTE_ID_ENTER              144 /* established */
#define AT29C040A_COMMAND_BYTE_SDP_ENABLE            160 /* established */
#define AT29C040A_COMMAND_BYTE_UNLOCK                170 /* established */
#define AT29C040A_COMMAND_BYTE_ID_EXIT               240 /* established */

/*
 * The second and fifth cycle address of every software command, A14 to A0 =
 * 2aaa, always written 0x55.
 */
/* cmd_2aaa: w8, space command, reset unknown */
#define AT29C040A_CMD_2AAA_OFFSET                    0x2aaau /* established */
#define AT29C040A_CMD_2AAA_DATA_SHIFT                0 /* established */
#define AT29C040A_CMD_2AAA_DATA_MASK                 0xffu
#define AT29C040A_CMD_2AAA_DATA_INPLACE (AT29C040A_CMD_2AAA_DATA_MASK << AT29C040A_CMD_2AAA_DATA_SHIFT)

/*
 * The first, third, fourth and sixth cycle address of every software command,
 * A14 to A0 = 5555. The cycle's data byte is the command. Each sequence starts
 * with 0xaa here, then 0x55 to address 0x2aaa, then the third-cycle byte here.
 * Enable software data protection is aa 55 a0 followed by a sector load;
 * disable is aa 55 80 aa 55 20 followed by a sector load; product
 * identification entry is aa 55 90 and exit is aa 55 f0; boot block lockout is
 * aa 55 80 aa 55 40, then data 00 at address 0x00000 (lower block) or ff to
 * address 0x7ffff (upper block), then 10 ms. All software program commands obey
 * the sector program timing (datasheet page 3).
 */
/* cmd_5555: w8, space command, reset unknown */
#define AT29C040A_CMD_5555_OFFSET                    0x5555u /* established */
#define AT29C040A_CMD_5555_DATA_SHIFT                0 /* established */
#define AT29C040A_CMD_5555_DATA_MASK                 0xffu
#define AT29C040A_CMD_5555_DATA_INPLACE (AT29C040A_CMD_5555_DATA_MASK << AT29C040A_CMD_5555_DATA_SHIFT)

/*
 * Manufacturer code read at address 0x00000 (A0 low, other address pins low) in
 * product identification mode: 0x1f, Atmel. The same code is read in the
 * hardware mode, which needs A9 at 12 V. Software entry is the 0x5555 and
 * 0x2aaa unlock followed by 0x90 and a 10 ms wait, exit is 0xf0 and a 10 ms
 * wait. The device does not stay in identification mode if powered down (page
 * 12).
 */
/* manufacturer_code: r8, space id, reset 0x1f */
#define AT29C040A_MANUFACTURER_CODE_OFFSET           0x0u /* established */

/*
 * Device code read at address 0x00001 (A0 high) in product identification mode:
 * 0xa4. Software can use it to select the sector size for program operations.
 */
/* device_code: r8, space id, reset 0xa4 */
#define AT29C040A_DEVICE_CODE_OFFSET                 0x1u /* established */

/*
 * Lockout state of the lower boot block (the first 16 KiB), read from address
 * 0x00002 in product identification mode: 0xfe means the block can be
 * programmed, 0xff means lockout is active. The state a part ships in is not
 * stated.
 */
/* boot_lock_lower: r8, space id, reset unknown */
#define AT29C040A_BOOT_LOCK_LOWER_OFFSET             0x2u /* established */
#define AT29C040A_BOOT_LOCK_LOWER_STATE_SHIFT        0 /* established */
#define AT29C040A_BOOT_LOCK_LOWER_STATE_MASK         0xffu
#define AT29C040A_BOOT_LOCK_LOWER_STATE_INPLACE (AT29C040A_BOOT_LOCK_LOWER_STATE_MASK << AT29C040A_BOOT_LOCK_LOWER_STATE_SHIFT)

/*
 * Lockout state of the upper boot block (the last 16 KiB), read from address
 * 0x7fff2 in product identification mode: 0xfe programmable, 0xff locked.
 */
/* boot_lock_upper: r8, space id, reset unknown */
#define AT29C040A_BOOT_LOCK_UPPER_OFFSET             0x7fff2u /* established */
#define AT29C040A_BOOT_LOCK_UPPER_STATE_SHIFT        0 /* established */
#define AT29C040A_BOOT_LOCK_UPPER_STATE_MASK         0xffu
#define AT29C040A_BOOT_LOCK_UPPER_STATE_INPLACE (AT29C040A_BOOT_LOCK_UPPER_STATE_MASK << AT29C040A_BOOT_LOCK_UPPER_STATE_SHIFT)

/*
 * What a read returns while a program cycle runs. I/O7 reads back complemented
 * at the last byte loaded (DATA polling), true data once the cycle ends; I/O6
 * toggles between one and zero on successive reads of a fixed address until the
 * cycle completes (toggle bit). Polling may begin at any time during the cycle.
 * A software-protected write without the unlock prefix starts the write timers
 * without changing the array, so it also polls. During a cycle every read is a
 * poll, and the level of the first and last toggle is not fixed. The address is
 * an array address, not a register offset.
 */
/* poll: r8, space poll, reset unknown */
#define AT29C040A_POLL_OFFSET                        0x0u /* established */
#define AT29C040A_POLL_IO7_DATA_POLL_SHIFT           7 /* established */
#define AT29C040A_POLL_IO7_DATA_POLL_MASK            0x1u
#define AT29C040A_POLL_IO7_DATA_POLL_INPLACE (AT29C040A_POLL_IO7_DATA_POLL_MASK << AT29C040A_POLL_IO7_DATA_POLL_SHIFT)
#define AT29C040A_POLL_IO6_TOGGLE_SHIFT              6 /* established */
#define AT29C040A_POLL_IO6_TOGGLE_MASK               0x1u
#define AT29C040A_POLL_IO6_TOGGLE_INPLACE (AT29C040A_POLL_IO6_TOGGLE_MASK << AT29C040A_POLL_IO6_TOGGLE_SHIFT)

#define AT29C040A_AT29C040A_ADDRESS_BITS             0x13u /* established */
#define AT29C040A_AT29C040A_ARRAY_BYTES              0x80000u /* established */
#define AT29C040A_AT29C040A_BOOT_BLOCK_BYTES         0x4000u /* established */
#define AT29C040A_AT29C040A_BOOT_BLOCK_LOWER_BASE    0x0u /* established */
#define AT29C040A_AT29C040A_BOOT_BLOCK_UPPER_BASE    0x7c000u /* inferred */
#define AT29C040A_AT29C040A_CMD_ADDR_FIRST           0x5555u /* established */
#define AT29C040A_AT29C040A_CMD_ADDR_MASK            0x7fffu /* established */
#define AT29C040A_AT29C040A_CMD_ADDR_SECOND          0x2aaau /* established */
#define AT29C040A_AT29C040A_CMD_UNLOCK_FIRST         0xaau /* established */
#define AT29C040A_AT29C040A_CMD_UNLOCK_SECOND        0x55u /* established */
#define AT29C040A_AT29C040A_DEVICE_CODE              0xa4u /* established */
#define AT29C040A_AT29C040A_ENDURANCE_TYP_CYCLES     0x2710u /* established */
#define AT29C040A_AT29C040A_HW_ID_VH_MV              0x2ee0u /* established */
#define AT29C040A_AT29C040A_LOCKOUT_LOWER_ADDR       0x0u /* established */
#define AT29C040A_AT29C040A_LOCKOUT_LOWER_DATA       0x0u /* established */
#define AT29C040A_AT29C040A_LOCKOUT_LOWER_ID_ADDR    0x2u /* established */
#define AT29C040A_AT29C040A_LOCKOUT_UPPER_ADDR       0x7ffffu /* established */
#define AT29C040A_AT29C040A_LOCKOUT_UPPER_DATA       0xffu /* established */
#define AT29C040A_AT29C040A_LOCKOUT_UPPER_ID_ADDR    0x7fff2u /* established */
#define AT29C040A_AT29C040A_MANUFACTURER_CODE        0x1fu /* established */
#define AT29C040A_AT29C040A_NOISE_FILTER_TYP_NS      0xfu /* established */
#define AT29C040A_AT29C040A_PROGRAM_SEQUENCE_CYCLES  0x3u /* established */
#define AT29C040A_AT29C040A_SECTOR_BYTES             0x100u /* established */
#define AT29C040A_AT29C040A_SECTOR_COUNT             0x800u /* established */
#define AT29C040A_AT29C040A_T_ACC_120_MAX_NS         0x78u /* established */
#define AT29C040A_AT29C040A_T_ACC_150_MAX_NS         0x96u /* established */
#define AT29C040A_AT29C040A_T_ACC_200_MAX_NS         0xc8u /* established */
#define AT29C040A_AT29C040A_T_ACC_90_MAX_NS          0x5au /* established */
#define AT29C040A_AT29C040A_T_AH_MIN_NS              0x32u /* established */
#define AT29C040A_AT29C040A_T_AS_MIN_NS              0xau /* established */
#define AT29C040A_AT29C040A_T_BLC_MAX_US             0x96u /* established */
#define AT29C040A_AT29C040A_T_DH_MIN_NS              0xau /* established */
#define AT29C040A_AT29C040A_T_DS_MIN_NS              0x32u /* established */
#define AT29C040A_AT29C040A_T_ID_PAUSE_US            0x2710u /* established */
#define AT29C040A_AT29C040A_T_OEHP_MIN_NS            0x96u /* established */
#define AT29C040A_AT29C040A_T_WC_MAX_US              0x2710u /* established */
#define AT29C040A_AT29C040A_T_WPH_MIN_NS             0x64u /* established */
#define AT29C040A_AT29C040A_T_WP_MIN_NS              0x5au /* established */
#define AT29C040A_AT29C040A_VCC_POWER_ON_DELAY_TYP_US 0x1388u /* established */
#define AT29C040A_AT29C040A_VCC_SENSE_TYP_MV         0xed8u /* established */

#endif /* AT29C040A_GEN_H */
