/* generated from devices/dm5/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 75b1e717e1ba7064a87ed380830182c30ad3e73867cf6a4bbd126a5e7db27727 */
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
/* software expectation */
#define DM5_PROBE_OFFSET                             0x40u

/*
 * Payload 14 bytes. Format info block, sent last of the ten requests. 14 bytes:
 * the high and low byte of seven words of the combination block (the timing
 * words the display format carries). Which word is which is not shown by the
 * software.
 */
/* format_info: w8, space denali_cmd, reset unknown; shipped VPro X module and
 * kernel driver, read as listings */
/* software expectation */
#define DM5_FORMAT_INFO_OFFSET                       0x98u

/*
 * Format selector, one byte, taken from the combination block.
 */
/* format_select: w8, space denali_cmd, reset unknown; shipped VPro X module and
 * kernel driver, read as listings */
/* software expectation */
#define DM5_FORMAT_SELECT_OFFSET                     0x99u

/*
 * Blanking: 1 when the screen control asks for blanking, 0 otherwise.
 */
/* blank: w8, space denali_cmd, reset unknown; shipped VPro X module and kernel
 * driver, read as listings */
/* software expectation */
#define DM5_BLANK_OFFSET                             0x9bu

/*
 * One byte taken from the combination block. Role unknown.
 */
/* reg_9d: w8, space denali_cmd, reset unknown; shipped VPro X module and kernel
 * driver, read as listings */
/* software expectation */
#define DM5_REG_9D_OFFSET                            0x9du

/*
 * Payload 2 bytes. Two bytes: an index and a value. The loader sends the index
 * 3 and then the index 2, each with the value 1 for high definition and 2 for
 * standard definition.
 */
/* reg_a0: w8, space denali_cmd, reset unknown; shipped VPro X module and kernel
 * driver, read as listings */
/* software expectation */
#define DM5_REG_A0_OFFSET                            0xa0u

/*
 * One byte, sent fourth of the ten requests: 176 for high definition when the
 * combination block word the X module tests (named on the VPro repository DM5
 * page) is 1, otherwise 128; for standard definition 8 when that word is 1,
 * otherwise 11.
 */
/* reg_a1: w8, space denali_cmd, reset unknown; shipped VPro X module and kernel
 * driver, read as listings */
/* software expectation */
#define DM5_REG_A1_OFFSET                            0xa1u

/*
 * Payload 16 bytes. Sixteen bytes: a leading 5 (6 for standard definition), the
 * same fourteen-byte timing block as the format info command, then a trailing
 * byte (1 for standard definition, otherwise 5 or 4 by the format).
 */
/* reg_a2: w8, space denali_cmd, reset unknown; shipped VPro X module and kernel
 * driver, read as listings */
/* software expectation */
#define DM5_REG_A2_OFFSET                            0xa2u

/*
 * Payload 2 bytes. Two bytes: a value and an index. The loader sends (1, 7) and
 * (3, 10) for high definition and (3, 7) and (1, 9) for standard definition.
 */
/* reg_a4: w8, space denali_cmd, reset unknown; shipped VPro X module and kernel
 * driver, read as listings */
/* software expectation */
#define DM5_REG_A4_OFFSET                            0xa4u

/*
 * Payload 4 bytes. Input rectangle origin: the high and low byte of the x
 * position, then of the y position. Sent by the loader and again whenever the
 * input window moves.
 */
/* input_rect: w8, space denali_cmd, reset unknown; shipped VPro X module and
 * kernel driver, read as listings */
/* software expectation */
#define DM5_INPUT_RECT_OFFSET                        0xa9u

/*
 * Clock part register 0: the kernel writes 16 before a message to the control
 * chip (and 0 or 0x30 around other option-port transfers).
 */
/* clock_ctl: w8, space option_clock, reset unknown; shipped VPro X module and
 * kernel driver, read as listings */
/* software expectation */
#define DM5_CLOCK_CTL_OFFSET                         0x0u

/*
 * Clock part register 5: the kernel reads it and writes it back with bit 5
 * cleared before a message to the control chip. What the bit does is unknown.
 */
/* clock_route: rw8, space option_clock, reset unknown; shipped VPro X module
 * and kernel driver, read as listings */
/* software expectation */
#define DM5_CLOCK_ROUTE_OFFSET                       0x5u

/* software expectation */
#define DM5_CLOCK_ADDR_BYTE                          0x1fu
/* software expectation */
#define DM5_IOCTL_I2C_CMD                            0x6f640021u
/* software expectation */
#define DM5_MSG_OVERHEAD                             0x2u
/* software expectation */
#define DM5_PORT                                     0x1u
/* software expectation */
#define DM5_REPLY_LEN_FIVE                           0x5u
/* software expectation */
#define DM5_SLAVE_ADDR                               0x77u
/* software expectation */
#define DM5_SLAVE_READ                               0xefu
/* software expectation */
#define DM5_SLAVE_WRITE                              0xeeu

#endif /* DM5_GEN_H */
