/* generated from devices/hal2/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 7351beb4687d84d6e47371b82692d8166139fbb06cf6bb435736b2e07c8aa7b2 */
/* HAL2 audio chip (Indy and Indigo2): direct window and indirect registers */
#ifndef HAL2_GEN_H
#define HAL2_GEN_H

#include <stdint.h>


/* enum bres_master */
#define HAL2_BRES_MASTER_MASTER_48K                  0 /* established */
#define HAL2_BRES_MASTER_MASTER_44K1                 1 /* established */
#define HAL2_BRES_MASTER_AES_RX                      2 /* established */

/*
 * Synth DMA control. The kernel driver never touches it; a stand-alone
 * diagnostic writes 0 to 7 and reads each back, so it is a 3-bit read-write
 * field (software expectation). No source says what the synth plays or whether
 * any board has the part. The read address is 0x1184.
 */
/* synth_c: rw16, space indirect, reset unknown */
#define HAL2_SYNTH_C_OFFSET                          0x1104u /* inferred */

/*
 * AES receiver DMA control. Bits 5, 6 and 7 are timestamp enable, timestamp
 * format and sign extension (Linux); the diagnostics write 0x28 plus the
 * channel number to enable timestamping. The kernel driver writes 2 at start.
 * The read address is 0x1284.
 */
/* aesrx_c: rw16, space indirect, reset unknown */
#define HAL2_AESRX_C_OFFSET                          0x1204u /* established */

/*
 * AES transmitter DMA control: the DMA channel in bits 2:0, the clock generator
 * id in bits 4:3 and the data type in bits 9:8 (1 mono, 2 stereo). The kernel
 * driver writes 0x21b (channel 3, generator 3, stereo), the PROM 0x10a (channel
 * 2, generator 1, mono) and the field diagnostic 0x213 (channel 3, generator 2,
 * stereo). The read address is 0x1384.
 */
/* aestx_c: rw16, space indirect, reset unknown */
#define HAL2_AESTX_C_OFFSET                          0x1304u /* established */
#define HAL2_AESTX_C_DATA_TYPE_SHIFT                 8 /* established */
#define HAL2_AESTX_C_DATA_TYPE_MASK                  0x3u
#define HAL2_AESTX_C_DATA_TYPE_INPLACE (HAL2_AESTX_C_DATA_TYPE_MASK << HAL2_AESTX_C_DATA_TYPE_SHIFT)
#define HAL2_AESTX_C_CLOCK_ID_SHIFT                  3 /* established */
#define HAL2_AESTX_C_CLOCK_ID_MASK                   0x3u
#define HAL2_AESTX_C_CLOCK_ID_INPLACE (HAL2_AESTX_C_CLOCK_ID_MASK << HAL2_AESTX_C_CLOCK_ID_SHIFT)
#define HAL2_AESTX_C_DMA_CHANNEL_SHIFT               0 /* inferred */
#define HAL2_AESTX_C_DMA_CHANNEL_MASK                0x7u
#define HAL2_AESTX_C_DMA_CHANNEL_INPLACE (HAL2_AESTX_C_DMA_CHANNEL_MASK << HAL2_AESTX_C_DMA_CHANNEL_SHIFT)

/*
 * Codec A (DAC) control one: the PBUS channel in bits 2:0, the clock generator
 * id in bits 4:3 and the data type in bits 9:8. In the Indigo arrangement codec
 * A is the DAC and codec B the ADC. The kernel driver writes 0x210 (channel 0,
 * generator 2, stereo) here and 0x209 to adc_c1 (channel 1, generator 1,
 * stereo); Linux and NetBSD use generator 1 for the DAC, so the assignment of
 * generators to codecs is software's choice. The read address is 0x1484.
 */
/* dac_c1: rw16, space indirect, reset unknown */
#define HAL2_DAC_C1_OFFSET                           0x1404u /* established */
#define HAL2_DAC_C1_DATA_TYPE_SHIFT                  8 /* established */
#define HAL2_DAC_C1_DATA_TYPE_MASK                   0x3u
#define HAL2_DAC_C1_DATA_TYPE_INPLACE (HAL2_DAC_C1_DATA_TYPE_MASK << HAL2_DAC_C1_DATA_TYPE_SHIFT)
#define HAL2_DAC_C1_CLOCK_ID_SHIFT                   3 /* established */
#define HAL2_DAC_C1_CLOCK_ID_MASK                    0x3u
#define HAL2_DAC_C1_CLOCK_ID_INPLACE (HAL2_DAC_C1_CLOCK_ID_MASK << HAL2_DAC_C1_CLOCK_ID_SHIFT)
#define HAL2_DAC_C1_DMA_CHANNEL_SHIFT                0 /* established */
#define HAL2_DAC_C1_DMA_CHANNEL_MASK                 0x7u
#define HAL2_DAC_C1_DMA_CHANNEL_INPLACE (HAL2_DAC_C1_DMA_CHANNEL_MASK << HAL2_DAC_C1_DMA_CHANNEL_SHIFT)

/*
 * Codec A (DAC) control two, written as two data words. Left and right output
 * attenuation (zero is loudest, 31 quietest), a mute bit and two digital output
 * port bits. Linux mutes with both attenuations at 31 and the mute bit set. The
 * read address is 0x1488 for the low word and 0x1489 for the high word.
 */
/* dac_c2: rw32, space indirect, reset unknown */
#define HAL2_DAC_C2_OFFSET                           0x1408u /* established */
#define HAL2_DAC_C2_ATT_LEFT_SHIFT                   23 /* established */
#define HAL2_DAC_C2_ATT_LEFT_MASK                    0x1fu
#define HAL2_DAC_C2_ATT_LEFT_INPLACE (HAL2_DAC_C2_ATT_LEFT_MASK << HAL2_DAC_C2_ATT_LEFT_SHIFT)
#define HAL2_DAC_C2_ATT_RIGHT_SHIFT                  18 /* established */
#define HAL2_DAC_C2_ATT_RIGHT_MASK                   0x1fu
#define HAL2_DAC_C2_ATT_RIGHT_INPLACE (HAL2_DAC_C2_ATT_RIGHT_MASK << HAL2_DAC_C2_ATT_RIGHT_SHIFT)
#define HAL2_DAC_C2_DIGITAL_OUT_SHIFT                16 /* established */
#define HAL2_DAC_C2_DIGITAL_OUT_MASK                 0x3u
#define HAL2_DAC_C2_DIGITAL_OUT_INPLACE (HAL2_DAC_C2_DIGITAL_OUT_MASK << HAL2_DAC_C2_DIGITAL_OUT_SHIFT)
#define HAL2_DAC_C2_MUTE_SHIFT                       10 /* established */
#define HAL2_DAC_C2_MUTE_MASK                        0x1u
#define HAL2_DAC_C2_MUTE_INPLACE (HAL2_DAC_C2_MUTE_MASK << HAL2_DAC_C2_MUTE_SHIFT)

/*
 * Codec B (ADC) control one, same layout as dac_c1. The read address is 0x1584.
 */
/* adc_c1: rw16, space indirect, reset unknown */
#define HAL2_ADC_C1_OFFSET                           0x1504u /* established */
#define HAL2_ADC_C1_DATA_TYPE_SHIFT                  8 /* established */
#define HAL2_ADC_C1_DATA_TYPE_MASK                   0x3u
#define HAL2_ADC_C1_DATA_TYPE_INPLACE (HAL2_ADC_C1_DATA_TYPE_MASK << HAL2_ADC_C1_DATA_TYPE_SHIFT)
#define HAL2_ADC_C1_CLOCK_ID_SHIFT                   3 /* established */
#define HAL2_ADC_C1_CLOCK_ID_MASK                    0x3u
#define HAL2_ADC_C1_CLOCK_ID_INPLACE (HAL2_ADC_C1_CLOCK_ID_MASK << HAL2_ADC_C1_CLOCK_ID_SHIFT)
#define HAL2_ADC_C1_DMA_CHANNEL_SHIFT                0 /* established */
#define HAL2_ADC_C1_DMA_CHANNEL_MASK                 0x7u
#define HAL2_ADC_C1_DMA_CHANNEL_INPLACE (HAL2_ADC_C1_DMA_CHANNEL_MASK << HAL2_ADC_C1_DMA_CHANNEL_SHIFT)

/*
 * Codec B (ADC) control two, written as two data words: left and right input
 * gain, left and right input select and a mute bit. The read address is 0x1588
 * and 0x1589.
 */
/* adc_c2: rw32, space indirect, reset unknown */
#define HAL2_ADC_C2_OFFSET                           0x1508u /* established */
#define HAL2_ADC_C2_MUTE_SHIFT                       10 /* established */
#define HAL2_ADC_C2_MUTE_MASK                        0x1u
#define HAL2_ADC_C2_MUTE_INPLACE (HAL2_ADC_C2_MUTE_MASK << HAL2_ADC_C2_MUTE_SHIFT)
#define HAL2_ADC_C2_SELECT_LEFT_SHIFT                9 /* established */
#define HAL2_ADC_C2_SELECT_LEFT_MASK                 0x1u
#define HAL2_ADC_C2_SELECT_LEFT_INPLACE (HAL2_ADC_C2_SELECT_LEFT_MASK << HAL2_ADC_C2_SELECT_LEFT_SHIFT)
#define HAL2_ADC_C2_SELECT_RIGHT_SHIFT               8 /* established */
#define HAL2_ADC_C2_SELECT_RIGHT_MASK                0x1u
#define HAL2_ADC_C2_SELECT_RIGHT_INPLACE (HAL2_ADC_C2_SELECT_RIGHT_MASK << HAL2_ADC_C2_SELECT_RIGHT_SHIFT)
#define HAL2_ADC_C2_GAIN_LEFT_SHIFT                  4 /* established */
#define HAL2_ADC_C2_GAIN_LEFT_MASK                   0xfu
#define HAL2_ADC_C2_GAIN_LEFT_INPLACE (HAL2_ADC_C2_GAIN_LEFT_MASK << HAL2_ADC_C2_GAIN_LEFT_SHIFT)
#define HAL2_ADC_C2_GAIN_RIGHT_SHIFT                 0 /* established */
#define HAL2_ADC_C2_GAIN_RIGHT_MASK                  0xfu
#define HAL2_ADC_C2_GAIN_RIGHT_INPLACE (HAL2_ADC_C2_GAIN_RIGHT_MASK << HAL2_ADC_C2_GAIN_RIGHT_SHIFT)

/*
 * Synth DMA handshake control. No shipped software here writes it, so its
 * access is not shown by any source. The read address is 0x1684.
 */
/* synth_map_c: w16, space indirect, reset unknown */
#define HAL2_SYNTH_MAP_C_OFFSET                      0x1604u /* inferred */

/*
 * Clock generator 1 to 3 control one (the three generators sit 0x100 apart):
 * the master clock select. 0 selects the 48 kHz master, 1 the 44.1 kHz master
 * and 2 the clock recovered by the AES receiver. The read address is the write
 * address plus 0x80.
 */
/* bres_c1: rw16, space indirect, reset unknown */
#define HAL2_BRES_C1_OFFSET                          0x2104u /* established */
#define HAL2_BRES_C1_COUNT                           3
#define HAL2_BRES_C1_STRIDE                          256
#define HAL2_BRES_C1_MASTER_SHIFT                    0 /* established */
#define HAL2_BRES_C1_MASTER_MASK                     0x3u
#define HAL2_BRES_C1_MASTER_INPLACE (HAL2_BRES_C1_MASTER_MASK << HAL2_BRES_C1_MASTER_SHIFT)

/*
 * Clock generator 1 to 3 control two, a Bresenham rate generator. The output
 * rate is the master rate times the increment divided by the modulus. The
 * driver reduces rate over master to two numbers of at most 16 bits: the
 * increment goes in the low word and (increment minus modulus minus one),
 * masked to 16 bits, in the high word. Linux fixes the increment at 4 and uses
 * modulus = 4 times master over rate, the diagnostics use 4 with modulus 6, 12
 * and 24 for 32, 16 and 8 kHz from the 48 kHz master, and the PROM uses
 * increment 1, modulus 1 (written as 0xffff) for the master rate itself. Before
 * a change the kernel driver writes increment 0 and the high word 0xffff, then
 * the new master select, then the new pair. The read address is the write
 * address plus 0x80 for the low word (the increment) and plus 0x81 for the high
 * word.
 */
/* bres_c2: rw32, space indirect, reset unknown */
#define HAL2_BRES_C2_OFFSET                          0x2108u /* established */
#define HAL2_BRES_C2_COUNT                           3
#define HAL2_BRES_C2_STRIDE                          256
#define HAL2_BRES_C2_MOD_CONTROL_SHIFT               16 /* established */
#define HAL2_BRES_C2_MOD_CONTROL_MASK                0xffffu
#define HAL2_BRES_C2_MOD_CONTROL_INPLACE (HAL2_BRES_C2_MOD_CONTROL_MASK << HAL2_BRES_C2_MOD_CONTROL_SHIFT)
#define HAL2_BRES_C2_INCREMENT_SHIFT                 0 /* established */
#define HAL2_BRES_C2_INCREMENT_MASK                  0xffffu
#define HAL2_BRES_C2_INCREMENT_INPLACE (HAL2_BRES_C2_INCREMENT_MASK << HAL2_BRES_C2_INCREMENT_SHIFT)

/*
 * Unix timer, four data words: microseconds (word 0, and the low four bits of
 * word 1), tenths of a microsecond (high four bits of word 1) and seconds
 * (words 2 and 3). Loading it arms the timer (status bit 1). The shipped IRIX
 * kernel driver does not use it (its timestamps come from the kernel); only the
 * layout from the public header is recorded. The read address is 0x3184.
 */
/* utime: rw64, space indirect, reset unknown */
#define HAL2_UTIME_OFFSET                            0x3104u /* inferred */

/*
 * State of the relay pin. Written 1 at start by every driver; the diagnostic
 * comment calls it headphone mode. The read address is 0x9180.
 */
/* relay_c: rw16, space indirect, reset unknown */
#define HAL2_RELAY_C_OFFSET                          0x9100u /* established */

/*
 * Global DMA port enable, one bit per port. The kernel driver writes 0x1e at
 * start (everything but the synth input) and Linux and NetBSD set and clear
 * single bits around a transfer. Reads back what was written (five bits). The
 * read address is 0x9184.
 */
/* dma_port_en: rw16, space indirect, reset unknown */
#define HAL2_DMA_PORT_EN_OFFSET                      0x9104u /* established */
#define HAL2_DMA_PORT_EN_CODEC_RX_SHIFT              4 /* established */
#define HAL2_DMA_PORT_EN_CODEC_RX_MASK               0x1u
#define HAL2_DMA_PORT_EN_CODEC_RX_INPLACE (HAL2_DMA_PORT_EN_CODEC_RX_MASK << HAL2_DMA_PORT_EN_CODEC_RX_SHIFT)
#define HAL2_DMA_PORT_EN_CODEC_TX_SHIFT              3 /* established */
#define HAL2_DMA_PORT_EN_CODEC_TX_MASK               0x1u
#define HAL2_DMA_PORT_EN_CODEC_TX_INPLACE (HAL2_DMA_PORT_EN_CODEC_TX_MASK << HAL2_DMA_PORT_EN_CODEC_TX_SHIFT)
#define HAL2_DMA_PORT_EN_AES_TX_SHIFT                2 /* established */
#define HAL2_DMA_PORT_EN_AES_TX_MASK                 0x1u
#define HAL2_DMA_PORT_EN_AES_TX_INPLACE (HAL2_DMA_PORT_EN_AES_TX_MASK << HAL2_DMA_PORT_EN_AES_TX_SHIFT)
#define HAL2_DMA_PORT_EN_AES_RX_SHIFT                1 /* established */
#define HAL2_DMA_PORT_EN_AES_RX_MASK                 0x1u
#define HAL2_DMA_PORT_EN_AES_RX_INPLACE (HAL2_DMA_PORT_EN_AES_RX_MASK << HAL2_DMA_PORT_EN_AES_RX_SHIFT)
#define HAL2_DMA_PORT_EN_SYNTH_IN_SHIFT              0 /* established */
#define HAL2_DMA_PORT_EN_SYNTH_IN_MASK               0x1u
#define HAL2_DMA_PORT_EN_SYNTH_IN_INPLACE (HAL2_DMA_PORT_EN_SYNTH_IN_MASK << HAL2_DMA_PORT_EN_SYNTH_IN_SHIFT)

/*
 * Global DMA endian select, one bit per port with the same bit numbers as
 * dma_port_en. 0 is big endian and 1 little endian. Every shipped sequence runs
 * on a big-endian CPU and leaves the HPC3 channel and descriptor bits big, so
 * this register is the only place a shipped program asks for little-endian
 * samples (NetBSD, for a little-endian encoding; the IRIX loopback diagnostic,
 * for its 'little' choice). What it does to the bytes of each 16-bit sample is
 * not documented: see the byte-order section of the chip page. The read address
 * is 0x9188.
 */
/* dma_end: rw16, space indirect, reset unknown */
#define HAL2_DMA_END_OFFSET                          0x9108u /* established */
#define HAL2_DMA_END_CODEC_RX_SHIFT                  4 /* established */
#define HAL2_DMA_END_CODEC_RX_MASK                   0x1u
#define HAL2_DMA_END_CODEC_RX_INPLACE (HAL2_DMA_END_CODEC_RX_MASK << HAL2_DMA_END_CODEC_RX_SHIFT)
#define HAL2_DMA_END_CODEC_TX_SHIFT                  3 /* established */
#define HAL2_DMA_END_CODEC_TX_MASK                   0x1u
#define HAL2_DMA_END_CODEC_TX_INPLACE (HAL2_DMA_END_CODEC_TX_MASK << HAL2_DMA_END_CODEC_TX_SHIFT)
#define HAL2_DMA_END_AES_TX_SHIFT                    2 /* established */
#define HAL2_DMA_END_AES_TX_MASK                     0x1u
#define HAL2_DMA_END_AES_TX_INPLACE (HAL2_DMA_END_AES_TX_MASK << HAL2_DMA_END_AES_TX_SHIFT)
#define HAL2_DMA_END_AES_RX_SHIFT                    1 /* established */
#define HAL2_DMA_END_AES_RX_MASK                     0x1u
#define HAL2_DMA_END_AES_RX_INPLACE (HAL2_DMA_END_AES_RX_MASK << HAL2_DMA_END_AES_RX_SHIFT)
#define HAL2_DMA_END_SYNTH_IN_SHIFT                  0 /* established */
#define HAL2_DMA_END_SYNTH_IN_MASK                   0x1u
#define HAL2_DMA_END_SYNTH_IN_INPLACE (HAL2_DMA_END_SYNTH_IN_MASK << HAL2_DMA_END_SYNTH_IN_SHIFT)

/*
 * Global PBUS DMA enable: one bit per HPC3 peripheral-bus channel, bit n lets
 * the chip drive its request line for channel n. The kernel driver writes 0xf
 * (channels 0 to 3); Linux sets the bit of each channel it uses. The read
 * address is 0x918c.
 */
/* dma_drv: rw16, space indirect, reset unknown */
#define HAL2_DMA_DRV_OFFSET                          0x910cu /* established */

/*
 * Status and reset. Software writes 0x18 to release the chip and the codec from
 * reset (Linux and the diagnostics first write 0 to assert both; the IRIX
 * kernel driver does not). Bit 0 is polled after every indirect-register access
 * and reads 1 while the access is in progress; the kernel driver polls it with
 * no timeout. The meaning of bit 1 (the timer is armed) and bit 2 (codec mode)
 * comes from the public header and Linux only; no shipped binary uses either.
 */
/* isr: rw32, space pio, reset unknown */
#define HAL2_ISR_OFFSET                              0x10u /* established */
#define HAL2_ISR_CODEC_RESET_N_SHIFT                 4 /* established */
#define HAL2_ISR_CODEC_RESET_N_MASK                  0x1u
#define HAL2_ISR_CODEC_RESET_N_INPLACE (HAL2_ISR_CODEC_RESET_N_MASK << HAL2_ISR_CODEC_RESET_N_SHIFT)
#define HAL2_ISR_GLOBAL_RESET_N_SHIFT                3 /* established */
#define HAL2_ISR_GLOBAL_RESET_N_MASK                 0x1u
#define HAL2_ISR_GLOBAL_RESET_N_INPLACE (HAL2_ISR_GLOBAL_RESET_N_MASK << HAL2_ISR_GLOBAL_RESET_N_SHIFT)
#define HAL2_ISR_QUAD_MODE_SHIFT                     2 /* inferred */
#define HAL2_ISR_QUAD_MODE_MASK                      0x1u
#define HAL2_ISR_QUAD_MODE_INPLACE (HAL2_ISR_QUAD_MODE_MASK << HAL2_ISR_QUAD_MODE_SHIFT)
#define HAL2_ISR_USTATUS_SHIFT                       1 /* inferred */
#define HAL2_ISR_USTATUS_MASK                        0x1u
#define HAL2_ISR_USTATUS_INPLACE (HAL2_ISR_USTATUS_MASK << HAL2_ISR_USTATUS_SHIFT)
#define HAL2_ISR_TSTATUS_SHIFT                       0 /* established */
#define HAL2_ISR_TSTATUS_MASK                        0x1u
#define HAL2_ISR_TSTATUS_INPLACE (HAL2_ISR_TSTATUS_MASK << HAL2_ISR_TSTATUS_SHIFT)

/*
 * Presence and revision. The inventory state is the low 15 bits, which hinv
 * prints as board.major.minor. Indy captures print 4.1.0 and Indigo2 captures
 * 1.1.0, so the registers read 0x4010 and 0x1010 (inferred from the printed
 * decode; no capture shows the raw read). The field diagnostic reads the
 * register forty times and expects the same value each time, and knows boards
 * 0, 1 and 4 and major revision 1.
 */
/* rev: r32, space pio, reset unknown */
#define HAL2_REV_OFFSET                              0x20u /* established */
#define HAL2_REV_AUDIO_ABSENT_SHIFT                  15 /* established */
#define HAL2_REV_AUDIO_ABSENT_MASK                   0x1u
#define HAL2_REV_AUDIO_ABSENT_INPLACE (HAL2_REV_AUDIO_ABSENT_MASK << HAL2_REV_AUDIO_ABSENT_SHIFT)
#define HAL2_REV_BOARD_SHIFT                         12 /* established */
#define HAL2_REV_BOARD_MASK                          0x7u
#define HAL2_REV_BOARD_INPLACE (HAL2_REV_BOARD_MASK << HAL2_REV_BOARD_SHIFT)
#define HAL2_REV_CHIP_MAJOR_SHIFT                    4 /* established */
#define HAL2_REV_CHIP_MAJOR_MASK                     0xfu
#define HAL2_REV_CHIP_MAJOR_INPLACE (HAL2_REV_CHIP_MAJOR_MASK << HAL2_REV_CHIP_MAJOR_SHIFT)
#define HAL2_REV_CHIP_MINOR_SHIFT                    0 /* established */
#define HAL2_REV_CHIP_MINOR_MASK                     0xfu
#define HAL2_REV_CHIP_MINOR_INPLACE (HAL2_REV_CHIP_MINOR_MASK << HAL2_REV_CHIP_MINOR_SHIFT)

/*
 * Indirect address. Writing it starts the access: with bit 7 clear the four
 * data registers are written into the indirect register, with bit 7 set the
 * indirect register is read back into the data registers (word chosen by bits
 * 1:0). Software waits for the busy bit in the status register to clear before
 * using the data registers. For a write all four data registers are meaningful
 * (software zeroes the ones it does not use).
 */
/* iar: w32, space pio, reset unknown */
#define HAL2_IAR_OFFSET                              0x30u /* established */
#define HAL2_IAR_BLOCK_SHIFT                         12 /* established */
#define HAL2_IAR_BLOCK_MASK                          0xfu
#define HAL2_IAR_BLOCK_INPLACE (HAL2_IAR_BLOCK_MASK << HAL2_IAR_BLOCK_SHIFT)
#define HAL2_IAR_INSTANCE_SHIFT                      8 /* established */
#define HAL2_IAR_INSTANCE_MASK                       0xfu
#define HAL2_IAR_INSTANCE_INPLACE (HAL2_IAR_INSTANCE_MASK << HAL2_IAR_INSTANCE_SHIFT)
#define HAL2_IAR_READ_SHIFT                          7 /* established */
#define HAL2_IAR_READ_MASK                           0x1u
#define HAL2_IAR_READ_INPLACE (HAL2_IAR_READ_MASK << HAL2_IAR_READ_SHIFT)
#define HAL2_IAR_PARAM_SHIFT                         2 /* inferred */
#define HAL2_IAR_PARAM_MASK                          0x3u
#define HAL2_IAR_PARAM_INPLACE (HAL2_IAR_PARAM_MASK << HAL2_IAR_PARAM_SHIFT)
#define HAL2_IAR_READ_WORD_SHIFT                     0 /* established */
#define HAL2_IAR_READ_WORD_MASK                      0x3u
#define HAL2_IAR_READ_WORD_INPLACE (HAL2_IAR_READ_WORD_MASK << HAL2_IAR_READ_WORD_SHIFT)

/*
 * The four indirect data registers, 16 bits each (only the low 16 bits count:
 * Linux masks reads with 0xffff). The first holds the low word of an indirect
 * register, the second the next word. An indirect register wider than 16 bits
 * is written by filling the registers before the address write. IDR0 to IDR3
 * sit 0x10 apart.
 */
/* idr: rw32, space pio, reset unknown */
#define HAL2_IDR_OFFSET                              0x40u /* established */
#define HAL2_IDR_COUNT                               4
#define HAL2_IDR_STRIDE                              16
#define HAL2_IDR_DATA_SHIFT                          0 /* established */
#define HAL2_IDR_DATA_MASK                           0xffffu
#define HAL2_IDR_DATA_INPLACE (HAL2_IDR_DATA_MASK << HAL2_IDR_DATA_SHIFT)

/*
 * AES receiver status words 1 and 2 (the second is at the next word). The
 * kernel driver never reads them; two shipped diagnostics do. A field
 * diagnostic reads the low byte of word 2 as flags (software expectation): bit
 * 4 weak or noisy signal, bit 3 cannot lock, bits 2:1 data errors, bit 0
 * validity error, any of bits 4:0 set counting as a failure. A stand-alone
 * audio diagnostic polls bits 2:1 of word 1, which show which part of the
 * 24-byte channel-status block is current. Whether the bits are sticky or live
 * is unknown. The AES rate code that RAD-class drivers read is a different
 * chip.
 */
/* aesrx_sr: r32, space pio, reset unknown */
#define HAL2_AESRX_SR_OFFSET                         0x400u /* inferred */
#define HAL2_AESRX_SR_COUNT                          2
#define HAL2_AESRX_SR_STRIDE                         4

/*
 * AES receiver control words 1 and 2. The probe in the shipped driver writes
 * 0xab and 1 and expects them back; if either differs it prints 'AES receiver
 * not responding' and fails. A write of 0 to the first resets the receiver chip
 * (diagnostic comment). Bit meanings are unknown.
 */
/* aesrx_cr: rw32, space pio, reset unknown */
#define HAL2_AESRX_CR_OFFSET                         0x408u /* established */
#define HAL2_AESRX_CR_COUNT                          2
#define HAL2_AESRX_CR_STRIDE                         4

/*
 * AES receiver user-data window, four words.
 */
/* aesrx_ud: r32, space pio, reset unknown */
#define HAL2_AESRX_UD_OFFSET                         0x410u /* inferred */
#define HAL2_AESRX_UD_COUNT                          4
#define HAL2_AESRX_UD_STRIDE                         4

/*
 * AES receiver channel-status bytes, one byte per word, 24 words. The driver
 * reads them to build the received subcode.
 */
/* aesrx_cs: r32, space pio, reset unknown */
#define HAL2_AESRX_CS_OFFSET                         0x420u /* inferred */
#define HAL2_AESRX_CS_COUNT                          24
#define HAL2_AESRX_CS_STRIDE                         4

/*
 * AES transmitter status word.
 */
/* aestx_sr: r32, space pio, reset unknown */
#define HAL2_AESTX_SR_OFFSET                         0x480u /* inferred */

/*
 * AES transmitter control words 1 to 3, at the next three words. The shipped
 * driver and the PROM write 0, 0x83 and 9 to words 1, 2 and 3 (the driver in
 * the order 1, 3, 2) and the driver expects each back; a mismatch prints 'AES
 * transmitter not responding'. Bit meanings are unknown.
 */
/* aestx_cr: rw32, space pio, reset unknown */
#define HAL2_AESTX_CR_OFFSET                         0x484u /* established */
#define HAL2_AESTX_CR_COUNT                          3
#define HAL2_AESTX_CR_STRIDE                         4

/*
 * AES transmitter user-data window, four words. The driver clears all four at
 * start.
 */
/* aestx_ud: w32, space pio, reset unknown */
#define HAL2_AESTX_UD_OFFSET                         0x490u /* established */
#define HAL2_AESTX_UD_COUNT                          4
#define HAL2_AESTX_UD_STRIDE                         4

/*
 * AES transmitter channel-status bytes, one byte per word, 24 words. The PROM
 * writes 4 to the first and zero to the rest.
 */
/* aestx_cs: w32, space pio, reset unknown */
#define HAL2_AESTX_CS_OFFSET                         0x4a0u /* established */
#define HAL2_AESTX_CS_COUNT                          24
#define HAL2_AESTX_CS_STRIDE                         4

/*
 * Headphone and speaker output volume, right then left. NetBSD stores 0 to both
 * at attach and treats 0 as the quiet end. The value range is not given by any
 * source read here. This window is an 8-bit device with its own PBUS PIO
 * timing.
 */
/* volume: w32, space pio, reset unknown */
#define HAL2_VOLUME_OFFSET                           0x800u /* established */
#define HAL2_VOLUME_COUNT                            2
#define HAL2_VOLUME_STRIDE                           4

/*
 * Synth block registers (the header calls the part a DOC): page, register
 * select, data low, data high, interrupt status and DRAM access, in that order
 * from the first offset. Neither the shipped IRIX kernel driver nor the PROM
 * touches this window, so only the layout is known.
 */
/* synth: rw32, space pio, reset unknown */
#define HAL2_SYNTH_OFFSET                            0xc08u /* inferred */
#define HAL2_SYNTH_COUNT                             6
#define HAL2_SYNTH_STRIDE                            4

#define HAL2_AESRX_BASE                              0x400u /* established */
#define HAL2_AESTX_BASE                              0x480u /* established */
#define HAL2_BRES_FIELD_MAX                          0xffffu /* established */
#define HAL2_MASTER_44K1                             0xac44u /* established */
#define HAL2_MASTER_48K                              0xbb80u /* established */
#define HAL2_PBUS_CHANNELS                           0x4u /* established */
/* established */
#define HAL2_PIO_BASE                                0x1fbd8000u
#define HAL2_RESET_ASSERT_US                         0x3deu /* established */
#define HAL2_RESET_RELEASE_US                        0x46u /* established */
#define HAL2_REV_SERVER                              0xffffu /* inferred */

#endif /* HAL2_GEN_H */
