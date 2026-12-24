/* generated from devices/z85c30/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 778f4ecd093a6bef47e88db16a17efc05777aee84eedb0dfb74db355431d37fe */
/* Zilog Z85C30 serial communications controller (one dual-channel chip), as
 * wired on the Indigo */
#ifndef Z85C30_GEN_H
#define Z85C30_GEN_H

#include <stdint.h>


/*
 * Transmit and receive status and external status. The PROM and IRIX poll bit 2
 * before writing a data byte and bit 0 before reading one. A qtest can
 * discriminate: bit 2 reads one with the transmitter enabled and idle; writing
 * a byte makes it read zero until sent; a received byte sets bit 0 until the
 * data port is read. After any reset bits 6 (transmit underrun/EOM) and 2
 * (transmit buffer empty) read one and bits 1 and 0 read zero; the other bits
 * are undefined (SCC/ESCC User's Manual 1992, Table 2-7), so a poll of bit 2
 * succeeds before the transmitter is enabled.
 */
/* rr0: r8, space z85c30_rr, reset unknown */
#define Z85C30_RR0_OFFSET                            0x0u /* established */
#define Z85C30_RR0_BREAK_ABORT_SHIFT                 7 /* established */
#define Z85C30_RR0_BREAK_ABORT_MASK                  0x1u
#define Z85C30_RR0_BREAK_ABORT_INPLACE (Z85C30_RR0_BREAK_ABORT_MASK << Z85C30_RR0_BREAK_ABORT_SHIFT)
#define Z85C30_RR0_TX_UNDERRUN_SHIFT                 6 /* established */
#define Z85C30_RR0_TX_UNDERRUN_MASK                  0x1u
#define Z85C30_RR0_TX_UNDERRUN_INPLACE (Z85C30_RR0_TX_UNDERRUN_MASK << Z85C30_RR0_TX_UNDERRUN_SHIFT)
#define Z85C30_RR0_CTS_SHIFT                         5 /* established */
#define Z85C30_RR0_CTS_MASK                          0x1u
#define Z85C30_RR0_CTS_INPLACE (Z85C30_RR0_CTS_MASK << Z85C30_RR0_CTS_SHIFT)
#define Z85C30_RR0_SYNC_HUNT_SHIFT                   4 /* established */
#define Z85C30_RR0_SYNC_HUNT_MASK                    0x1u
#define Z85C30_RR0_SYNC_HUNT_INPLACE (Z85C30_RR0_SYNC_HUNT_MASK << Z85C30_RR0_SYNC_HUNT_SHIFT)
#define Z85C30_RR0_DCD_SHIFT                         3 /* established */
#define Z85C30_RR0_DCD_MASK                          0x1u
#define Z85C30_RR0_DCD_INPLACE (Z85C30_RR0_DCD_MASK << Z85C30_RR0_DCD_SHIFT)
#define Z85C30_RR0_TX_EMPTY_SHIFT                    2 /* established */
#define Z85C30_RR0_TX_EMPTY_MASK                     0x1u
#define Z85C30_RR0_TX_EMPTY_INPLACE (Z85C30_RR0_TX_EMPTY_MASK << Z85C30_RR0_TX_EMPTY_SHIFT)
#define Z85C30_RR0_ZERO_COUNT_SHIFT                  1 /* established */
#define Z85C30_RR0_ZERO_COUNT_MASK                   0x1u
#define Z85C30_RR0_ZERO_COUNT_INPLACE (Z85C30_RR0_ZERO_COUNT_MASK << Z85C30_RR0_ZERO_COUNT_SHIFT)
#define Z85C30_RR0_RX_AVAILABLE_SHIFT                0 /* established */
#define Z85C30_RR0_RX_AVAILABLE_MASK                 0x1u
#define Z85C30_RR0_RX_AVAILABLE_INPLACE (Z85C30_RR0_RX_AVAILABLE_MASK << Z85C30_RR0_RX_AVAILABLE_SHIFT)

/*
 * Special receive condition status. The PROM spins on bit 0 (all sent) before
 * resetting a channel. A qtest can discriminate: bit 0 reads one when the
 * transmitter is idle and zero while a byte is being sent (and, inferred, while
 * one waits with the transmitter off).
 */
/* rr1: r8, space z85c30_rr, reset unknown */
#define Z85C30_RR1_OFFSET                            0x1u /* established */
#define Z85C30_RR1_END_OF_FRAME_SHIFT                7 /* established */
#define Z85C30_RR1_END_OF_FRAME_MASK                 0x1u
#define Z85C30_RR1_END_OF_FRAME_INPLACE (Z85C30_RR1_END_OF_FRAME_MASK << Z85C30_RR1_END_OF_FRAME_SHIFT)
#define Z85C30_RR1_CRC_FRAMING_ERROR_SHIFT           6 /* established */
#define Z85C30_RR1_CRC_FRAMING_ERROR_MASK            0x1u
#define Z85C30_RR1_CRC_FRAMING_ERROR_INPLACE (Z85C30_RR1_CRC_FRAMING_ERROR_MASK << Z85C30_RR1_CRC_FRAMING_ERROR_SHIFT)
#define Z85C30_RR1_RX_OVERRUN_SHIFT                  5 /* established */
#define Z85C30_RR1_RX_OVERRUN_MASK                   0x1u
#define Z85C30_RR1_RX_OVERRUN_INPLACE (Z85C30_RR1_RX_OVERRUN_MASK << Z85C30_RR1_RX_OVERRUN_SHIFT)
#define Z85C30_RR1_PARITY_ERROR_SHIFT                4 /* established */
#define Z85C30_RR1_PARITY_ERROR_MASK                 0x1u
#define Z85C30_RR1_PARITY_ERROR_INPLACE (Z85C30_RR1_PARITY_ERROR_MASK << Z85C30_RR1_PARITY_ERROR_SHIFT)
#define Z85C30_RR1_RESIDUE_SHIFT                     1 /* established */
#define Z85C30_RR1_RESIDUE_MASK                      0x7u
#define Z85C30_RR1_RESIDUE_INPLACE (Z85C30_RR1_RESIDUE_MASK << Z85C30_RR1_RESIDUE_SHIFT)
#define Z85C30_RR1_ALL_SENT_SHIFT                    0 /* established */
#define Z85C30_RR1_ALL_SENT_MASK                     0x1u
#define Z85C30_RR1_ALL_SENT_INPLACE (Z85C30_RR1_ALL_SENT_MASK << Z85C30_RR1_ALL_SENT_SHIFT)

/*
 * Interrupt vector, modified by status in channel B only. No shipped Indigo
 * code reads it.
 */
/* rr2: r8, space z85c30_rr, reset unknown */
#define Z85C30_RR2_OFFSET                            0x2u /* established */

/*
 * Interrupt pending bits, channel A only (always zero from channel B per the
 * figure; IRIX reads it only through channel A's control port). The handler
 * reads it first to see which channel and which cause interrupted. A qtest can
 * discriminate: a received character with receive interrupts enabled sets the
 * channel's receive pending bit; the reset-highest-IUS command and the data
 * read clear it.
 */
/* rr3: r8, space z85c30_rr, reset 0x0 */
#define Z85C30_RR3_OFFSET                            0x3u /* established */
#define Z85C30_RR3_A_RX_IP_SHIFT                     5 /* established */
#define Z85C30_RR3_A_RX_IP_MASK                      0x1u
#define Z85C30_RR3_A_RX_IP_INPLACE (Z85C30_RR3_A_RX_IP_MASK << Z85C30_RR3_A_RX_IP_SHIFT)
#define Z85C30_RR3_A_TX_IP_SHIFT                     4 /* established */
#define Z85C30_RR3_A_TX_IP_MASK                      0x1u
#define Z85C30_RR3_A_TX_IP_INPLACE (Z85C30_RR3_A_TX_IP_MASK << Z85C30_RR3_A_TX_IP_SHIFT)
#define Z85C30_RR3_A_EXT_IP_SHIFT                    3 /* established */
#define Z85C30_RR3_A_EXT_IP_MASK                     0x1u
#define Z85C30_RR3_A_EXT_IP_INPLACE (Z85C30_RR3_A_EXT_IP_MASK << Z85C30_RR3_A_EXT_IP_SHIFT)
#define Z85C30_RR3_B_RX_IP_SHIFT                     2 /* established */
#define Z85C30_RR3_B_RX_IP_MASK                      0x1u
#define Z85C30_RR3_B_RX_IP_INPLACE (Z85C30_RR3_B_RX_IP_MASK << Z85C30_RR3_B_RX_IP_SHIFT)
#define Z85C30_RR3_B_TX_IP_SHIFT                     1 /* established */
#define Z85C30_RR3_B_TX_IP_MASK                      0x1u
#define Z85C30_RR3_B_TX_IP_INPLACE (Z85C30_RR3_B_TX_IP_MASK << Z85C30_RR3_B_TX_IP_SHIFT)
#define Z85C30_RR3_B_EXT_IP_SHIFT                    0 /* established */
#define Z85C30_RR3_B_EXT_IP_MASK                     0x1u
#define Z85C30_RR3_B_EXT_IP_INPLACE (Z85C30_RR3_B_EXT_IP_MASK << Z85C30_RR3_B_EXT_IP_SHIFT)

/*
 * With extended read enabled (write register 7 prime bit 6) this returns write
 * register 5 as last written; with it off the data sheet makes it an image of
 * read register 1. The data sheet says only that extended read lets the written
 * value be read back, not which read register returns which, so the mapping is
 * inferred from the PROM's read-modify-write of RTS, which makes sense only if
 * the read returns write register 5. A qtest can discriminate: set write
 * register 15 bit 0, write 7 prime 0x40, write 5 0x6a, then read pointer 5:
 * 0x6a, not the read register 1 image. Without the feature the PROM's helper
 * writes back a status byte as write register 5 and can switch the keyboard
 * channel's transmitter off. The 1992 SCC/ESCC User's Manual names RR5 as the
 * read-back of write register 5 (ESCC; inferred for the board's part).
 */
/* rr5: r8, space z85c30_rr, reset unknown */
#define Z85C30_RR5_OFFSET                            0x5u /* inferred */

/*
 * Receive buffer: the same register as the data port on a read. The Indigo's
 * drivers use the data port.
 */
/* rr8: r8, space z85c30_rr, reset unknown */
#define Z85C30_RR8_OFFSET                            0x8u /* established */

/*
 * Miscellaneous status (loop and missing-clock bits). No shipped Indigo code
 * reads it.
 */
/* rr10: r8, space z85c30_rr, reset unknown */
#define Z85C30_RR10_OFFSET                           0xau /* established */

/*
 * Baud rate generator time constant, low byte: reads back what write register
 * 12 holds.
 */
/* rr12: r8, space z85c30_rr, reset unknown */
#define Z85C30_RR12_OFFSET                           0xcu /* established */

/*
 * Baud rate generator time constant, high byte.
 */
/* rr13: r8, space z85c30_rr, reset unknown */
#define Z85C30_RR13_OFFSET                           0xdu /* established */

/*
 * Read-back of write register 7 prime on an 85C30 with the extended-read
 * feature enabled. The data sheet names the extended-read feature but not this
 * register number; IRIX writes 0x60 to write register 7 prime and expects to
 * read 0x60 here, and otherwise sets a flag that marks the chip as a plain
 * Z8530. A qtest can discriminate: write register 15 gets 0x01, write register
 * 7 prime gets 0x60, read register 14 returns 0x60. The 1992 SCC/ESCC User's
 * Manual names RR14 as the read-back of write register 7 prime when extended
 * read is on (stated for the ESCC; inferred for the board's part).
 */
/* rr14: r8, space z85c30_rr, reset unknown */
#define Z85C30_RR14_OFFSET                           0xeu /* inferred */

/*
 * External/status interrupt enables as written (zero count, DCD, sync/hunt,
 * CTS, transmit underrun, break/abort). Bits 0 and 2 read zero (figure 20).
 */
/* rr15: r8, space z85c30_rr, reset unknown */
#define Z85C30_RR15_OFFSET                           0xfu /* established */

/*
 * Channel B control port. A write goes to the register the pointer selects
 * (write register 0 when the pointer is clear); a read returns the register the
 * pointer selects (read register 0 when clear). The pointer is set only by a
 * write to write register 0 and clears after every access. A qtest can
 * discriminate: write 12 then 10 to set the time constant, then write 12 and
 * read: the control port returns 10, and a following read returns read register
 * 0.
 */
/* ctrl_b: rw8, space z85c30_window, reset unknown */
#define Z85C30_CTRL_B_OFFSET                         0x3u /* established */

/*
 * Channel B data port: transmit buffer on a write, receive buffer on a read. A
 * read with no character returns the last or an undefined value; no shipped
 * code reads it unless read register 0 reports a character. A qtest can
 * discriminate: a data read clears read register 0 bit 0.
 */
/* data_b: rw8, space z85c30_window, reset unknown */
#define Z85C30_DATA_B_OFFSET                         0x7u /* established */

/*
 * Channel A control port. Write registers 2 and 9 and read register 3 are
 * shared by the pair and are reached through either channel; IRIX reads read
 * register 3 through this port and the PROM writes write register 9 through
 * either channel's port. A qtest can discriminate: a hardware reset written to
 * write register 9 through channel A resets channel B too.
 */
/* ctrl_a: rw8, space z85c30_window, reset unknown */
#define Z85C30_CTRL_A_OFFSET                         0xbu /* established */

/*
 * Channel A data port. Same as the channel B data port.
 */
/* data_a: rw8, space z85c30_window, reset unknown */
#define Z85C30_DATA_A_OFFSET                         0xfu /* established */

/*
 * Command and pointer. Bits 2:0 select the register for the next control-port
 * access, bits 5:3 are a command code, bits 7:6 are a CRC command. Every
 * shipped write to a register other than 0 is two control-port writes: the
 * number, then the value. A qtest can discriminate: a pointer written then a
 * second write leaves the pointer clear, so a third write is again to write
 * register 0.
 */
/* wr0: w8, space z85c30_wr, reset 0x0 */
#define Z85C30_WR0_OFFSET                            0x0u /* established */
#define Z85C30_WR0_CRC_SHIFT                         6 /* established */
#define Z85C30_WR0_CRC_MASK                          0x3u
#define Z85C30_WR0_CRC_INPLACE (Z85C30_WR0_CRC_MASK << Z85C30_WR0_CRC_SHIFT)
#define Z85C30_WR0_COMMAND_SHIFT                     3 /* established */
#define Z85C30_WR0_COMMAND_MASK                      0x7u
#define Z85C30_WR0_COMMAND_INPLACE (Z85C30_WR0_COMMAND_MASK << Z85C30_WR0_COMMAND_SHIFT)
#define Z85C30_WR0_POINTER_SHIFT                     0 /* established */
#define Z85C30_WR0_POINTER_MASK                      0x7u
#define Z85C30_WR0_POINTER_INPLACE (Z85C30_WR0_POINTER_MASK << Z85C30_WR0_POINTER_SHIFT)

/*
 * Transmit and receive interrupt modes. The IRIX driver keeps a copy and ORs in
 * the external-interrupt enable when a modem line must wake it; the PROM writes
 * 1 on the mouse channel (external interrupt only) and leaves the others
 * polled. A qtest can discriminate: with bit 1 and master interrupt enable set,
 * the channel's interrupt line asserts when a written byte leaves the transmit
 * buffer; setting bit 1 on an already idle channel raises nothing (inferred,
 * README Interrupts).
 */
/* wr1: w8, space z85c30_wr, reset unknown */
#define Z85C30_WR1_OFFSET                            0x1u /* established */
#define Z85C30_WR1_WAIT_DMA_ENABLE_SHIFT             7 /* established */
#define Z85C30_WR1_WAIT_DMA_ENABLE_MASK              0x1u
#define Z85C30_WR1_WAIT_DMA_ENABLE_INPLACE (Z85C30_WR1_WAIT_DMA_ENABLE_MASK << Z85C30_WR1_WAIT_DMA_ENABLE_SHIFT)
#define Z85C30_WR1_WAIT_DMA_FUNCTION_SHIFT           6 /* established */
#define Z85C30_WR1_WAIT_DMA_FUNCTION_MASK            0x1u
#define Z85C30_WR1_WAIT_DMA_FUNCTION_INPLACE (Z85C30_WR1_WAIT_DMA_FUNCTION_MASK << Z85C30_WR1_WAIT_DMA_FUNCTION_SHIFT)
#define Z85C30_WR1_WAIT_DMA_ON_RX_SHIFT              5 /* established */
#define Z85C30_WR1_WAIT_DMA_ON_RX_MASK               0x1u
#define Z85C30_WR1_WAIT_DMA_ON_RX_INPLACE (Z85C30_WR1_WAIT_DMA_ON_RX_MASK << Z85C30_WR1_WAIT_DMA_ON_RX_SHIFT)
#define Z85C30_WR1_RX_INT_MODE_SHIFT                 3 /* established */
#define Z85C30_WR1_RX_INT_MODE_MASK                  0x3u
#define Z85C30_WR1_RX_INT_MODE_INPLACE (Z85C30_WR1_RX_INT_MODE_MASK << Z85C30_WR1_RX_INT_MODE_SHIFT)
#define Z85C30_WR1_PARITY_SPECIAL_SHIFT              2 /* established */
#define Z85C30_WR1_PARITY_SPECIAL_MASK               0x1u
#define Z85C30_WR1_PARITY_SPECIAL_INPLACE (Z85C30_WR1_PARITY_SPECIAL_MASK << Z85C30_WR1_PARITY_SPECIAL_SHIFT)
#define Z85C30_WR1_TX_INT_ENABLE_SHIFT               1 /* established */
#define Z85C30_WR1_TX_INT_ENABLE_MASK                0x1u
#define Z85C30_WR1_TX_INT_ENABLE_INPLACE (Z85C30_WR1_TX_INT_ENABLE_MASK << Z85C30_WR1_TX_INT_ENABLE_SHIFT)
#define Z85C30_WR1_EXT_INT_ENABLE_SHIFT              0 /* established */
#define Z85C30_WR1_EXT_INT_ENABLE_MASK               0x1u
#define Z85C30_WR1_EXT_INT_ENABLE_INPLACE (Z85C30_WR1_EXT_INT_ENABLE_MASK << Z85C30_WR1_EXT_INT_ENABLE_SHIFT)

/*
 * Interrupt vector, shared by both channels. The Indigo has no
 * interrupt-acknowledge cycle to the chip: its interrupt output is an ordinary
 * level into the interrupt controller and the handler reads read register 3, so
 * the vector is never delivered. No shipped Indigo code reads read register 2.
 */
/* wr2: w8, space z85c30_wr, reset unknown */
#define Z85C30_WR2_OFFSET                            0x2u /* established */

/*
 * Receive parameters. The PROM writes 0xc0 (eight bits, receiver disabled) then
 * 0xc1 (receiver enabled); the IRIX driver builds the value from the character
 * size and ORs in the receiver enable and auto-enables as the port mode
 * requires.
 */
/* wr3: w8, space z85c30_wr, reset unknown */
#define Z85C30_WR3_OFFSET                            0x3u /* established */
#define Z85C30_WR3_RX_BITS_SHIFT                     6 /* established */
#define Z85C30_WR3_RX_BITS_MASK                      0x3u
#define Z85C30_WR3_RX_BITS_INPLACE (Z85C30_WR3_RX_BITS_MASK << Z85C30_WR3_RX_BITS_SHIFT)
#define Z85C30_WR3_AUTO_ENABLES_SHIFT                5 /* established */
#define Z85C30_WR3_AUTO_ENABLES_MASK                 0x1u
#define Z85C30_WR3_AUTO_ENABLES_INPLACE (Z85C30_WR3_AUTO_ENABLES_MASK << Z85C30_WR3_AUTO_ENABLES_SHIFT)
#define Z85C30_WR3_ENTER_HUNT_SHIFT                  4 /* established */
#define Z85C30_WR3_ENTER_HUNT_MASK                   0x1u
#define Z85C30_WR3_ENTER_HUNT_INPLACE (Z85C30_WR3_ENTER_HUNT_MASK << Z85C30_WR3_ENTER_HUNT_SHIFT)
#define Z85C30_WR3_RX_CRC_ENABLE_SHIFT               3 /* established */
#define Z85C30_WR3_RX_CRC_ENABLE_MASK                0x1u
#define Z85C30_WR3_RX_CRC_ENABLE_INPLACE (Z85C30_WR3_RX_CRC_ENABLE_MASK << Z85C30_WR3_RX_CRC_ENABLE_SHIFT)
#define Z85C30_WR3_ADDRESS_SEARCH_SHIFT              2 /* established */
#define Z85C30_WR3_ADDRESS_SEARCH_MASK               0x1u
#define Z85C30_WR3_ADDRESS_SEARCH_INPLACE (Z85C30_WR3_ADDRESS_SEARCH_MASK << Z85C30_WR3_ADDRESS_SEARCH_SHIFT)
#define Z85C30_WR3_SYNC_LOAD_INHIBIT_SHIFT           1 /* established */
#define Z85C30_WR3_SYNC_LOAD_INHIBIT_MASK            0x1u
#define Z85C30_WR3_SYNC_LOAD_INHIBIT_INPLACE (Z85C30_WR3_SYNC_LOAD_INHIBIT_MASK << Z85C30_WR3_SYNC_LOAD_INHIBIT_SHIFT)
#define Z85C30_WR3_RX_ENABLE_SHIFT                   0 /* established */
#define Z85C30_WR3_RX_ENABLE_MASK                    0x1u
#define Z85C30_WR3_RX_ENABLE_INPLACE (Z85C30_WR3_RX_ENABLE_MASK << Z85C30_WR3_RX_ENABLE_SHIFT)

/*
 * Transmit and receive modes. The PROM writes 0x44 (x16 clock, one stop bit, no
 * parity) for every port except the keyboard, which gets 0x45 (odd parity
 * enabled). The IRIX driver derives parity and stop bits from the termios flags
 * and always uses x16 clock mode.
 */
/* wr4: w8, space z85c30_wr, reset unknown */
#define Z85C30_WR4_OFFSET                            0x4u /* established */
#define Z85C30_WR4_CLOCK_MODE_SHIFT                  6 /* established */
#define Z85C30_WR4_CLOCK_MODE_MASK                   0x3u
#define Z85C30_WR4_CLOCK_MODE_INPLACE (Z85C30_WR4_CLOCK_MODE_MASK << Z85C30_WR4_CLOCK_MODE_SHIFT)
#define Z85C30_WR4_SYNC_MODE_SHIFT                   4 /* established */
#define Z85C30_WR4_SYNC_MODE_MASK                    0x3u
#define Z85C30_WR4_SYNC_MODE_INPLACE (Z85C30_WR4_SYNC_MODE_MASK << Z85C30_WR4_SYNC_MODE_SHIFT)
#define Z85C30_WR4_STOP_BITS_SHIFT                   2 /* established */
#define Z85C30_WR4_STOP_BITS_MASK                    0x3u
#define Z85C30_WR4_STOP_BITS_INPLACE (Z85C30_WR4_STOP_BITS_MASK << Z85C30_WR4_STOP_BITS_SHIFT)
#define Z85C30_WR4_PARITY_EVEN_SHIFT                 1 /* established */
#define Z85C30_WR4_PARITY_EVEN_MASK                  0x1u
#define Z85C30_WR4_PARITY_EVEN_INPLACE (Z85C30_WR4_PARITY_EVEN_MASK << Z85C30_WR4_PARITY_EVEN_SHIFT)
#define Z85C30_WR4_PARITY_ENABLE_SHIFT               0 /* established */
#define Z85C30_WR4_PARITY_ENABLE_MASK                0x1u
#define Z85C30_WR4_PARITY_ENABLE_INPLACE (Z85C30_WR4_PARITY_ENABLE_MASK << Z85C30_WR4_PARITY_ENABLE_SHIFT)

/*
 * Transmit parameters and modem outputs. The PROM's earliest serial write sets
 * the keyboard channel to eight bits with the transmitter enabled and RTS
 * asserted (0x6a); its later initialisation leaves that channel at 0x02 (RTS
 * only). The PROM reads this register back through the extended-read path to
 * toggle RTS (a lamp helper). IRIX toggles RTS in the RS-422 mode switch. A
 * qtest can discriminate: a write of 0x68 enables the transmitter so read
 * register 0 bit 2 reads one.
 */
/* wr5: w8, space z85c30_wr, reset unknown */
#define Z85C30_WR5_OFFSET                            0x5u /* established */
#define Z85C30_WR5_DTR_SHIFT                         7 /* established */
#define Z85C30_WR5_DTR_MASK                          0x1u
#define Z85C30_WR5_DTR_INPLACE (Z85C30_WR5_DTR_MASK << Z85C30_WR5_DTR_SHIFT)
#define Z85C30_WR5_TX_BITS_SHIFT                     5 /* established */
#define Z85C30_WR5_TX_BITS_MASK                      0x3u
#define Z85C30_WR5_TX_BITS_INPLACE (Z85C30_WR5_TX_BITS_MASK << Z85C30_WR5_TX_BITS_SHIFT)
#define Z85C30_WR5_SEND_BREAK_SHIFT                  4 /* established */
#define Z85C30_WR5_SEND_BREAK_MASK                   0x1u
#define Z85C30_WR5_SEND_BREAK_INPLACE (Z85C30_WR5_SEND_BREAK_MASK << Z85C30_WR5_SEND_BREAK_SHIFT)
#define Z85C30_WR5_TX_ENABLE_SHIFT                   3 /* established */
#define Z85C30_WR5_TX_ENABLE_MASK                    0x1u
#define Z85C30_WR5_TX_ENABLE_INPLACE (Z85C30_WR5_TX_ENABLE_MASK << Z85C30_WR5_TX_ENABLE_SHIFT)
#define Z85C30_WR5_CRC16_SHIFT                       2 /* established */
#define Z85C30_WR5_CRC16_MASK                        0x1u
#define Z85C30_WR5_CRC16_INPLACE (Z85C30_WR5_CRC16_MASK << Z85C30_WR5_CRC16_SHIFT)
#define Z85C30_WR5_RTS_SHIFT                         1 /* established */
#define Z85C30_WR5_RTS_MASK                          0x1u
#define Z85C30_WR5_RTS_INPLACE (Z85C30_WR5_RTS_MASK << Z85C30_WR5_RTS_SHIFT)
#define Z85C30_WR5_TX_CRC_ENABLE_SHIFT               0 /* established */
#define Z85C30_WR5_TX_CRC_ENABLE_MASK                0x1u
#define Z85C30_WR5_TX_CRC_ENABLE_INPLACE (Z85C30_WR5_TX_CRC_ENABLE_MASK << Z85C30_WR5_TX_CRC_ENABLE_SHIFT)

/*
 * Sync character or SDLC address. No shipped Indigo code writes it.
 */
/* wr6: w8, space z85c30_wr, reset unknown */
#define Z85C30_WR6_OFFSET                            0x6u /* established */

/*
 * Sync character or SDLC flag. No shipped Indigo code writes it as such; the
 * pointer value 7 reaches write register 7 prime instead when bit 0 of write
 * register 15 is set (see wr7p).
 */
/* wr7: w8, space z85c30_wr, reset unknown */
#define Z85C30_WR7_OFFSET                            0x7u /* established */

/*
 * Transmit buffer: the same register as the data port on a write. IRIX and the
 * PROM's port driver use the data port, but the PROM's early console (used
 * before RAM is up) writes 8 to the control port and then the character as the
 * next control-port write, so a write through pointer 8 must transmit exactly
 * as a data-port write does. A qtest can discriminate: write 8 then a byte to
 * the control port with the transmitter enabled; the byte leaves the channel
 * and read register 0 bit 2 reads zero until it is sent.
 */
/* wr8: w8, space z85c30_wr, reset unknown */
#define Z85C30_WR8_OFFSET                            0x8u /* established */

/*
 * Master interrupt control and reset, shared by both channels. The PROM writes
 * 0xc0 (hardware reset) to channel B of the console chip and channel A of the
 * other two. IRIX writes 0xc8 (hardware reset and master interrupt enable) to
 * each chip it uses at start-up, 0x08 alone to keep an in-use debug chip alive.
 * The PROM's per-port configure writes 0x40 or 0x80 (channel reset B or A,
 * chosen by bit 3 of the control address). Vector-include and status-high bits
 * are never set. A qtest can discriminate: 0xc0 resets both channels' pointer
 * and interrupt state; 0x08 enables the chip's interrupt output; a channel
 * reset leaves the other channel's registers alone.
 */
/* wr9: w8, space z85c30_wr, reset unknown */
#define Z85C30_WR9_OFFSET                            0x9u /* established */
#define Z85C30_WR9_RESET_SHIFT                       6 /* established */
#define Z85C30_WR9_RESET_MASK                        0x3u
#define Z85C30_WR9_RESET_INPLACE (Z85C30_WR9_RESET_MASK << Z85C30_WR9_RESET_SHIFT)
#define Z85C30_WR9_SOFT_INTACK_SHIFT                 5 /* established */
#define Z85C30_WR9_SOFT_INTACK_MASK                  0x1u
#define Z85C30_WR9_SOFT_INTACK_INPLACE (Z85C30_WR9_SOFT_INTACK_MASK << Z85C30_WR9_SOFT_INTACK_SHIFT)
#define Z85C30_WR9_STATUS_HIGH_SHIFT                 4 /* established */
#define Z85C30_WR9_STATUS_HIGH_MASK                  0x1u
#define Z85C30_WR9_STATUS_HIGH_INPLACE (Z85C30_WR9_STATUS_HIGH_MASK << Z85C30_WR9_STATUS_HIGH_SHIFT)
#define Z85C30_WR9_MIE_SHIFT                         3 /* established */
#define Z85C30_WR9_MIE_MASK                          0x1u
#define Z85C30_WR9_MIE_INPLACE (Z85C30_WR9_MIE_MASK << Z85C30_WR9_MIE_SHIFT)
#define Z85C30_WR9_DLC_SHIFT                         2 /* established */
#define Z85C30_WR9_DLC_MASK                          0x1u
#define Z85C30_WR9_DLC_INPLACE (Z85C30_WR9_DLC_MASK << Z85C30_WR9_DLC_SHIFT)
#define Z85C30_WR9_NV_SHIFT                          1 /* established */
#define Z85C30_WR9_NV_MASK                           0x1u
#define Z85C30_WR9_NV_INPLACE (Z85C30_WR9_NV_MASK << Z85C30_WR9_NV_SHIFT)
#define Z85C30_WR9_VIS_SHIFT                         0 /* established */
#define Z85C30_WR9_VIS_MASK                          0x1u
#define Z85C30_WR9_VIS_INPLACE (Z85C30_WR9_VIS_MASK << Z85C30_WR9_VIS_SHIFT)

/*
 * Miscellaneous transmitter and receiver control: NRZ, no loop, as the IRIX
 * driver writes zero after every reconfiguration. The PROM does not write it.
 */
/* wr10: w8, space z85c30_wr, reset 0x0 */
#define Z85C30_WR10_OFFSET                           0xau /* established */

/*
 * Clock mode. Both the PROM and IRIX write 0x50: receive and transmit clocks
 * from the baud rate generator, TRxC an input. IRIX's external-clock ioctl
 * writes 0x28 instead (both clocks from the TRxC pin). A qtest can
 * discriminate: with 0x50 the channel's baud rate follows the time constant.
 */
/* wr11: w8, space z85c30_wr, reset 0x8 */
#define Z85C30_WR11_OFFSET                           0xbu /* established */
#define Z85C30_WR11_RTXC_XTAL_SHIFT                  7 /* established */
#define Z85C30_WR11_RTXC_XTAL_MASK                   0x1u
#define Z85C30_WR11_RTXC_XTAL_INPLACE (Z85C30_WR11_RTXC_XTAL_MASK << Z85C30_WR11_RTXC_XTAL_SHIFT)
#define Z85C30_WR11_RX_CLOCK_SHIFT                   5 /* established */
#define Z85C30_WR11_RX_CLOCK_MASK                    0x3u
#define Z85C30_WR11_RX_CLOCK_INPLACE (Z85C30_WR11_RX_CLOCK_MASK << Z85C30_WR11_RX_CLOCK_SHIFT)
#define Z85C30_WR11_TX_CLOCK_SHIFT                   3 /* established */
#define Z85C30_WR11_TX_CLOCK_MASK                    0x3u
#define Z85C30_WR11_TX_CLOCK_INPLACE (Z85C30_WR11_TX_CLOCK_MASK << Z85C30_WR11_TX_CLOCK_SHIFT)
#define Z85C30_WR11_TRXC_OUT_SHIFT                   2 /* established */
#define Z85C30_WR11_TRXC_OUT_MASK                    0x1u
#define Z85C30_WR11_TRXC_OUT_INPLACE (Z85C30_WR11_TRXC_OUT_MASK << Z85C30_WR11_TRXC_OUT_SHIFT)
#define Z85C30_WR11_TRXC_SOURCE_SHIFT                0 /* established */
#define Z85C30_WR11_TRXC_SOURCE_MASK                 0x3u
#define Z85C30_WR11_TRXC_SOURCE_INPLACE (Z85C30_WR11_TRXC_SOURCE_MASK << Z85C30_WR11_TRXC_SOURCE_SHIFT)

/*
 * Baud rate generator time constant, low byte. Both programs compute the
 * constant as (3672000 + 16 x baud) / (32 x baud) minus 2, integer division: 10
 * for 9600 baud, 189 for 600, 22 for 4800, 94 for 1200 (computed, not read from
 * a table). A qtest can discriminate: a time constant of 10 with the x16 clock
 * mode and a 3.672 MHz source is about 9562 baud.
 */
/* wr12: w8, space z85c30_wr, reset unknown */
#define Z85C30_WR12_OFFSET                           0xcu /* established */

/*
 * Baud rate generator time constant, high byte. Zero for every rate at or above
 * 300 baud.
 */
/* wr13: w8, space z85c30_wr, reset unknown */
#define Z85C30_WR13_OFFSET                           0xdu /* established */

/*
 * Miscellaneous control. The IRIX driver writes 0 while changing the time
 * constant, then 1 (generator enabled, source bit clear); the PROM writes only
 * 1, after the time constant (the 0 in its sequence is write register 13). The
 * source bit is never set. Bit 1 clear selects the RTxC pin (or the crystal
 * oscillator, per write register 11 bit 7) and set selects PCLK (SCC/ESCC
 * User's Manual 1992, write register 14 text); which board net carries the
 * 3.672 MHz is not known, and a model needs only the frequency.
 */
/* wr14: w8, space z85c30_wr, reset unknown */
#define Z85C30_WR14_OFFSET                           0xeu /* established */
#define Z85C30_WR14_DPLL_COMMAND_SHIFT               5 /* established */
#define Z85C30_WR14_DPLL_COMMAND_MASK                0x7u
#define Z85C30_WR14_DPLL_COMMAND_INPLACE (Z85C30_WR14_DPLL_COMMAND_MASK << Z85C30_WR14_DPLL_COMMAND_SHIFT)
#define Z85C30_WR14_LOCAL_LOOPBACK_SHIFT             4 /* established */
#define Z85C30_WR14_LOCAL_LOOPBACK_MASK              0x1u
#define Z85C30_WR14_LOCAL_LOOPBACK_INPLACE (Z85C30_WR14_LOCAL_LOOPBACK_MASK << Z85C30_WR14_LOCAL_LOOPBACK_SHIFT)
#define Z85C30_WR14_AUTO_ECHO_SHIFT                  3 /* established */
#define Z85C30_WR14_AUTO_ECHO_MASK                   0x1u
#define Z85C30_WR14_AUTO_ECHO_INPLACE (Z85C30_WR14_AUTO_ECHO_MASK << Z85C30_WR14_AUTO_ECHO_SHIFT)
#define Z85C30_WR14_DTR_REQ_FUNCTION_SHIFT           2 /* established */
#define Z85C30_WR14_DTR_REQ_FUNCTION_MASK            0x1u
#define Z85C30_WR14_DTR_REQ_FUNCTION_INPLACE (Z85C30_WR14_DTR_REQ_FUNCTION_MASK << Z85C30_WR14_DTR_REQ_FUNCTION_SHIFT)
#define Z85C30_WR14_BRG_SOURCE_SHIFT                 1 /* established */
#define Z85C30_WR14_BRG_SOURCE_MASK                  0x1u
#define Z85C30_WR14_BRG_SOURCE_INPLACE (Z85C30_WR14_BRG_SOURCE_MASK << Z85C30_WR14_BRG_SOURCE_SHIFT)
#define Z85C30_WR14_BRG_ENABLE_SHIFT                 0 /* established */
#define Z85C30_WR14_BRG_ENABLE_MASK                  0x1u
#define Z85C30_WR14_BRG_ENABLE_INPLACE (Z85C30_WR14_BRG_ENABLE_MASK << Z85C30_WR14_BRG_ENABLE_SHIFT)

/*
 * External/status interrupt control. IRIX writes 0x01 on every port at
 * start-up, then ORs 0x20 (CTS interrupt) into the mouse channel's copy; the
 * PROM writes 0x81 (break interrupt plus bit 0), or 0x09 (DCD interrupt plus
 * bit 0) on the mouse channel. Bit 0 is labelled zero in the data sheet figure
 * and the Indigo drivers set it before writing pointer 7; see wr7p.
 */
/* wr15: w8, space z85c30_wr, reset 0xf8 */
#define Z85C30_WR15_OFFSET                           0xfu /* established */
#define Z85C30_WR15_BREAK_ABORT_IE_SHIFT             7 /* established */
#define Z85C30_WR15_BREAK_ABORT_IE_MASK              0x1u
#define Z85C30_WR15_BREAK_ABORT_IE_INPLACE (Z85C30_WR15_BREAK_ABORT_IE_MASK << Z85C30_WR15_BREAK_ABORT_IE_SHIFT)
#define Z85C30_WR15_TX_UNDERRUN_IE_SHIFT             6 /* established */
#define Z85C30_WR15_TX_UNDERRUN_IE_MASK              0x1u
#define Z85C30_WR15_TX_UNDERRUN_IE_INPLACE (Z85C30_WR15_TX_UNDERRUN_IE_MASK << Z85C30_WR15_TX_UNDERRUN_IE_SHIFT)
#define Z85C30_WR15_CTS_IE_SHIFT                     5 /* established */
#define Z85C30_WR15_CTS_IE_MASK                      0x1u
#define Z85C30_WR15_CTS_IE_INPLACE (Z85C30_WR15_CTS_IE_MASK << Z85C30_WR15_CTS_IE_SHIFT)
#define Z85C30_WR15_SYNC_HUNT_IE_SHIFT               4 /* established */
#define Z85C30_WR15_SYNC_HUNT_IE_MASK                0x1u
#define Z85C30_WR15_SYNC_HUNT_IE_INPLACE (Z85C30_WR15_SYNC_HUNT_IE_MASK << Z85C30_WR15_SYNC_HUNT_IE_SHIFT)
#define Z85C30_WR15_DCD_IE_SHIFT                     3 /* established */
#define Z85C30_WR15_DCD_IE_MASK                      0x1u
#define Z85C30_WR15_DCD_IE_INPLACE (Z85C30_WR15_DCD_IE_MASK << Z85C30_WR15_DCD_IE_SHIFT)
#define Z85C30_WR15_SDLC_FIFO_ENABLE_SHIFT           2 /* established */
#define Z85C30_WR15_SDLC_FIFO_ENABLE_MASK            0x1u
#define Z85C30_WR15_SDLC_FIFO_ENABLE_INPLACE (Z85C30_WR15_SDLC_FIFO_ENABLE_MASK << Z85C30_WR15_SDLC_FIFO_ENABLE_SHIFT)
#define Z85C30_WR15_ZERO_COUNT_IE_SHIFT              1 /* established */
#define Z85C30_WR15_ZERO_COUNT_IE_MASK               0x1u
#define Z85C30_WR15_ZERO_COUNT_IE_INPLACE (Z85C30_WR15_ZERO_COUNT_IE_MASK << Z85C30_WR15_ZERO_COUNT_IE_SHIFT)
#define Z85C30_WR15_WR7P_ENABLE_SHIFT                0 /* inferred */
#define Z85C30_WR15_WR7P_ENABLE_MASK                 0x1u
#define Z85C30_WR15_WR7P_ENABLE_INPLACE (Z85C30_WR15_WR7P_ENABLE_MASK << Z85C30_WR15_WR7P_ENABLE_SHIFT)

/*
 * Extended feature and FIFO control (85C30 only). The data sheet names the
 * register and its bits but does not say how it is reached; the shipped drivers
 * set bit 0 of write register 15 first and then write pointer 7, so that is the
 * inferred switch. The PROM writes 0x40 (extended read enable); IRIX writes
 * 0x60 (extended read enable and complete-CRC-reception) and then reads read
 * register 14 expecting the same value, which it uses to tell a 85C30 from a
 * plain Z8530 (see the page). A qtest can discriminate: after write register 15
 * gets 0x01 and write register 7 prime gets 0x60, a read of read register 14
 * returns 0x60.
 */
/* wr7p: w8, space z85c30_wr_prime, reset unknown */
#define Z85C30_WR7P_OFFSET                           0x7u /* inferred */
#define Z85C30_WR7P_EXTENDED_READ_ENABLE_SHIFT       6 /* established */
#define Z85C30_WR7P_EXTENDED_READ_ENABLE_MASK        0x1u
#define Z85C30_WR7P_EXTENDED_READ_ENABLE_INPLACE (Z85C30_WR7P_EXTENDED_READ_ENABLE_MASK << Z85C30_WR7P_EXTENDED_READ_ENABLE_SHIFT)
#define Z85C30_WR7P_COMPLETE_CRC_RX_SHIFT            5 /* established */
#define Z85C30_WR7P_COMPLETE_CRC_RX_MASK             0x1u
#define Z85C30_WR7P_COMPLETE_CRC_RX_INPLACE (Z85C30_WR7P_COMPLETE_CRC_RX_MASK << Z85C30_WR7P_COMPLETE_CRC_RX_SHIFT)
#define Z85C30_WR7P_DTR_REQ_FAST_SHIFT               4 /* established */
#define Z85C30_WR7P_DTR_REQ_FAST_MASK                0x1u
#define Z85C30_WR7P_DTR_REQ_FAST_INPLACE (Z85C30_WR7P_DTR_REQ_FAST_MASK << Z85C30_WR7P_DTR_REQ_FAST_SHIFT)
#define Z85C30_WR7P_FORCE_TXD_HIGH_SHIFT             3 /* established */
#define Z85C30_WR7P_FORCE_TXD_HIGH_MASK              0x1u
#define Z85C30_WR7P_FORCE_TXD_HIGH_INPLACE (Z85C30_WR7P_FORCE_TXD_HIGH_MASK << Z85C30_WR7P_FORCE_TXD_HIGH_SHIFT)
#define Z85C30_WR7P_AUTO_RTS_DEACTIVATE_SHIFT        2 /* established */
#define Z85C30_WR7P_AUTO_RTS_DEACTIVATE_MASK         0x1u
#define Z85C30_WR7P_AUTO_RTS_DEACTIVATE_INPLACE (Z85C30_WR7P_AUTO_RTS_DEACTIVATE_MASK << Z85C30_WR7P_AUTO_RTS_DEACTIVATE_SHIFT)
#define Z85C30_WR7P_AUTO_EOM_RESET_SHIFT             1 /* established */
#define Z85C30_WR7P_AUTO_EOM_RESET_MASK              0x1u
#define Z85C30_WR7P_AUTO_EOM_RESET_INPLACE (Z85C30_WR7P_AUTO_EOM_RESET_MASK << Z85C30_WR7P_AUTO_EOM_RESET_SHIFT)
#define Z85C30_WR7P_AUTO_TX_FLAG_SHIFT               0 /* established */
#define Z85C30_WR7P_AUTO_TX_FLAG_MASK                0x1u
#define Z85C30_WR7P_AUTO_TX_FLAG_INPLACE (Z85C30_WR7P_AUTO_TX_FLAG_MASK << Z85C30_WR7P_AUTO_TX_FLAG_SHIFT)

#define Z85C30_CMD_ENABLE_INT_NEXT_RX                0x20u /* established */
#define Z85C30_CMD_ERROR_RESET                       0x30u /* established */
#define Z85C30_CMD_NULL                              0x0u /* established */
#define Z85C30_CMD_POINT_HIGH                        0x8u /* established */
#define Z85C30_CMD_RESET_EXT_STATUS                  0x10u /* established */
#define Z85C30_CMD_RESET_IUS                         0x38u /* established */
#define Z85C30_CMD_RESET_TX_INT                      0x28u /* established */
#define Z85C30_RESET_CHANNEL_A                       0x80u /* established */
#define Z85C30_RESET_CHANNEL_B                       0x40u /* established */
#define Z85C30_RESET_HARDWARE                        0xc0u /* established */

#endif /* Z85C30_GEN_H */
