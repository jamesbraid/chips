/* generated from devices/hal1/registers.toml by defs-gen - do not edit, change
 * the source */
/* defs-gen 4 */
/* input sha256 42aad1ba82c8b45a5c9a7a742e4058e8bc4089cb7727c6ed8b6d9fe5c51de82b */
/* HAL1 audio gate array behind the Indigo's DSP56001 (R3000 and R4000 boards)
 */
#ifndef HAL1_GEN_H
#define HAL1_GEN_H

#include <stdint.h>


/*
 * Left analogue input: input select in bits 1:0 and a gain field above it. The
 * diagnostics build the byte as the host's gain value shifted left two bits OR
 * the select, one word for microphone and one for line. Which gain steps mean
 * which dB is unknown. A model can ignore the register unless it produces
 * sound; a qtest of the DSP-visible side can write and read nothing back (there
 * is no read path).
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
 * two, with no select bits. The input select is held by register 0.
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
 * start'). The values 0x00 to 0x07 therefore select bits 2:0, bit 4 is a 'go'
 * bit and bit 3 and bit 6 appear in the 0x1f and 0x5f test variants. What the
 * individual bits do is unknown; a model needs only to accept the writes.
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
 * below 0x80.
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
 * bits 3:0 is inferred from those five values; the soft-interrupt bit (bit 4)
 * is inferred to be active low as well, which fits the 0x0f enable store but
 * leaves the end-of-test 'disable all' store at 0x0f unexplained. The interrupt
 * output reaches the DSP's IRQB pin.
 */
/* int_enable: w8, space hal1, reset unknown */
#define HAL1_INT_ENABLE_OFFSET                       0x7u /* inferred */

/*
 * Read: interrupt status, bits 4:0 as the INT_STATUS constants (the handler
 * reads with register field 8, then stores 0x1f to clear). Write 0x1f: clear
 * all status bits. Write 0x00: force the soft interrupt (status bit 4). The two
 * writes are the only values stored. A qtest can discriminate: a read after the
 * clear store shows 0 in bits 4:0; a force store then raises bit 4 and IRQB.
 */
/* int_status: rw8, space hal1, reset unknown */
#define HAL1_INT_STATUS_OFFSET                       0x8u /* established */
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
#define HAL1_ADC_CTL_RATE_MASK                       0x7u
#define HAL1_ADC_CTL_RATE_INPLACE (HAL1_ADC_CTL_RATE_MASK << HAL1_ADC_CTL_RATE_SHIFT)
#define HAL1_ADC_CTL_ENABLE_SHIFT                    0 /* established */
#define HAL1_ADC_CTL_ENABLE_MASK                     0x1u
#define HAL1_ADC_CTL_ENABLE_INPLACE (HAL1_ADC_CTL_ENABLE_MASK << HAL1_ADC_CTL_ENABLE_SHIFT)

/*
 * Transmit control: the digital-to-analogue and digital-output side. The PROM
 * stores 0x8d ('no diagnostic mode, use the AES clock, go'). The diagnostics
 * store 0x80 ('no diagnostic mode, use the 48 kHz clock, do not start') in the
 * dispatch prologue and 0x81 or'd with a transmit sample-rate selector shifted
 * left one to start a test. Bit 7 is therefore the no-diagnostic bit (set in
 * every value seen), bit 0 'go', and the field in between selects the clock; 6
 * is the AES clock in the PROM's value 0x8d, and the host's own transmit rate
 * selector fills the same field in the diagnostics.
 */
/* tx_ctl: w8, space hal1, reset unknown */
#define HAL1_TX_CTL_OFFSET                           0xau /* inferred */
#define HAL1_TX_CTL_NO_DIAG_SHIFT                    7 /* inferred */
#define HAL1_TX_CTL_NO_DIAG_MASK                     0x1u
#define HAL1_TX_CTL_NO_DIAG_INPLACE (HAL1_TX_CTL_NO_DIAG_MASK << HAL1_TX_CTL_NO_DIAG_SHIFT)
#define HAL1_TX_CTL_CLOCK_SHIFT                      1 /* inferred */
#define HAL1_TX_CTL_CLOCK_MASK                       0x7u
#define HAL1_TX_CTL_CLOCK_INPLACE (HAL1_TX_CTL_CLOCK_MASK << HAL1_TX_CTL_CLOCK_SHIFT)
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
