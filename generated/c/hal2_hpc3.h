/* generated from devices/hal2/registers-extra.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 4f01ccd5a441bb631bbb0aff33abf56458b93bd3ff156b39fd2e883ccbfaeb27 */
/* HPC3 registers used by the HAL2 audio path (peripheral-bus DMA, PIO timing,
 * interrupt status) */
#ifndef HAL2_HPC3_GEN_H
#define HAL2_HPC3_GEN_H

#include <stdint.h>


/*
 * Current buffer pointer of peripheral-bus channel n (channels 0 to 7 are
 * 0x2000 apart). The audio drivers of Linux read it to track the DMA position.
 */
/* pbus_bp: r32, reset unknown */
#define HAL2_HPC3_PBUS_BP_OFFSET                     0x0u /* established */
#define HAL2_HPC3_PBUS_BP_COUNT                      8
#define HAL2_HPC3_PBUS_BP_STRIDE                     8192

/*
 * Descriptor pointer of channel n: the physical address of the first
 * descriptor. Software writes it, then writes the control register to start the
 * channel. The kernel driver reads it back twice before the write as a
 * synchronisation step.
 */
/* pbus_dp: rw32, reset unknown */
#define HAL2_HPC3_PBUS_DP_OFFSET                     0x4u /* established */
#define HAL2_HPC3_PBUS_DP_COUNT                      8
#define HAL2_HPC3_PBUS_DP_STRIDE                     8192

/*
 * Channel n control. The layout below is the write layout. A read returns a
 * different layout (word PBUS_CTRL_READ): the interrupt flag in bit 0, which
 * clears when read, and the channel-active flag in bit 1. Software starts a
 * channel with ch_act and ch_act_ld set and stops it by writing only ch_act_ld.
 * The kernel driver builds the word with real_time, ch_act_ld and ch_act set,
 * the receive bit set for input, the flush bit clear, and the little-endian bit
 * clear.
 */
/* pbus_ctrl: rw32, reset unknown */
#define HAL2_HPC3_PBUS_CTRL_OFFSET                   0x1000u /* established */
#define HAL2_HPC3_PBUS_CTRL_COUNT                    8
#define HAL2_HPC3_PBUS_CTRL_STRIDE                   8192
#define HAL2_HPC3_PBUS_CTRL_FIFO_END_SHIFT           24 /* established */
#define HAL2_HPC3_PBUS_CTRL_FIFO_END_MASK            0x3fu
#define HAL2_HPC3_PBUS_CTRL_FIFO_END_INPLACE (HAL2_HPC3_PBUS_CTRL_FIFO_END_MASK << HAL2_HPC3_PBUS_CTRL_FIFO_END_SHIFT)
#define HAL2_HPC3_PBUS_CTRL_FIFO_BEG_SHIFT           16 /* established */
#define HAL2_HPC3_PBUS_CTRL_FIFO_BEG_MASK            0x3fu
#define HAL2_HPC3_PBUS_CTRL_FIFO_BEG_INPLACE (HAL2_HPC3_PBUS_CTRL_FIFO_BEG_MASK << HAL2_HPC3_PBUS_CTRL_FIFO_BEG_SHIFT)
#define HAL2_HPC3_PBUS_CTRL_HIGHWATER_SHIFT          8 /* established */
#define HAL2_HPC3_PBUS_CTRL_HIGHWATER_MASK           0xffu
#define HAL2_HPC3_PBUS_CTRL_HIGHWATER_INPLACE (HAL2_HPC3_PBUS_CTRL_HIGHWATER_MASK << HAL2_HPC3_PBUS_CTRL_HIGHWATER_SHIFT)
#define HAL2_HPC3_PBUS_CTRL_REAL_TIME_SHIFT          6 /* established */
#define HAL2_HPC3_PBUS_CTRL_REAL_TIME_MASK           0x1u
#define HAL2_HPC3_PBUS_CTRL_REAL_TIME_INPLACE (HAL2_HPC3_PBUS_CTRL_REAL_TIME_MASK << HAL2_HPC3_PBUS_CTRL_REAL_TIME_SHIFT)
#define HAL2_HPC3_PBUS_CTRL_CH_ACT_LD_SHIFT          5 /* established */
#define HAL2_HPC3_PBUS_CTRL_CH_ACT_LD_MASK           0x1u
#define HAL2_HPC3_PBUS_CTRL_CH_ACT_LD_INPLACE (HAL2_HPC3_PBUS_CTRL_CH_ACT_LD_MASK << HAL2_HPC3_PBUS_CTRL_CH_ACT_LD_SHIFT)
#define HAL2_HPC3_PBUS_CTRL_CH_ACT_SHIFT             4 /* established */
#define HAL2_HPC3_PBUS_CTRL_CH_ACT_MASK              0x1u
#define HAL2_HPC3_PBUS_CTRL_CH_ACT_INPLACE (HAL2_HPC3_PBUS_CTRL_CH_ACT_MASK << HAL2_HPC3_PBUS_CTRL_CH_ACT_SHIFT)
#define HAL2_HPC3_PBUS_CTRL_FLUSH_SHIFT              3 /* established */
#define HAL2_HPC3_PBUS_CTRL_FLUSH_MASK               0x1u
#define HAL2_HPC3_PBUS_CTRL_FLUSH_INPLACE (HAL2_HPC3_PBUS_CTRL_FLUSH_MASK << HAL2_HPC3_PBUS_CTRL_FLUSH_SHIFT)
#define HAL2_HPC3_PBUS_CTRL_RECEIVE_SHIFT            2 /* established */
#define HAL2_HPC3_PBUS_CTRL_RECEIVE_MASK             0x1u
#define HAL2_HPC3_PBUS_CTRL_RECEIVE_INPLACE (HAL2_HPC3_PBUS_CTRL_RECEIVE_MASK << HAL2_HPC3_PBUS_CTRL_RECEIVE_SHIFT)
#define HAL2_HPC3_PBUS_CTRL_LITTLE_SHIFT             1 /* established */
#define HAL2_HPC3_PBUS_CTRL_LITTLE_MASK              0x1u
#define HAL2_HPC3_PBUS_CTRL_LITTLE_INPLACE (HAL2_HPC3_PBUS_CTRL_LITTLE_MASK << HAL2_HPC3_PBUS_CTRL_LITTLE_SHIFT)

/*
 * DMA interrupt status of every channel except Ethernet: bits 7:0 the
 * peripheral-bus channels, bit 8 and 9 the two SCSI channels. Reading it
 * changes nothing. The register cannot be read in one piece: bits 4:0 are
 * correct at this offset and bits 9:5 at intstat_hi, and the other bits of each
 * read are indeterminate. The kernel interrupt dispatcher reads both and merges
 * them. The status bits are also visible in each channel's own control
 * register.
 */
/* intstat: r32, reset unknown */
#define HAL2_HPC3_INTSTAT_OFFSET                     0x30000u /* established */
#define HAL2_HPC3_INTSTAT_PBUS_SHIFT                 0 /* established */
#define HAL2_HPC3_INTSTAT_PBUS_MASK                  0x1fu
#define HAL2_HPC3_INTSTAT_PBUS_INPLACE (HAL2_HPC3_INTSTAT_PBUS_MASK << HAL2_HPC3_INTSTAT_PBUS_SHIFT)

/*
 * Miscellaneous bits. The PROM sets en_real_time and clears des_endian at
 * start. The reset value is not stated by the specification.
 */
/* misc: rw32, reset unknown */
#define HAL2_HPC3_MISC_OFFSET                        0x30004u /* established */
#define HAL2_HPC3_MISC_DES_ENDIAN_SHIFT              1 /* established */
#define HAL2_HPC3_MISC_DES_ENDIAN_MASK               0x1u
#define HAL2_HPC3_MISC_DES_ENDIAN_INPLACE (HAL2_HPC3_MISC_DES_ENDIAN_MASK << HAL2_HPC3_MISC_DES_ENDIAN_SHIFT)
#define HAL2_HPC3_MISC_EN_REAL_TIME_SHIFT            0 /* established */
#define HAL2_HPC3_MISC_EN_REAL_TIME_MASK             0x1u
#define HAL2_HPC3_MISC_EN_REAL_TIME_INPLACE (HAL2_HPC3_MISC_EN_REAL_TIME_MASK << HAL2_HPC3_MISC_EN_REAL_TIME_SHIFT)

/*
 * Second read window of the DMA interrupt status: bits 9:5 are valid here
 * (peripheral-bus channels 5 to 7 and the two SCSI channels), the rest
 * indeterminate.
 */
/* intstat_hi: r32, reset unknown */
#define HAL2_HPC3_INTSTAT_HI_OFFSET                  0x3000cu /* established */
#define HAL2_HPC3_INTSTAT_HI_UPPER_SHIFT             5 /* established */
#define HAL2_HPC3_INTSTAT_HI_UPPER_MASK              0x1fu
#define HAL2_HPC3_INTSTAT_HI_UPPER_INPLACE (HAL2_HPC3_INTSTAT_HI_UPPER_MASK << HAL2_HPC3_INTSTAT_HI_UPPER_SHIFT)

/*
 * Timing and data format of the device behind each DMA channel, a whole word
 * per channel at a 0x200 stride. A cycle count of zero in a four-bit field
 * means 16 cycles; D3 is two cycles when 0 and three when 1. The kernel driver
 * builds the word from a table, writes it with a K1 store and reads it back to
 * compare. The PROM sets channels 1 to 4 and leaves 0 alone; the kernel sets
 * channels 0 to 3.
 */
/* cfgdma: rw32, reset unknown */
#define HAL2_HPC3_CFGDMA_OFFSET                      0x5c000u /* established */
#define HAL2_HPC3_CFGDMA_COUNT                       8
#define HAL2_HPC3_CFGDMA_STRIDE                      512
#define HAL2_HPC3_CFGDMA_DRQ_LIVE_SHIFT              27 /* established */
#define HAL2_HPC3_CFGDMA_DRQ_LIVE_MASK               0x1u
#define HAL2_HPC3_CFGDMA_DRQ_LIVE_INPLACE (HAL2_HPC3_CFGDMA_DRQ_LIVE_MASK << HAL2_HPC3_CFGDMA_DRQ_LIVE_SHIFT)
#define HAL2_HPC3_CFGDMA_BURST_COUNT_SHIFT           22 /* established */
#define HAL2_HPC3_CFGDMA_BURST_COUNT_MASK            0x1fu
#define HAL2_HPC3_CFGDMA_BURST_COUNT_INPLACE (HAL2_HPC3_CFGDMA_BURST_COUNT_MASK << HAL2_HPC3_CFGDMA_BURST_COUNT_SHIFT)
#define HAL2_HPC3_CFGDMA_REAL_TIME_SHIFT             21 /* established */
#define HAL2_HPC3_CFGDMA_REAL_TIME_MASK              0x1u
#define HAL2_HPC3_CFGDMA_REAL_TIME_INPLACE (HAL2_HPC3_CFGDMA_REAL_TIME_MASK << HAL2_HPC3_CFGDMA_REAL_TIME_SHIFT)
#define HAL2_HPC3_CFGDMA_EVEN_HIGH_SHIFT             19 /* established */
#define HAL2_HPC3_CFGDMA_EVEN_HIGH_MASK              0x1u
#define HAL2_HPC3_CFGDMA_EVEN_HIGH_INPLACE (HAL2_HPC3_CFGDMA_EVEN_HIGH_MASK << HAL2_HPC3_CFGDMA_EVEN_HIGH_SHIFT)
#define HAL2_HPC3_CFGDMA_DS_16_SHIFT                 18 /* established */
#define HAL2_HPC3_CFGDMA_DS_16_MASK                  0x1u
#define HAL2_HPC3_CFGDMA_DS_16_INPLACE (HAL2_HPC3_CFGDMA_DS_16_MASK << HAL2_HPC3_CFGDMA_DS_16_SHIFT)
#define HAL2_HPC3_CFGDMA_WR_D5_SHIFT                 14 /* established */
#define HAL2_HPC3_CFGDMA_WR_D5_MASK                  0xfu
#define HAL2_HPC3_CFGDMA_WR_D5_INPLACE (HAL2_HPC3_CFGDMA_WR_D5_MASK << HAL2_HPC3_CFGDMA_WR_D5_SHIFT)
#define HAL2_HPC3_CFGDMA_WR_D4_SHIFT                 10 /* established */
#define HAL2_HPC3_CFGDMA_WR_D4_MASK                  0xfu
#define HAL2_HPC3_CFGDMA_WR_D4_INPLACE (HAL2_HPC3_CFGDMA_WR_D4_MASK << HAL2_HPC3_CFGDMA_WR_D4_SHIFT)
#define HAL2_HPC3_CFGDMA_WR_D3_SHIFT                 9 /* established */
#define HAL2_HPC3_CFGDMA_WR_D3_MASK                  0x1u
#define HAL2_HPC3_CFGDMA_WR_D3_INPLACE (HAL2_HPC3_CFGDMA_WR_D3_MASK << HAL2_HPC3_CFGDMA_WR_D3_SHIFT)
#define HAL2_HPC3_CFGDMA_RD_D5_SHIFT                 5 /* established */
#define HAL2_HPC3_CFGDMA_RD_D5_MASK                  0xfu
#define HAL2_HPC3_CFGDMA_RD_D5_INPLACE (HAL2_HPC3_CFGDMA_RD_D5_MASK << HAL2_HPC3_CFGDMA_RD_D5_SHIFT)
#define HAL2_HPC3_CFGDMA_RD_D4_SHIFT                 1 /* established */
#define HAL2_HPC3_CFGDMA_RD_D4_MASK                  0xfu
#define HAL2_HPC3_CFGDMA_RD_D4_INPLACE (HAL2_HPC3_CFGDMA_RD_D4_MASK << HAL2_HPC3_CFGDMA_RD_D4_SHIFT)
#define HAL2_HPC3_CFGDMA_RD_D3_SHIFT                 0 /* established */
#define HAL2_HPC3_CFGDMA_RD_D3_MASK                  0x1u
#define HAL2_HPC3_CFGDMA_RD_D3_INPLACE (HAL2_HPC3_CFGDMA_RD_D3_MASK << HAL2_HPC3_CFGDMA_RD_D3_SHIFT)

/*
 * PIO timing and data format of each of the ten peripheral-bus PIO windows, a
 * word per window at a 0x100 stride. A count of zero in the P3 and P4 fields
 * means 16 cycles; P2 is two cycles when 0 and one when 1 (HPC3 specification
 * section 3.4). The audio windows are 0 (HAL2 control, 16-bit), 1 (AES chips,
 * 8-bit on bits 15:8), 2 (volume, 8-bit) and 3 (synth, 16-bit with even bytes
 * high). The kernel driver writes them from a table and reads them back to
 * compare; the PROM writes the same four values.
 */
/* cfgpio: rw32, reset unknown */
#define HAL2_HPC3_CFGPIO_OFFSET                      0x5d000u /* established */
#define HAL2_HPC3_CFGPIO_COUNT                       10
#define HAL2_HPC3_CFGPIO_STRIDE                      256
#define HAL2_HPC3_CFGPIO_EVEN_HIGH_SHIFT             19 /* established */
#define HAL2_HPC3_CFGPIO_EVEN_HIGH_MASK              0x1u
#define HAL2_HPC3_CFGPIO_EVEN_HIGH_INPLACE (HAL2_HPC3_CFGPIO_EVEN_HIGH_MASK << HAL2_HPC3_CFGPIO_EVEN_HIGH_SHIFT)
#define HAL2_HPC3_CFGPIO_DS_16_SHIFT                 18 /* established */
#define HAL2_HPC3_CFGPIO_DS_16_MASK                  0x1u
#define HAL2_HPC3_CFGPIO_DS_16_INPLACE (HAL2_HPC3_CFGPIO_DS_16_MASK << HAL2_HPC3_CFGPIO_DS_16_SHIFT)
#define HAL2_HPC3_CFGPIO_WR_P4_SHIFT                 14 /* established */
#define HAL2_HPC3_CFGPIO_WR_P4_MASK                  0xfu
#define HAL2_HPC3_CFGPIO_WR_P4_INPLACE (HAL2_HPC3_CFGPIO_WR_P4_MASK << HAL2_HPC3_CFGPIO_WR_P4_SHIFT)
#define HAL2_HPC3_CFGPIO_WR_P3_SHIFT                 10 /* established */
#define HAL2_HPC3_CFGPIO_WR_P3_MASK                  0xfu
#define HAL2_HPC3_CFGPIO_WR_P3_INPLACE (HAL2_HPC3_CFGPIO_WR_P3_MASK << HAL2_HPC3_CFGPIO_WR_P3_SHIFT)
#define HAL2_HPC3_CFGPIO_WR_P2_SHIFT                 9 /* established */
#define HAL2_HPC3_CFGPIO_WR_P2_MASK                  0x1u
#define HAL2_HPC3_CFGPIO_WR_P2_INPLACE (HAL2_HPC3_CFGPIO_WR_P2_MASK << HAL2_HPC3_CFGPIO_WR_P2_SHIFT)
#define HAL2_HPC3_CFGPIO_RD_P4_SHIFT                 5 /* established */
#define HAL2_HPC3_CFGPIO_RD_P4_MASK                  0xfu
#define HAL2_HPC3_CFGPIO_RD_P4_INPLACE (HAL2_HPC3_CFGPIO_RD_P4_MASK << HAL2_HPC3_CFGPIO_RD_P4_SHIFT)
#define HAL2_HPC3_CFGPIO_RD_P3_SHIFT                 1 /* established */
#define HAL2_HPC3_CFGPIO_RD_P3_MASK                  0xfu
#define HAL2_HPC3_CFGPIO_RD_P3_INPLACE (HAL2_HPC3_CFGPIO_RD_P3_MASK << HAL2_HPC3_CFGPIO_RD_P3_SHIFT)
#define HAL2_HPC3_CFGPIO_RD_P2_SHIFT                 0 /* established */
#define HAL2_HPC3_CFGPIO_RD_P2_MASK                  0x1u
#define HAL2_HPC3_CFGPIO_RD_P2_INPLACE (HAL2_HPC3_CFGPIO_RD_P2_MASK << HAL2_HPC3_CFGPIO_RD_P2_SHIFT)

/*
 * Second word of a DMA descriptor (the first is the buffer address, the third
 * the next-descriptor address, the fourth padding to 16 bytes). The kernel
 * driver writes a 14-bit byte count and sets end-of-transfer only on a
 * descriptor with no successor, and leaves interrupt-on-completion clear; Linux
 * sets it on every 1 KiB block and NetBSD on the descriptor that ends each
 * interrupt block. A descriptor carries no endian bit: byte order comes from
 * misc and the channel's control word.
 */
/* word DMA_DESC_COUNT: 32 bits */
#define HAL2_HPC3_DMA_DESC_COUNT_WIDTH               32 /* established */
#define HAL2_HPC3_DMA_DESC_COUNT_EOX_SHIFT           31 /* established */
#define HAL2_HPC3_DMA_DESC_COUNT_EOX_MASK            0x1u
#define HAL2_HPC3_DMA_DESC_COUNT_EOX_INPLACE (HAL2_HPC3_DMA_DESC_COUNT_EOX_MASK << HAL2_HPC3_DMA_DESC_COUNT_EOX_SHIFT)
#define HAL2_HPC3_DMA_DESC_COUNT_XIE_SHIFT           29 /* established */
#define HAL2_HPC3_DMA_DESC_COUNT_XIE_MASK            0x1u
#define HAL2_HPC3_DMA_DESC_COUNT_XIE_INPLACE (HAL2_HPC3_DMA_DESC_COUNT_XIE_MASK << HAL2_HPC3_DMA_DESC_COUNT_XIE_SHIFT)
#define HAL2_HPC3_DMA_DESC_COUNT_BYTE_COUNT_SHIFT    0 /* established */
#define HAL2_HPC3_DMA_DESC_COUNT_BYTE_COUNT_MASK     0x3fffu
#define HAL2_HPC3_DMA_DESC_COUNT_BYTE_COUNT_INPLACE (HAL2_HPC3_DMA_DESC_COUNT_BYTE_COUNT_MASK << HAL2_HPC3_DMA_DESC_COUNT_BYTE_COUNT_SHIFT)

/*
 * What a read of pbus_ctrl returns. The interrupt flag clears after the read,
 * which is the only acknowledgement the audio path has: the Linux and NetBSD
 * handlers read the channel's control register and test bit 0.
 */
/* word PBUS_CTRL_READ: 32 bits */
#define HAL2_HPC3_PBUS_CTRL_READ_WIDTH               32 /* established */
#define HAL2_HPC3_PBUS_CTRL_READ_ACTIVE_SHIFT        1 /* established */
#define HAL2_HPC3_PBUS_CTRL_READ_ACTIVE_MASK         0x1u
#define HAL2_HPC3_PBUS_CTRL_READ_ACTIVE_INPLACE (HAL2_HPC3_PBUS_CTRL_READ_ACTIVE_MASK << HAL2_HPC3_PBUS_CTRL_READ_ACTIVE_SHIFT)
#define HAL2_HPC3_PBUS_CTRL_READ_INTERRUPT_SHIFT     0 /* established */
#define HAL2_HPC3_PBUS_CTRL_READ_INTERRUPT_MASK      0x1u
#define HAL2_HPC3_PBUS_CTRL_READ_INTERRUPT_INPLACE (HAL2_HPC3_PBUS_CTRL_READ_INTERRUPT_MASK << HAL2_HPC3_PBUS_CTRL_READ_INTERRUPT_SHIFT)

#define HAL2_HPC3_AUDIO_FIFO_ROWS                    0x30u /* established */
/* established */
#define HAL2_HPC3_CFGDMA_AUDIO_PUBLIC_DRIVERS        0x8208844u
/* established */
#define HAL2_HPC3_CFGDMA_AUDIO_SPEC                  0x8248844u
/* established */
#define HAL2_HPC3_HPC3_IO_BASE                       0x1fb80000u
#define HAL2_HPC3_INT3_LOCAL1_HPC3_BIT               0x10u /* established */

#endif /* HAL2_HPC3_GEN_H */
