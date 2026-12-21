/* generated from devices/hal1/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 3c23f6a0d8782548d354bb261dd06d74e1aa6e6cd719c67e8b7429d9b860f99a */
/* HAL1 audio gate array behind the Indigo's DSP56001 (R3000 and R4000 boards)
 */
#ifndef HAL1_GEN_H
#define HAL1_GEN_H

#include <stdint.h>


/*
 * Left analogue input: input select in bits 1:0 and a gain field above it. The
 * diagnostics build the byte as the host's gain value shifted left two bits OR
 * the select, one word for microphone and one for line. The diagnostic also
 * stores 0xfe to this register and then 0xfc and 0xfe to register 1 under the
 * comment 'calibrate the ADC' before anything else (the audio diagnostic DSP
 * program only; the PROM program never writes registers 0 or 1). A model can
 * ignore the register unless it produces sound; a qtest of the DSP-visible side
 * can write and read nothing back (there is no read path). The microcode writes
 * 0x32 at start-up (gain index 12, microphone) and later masks the client's
 * value with 0xfc, so bits 7:2 are the index. The shipped audio diagnostic
 * names the gain part as an AD7118 and expects 1.5 dB of attenuation per index
 * (its expected powers fall by 10^0.15 per index; index 11 is 16.5 dB, index 14
 * 21.0 dB), over 45 indices (0 to 44).
 */
/* adc_left: w8, space hal1, reset unknown */
#define HAL1_ADC_LEFT_OFFSET                         0x0u /* inferred */
#define HAL1_ADC_LEFT_GAIN_SHIFT                     2 /* established */
#define HAL1_ADC_LEFT_GAIN_MASK                      0x3fu
#define HAL1_ADC_LEFT_GAIN_INPLACE (HAL1_ADC_LEFT_GAIN_MASK << HAL1_ADC_LEFT_GAIN_SHIFT)
#define HAL1_ADC_LEFT_INPUT_SELECT_SHIFT             0 /* established */
#define HAL1_ADC_LEFT_INPUT_SELECT_MASK              0x3u
#define HAL1_ADC_LEFT_INPUT_SELECT_INPLACE (HAL1_ADC_LEFT_INPUT_SELECT_MASK << HAL1_ADC_LEFT_INPUT_SELECT_SHIFT)

/*
 * Right analogue input gain; the diagnostics write the host gain shifted left
 * two, with no select bits (0xfc then 0xfe in the calibrate sequence, see
 * adc_left). The input select is held by register 0. The microcode writes 0x30
 * at start-up (index 12) and masks the client's value with 0xfc; the step is
 * 1.5 dB per index as for register 0.
 */
/* adc_right: w8, space hal1, reset unknown */
#define HAL1_ADC_RIGHT_OFFSET                        0x1u /* inferred */
#define HAL1_ADC_RIGHT_GAIN_SHIFT                    2 /* established */
#define HAL1_ADC_RIGHT_GAIN_MASK                     0x3fu
#define HAL1_ADC_RIGHT_GAIN_INPLACE (HAL1_ADC_RIGHT_GAIN_MASK << HAL1_ADC_RIGHT_GAIN_SHIFT)

/*
 * Digital audio (AES/EBU or S/PDIF class) receiver control. Values stored: 0x00
 * and 0x01 (called 'reset' by the two programs, which disagree on which one is
 * reset), 0x07 ('unreset, do not start'), 0x17, 0x1f and 0x5f ('unreset and
 * start'). Bit 4 is set in every 'unreset and start' value and clear in the 'do
 * not start' ones; the low three bits take the values 0, 1 and 7 in the PROM
 * and the diagnostics (the microcode also writes 6); bits 3 and 6 appear only
 * in the 0x1f and 0x5f test variants. What the individual bits do is unknown.
 * The PROM program stores 0x01 (binary, both builds); the other values are the
 * audio diagnostic DSP program only. A model needs only to accept the writes.
 * The IRIX microcode writes 6 then 7 at start-up and keeps its copy of the
 * register in a variable whose bit 4 it sets when the digital input is selected
 * and clears when an analogue input is, so bit 4 is the receiver go bit it uses
 * (as the diagnostics' values suggest); the microcode changes nothing else.
 */
/* aes_ctl: w8, space hal1, reset unknown */
#define HAL1_AES_CTL_OFFSET                          0x2u /* inferred */
#define HAL1_AES_CTL_GO_SHIFT                        4 /* inferred */
#define HAL1_AES_CTL_GO_MASK                         0x1u
#define HAL1_AES_CTL_GO_INPLACE (HAL1_AES_CTL_GO_MASK << HAL1_AES_CTL_GO_SHIFT)

/*
 * Read-only. After a receive non-audio interrupt the DSP reads this register
 * thirteen times to collect the received channel-status bytes; the diagnostics
 * store each byte. Writes not seen. The read address is established from the
 * port word the programs store before the read, whose register field is 3. The
 * IRIX microcode reads it four times per block from its receive non-audio
 * handler; the audio diagnostic reads it thirteen times.
 */
/* rx_nonaudio_data: r8, space hal1, reset unknown */
#define HAL1_RX_NONAUDIO_DATA_OFFSET                 0x3u /* inferred */

/*
 * Read-only revision key. Both programs read it with the read strobe low and
 * register field 5. The PROM's host loader comments call it register 7 of the
 * Actel part; the address field in the instruction is 5, so the index here
 * follows the instruction and the disagreement is recorded as an open question.
 * Bit 7 clear means the gate array is present; the byte's low 8 bits are the
 * revision number the PROM returns and hinv prints as 'Iris Audio Processor:
 * revision N'. Published hinv captures (Usenet, 2026-11-27) give the value on
 * real boards: R3000 Indigos print revision 3 (38 captures) or 10 (25), R4000
 * Indigos print 10 in all 70 that show it. The kernel does not read the part;
 * it keeps the state field of the PROM's audio inventory entry (the audio
 * inventory reader in the R3000 Indigo kernel), so the printed value is what
 * the PROM's DSP program read from this register. No board id, PROM or chip
 * revision appears beside any capture, so which board revision gives 3 or 10 is
 * unknown; a model should offer both (R4000: 10). The audio diagnostic refuses
 * to continue unless the revision is above 1 (its message says the revision
 * should be greater than one), so revision 1 or 0 is an old part. The IRIX
 * microcode reads this register once at start-up (p:$ec93 to $ec98) and
 * discards the value, so under IRIX only the PROM's probe depends on it.
 */
/* revision: r8, space hal1, reset unknown */
#define HAL1_REVISION_OFFSET                         0x5u /* inferred */
#define HAL1_REVISION_ABSENT_SHIFT                   7 /* established */
#define HAL1_REVISION_ABSENT_MASK                    0x1u
#define HAL1_REVISION_ABSENT_INPLACE (HAL1_REVISION_ABSENT_MASK << HAL1_REVISION_ABSENT_SHIFT)
#define HAL1_REVISION_REVISION_SHIFT                 0 /* inferred */
#define HAL1_REVISION_REVISION_MASK                  0x7fu
#define HAL1_REVISION_REVISION_INPLACE (HAL1_REVISION_REVISION_MASK << HAL1_REVISION_REVISION_SHIFT)

/*
 * Written once with 0x00 early in the PROM's boot-tune program, first of its
 * register initialisations; its own comment calls it a simulation register. A
 * part that has a test or simulation register behind this index would be put in
 * a known state by the zero. Function otherwise unknown.
 */
/* sim: w8, space hal1, reset unknown */
#define HAL1_SIM_OFFSET                              0x6u /* inferred */

/*
 * Interrupt enable, one bit per interrupt source with the sense inverted: 0x0e
 * enables the receive block interrupt (status bit 0), 0x0d the receive
 * non-audio interrupt (bit 1), 0x0b the transmit block interrupt (bit 2), 0x07
 * the transmit non-audio interrupt (bit 3), and 0x0f is stored both to enable
 * the soft interrupt and to disable all of the others. The active-low sense for
 * bits 3:0 is inferred from those five values; bit 4 is clear in every value
 * stored, including 0x0f, which the diagnostic uses both to 'enable soft
 * interrupts' and to 'disable all interrupts', so the soft interrupt is either
 * never maskable by this register or enabled by the same bits-3:0-high value;
 * bit 4 itself has no demonstrated role. Basis: the audio diagnostic DSP
 * program only; the PROM program never writes this register. The interrupt
 * output reaches the DSP's IRQB pin. The IRIX microcode writes 0x0f (all four
 * masked) at start-up and 0x02 once its transmit sequence is running; with the
 * active-low sense that leaves the receive block, transmit block and transmit
 * non-audio sources enabled and the receive non-audio source masked, which is
 * what a transmitter-driven microcode needs (it polls and services exactly
 * those). The opposite sense would enable only the one source the microcode has
 * no use for. Bit 4 is never set: the microcode stores only 0x0f, 0x02 and 0x00
 * here (0x00 in its receive block handler, enabling the receive non-audio
 * source until that handler stores 0x02), and no program stores a value with
 * bit 4 set; its function, and whether the soft interrupt is maskable at all,
 * is unknown.
 */
/* int_enable: w8, space hal1, reset unknown */
#define HAL1_INT_ENABLE_OFFSET                       0x7u /* inferred */

/*
 * Interrupt status, bits 4:0 as the INT_STATUS constants. The handler reads
 * with register field 8, then stores 0x1f ('clear interrupts'); a store of 0x00
 * is commented 'cause soft interrupts'. Polarity is inferred active low: each
 * of the five tests masks the read value with the source's bit and takes the
 * passing branch when the result is zero (AND, then jump-if-equal; the DSP56001
 * manual sets Z when the 24-bit result is zero), and the error text for a
 * nonzero result is 'interrupt bit missing'. That reads 0 for a pending source,
 * in line with the active-low enable register, and fits 0x1f as 'nothing
 * pending' and 0x00 as 'force'. Whether a 0x00 store forces all five bits or
 * only the soft one is unknown. A qtest cannot decide the polarity from the
 * host side; once a DSP model exists, read after a clear and after a force
 * store and compare with the five tests. The IRIX microcode agrees with the
 * diagnostic on both the read and the write sense: its interrupt routine reads
 * this register and dispatches on the source whose bit reads 0 (tests on bits
 * 2, 3, 0 and 1 that jump when the bit is clear), and each handler acknowledges
 * by writing the source's bit together with bit 4 (0x14, 0x18, 0x11, 0x12), so
 * a written 1 returns a source to idle and the diagnostic's 0x1f clears all
 * five. Two independent programs, one reading each.
 */
/* int_status: rw8, space hal1, reset unknown */
#define HAL1_INT_STATUS_OFFSET                       0x8u /* inferred */
#define HAL1_INT_STATUS_SOFT_SHIFT                   4 /* established */
#define HAL1_INT_STATUS_SOFT_MASK                    0x1u
#define HAL1_INT_STATUS_SOFT_INPLACE (HAL1_INT_STATUS_SOFT_MASK << HAL1_INT_STATUS_SOFT_SHIFT)
#define HAL1_INT_STATUS_TX_NONAUDIO_SHIFT            3 /* established */
#define HAL1_INT_STATUS_TX_NONAUDIO_MASK             0x1u
#define HAL1_INT_STATUS_TX_NONAUDIO_INPLACE (HAL1_INT_STATUS_TX_NONAUDIO_MASK << HAL1_INT_STATUS_TX_NONAUDIO_SHIFT)
#define HAL1_INT_STATUS_TX_BLOCK_SHIFT               2 /* established */
#define HAL1_INT_STATUS_TX_BLOCK_MASK                0x1u
#define HAL1_INT_STATUS_TX_BLOCK_INPLACE (HAL1_INT_STATUS_TX_BLOCK_MASK << HAL1_INT_STATUS_TX_BLOCK_SHIFT)
#define HAL1_INT_STATUS_RX_NONAUDIO_SHIFT            1 /* established */
#define HAL1_INT_STATUS_RX_NONAUDIO_MASK             0x1u
#define HAL1_INT_STATUS_RX_NONAUDIO_INPLACE (HAL1_INT_STATUS_RX_NONAUDIO_MASK << HAL1_INT_STATUS_RX_NONAUDIO_SHIFT)
#define HAL1_INT_STATUS_RX_BLOCK_SHIFT               0 /* established */
#define HAL1_INT_STATUS_RX_BLOCK_MASK                0x1u
#define HAL1_INT_STATUS_RX_BLOCK_INPLACE (HAL1_INT_STATUS_RX_BLOCK_MASK << HAL1_INT_STATUS_RX_BLOCK_SHIFT)

/*
 * Analogue-to-digital converter control. Both programs store 0x00 to disable
 * the converter before configuration (the PROM's comment and the diagnostics
 * agree). The diagnostics enable it with 0x01 OR the host's receive sample-rate
 * selector shifted left one. The IRIX microcode writes (rate & 0x7e) | 1 for
 * the client's input rate and 0x01 at start-up; the HDSP_RATE_* values of the
 * shipped audio header have exactly the fields below.
 */
/* adc_ctl: w8, space hal1, reset unknown */
#define HAL1_ADC_CTL_OFFSET                          0x9u /* inferred */
#define HAL1_ADC_CTL_RATE_SHIFT                      1 /* established */
#define HAL1_ADC_CTL_RATE_MASK                       0x3fu
#define HAL1_ADC_CTL_RATE_INPLACE (HAL1_ADC_CTL_RATE_MASK << HAL1_ADC_CTL_RATE_SHIFT)
#define HAL1_ADC_CTL_ENABLE_SHIFT                    0 /* established */
#define HAL1_ADC_CTL_ENABLE_MASK                     0x1u
#define HAL1_ADC_CTL_ENABLE_INPLACE (HAL1_ADC_CTL_ENABLE_MASK << HAL1_ADC_CTL_ENABLE_SHIFT)

/*
 * Transmit control: the digital-to-analogue and digital-output side. The PROM
 * stores 0x8d (binary, both builds; its comment: no diagnostic mode, use the
 * AES clock, go). The diagnostics store 0x80 (no diagnostic mode, 48 kHz clock,
 * do not start) in the dispatch prologue and 0x81 or'd with the host's transmit
 * sample-rate code shifted left one to start a test. The code layout is
 * described in a comment in the public host-side audio test source: bit 0
 * multiply by 2/3, bits 2:1 clock source (00 is 48 kHz, 01 44.1 kHz, 10 video,
 * 11 AES receiver), bits 5:3 divide; shifted left one that gives the fields
 * below. The PROM's 0x8d is then source 3 (AES receiver), no multiply, no
 * divide, go; the 44.1 kHz crystal value would be 0x85, so 0x8d cannot select
 * it (the shipped header's rate macros, the diagnostic's table and its shift,
 * and the PROM source's comment agree). The tune data the PROM plays is written
 * for a 48 kHz frame rate (decoded from both PROMs); what clock source 3
 * delivers with no digital input is unknown. Source-only for the layout; the
 * PROM binary shows only the value. The IRIX microcode writes 0x01 at start-up
 * (internal 48 kHz clock, transmit on) and (rate & 0x7e) | 1 for the client's
 * output rate, or 0x0d when the output follows an active digital input; it
 * never sets bit 7 and the PROM program and diagnostics always do, so the sense
 * of bit 7 on the production path is unknown (the name 'no diagnostic mode'
 * sits oddly with a bit that is clear in normal use). The PROM's 0x8d and the
 * microcode's 0x0d (output follows a live digital input) differ only in bit 7.
 * The shipped audio header defines the rate fields exactly as below; the rate
 * is the clock source's rate times 2/3 if bit 1, divided by the field in bits
 * 6:4 plus one (the 2/3 applied first), so 0x05 is 44,100 Hz and 0x01 is 48,000
 * Hz.
 */
/* tx_ctl: w8, space hal1, reset unknown */
#define HAL1_TX_CTL_OFFSET                           0xau /* inferred */
#define HAL1_TX_CTL_NO_DIAG_SHIFT                    7 /* unknown */
#define HAL1_TX_CTL_NO_DIAG_MASK                     0x1u
#define HAL1_TX_CTL_NO_DIAG_INPLACE (HAL1_TX_CTL_NO_DIAG_MASK << HAL1_TX_CTL_NO_DIAG_SHIFT)
#define HAL1_TX_CTL_DIVIDE_SHIFT                     4 /* established */
#define HAL1_TX_CTL_DIVIDE_MASK                      0x7u
#define HAL1_TX_CTL_DIVIDE_INPLACE (HAL1_TX_CTL_DIVIDE_MASK << HAL1_TX_CTL_DIVIDE_SHIFT)
#define HAL1_TX_CTL_CLOCK_SOURCE_SHIFT               2 /* established */
#define HAL1_TX_CTL_CLOCK_SOURCE_MASK                0x3u
#define HAL1_TX_CTL_CLOCK_SOURCE_INPLACE (HAL1_TX_CTL_CLOCK_SOURCE_MASK << HAL1_TX_CTL_CLOCK_SOURCE_SHIFT)
#define HAL1_TX_CTL_RATIO_SHIFT                      1 /* established */
#define HAL1_TX_CTL_RATIO_MASK                       0x1u
#define HAL1_TX_CTL_RATIO_INPLACE (HAL1_TX_CTL_RATIO_MASK << HAL1_TX_CTL_RATIO_SHIFT)
#define HAL1_TX_CTL_GO_SHIFT                         0 /* established */
#define HAL1_TX_CTL_GO_MASK                          0x1u
#define HAL1_TX_CTL_GO_INPLACE (HAL1_TX_CTL_GO_MASK << HAL1_TX_CTL_GO_SHIFT)

/*
 * Transmit non-audio data byte. The DSP writes four bytes in a row for each
 * block of channel-status (type 0), user (type 1) or general-purpose control
 * (type 2) data, after selecting the type in register 12. Byte 0's bit 0
 * selects consumer (0) or professional (1) channel status; the other byte
 * meanings are the standard digital-audio channel-status layout as the
 * diagnostics' comments quote it and are not otherwise verified.
 */
/* nonaudio_data: w8, space hal1, reset unknown */
#define HAL1_NONAUDIO_DATA_OFFSET                    0xbu /* inferred */

/*
 * Transmit non-audio data type and reset. The PROM stores 0x00 as part of
 * initialisation. The diagnostics store 0x00, 0x01 or 0x02 to select
 * channel-status, user or general-purpose data and 0x40 then 0x00 to reset the
 * sample address clock.
 */
/* nonaudio_type: w8, space hal1, reset unknown */
#define HAL1_NONAUDIO_TYPE_OFFSET                    0xcu /* inferred */
#define HAL1_NONAUDIO_TYPE_RESET_ADDRESS_CLOCK_SHIFT 6 /* inferred */
#define HAL1_NONAUDIO_TYPE_RESET_ADDRESS_CLOCK_MASK  0x1u
#define HAL1_NONAUDIO_TYPE_RESET_ADDRESS_CLOCK_INPLACE (HAL1_NONAUDIO_TYPE_RESET_ADDRESS_CLOCK_MASK << HAL1_NONAUDIO_TYPE_RESET_ADDRESS_CLOCK_SHIFT)
#define HAL1_NONAUDIO_TYPE_TYPE_SHIFT                0 /* inferred */
#define HAL1_NONAUDIO_TYPE_TYPE_MASK                 0x3u
#define HAL1_NONAUDIO_TYPE_TYPE_INPLACE (HAL1_NONAUDIO_TYPE_TYPE_MASK << HAL1_NONAUDIO_TYPE_TYPE_SHIFT)

#define HAL1_INT_CLEAR_ALL                           0x1fu /* established */
#define HAL1_INT_STATUS_RX_BLOCK                     0x1u /* established */
#define HAL1_INT_STATUS_RX_NONAUDIO                  0x2u /* established */
#define HAL1_INT_STATUS_SOFT                         0x10u /* established */
#define HAL1_INT_STATUS_TX_BLOCK                     0x4u /* established */
#define HAL1_INT_STATUS_TX_NONAUDIO                  0x8u /* established */
#define HAL1_PORTB_DDR_READ                          0x7f00u /* established */
#define HAL1_PORTB_DDR_WRITE                         0x7fffu /* established */
#define HAL1_PORTB_IDLE                              0x6000u /* established */
#define HAL1_PORTB_RD_STROBE                         0x2000u /* established */
#define HAL1_PORTB_REG_SHIFT                         0x8u /* established */
#define HAL1_PORTB_WR_STROBE                         0x4000u /* established */
#define HAL1_REVISION_ABSENT_BIT                     0x80u /* established */

#endif /* HAL1_GEN_H */
