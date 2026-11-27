/* generated from devices/ds1685/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 df432fab692da216d6c46b00168a3fec8c199093e0a3e24201e31b28dc192b1d */
/* Dallas DS1685/DS1687 real-time clock and battery-backed RAM (Octane and
 * Octane2 system boards) */
#ifndef DS1685_GEN_H
#define DS1685_GEN_H

#include <stdint.h>


/* enum rate_select: Control A bits 3:0, Table 3 on datasheet page 16. With E32K
 * clear the value picks the SQW frequency and the periodic-interrupt rate
 * together; with E32K set the SQW pin carries 32.768 kHz whatever this field
 * holds. */
#define DS1685_RATE_SELECT_NONE                      0 /* established */
#define DS1685_RATE_SELECT_HZ_256_ALIAS              1 /* established */
#define DS1685_RATE_SELECT_HZ_128_ALIAS              2 /* established */
#define DS1685_RATE_SELECT_HZ_8192                   3 /* established */
#define DS1685_RATE_SELECT_HZ_4096                   4 /* established */
#define DS1685_RATE_SELECT_HZ_2048                   5 /* established */
#define DS1685_RATE_SELECT_HZ_1024                   6 /* established */
#define DS1685_RATE_SELECT_HZ_512                    7 /* established */
#define DS1685_RATE_SELECT_HZ_256                    8 /* established */
#define DS1685_RATE_SELECT_HZ_128                    9 /* established */
#define DS1685_RATE_SELECT_HZ_64                     10 /* established */
#define DS1685_RATE_SELECT_HZ_32                     11 /* established */
#define DS1685_RATE_SELECT_HZ_16                     12 /* established */
#define DS1685_RATE_SELECT_HZ_8                      13 /* established */
#define DS1685_RATE_SELECT_HZ_4                      14 /* established */
#define DS1685_RATE_SELECT_HZ_2                      15 /* established */

/*
 * User RAM, 64 bytes from 40h to 7Fh, present only while bank 0 is selected.
 * With the 50 bytes below it, bank 0 holds 114 bytes of user RAM. A RAM clear
 * sets every user-RAM byte to FFh.
 */
/* user_ram_bank0: rw8, space bank0, reset unknown; Maxim DS1685 datasheet
 * 19-5215 rev 10/12, page 14, 17 and 18 */
#define DS1685_USER_RAM_BANK0_OFFSET                 0x40u /* established */
#define DS1685_USER_RAM_BANK0_COUNT                  64
#define DS1685_USER_RAM_BANK0_STRIDE                 1

/*
 * Model number byte, the first of the eight silicon-serial-number bytes. The
 * DS1685 and DS1687 carry 71h. Read-only.
 */
/* model_number: r8, space bank1, reset 0x71; Maxim DS1685 datasheet 19-5215 rev
 * 10/12, page 19 */
#define DS1685_MODEL_NUMBER_OFFSET                   0x40u /* established */

/*
 * Six serial-number bytes, a unique laser-programmed binary number: no two
 * devices share the value in 41h to 47h. Read-only.
 */
/* serial_number: r8, space bank1, reset unknown; Maxim DS1685 datasheet 19-5215
 * rev 10/12, page 19 */
#define DS1685_SERIAL_NUMBER_OFFSET                  0x41u /* established */
#define DS1685_SERIAL_NUMBER_COUNT                   6
#define DS1685_SERIAL_NUMBER_STRIDE                  1

/*
 * CRC byte validating 40h to 46h. Read-only. The datasheet gives no polynomial,
 * and no driver consulted checks it.
 */
/* crc_byte: r8, space bank1, reset unknown; Maxim DS1685 datasheet 19-5215 rev
 * 10/12, page 19 */
#define DS1685_CRC_BYTE_OFFSET                       0x47u /* established */

/*
 * Century counter, 00 to 99 (binary 00 to 63h), read in the format Control B DM
 * selects. Bank 1 only. Linux computes the year as the year byte plus the
 * century times 100.
 */
/* century: rw8, space bank1, reset unknown; Maxim DS1685 datasheet 19-5215 rev
 * 10/12, page 9, 10 and 19 */
#define DS1685_CENTURY_OFFSET                        0x48u /* established */
#define DS1685_CENTURY_VALUE_SHIFT                   0 /* established */
#define DS1685_CENTURY_VALUE_MASK                    0xffu
#define DS1685_CENTURY_VALUE_INPLACE (DS1685_CENTURY_VALUE_MASK << DS1685_CENTURY_VALUE_SHIFT)

/*
 * Date alarm, 01 to 31. Only the wake-up alarm uses it: the wake-up fires when
 * this byte and the hours, minutes and seconds alarm bytes all match while WIE
 * is set. The ordinary alarm (AIE, AF) ignores it. Bank 1 only.
 */
/* date_alarm: rw8, space bank1, reset unknown; Maxim DS1685 datasheet 19-5215
 * rev 10/12, page 9, 10 and 19 */
#define DS1685_DATE_ALARM_OFFSET                     0x49u /* established */
#define DS1685_DATE_ALARM_VALUE_SHIFT                0 /* established */
#define DS1685_DATE_ALARM_VALUE_MASK                 0x3fu
#define DS1685_DATE_ALARM_VALUE_INPLACE (DS1685_DATE_ALARM_VALUE_MASK << DS1685_DATE_ALARM_VALUE_SHIFT)

/*
 * Extended Control 4A: battery and update status, the power-pin control and the
 * three wake flags. The flags RF, WF and KF are not cleared by a read: each is
 * cleared only by writing 0 to it, and writing 1 sets it, which forces the
 * matching interrupt condition. Bank 1 only.
 */
/* ext_ctrl_4a: rw8, space bank1, reset unknown; Maxim DS1685 datasheet 19-5215
 * rev 10/12, page 21 (Extended Control Register 4A) */
#define DS1685_EXT_CTRL_4A_OFFSET                    0x4au /* established */
#define DS1685_EXT_CTRL_4A_VRT2_SHIFT                7 /* established */
#define DS1685_EXT_CTRL_4A_VRT2_MASK                 0x1u
#define DS1685_EXT_CTRL_4A_VRT2_INPLACE (DS1685_EXT_CTRL_4A_VRT2_MASK << DS1685_EXT_CTRL_4A_VRT2_SHIFT)
#define DS1685_EXT_CTRL_4A_INCR_SHIFT                6 /* established */
#define DS1685_EXT_CTRL_4A_INCR_MASK                 0x1u
#define DS1685_EXT_CTRL_4A_INCR_INPLACE (DS1685_EXT_CTRL_4A_INCR_MASK << DS1685_EXT_CTRL_4A_INCR_SHIFT)
#define DS1685_EXT_CTRL_4A_RESERVED_SHIFT            4 /* established */
#define DS1685_EXT_CTRL_4A_RESERVED_MASK             0x3u
#define DS1685_EXT_CTRL_4A_RESERVED_INPLACE (DS1685_EXT_CTRL_4A_RESERVED_MASK << DS1685_EXT_CTRL_4A_RESERVED_SHIFT)
#define DS1685_EXT_CTRL_4A_PAB_SHIFT                 3 /* established */
#define DS1685_EXT_CTRL_4A_PAB_MASK                  0x1u
#define DS1685_EXT_CTRL_4A_PAB_INPLACE (DS1685_EXT_CTRL_4A_PAB_MASK << DS1685_EXT_CTRL_4A_PAB_SHIFT)
#define DS1685_EXT_CTRL_4A_RF_SHIFT                  2 /* established */
#define DS1685_EXT_CTRL_4A_RF_MASK                   0x1u
#define DS1685_EXT_CTRL_4A_RF_INPLACE (DS1685_EXT_CTRL_4A_RF_MASK << DS1685_EXT_CTRL_4A_RF_SHIFT)
#define DS1685_EXT_CTRL_4A_WF_SHIFT                  1 /* established */
#define DS1685_EXT_CTRL_4A_WF_MASK                   0x1u
#define DS1685_EXT_CTRL_4A_WF_INPLACE (DS1685_EXT_CTRL_4A_WF_MASK << DS1685_EXT_CTRL_4A_WF_SHIFT)
#define DS1685_EXT_CTRL_4A_KF_SHIFT                  0 /* established */
#define DS1685_EXT_CTRL_4A_KF_MASK                   0x1u
#define DS1685_EXT_CTRL_4A_KF_INPLACE (DS1685_EXT_CTRL_4A_KF_MASK << DS1685_EXT_CTRL_4A_KF_SHIFT)

/*
 * Extended Control 4B: the auxiliary-battery and pin enables and the three
 * extended interrupt enables. Bank 1 only. E32K is set when VCC is applied; the
 * datasheet states no other power-up value.
 */
/* ext_ctrl_4b: rw8, space bank1, reset unknown; Maxim DS1685 datasheet 19-5215
 * rev 10/12, page 22 (Extended Control Register 4B) */
#define DS1685_EXT_CTRL_4B_OFFSET                    0x4bu /* established */
#define DS1685_EXT_CTRL_4B_ABE_SHIFT                 7 /* established */
#define DS1685_EXT_CTRL_4B_ABE_MASK                  0x1u
#define DS1685_EXT_CTRL_4B_ABE_INPLACE (DS1685_EXT_CTRL_4B_ABE_MASK << DS1685_EXT_CTRL_4B_ABE_SHIFT)
#define DS1685_EXT_CTRL_4B_E32K_SHIFT                6 /* established */
#define DS1685_EXT_CTRL_4B_E32K_MASK                 0x1u
#define DS1685_EXT_CTRL_4B_E32K_INPLACE (DS1685_EXT_CTRL_4B_E32K_MASK << DS1685_EXT_CTRL_4B_E32K_SHIFT)
#define DS1685_EXT_CTRL_4B_CS_SHIFT                  5 /* established */
#define DS1685_EXT_CTRL_4B_CS_MASK                   0x1u
#define DS1685_EXT_CTRL_4B_CS_INPLACE (DS1685_EXT_CTRL_4B_CS_MASK << DS1685_EXT_CTRL_4B_CS_SHIFT)
#define DS1685_EXT_CTRL_4B_RCE_SHIFT                 4 /* established */
#define DS1685_EXT_CTRL_4B_RCE_MASK                  0x1u
#define DS1685_EXT_CTRL_4B_RCE_INPLACE (DS1685_EXT_CTRL_4B_RCE_MASK << DS1685_EXT_CTRL_4B_RCE_SHIFT)
#define DS1685_EXT_CTRL_4B_PRS_SHIFT                 3 /* established */
#define DS1685_EXT_CTRL_4B_PRS_MASK                  0x1u
#define DS1685_EXT_CTRL_4B_PRS_INPLACE (DS1685_EXT_CTRL_4B_PRS_MASK << DS1685_EXT_CTRL_4B_PRS_SHIFT)
#define DS1685_EXT_CTRL_4B_RIE_SHIFT                 2 /* established */
#define DS1685_EXT_CTRL_4B_RIE_MASK                  0x1u
#define DS1685_EXT_CTRL_4B_RIE_INPLACE (DS1685_EXT_CTRL_4B_RIE_MASK << DS1685_EXT_CTRL_4B_RIE_SHIFT)
#define DS1685_EXT_CTRL_4B_WIE_SHIFT                 1 /* established */
#define DS1685_EXT_CTRL_4B_WIE_MASK                  0x1u
#define DS1685_EXT_CTRL_4B_WIE_INPLACE (DS1685_EXT_CTRL_4B_WIE_MASK << DS1685_EXT_CTRL_4B_WIE_SHIFT)
#define DS1685_EXT_CTRL_4B_KSE_SHIFT                 0 /* established */
#define DS1685_EXT_CTRL_4B_KSE_MASK                  0x1u
#define DS1685_EXT_CTRL_4B_KSE_INPLACE (DS1685_EXT_CTRL_4B_KSE_MASK << DS1685_EXT_CTRL_4B_KSE_SHIFT)

/*
 * Two reserved bytes, 4Ch and 4Dh. The datasheet says bits in reserved bank-1
 * locations cannot be written and read 0.
 */
/* reserved_4c: r8, space bank1, reset 0x0; Maxim DS1685 datasheet 19-5215 rev
 * 10/12, page 18 (Figure 5 and the text below it) */
#define DS1685_RESERVED_4C_OFFSET                    0x4cu /* established */
#define DS1685_RESERVED_4C_COUNT                     2
#define DS1685_RESERVED_4C_STRIDE                    1

/*
 * SMI recovery stack: RTC ADDRESS-2 at 4Eh and RTC ADDRESS-3 at 4Fh. The chip
 * pushes the address of every access it latches (the falling edge of ALE) into
 * a four-deep stack, whose top two entries are not readable; BIOS code reads
 * these two to recover the address an SMI interrupted. Bit 7 holds DV0 at the
 * time and bits 6:0 the address. The datasheet does not say whether the bytes
 * can be written.
 */
/* smi_stack: r8, space bank1, reset unknown; Maxim DS1685 datasheet 19-5215 rev
 * 10/12, page 22 and 23 */
#define DS1685_SMI_STACK_OFFSET                      0x4eu /* established */
#define DS1685_SMI_STACK_COUNT                       2
#define DS1685_SMI_STACK_STRIDE                      1
#define DS1685_SMI_STACK_DV0_SHIFT                   7 /* established */
#define DS1685_SMI_STACK_DV0_MASK                    0x1u
#define DS1685_SMI_STACK_DV0_INPLACE (DS1685_SMI_STACK_DV0_MASK << DS1685_SMI_STACK_DV0_SHIFT)
#define DS1685_SMI_STACK_ADDRESS_SHIFT               0 /* established */
#define DS1685_SMI_STACK_ADDRESS_MASK                0x7fu
#define DS1685_SMI_STACK_ADDRESS_INPLACE (DS1685_SMI_STACK_ADDRESS_MASK << DS1685_SMI_STACK_ADDRESS_SHIFT)

/*
 * Extended-RAM address: 7 bits, 00h to 7Fh, selecting the byte the data port
 * reaches. It does not advance by itself; the byte can be read or written
 * repeatedly without reloading it. Linux writes it and never reads it back; the
 * datasheet does not say whether it reads back.
 */
/* extended_ram_address: w8, space bank1, reset unknown; Maxim DS1685 datasheet
 * 19-5215 rev 10/12, page 21 (128 x 8 extended RAM) */
#define DS1685_EXTENDED_RAM_ADDRESS_OFFSET           0x50u /* established */
#define DS1685_EXTENDED_RAM_ADDRESS_ADDRESS_SHIFT    0 /* established */
#define DS1685_EXTENDED_RAM_ADDRESS_ADDRESS_MASK     0x7fu
#define DS1685_EXTENDED_RAM_ADDRESS_ADDRESS_INPLACE (DS1685_EXTENDED_RAM_ADDRESS_ADDRESS_MASK << DS1685_EXTENDED_RAM_ADDRESS_ADDRESS_SHIFT)

/*
 * Two reserved bytes, 51h and 52h, between the extended-RAM address and data
 * port.
 */
/* reserved_51: r8, space bank1, reset 0x0; Maxim DS1685 datasheet 19-5215 rev
 * 10/12, page 18 */
#define DS1685_RESERVED_51_OFFSET                    0x51u /* established */
#define DS1685_RESERVED_51_COUNT                     2
#define DS1685_RESERVED_51_STRIDE                    1

/*
 * Data port for the extended RAM: a read or write here reads or writes the byte
 * at the address in the extended-RAM address register.
 */
/* extended_ram_data_port: rw8, space bank1, reset unknown; Maxim DS1685
 * datasheet 19-5215 rev 10/12, page 21 */
#define DS1685_EXTENDED_RAM_DATA_PORT_OFFSET         0x53u /* established */

/*
 * Reserved bytes 54h to 7Fh.
 */
/* reserved_54: r8, space bank1, reset 0x0; Maxim DS1685 datasheet 19-5215 rev
 * 10/12, page 18 */
#define DS1685_RESERVED_54_OFFSET                    0x54u /* established */
#define DS1685_RESERVED_54_COUNT                     44
#define DS1685_RESERVED_54_STRIDE                    1

/*
 * Seconds, 00 to 59. BCD: tens in bits 6:4, units in bits 3:0. Binary: bits
 * 5:0. Bit 7 is read-only and reads 0. Both banks. Software sets SET in Control
 * B before writing and the update cycle advances the byte once a second.
 */
/* seconds: rw8, space common, reset unknown; Maxim DS1685 datasheet 19-5215 rev
 * 10/12, page 9 and 10 (Tables 2 and 2A); 9 (bit 7 read-only) */
#define DS1685_SECONDS_OFFSET                        0x0u /* established */
#define DS1685_SECONDS_VALUE_SHIFT                   0 /* established */
#define DS1685_SECONDS_VALUE_MASK                    0x7fu
#define DS1685_SECONDS_VALUE_INPLACE (DS1685_SECONDS_VALUE_MASK << DS1685_SECONDS_VALUE_SHIFT)

/*
 * Seconds alarm. Same layout as seconds. A value from C0h to FFh (both top bits
 * set) is a don't-care that matches every second.
 */
/* seconds_alarm: rw8, space common, reset unknown; Maxim DS1685 datasheet
 * 19-5215 rev 10/12, page 8 and 9 (Table 2A) */
#define DS1685_SECONDS_ALARM_OFFSET                  0x1u /* established */
#define DS1685_SECONDS_ALARM_DONT_CARE_SHIFT         6 /* established */
#define DS1685_SECONDS_ALARM_DONT_CARE_MASK          0x3u
#define DS1685_SECONDS_ALARM_DONT_CARE_INPLACE (DS1685_SECONDS_ALARM_DONT_CARE_MASK << DS1685_SECONDS_ALARM_DONT_CARE_SHIFT)
#define DS1685_SECONDS_ALARM_VALUE_SHIFT             0 /* established */
#define DS1685_SECONDS_ALARM_VALUE_MASK              0x3fu
#define DS1685_SECONDS_ALARM_VALUE_INPLACE (DS1685_SECONDS_ALARM_VALUE_MASK << DS1685_SECONDS_ALARM_VALUE_SHIFT)

/*
 * Minutes, 00 to 59, in the DM format. Both banks.
 */
/* minutes: rw8, space common, reset unknown; Maxim DS1685 datasheet 19-5215 rev
 * 10/12, page 9 and 10 (Tables 2 and 2A) */
#define DS1685_MINUTES_OFFSET                        0x2u /* established */
#define DS1685_MINUTES_VALUE_SHIFT                   0 /* established */
#define DS1685_MINUTES_VALUE_MASK                    0x7fu
#define DS1685_MINUTES_VALUE_INPLACE (DS1685_MINUTES_VALUE_MASK << DS1685_MINUTES_VALUE_SHIFT)

/*
 * Minutes alarm, same layout as minutes; C0h to FFh is a don't-care.
 */
/* minutes_alarm: rw8, space common, reset unknown; Maxim DS1685 datasheet
 * 19-5215 rev 10/12, page 8 and 9 */
#define DS1685_MINUTES_ALARM_OFFSET                  0x3u /* established */
#define DS1685_MINUTES_ALARM_DONT_CARE_SHIFT         6 /* established */
#define DS1685_MINUTES_ALARM_DONT_CARE_MASK          0x3u
#define DS1685_MINUTES_ALARM_DONT_CARE_INPLACE (DS1685_MINUTES_ALARM_DONT_CARE_MASK << DS1685_MINUTES_ALARM_DONT_CARE_SHIFT)
#define DS1685_MINUTES_ALARM_VALUE_SHIFT             0 /* established */
#define DS1685_MINUTES_ALARM_VALUE_MASK              0x3fu
#define DS1685_MINUTES_ALARM_VALUE_INPLACE (DS1685_MINUTES_ALARM_VALUE_MASK << DS1685_MINUTES_ALARM_VALUE_SHIFT)

/*
 * Hours. 12-hour mode (Control B 24/12 clear): 1 to 12 with the PM flag in bit
 * 7; BCD keeps the tens in bit 4. 24-hour mode: 00 to 23, BCD tens in bits 5:4.
 * The format cannot change without rewriting the hours bytes.
 */
/* hours: rw8, space common, reset unknown; Maxim DS1685 datasheet 19-5215 rev
 * 10/12, page 8 and 9 (Table 2A) */
#define DS1685_HOURS_OFFSET                          0x4u /* established */
#define DS1685_HOURS_PM_SHIFT                        7 /* established */
#define DS1685_HOURS_PM_MASK                         0x1u
#define DS1685_HOURS_PM_INPLACE (DS1685_HOURS_PM_MASK << DS1685_HOURS_PM_SHIFT)
#define DS1685_HOURS_VALUE_SHIFT                     0 /* established */
#define DS1685_HOURS_VALUE_MASK                      0x7fu
#define DS1685_HOURS_VALUE_INPLACE (DS1685_HOURS_VALUE_MASK << DS1685_HOURS_VALUE_SHIFT)

/*
 * Hours alarm, same layout as hours. C0h to FFh is a don't-care; in 12-hour
 * mode bit 7 is also the PM flag, so a value with both top bits set is read as
 * a don't-care.
 */
/* hours_alarm: rw8, space common, reset unknown; Maxim DS1685 datasheet 19-5215
 * rev 10/12, page 8 and 9 */
#define DS1685_HOURS_ALARM_OFFSET                    0x5u /* established */
#define DS1685_HOURS_ALARM_DONT_CARE_SHIFT           6 /* established */
#define DS1685_HOURS_ALARM_DONT_CARE_MASK            0x3u
#define DS1685_HOURS_ALARM_DONT_CARE_INPLACE (DS1685_HOURS_ALARM_DONT_CARE_MASK << DS1685_HOURS_ALARM_DONT_CARE_SHIFT)
#define DS1685_HOURS_ALARM_VALUE_SHIFT               0 /* established */
#define DS1685_HOURS_ALARM_VALUE_MASK                0x3fu
#define DS1685_HOURS_ALARM_VALUE_INPLACE (DS1685_HOURS_ALARM_VALUE_MASK << DS1685_HOURS_ALARM_VALUE_SHIFT)

/*
 * Day of the week, 01 to 07. The datasheet does not say which value is Sunday.
 */
/* day: rw8, space common, reset unknown; Maxim DS1685 datasheet 19-5215 rev
 * 10/12, page 9 and 10 */
#define DS1685_DAY_OFFSET                            0x6u /* established */
#define DS1685_DAY_VALUE_SHIFT                       0 /* established */
#define DS1685_DAY_VALUE_MASK                        0x7u
#define DS1685_DAY_VALUE_INPLACE (DS1685_DAY_VALUE_MASK << DS1685_DAY_VALUE_SHIFT)

/*
 * Date of the month, 01 to 31. BCD tens in bits 5:4; binary bits 4:0.
 */
/* date: rw8, space common, reset unknown; Maxim DS1685 datasheet 19-5215 rev
 * 10/12, page 9 and 10 */
#define DS1685_DATE_OFFSET                           0x7u /* established */
#define DS1685_DATE_VALUE_SHIFT                      0 /* established */
#define DS1685_DATE_VALUE_MASK                       0x3fu
#define DS1685_DATE_VALUE_INPLACE (DS1685_DATE_VALUE_MASK << DS1685_DATE_VALUE_SHIFT)

/*
 * Month, 01 to 12.
 */
/* month: rw8, space common, reset unknown; Maxim DS1685 datasheet 19-5215 rev
 * 10/12, page 9 and 10 */
#define DS1685_MONTH_OFFSET                          0x8u /* established */
#define DS1685_MONTH_VALUE_SHIFT                     0 /* established */
#define DS1685_MONTH_VALUE_MASK                      0x1fu
#define DS1685_MONTH_VALUE_INPLACE (DS1685_MONTH_VALUE_MASK << DS1685_MONTH_VALUE_SHIFT)

/*
 * Year within the century, 00 to 99 (binary 00 to 63h). The century is a
 * separate byte in bank 1.
 */
/* year: rw8, space common, reset unknown; Maxim DS1685 datasheet 19-5215 rev
 * 10/12, page 9 and 10 */
#define DS1685_YEAR_OFFSET                           0x9u /* established */
#define DS1685_YEAR_VALUE_SHIFT                      0 /* established */
#define DS1685_YEAR_VALUE_MASK                       0xffu
#define DS1685_YEAR_VALUE_INPLACE (DS1685_YEAR_VALUE_MASK << DS1685_YEAR_VALUE_SHIFT)

/*
 * Control A. Present in both banks and readable at all times, including during
 * an update. Bit 7 is read-only. DV2:DV1:DV0 reset the countdown chain and gate
 * the oscillator: pattern 01X runs the oscillator and the chain; 11X runs the
 * oscillator with the chain held in reset (the next update comes 500 ms after
 * 01X is written); every other pattern keeps the oscillator off. DV1 is set
 * when VCC is applied and a DS1687 leaves the factory with the oscillator off.
 * DV0 is the bank select (datasheet page 18): write 0 for bank 0, 1 for bank 1.
 * The datasheet gives no value for the other bits at power-up.
 */
/* control_a: rw8, space common, reset unknown; Maxim DS1685 datasheet 19-5215
 * rev 10/12, page 11 (Register A), 15 (oscillator control), 18 (bank select) */
#define DS1685_CONTROL_A_OFFSET                      0xau /* established */
#define DS1685_CONTROL_A_UIP_SHIFT                   7 /* established */
#define DS1685_CONTROL_A_UIP_MASK                    0x1u
#define DS1685_CONTROL_A_UIP_INPLACE (DS1685_CONTROL_A_UIP_MASK << DS1685_CONTROL_A_UIP_SHIFT)
#define DS1685_CONTROL_A_DV2_SHIFT                   6 /* established */
#define DS1685_CONTROL_A_DV2_MASK                    0x1u
#define DS1685_CONTROL_A_DV2_INPLACE (DS1685_CONTROL_A_DV2_MASK << DS1685_CONTROL_A_DV2_SHIFT)
#define DS1685_CONTROL_A_DV2_ENABLED                 0 /* established */
#define DS1685_CONTROL_A_DV2_RESET                   1 /* established */
#define DS1685_CONTROL_A_DV1_SHIFT                   5 /* established */
#define DS1685_CONTROL_A_DV1_MASK                    0x1u
#define DS1685_CONTROL_A_DV1_INPLACE (DS1685_CONTROL_A_DV1_MASK << DS1685_CONTROL_A_DV1_SHIFT)
#define DS1685_CONTROL_A_DV1_OFF                     0 /* established */
#define DS1685_CONTROL_A_DV1_ON                      1 /* established */
#define DS1685_CONTROL_A_DV0_SHIFT                   4 /* established */
#define DS1685_CONTROL_A_DV0_MASK                    0x1u
#define DS1685_CONTROL_A_DV0_INPLACE (DS1685_CONTROL_A_DV0_MASK << DS1685_CONTROL_A_DV0_SHIFT)
#define DS1685_CONTROL_A_DV0_BANK0                   0 /* established */
#define DS1685_CONTROL_A_DV0_BANK1                   1 /* established */
#define DS1685_CONTROL_A_RS_SHIFT                    0 /* established */
#define DS1685_CONTROL_A_RS_MASK                     0xfu
#define DS1685_CONTROL_A_RS_INPLACE (DS1685_CONTROL_A_RS_MASK << DS1685_CONTROL_A_RS_SHIFT)

/*
 * Control B. Present in both banks. Every bit is read/write and no internal
 * function changes it, except that SET going high clears UIE. The data mode and
 * the 24/12 format apply to all ten time, calendar and alarm bytes; changing
 * either needs the bytes rewritten.
 */
/* control_b: rw8, space common, reset unknown; Maxim DS1685 datasheet 19-5215
 * rev 10/12, page 12 (Register B) */
#define DS1685_CONTROL_B_OFFSET                      0xbu /* established */
#define DS1685_CONTROL_B_SET_SHIFT                   7 /* established */
#define DS1685_CONTROL_B_SET_MASK                    0x1u
#define DS1685_CONTROL_B_SET_INPLACE (DS1685_CONTROL_B_SET_MASK << DS1685_CONTROL_B_SET_SHIFT)
#define DS1685_CONTROL_B_PIE_SHIFT                   6 /* established */
#define DS1685_CONTROL_B_PIE_MASK                    0x1u
#define DS1685_CONTROL_B_PIE_INPLACE (DS1685_CONTROL_B_PIE_MASK << DS1685_CONTROL_B_PIE_SHIFT)
#define DS1685_CONTROL_B_AIE_SHIFT                   5 /* established */
#define DS1685_CONTROL_B_AIE_MASK                    0x1u
#define DS1685_CONTROL_B_AIE_INPLACE (DS1685_CONTROL_B_AIE_MASK << DS1685_CONTROL_B_AIE_SHIFT)
#define DS1685_CONTROL_B_UIE_SHIFT                   4 /* established */
#define DS1685_CONTROL_B_UIE_MASK                    0x1u
#define DS1685_CONTROL_B_UIE_INPLACE (DS1685_CONTROL_B_UIE_MASK << DS1685_CONTROL_B_UIE_SHIFT)
#define DS1685_CONTROL_B_SQWE_SHIFT                  3 /* established */
#define DS1685_CONTROL_B_SQWE_MASK                   0x1u
#define DS1685_CONTROL_B_SQWE_INPLACE (DS1685_CONTROL_B_SQWE_MASK << DS1685_CONTROL_B_SQWE_SHIFT)
#define DS1685_CONTROL_B_DM_SHIFT                    2 /* established */
#define DS1685_CONTROL_B_DM_MASK                     0x1u
#define DS1685_CONTROL_B_DM_INPLACE (DS1685_CONTROL_B_DM_MASK << DS1685_CONTROL_B_DM_SHIFT)
#define DS1685_CONTROL_B_DM_BCD                      0 /* established */
#define DS1685_CONTROL_B_DM_BINARY                   1 /* established */
#define DS1685_CONTROL_B_MODE_24_12_SHIFT            1 /* established */
#define DS1685_CONTROL_B_MODE_24_12_MASK             0x1u
#define DS1685_CONTROL_B_MODE_24_12_INPLACE (DS1685_CONTROL_B_MODE_24_12_MASK << DS1685_CONTROL_B_MODE_24_12_SHIFT)
#define DS1685_CONTROL_B_MODE_24_12_HOURS_12         0 /* established */
#define DS1685_CONTROL_B_MODE_24_12_HOURS_24         1 /* established */
#define DS1685_CONTROL_B_DSE_SHIFT                   0 /* established */
#define DS1685_CONTROL_B_DSE_MASK                    0x1u
#define DS1685_CONTROL_B_DSE_INPLACE (DS1685_CONTROL_B_DSE_MASK << DS1685_CONTROL_B_DSE_SHIFT)

/*
 * Control C. Present in both banks, read-only. PF, AF and UF are cleared when
 * the register is read; a flag that sets during the read is held until after
 * the read cycle. Bits 3:0 always read 0 and cannot be written. IRQF is the OR
 * of every enabled flag across Control C and Extended 4A, so it can stay 1
 * after a read when WF, KF or RF is still set and enabled.
 */
/* control_c: r8, space common, reset unknown; Maxim DS1685 datasheet 19-5215
 * rev 10/12, page 13 (Register C), 14 (flag clearing) */
#define DS1685_CONTROL_C_OFFSET                      0xcu /* established */
#define DS1685_CONTROL_C_IRQF_SHIFT                  7 /* established */
#define DS1685_CONTROL_C_IRQF_MASK                   0x1u
#define DS1685_CONTROL_C_IRQF_INPLACE (DS1685_CONTROL_C_IRQF_MASK << DS1685_CONTROL_C_IRQF_SHIFT)
#define DS1685_CONTROL_C_PF_SHIFT                    6 /* established */
#define DS1685_CONTROL_C_PF_MASK                     0x1u
#define DS1685_CONTROL_C_PF_INPLACE (DS1685_CONTROL_C_PF_MASK << DS1685_CONTROL_C_PF_SHIFT)
#define DS1685_CONTROL_C_AF_SHIFT                    5 /* established */
#define DS1685_CONTROL_C_AF_MASK                     0x1u
#define DS1685_CONTROL_C_AF_INPLACE (DS1685_CONTROL_C_AF_MASK << DS1685_CONTROL_C_AF_SHIFT)
#define DS1685_CONTROL_C_UF_SHIFT                    4 /* established */
#define DS1685_CONTROL_C_UF_MASK                     0x1u
#define DS1685_CONTROL_C_UF_INPLACE (DS1685_CONTROL_C_UF_MASK << DS1685_CONTROL_C_UF_SHIFT)

/*
 * Control D. Present in both banks, read-only. Bits 6:0 read 0 and cannot be
 * written.
 */
/* control_d: r8, space common, reset unknown; Maxim DS1685 datasheet 19-5215
 * rev 10/12, page 13 (Register D) */
#define DS1685_CONTROL_D_OFFSET                      0xdu /* established */
#define DS1685_CONTROL_D_VRT_SHIFT                   7 /* established */
#define DS1685_CONTROL_D_VRT_MASK                    0x1u
#define DS1685_CONTROL_D_VRT_INPLACE (DS1685_CONTROL_D_VRT_MASK << DS1685_CONTROL_D_VRT_SHIFT)

/*
 * User RAM, 50 bytes from 0Eh to 3Fh, the same in both banks. General purpose;
 * the chip gives it no function.
 */
/* user_ram_common: rw8, space common, reset unknown; Maxim DS1685 datasheet
 * 19-5215 rev 10/12, page 14 (NV RAM), 17 and 18 (Figure 5) */
#define DS1685_USER_RAM_COMMON_OFFSET                0xeu /* established */
#define DS1685_USER_RAM_COMMON_COUNT                 50
#define DS1685_USER_RAM_COMMON_STRIDE                1

/*
 * The 128 bytes of extended RAM, battery-backed and reached only through the
 * address and data ports in bank 1. It is distinct from the 114 bytes in bank
 * 0. Whether a RAM clear also sets these bytes to FFh is contradicted within
 * the datasheet; see the open question.
 */
/* extended_ram: rw8, space extram, reset unknown; Maxim DS1685 datasheet
 * 19-5215 rev 10/12, page 14 and 21 */
#define DS1685_EXTENDED_RAM_OFFSET                   0x0u /* established */
#define DS1685_EXTENDED_RAM_COUNT                    128
#define DS1685_EXTENDED_RAM_STRIDE                   1

#define DS1685_ALARM_DONT_CARE_MIN                   0xc0u /* established */
#define DS1685_BANK0_RAM_BYTES                       0x72u /* established */
#define DS1685_BANK_WINDOW_BYTES                     0x40u /* established */
#define DS1685_COMMON_BYTES                          0x40u /* established */
#define DS1685_COUNTDOWN_START_DELAY_MS              0x1f4u /* established */
#define DS1685_EXT_4A_FLAG_MASK                      0x7u /* established */
#define DS1685_EXT_RAM_BYTES                         0x80u /* established */
#define DS1685_INCR_LEAD_US                          0x7au /* established */
#define DS1685_KICKSTART_MIN_PULSE_US                0x2u /* established */
#define DS1685_MODEL_NUMBER_DS1685                   0x71u /* established */
#define DS1685_POWER_ON_TIMEOUT_MIN_S                0x2u /* established */
#define DS1685_RAM_CLEAR_RECOVERY_MS                 0x96u /* established */
#define DS1685_RAM_TOTAL_BYTES                       0xf2u /* established */
#define DS1685_UPDATE_LEAD_US                        0xf4u /* established */

#endif /* DS1685_GEN_H */
