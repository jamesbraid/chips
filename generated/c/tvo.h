/* generated from devices/tvo/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 2bd8ed33f2f1627fb2dfb907b24d93497bfed3abb355a9cddc0f74abd0014721 */
/* TVO option board (HD GVO) of the InfiniteReality DG5-2: the display-bus words
 * and the serial controller the shipped firmware uses for it */
#ifndef TVO_GEN_H
#define TVO_GEN_H

#include <stdint.h>


/*
 * TVO pixel mux word. The format loader reads it, replaces the low bits from
 * the format's pixels-per-clock divisor and writes it back, for the channels
 * 0x5e-0x60. The read value is not tested by the firmware, so any stored value
 * is accepted.
 */
/* pixel_mux: rw32, space dg_bus, reset unknown; display-generator firmware,
 * read as a listing */
/* software expectation */
#define TVO_PIXEL_MUX_OFFSET                         0x6300u
/* software expectation */
#define TVO_PIXEL_MUX_BIT6_SHIFT                     6
#define TVO_PIXEL_MUX_BIT6_MASK                      0x1u
#define TVO_PIXEL_MUX_BIT6_INPLACE (TVO_PIXEL_MUX_BIT6_MASK << TVO_PIXEL_MUX_BIT6_SHIFT)
/* software expectation */
#define TVO_PIXEL_MUX_MUX_SHIFT                      0
#define TVO_PIXEL_MUX_MUX_MASK                       0x3fu
#define TVO_PIXEL_MUX_MUX_INPLACE (TVO_PIXEL_MUX_MUX_MASK << TVO_PIXEL_MUX_MUX_SHIFT)

/*
 * Option mode word. The TVO path keeps a saved copy of it in the firmware's
 * display state, clears bits 12-11, sets the field to 1 and stores the word, in
 * `dgMakeTvoFetal` and again in the data-format request for ids 0x5e-0x60. The
 * GVO writes the same field value; DPLEX and DVP write 2. What the field
 * selects on the board is unknown.
 */
/* option_mode: w32, space dg_bus, reset unknown; display-generator firmware,
 * read as a listing */
/* software expectation */
#define TVO_OPTION_MODE_OFFSET                       0x8400u
/* software expectation */
#define TVO_OPTION_MODE_BOARD_TYPE_SHIFT             11
#define TVO_OPTION_MODE_BOARD_TYPE_MASK              0x3u
#define TVO_OPTION_MODE_BOARD_TYPE_INPLACE (TVO_OPTION_MODE_BOARD_TYPE_MASK << TVO_OPTION_MODE_BOARD_TYPE_SHIFT)

/*
 * Serial-bus controller data word. A byte to send, including the slave address
 * after a start, is stored here; the controller reset stores 0x50 here after
 * the 0x80 reset; a received byte is read from the same word once the status
 * shows ready (the first read of a transfer is a discarded dummy). Only the low
 * 8 bits are used. The initialisation routine later reads it back and requires
 * the low byte to be 0x50.
 */
/* i2c_data: rw32, space dg_bus, reset unknown; display-generator firmware, read
 * as a listing */
/* software expectation */
#define TVO_I2C_DATA_OFFSET                          0xa000u

/*
 * Serial-bus controller control and status word. Written with 0x80 (reset),
 * 0xc1 (enable), 0xc5 (start) and 0xc3 (stop); read as the status, bit 7 busy
 * and bit 3 no acknowledge. Before the last byte of a read the firmware writes
 * 0x40, which is ESO with ACK clear in the PCF8584 control byte, so the
 * controller does not acknowledge the last byte. The firmware sleeps 22000
 * ticks between steps. Inferred from the values to be an I2C controller of the
 * PCF8584 kind: they match the control bits and the initialisation order of the
 * Philips PCF8584 datasheet (Library
 * `datasheets/pcf8584-i2c-bus-controller-philips.pdf`: S1 bits PIN, ESO, ES1,
 * ES2, ENI, STA, STO, ACK; status bit 7 PIN, bit 3 LRB). No source names the
 * part on the board. The controller initialisation routine in the pipe
 * controller firmware (`i2c_init`, `0x0c00d6fc`) is: a pause after every store;
 * control byte 0x80; own-address byte 0x50 in the data word; control 0xa0; the
 * clock byte 0x1c (0x14 when the controller word is not 0xa000); control 0x80;
 * a readback of the data word whose low byte must be 0x50, otherwise the
 * routine returns -1; then 0x80, 0x50 and finally 0xc0. A stand-in that merely
 * acknowledges every byte fails the readback.
 */
/* i2c_ctl: rw32, space dg_bus, reset unknown; display-generator firmware, read
 * as a listing */
/* software expectation */
#define TVO_I2C_CTL_OFFSET                           0xa001u

/* software expectation */
#define TVO_BOARD_TYPE                               0x3u
/* software expectation */
#define TVO_I2C_CTRL_ENABLE                          0xc1u
/* software expectation */
#define TVO_I2C_CTRL_RESET                           0x80u
/* software expectation */
#define TVO_I2C_CTRL_START                           0xc5u
/* software expectation */
#define TVO_I2C_CTRL_STOP                            0xc3u
/* software expectation */
#define TVO_I2C_STATUS_BUSY                          0x80u
/* software expectation */
#define TVO_I2C_STATUS_NOACK                         0x8u
/* software expectation */
#define TVO_SLAVE_READ                               0xefu
/* software expectation */
#define TVO_SLAVE_WRITE                              0xeeu
/* software expectation */
#define TVO_VOC_ID_0                                 0x5eu
/* software expectation */
#define TVO_VOC_ID_1                                 0x5fu
/* software expectation */
#define TVO_VOC_ID_2                                 0x60u

#endif /* TVO_GEN_H */
