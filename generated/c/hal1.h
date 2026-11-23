/* generated from devices/hal1/registers.toml by defs-gen - do not edit, change
 * the source */
/* defs-gen 4 */
/* input sha256 b396313e787aa345daede108dd656f8d17c2c6d1f003aec5b858c2de640ffe08 */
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
 * comment 'calibrate the ADC' before anything else (audiotst.asm only; the PROM
 * program never writes registers 0 or 1). Which gain steps mean which dB is
 * unknown. A model can ignore the register unless it produces sound; a qtest of
 * the DSP-visible side can write and read nothing back (there is no read path).
 */
/* adc_left: w8, space hal1, reset unknown */
#define HAL1_ADC_LEFT_OFFSET                         0x0u /* inferred */
#define HAL1_ADC_LEFT_GAIN_SHIFT                     2 /* inferred */
#define HAL1_ADC_LEFT_GAIN_MASK                      0x3fu
#define HAL1_ADC_LEFT_GAIN_INPLACE (HAL1_ADC_LEFT_GAIN_MASK << HAL1_ADC_LEFT_GAIN_SHIFT)
#define HAL1_ADC_LEFT_INPUT_SELECT_SHIFT             0 /* established */
#define HAL1_ADC_LEFT_INPUT_SELECT_MASK              0x3u
#define HAL1_ADC_LEFT_INPUT_SELECT_INPLACE (HAL1_ADC_LEFT_INPUT_SELECT_MASK << HAL1_ADC_LEFT_INPUT_SELECT_SHIFT)

/*
 * Right analogue input gain; the diagnostics write the host gain shifted left
 * two, with no select bits (0xfc then 0xfe in the calibrate sequence, see
 * adc_left). The input select is held by register 0.
 */
/* adc_right: w8, space hal1, reset unknown */
#define HAL1_ADC_RIGHT_OFFSET                        0x1u /* inferred */
#define HAL1_ADC_RIGHT_GAIN_SHIFT                    2 /* inferred */
#define HAL1_ADC_RIGHT_GAIN_MASK                     0x3fu
#define HAL1_ADC_RIGHT_GAIN_INPLACE (HAL1_ADC_RIGHT_GAIN_MASK << HAL1_ADC_RIGHT_GAIN_SHIFT)

/*
 * Digital audio (AES/EBU or S/PDIF class) receiver control. Values stored: 0x00
 * and 0x01 (called 'reset' by the two programs, which disagree on which one is
 * reset), 0x07 ('unreset, do not start'), 0x17, 0x1f and 0x5f ('unreset and
 * start'). Bit 4 is set in every 'unreset and start' value and clear in the 'do
 * not start' ones; the low three bits take the values 0, 1 and 7; bits 3 and 6
 * appear only in the 0x1f and 0x5f test variants. What the individual bits do
 * is unknown. The PROM program stores 0x01 (binary, both builds); the other
 * values are audiotst.asm only. A model needs only to accept the writes.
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
 * port word the programs store before the read, whose register field is 3.
 */
/* rx_nonaudio_data: r8, space hal1, reset unknown */
#define HAL1_RX_NONAUDIO_DATA_OFFSET                 0x3u /* established */

/*
 * Read-only revision key. Both programs read it with the read strobe low and
 * register field 5. The PROM's host loader comments call it register 7 of the
 * Actel part; the address field in the instruction is 5, so the index here
 * follows the instruction and the disagreement is recorded as an open question.
 * Bit 7 clear means the gate array is present; the byte's low 8 bits are the
 * revision number the PROM returns and hinv prints as 'Iris Audio Processor:
 * revision N'. The numeric revision of any shipped board is unknown (no hinv
 * capture of an Indigo was found); a PROM-pass model returns a small value
 * below 0x80. A 1994 Usenet post (message-id 310u3v$493@fido.asd.sgi.com)
 * quotes hinv on a 4D/35 as 'Iris Audio Processor: revision 3' and says
 * revision 2 would be a problem for the digital input: the same audio board
 * family but not an R4000-board capture, so 3 is the best-supported value
 * without being a reading from this board. Basis for the index: the PROM binary
 * (both builds) stores the read word with register field 5 and the read strobe
 * low before the read.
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
 * bit 4 itself has no demonstrated role. Basis: audiotst.asm only; the PROM
 * program never writes this register. The interrupt output reaches the DSP's
 * IRQB pin.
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
 * store and compare with the five tests.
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
 * selector shifted left one. The width and encoding of the rate field are not
 * shown.
 */
/* adc_ctl: w8, space hal1, reset unknown */
#define HAL1_ADC_CTL_OFFSET                          0x9u /* inferred */
#define HAL1_ADC_CTL_RATE_SHIFT                      1 /* inferred */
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
 * divide, go. Source-only for the layout; the PROM binary shows only the value.
 */
/* tx_ctl: w8, space hal1, reset unknown */
#define HAL1_TX_CTL_OFFSET                           0xau /* inferred */
#define HAL1_TX_CTL_NO_DIAG_SHIFT                    7 /* inferred */
#define HAL1_TX_CTL_NO_DIAG_MASK                     0x1u
#define HAL1_TX_CTL_NO_DIAG_INPLACE (HAL1_TX_CTL_NO_DIAG_MASK << HAL1_TX_CTL_NO_DIAG_SHIFT)
#define HAL1_TX_CTL_DIVIDE_SHIFT                     4 /* inferred */
#define HAL1_TX_CTL_DIVIDE_MASK                      0x7u
#define HAL1_TX_CTL_DIVIDE_INPLACE (HAL1_TX_CTL_DIVIDE_MASK << HAL1_TX_CTL_DIVIDE_SHIFT)
#define HAL1_TX_CTL_CLOCK_SOURCE_SHIFT               2 /* inferred */
#define HAL1_TX_CTL_CLOCK_SOURCE_MASK                0x3u
#define HAL1_TX_CTL_CLOCK_SOURCE_INPLACE (HAL1_TX_CTL_CLOCK_SOURCE_MASK << HAL1_TX_CTL_CLOCK_SOURCE_SHIFT)
#define HAL1_TX_CTL_RATIO_SHIFT                      1 /* inferred */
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
