/* generated from devices/dm5/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 67b203561ec67059790b74480c2ec9c48d30696d66237624e57403e5f9d15f80 */
/* DMediaPro DM5 graphics-to-video-out option (VBOB daughterboard): the command
 * set of its control chip, reached over the VPro option port's two-wire bus */
#ifndef DM5_GEN_H
#define DM5_GEN_H

#include <stdint.h>


/*
 * Presence probe: sent with no payload (the bytes 2, 0, 0x40) and followed by
 * polling for a status of 10. After a 300 microsecond wait the kernel reads
 * replies up to ten times, ten microseconds apart, until the first reply byte
 * is 10 (a first byte of 5 is read as 10); ten misses mean no DM5.
 */
/* probe: w8, space denali_cmd, reset unknown; shipped VPro X module and kernel
 * driver, read as listings */
#define DM5_PROBE_OFFSET                             0x40u /* established */

/*
 * Payload 14 bytes. Format info block, sent last of the ten requests. 14 bytes:
 * the high and low byte of each of the six raster words at combination block
 * offsets 0x14a4 to 0x14b8, then one byte each from 0x14bc and 0x14c0. The
 * values per format are in the unit README.
 */
/* format_info: w8, space denali_cmd, reset unknown; shipped VPro X module and
 * kernel driver, read as listings */
#define DM5_FORMAT_INFO_OFFSET                       0x98u /* established */

/*
 * One byte, the colour-space code from combination block word 0x1488 (dmconf
 * colorspace: 1 CCIR601 10-bit, 2 CCIR601 8-bit, 3 Rec. 709 10-bit, 4 Rec. 709
 * 8-bit, 5 REC240 10-bit, 6 REC240 8-bit). It is not the format selector word.
 */
/* format_select: w8, space denali_cmd, reset unknown; shipped VPro X module and
 * kernel driver, read as listings */
#define DM5_FORMAT_SELECT_OFFSET                     0x99u /* established */

/*
 * Blanking: 1 when the screen control asks for blanking, 0 otherwise.
 */
/* blank: w8, space denali_cmd, reset unknown; shipped VPro X module and kernel
 * driver, read as listings */
#define DM5_BLANK_OFFSET                             0x9bu /* established */

/*
 * One byte, the decimation filter choice from combination block word 0x14c8
 * (dmconf decimationfilter: 0 off, 1 narrow, 2 SMPTE). What the box does with
 * it is unknown.
 */
/* reg_9d: w8, space denali_cmd, reset unknown; shipped VPro X module and kernel
 * driver, read as listings */
#define DM5_REG_9D_OFFSET                            0x9du /* established */

/*
 * Payload 2 bytes. Two bytes: an index and a value. The loader sends the index
 * 3 and then the index 2, each with the value 1 for high definition and 2 for
 * standard definition.
 */
/* reg_a0: w8, space denali_cmd, reset unknown; shipped VPro X module and kernel
 * driver, read as listings */
#define DM5_REG_A0_OFFSET                            0xa0u /* established */

/*
 * One byte, sent fourth of the ten requests: the value depends on the sync
 * source (combination block word 0x300: 1 external, 0 internal). High
 * definition sends 176 for external and 128 for internal; standard definition
 * sends 11 for external and 8 for internal.
 */
/* reg_a1: w8, space denali_cmd, reset unknown; shipped VPro X module and kernel
 * driver, read as listings */
#define DM5_REG_A1_OFFSET                            0xa1u /* established */

/*
 * Payload 16 bytes. Sixteen bytes: a leading 5 (6 for standard definition), the
 * same fourteen-byte timing block as the format info command, then a trailing
 * byte (1 for standard definition; otherwise 5 for format selectors 2, 3, 5, 7,
 * 10 and 15 and 4 for the rest; standard definition is selectors 12 and 13).
 * For standard definition the last timing pair is reduced by 1 when the
 * selector is 12.
 */
/* reg_a2: w8, space denali_cmd, reset unknown; shipped VPro X module and kernel
 * driver, read as listings */
#define DM5_REG_A2_OFFSET                            0xa2u /* established */

/*
 * Payload 2 bytes. Two bytes: a value and an index. The loader sends (1, 7) and
 * (3, 10) for high definition and (3, 7) and (1, 9) for standard definition.
 */
/* reg_a4: w8, space denali_cmd, reset unknown; shipped VPro X module and kernel
 * driver, read as listings */
#define DM5_REG_A4_OFFSET                            0xa4u /* established */

/*
 * Payload 4 bytes. Input rectangle origin: the high and low byte of the x
 * position, then of the y position. Sent by the loader and again whenever the
 * input window moves.
 */
/* input_rect: w8, space denali_cmd, reset unknown; shipped VPro X module and
 * kernel driver, read as listings */
#define DM5_INPUT_RECT_OFFSET                        0xa9u /* established */

/*
 * Clock part register 0: unless the board record says a DM5 was found by the
 * direct probe, the kernel writes 0x10 (0x20 for channel 1) before a message to
 * the control chip and 0x30 after it; 0 or 0x30 is written around other
 * option-port transfers. The presence probe writes 0x10 for channel 0, 0x20 for
 * channel 1 and 0x30 afterwards.
 */
/* clock_ctl: w8, space option_clock, reset unknown; shipped VPro X module and
 * kernel driver, read as listings */
#define DM5_CLOCK_CTL_OFFSET                         0x0u /* established */

/*
 * Clock part register 5: before a message to the control chip the kernel reads
 * it and writes it back with bit 5 cleared for channel 0 and set for channel 1;
 * the presence probe does the same. What the bit does is unknown.
 */
/* clock_route: rw8, space option_clock, reset unknown; shipped VPro X module
 * and kernel driver, read as listings */
#define DM5_CLOCK_ROUTE_OFFSET                       0x5u /* established */

#define DM5_CLOCK_ADDR_BYTE                          0x1fu /* established */
/* established */
#define DM5_IOCTL_I2C_CMD                            0x6f640021u
#define DM5_MSG_OVERHEAD                             0x2u /* established */
#define DM5_PORT                                     0x1u /* established */
#define DM5_REPLY_LEN_FIVE                           0x5u /* established */
#define DM5_SLAVE_ADDR                               0x77u /* established */
#define DM5_SLAVE_READ                               0xefu /* established */
#define DM5_SLAVE_WRITE                              0xeeu /* established */

#endif /* DM5_GEN_H */
