/* generated from devices/mace_video_in/registers.toml by defs-gen - do not
 * edit, change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 729f41ac6829cd2b0bc553e346789a0ef4b6b5cd9b0b4a3967076bc40d96fd77 */
/* O2 MACE video input channel registers */
#ifndef MACE_VIDEO_IN_GEN_H
#define MACE_VIDEO_IN_GEN_H

#include <stdint.h>


/*
 * Bit 0 enables the DMA engine and writing 0 stops DMA and resets the engine;
 * bits 1 to 9 enable the interrupt of the status bit with the same number. All
 * bits reset to 0 (printed pages 34 and 35, table 6). The shipped IRIX video
 * driver writes the whole word, changing only its low nine bits.
 */
/* control: rw64, space mace_video_in, reset 0x0 */
#define MACE_VIDEO_IN_CONTROL_OFFSET                 0x0u /* established */
#define MACE_VIDEO_IN_CONTROL_INT_GPIB_SHIFT         9 /* established */
#define MACE_VIDEO_IN_CONTROL_INT_GPIB_MASK          0x1ull
#define MACE_VIDEO_IN_CONTROL_INT_GPIB_INPLACE (MACE_VIDEO_IN_CONTROL_INT_GPIB_MASK << MACE_VIDEO_IN_CONTROL_INT_GPIB_SHIFT)
#define MACE_VIDEO_IN_CONTROL_INT_CRIME_ERROR_SHIFT  8 /* established */
#define MACE_VIDEO_IN_CONTROL_INT_CRIME_ERROR_MASK   0x1ull
#define MACE_VIDEO_IN_CONTROL_INT_CRIME_ERROR_INPLACE (MACE_VIDEO_IN_CONTROL_INT_CRIME_ERROR_MASK << MACE_VIDEO_IN_CONTROL_INT_CRIME_ERROR_SHIFT)
#define MACE_VIDEO_IN_CONTROL_INT_FIFO_OVERFLOW_SHIFT 7 /* established */
#define MACE_VIDEO_IN_CONTROL_INT_FIFO_OVERFLOW_MASK 0x1ull
#define MACE_VIDEO_IN_CONTROL_INT_FIFO_OVERFLOW_INPLACE (MACE_VIDEO_IN_CONTROL_INT_FIFO_OVERFLOW_MASK << MACE_VIDEO_IN_CONTROL_INT_FIFO_OVERFLOW_SHIFT)
#define MACE_VIDEO_IN_CONTROL_INT_V_OVERFLOW_SHIFT   6 /* established */
#define MACE_VIDEO_IN_CONTROL_INT_V_OVERFLOW_MASK    0x1ull
#define MACE_VIDEO_IN_CONTROL_INT_V_OVERFLOW_INPLACE (MACE_VIDEO_IN_CONTROL_INT_V_OVERFLOW_MASK << MACE_VIDEO_IN_CONTROL_INT_V_OVERFLOW_SHIFT)
#define MACE_VIDEO_IN_CONTROL_INT_H_OVERFLOW_SHIFT   5 /* established */
#define MACE_VIDEO_IN_CONTROL_INT_H_OVERFLOW_MASK    0x1ull
#define MACE_VIDEO_IN_CONTROL_INT_H_OVERFLOW_INPLACE (MACE_VIDEO_IN_CONTROL_INT_H_OVERFLOW_MASK << MACE_VIDEO_IN_CONTROL_INT_H_OVERFLOW_SHIFT)
#define MACE_VIDEO_IN_CONTROL_INT_BUFFER_SHIFT       4 /* established */
#define MACE_VIDEO_IN_CONTROL_INT_BUFFER_MASK        0x1ull
#define MACE_VIDEO_IN_CONTROL_INT_BUFFER_INPLACE (MACE_VIDEO_IN_CONTROL_INT_BUFFER_MASK << MACE_VIDEO_IN_CONTROL_INT_BUFFER_SHIFT)
#define MACE_VIDEO_IN_CONTROL_INT_LOST_SYNC_SHIFT    3 /* established */
#define MACE_VIDEO_IN_CONTROL_INT_LOST_SYNC_MASK     0x1ull
#define MACE_VIDEO_IN_CONTROL_INT_LOST_SYNC_INPLACE (MACE_VIDEO_IN_CONTROL_INT_LOST_SYNC_MASK << MACE_VIDEO_IN_CONTROL_INT_LOST_SYNC_SHIFT)
#define MACE_VIDEO_IN_CONTROL_INT_DMA_DONE_SHIFT     2 /* established */
#define MACE_VIDEO_IN_CONTROL_INT_DMA_DONE_MASK      0x1ull
#define MACE_VIDEO_IN_CONTROL_INT_DMA_DONE_INPLACE (MACE_VIDEO_IN_CONTROL_INT_DMA_DONE_MASK << MACE_VIDEO_IN_CONTROL_INT_DMA_DONE_SHIFT)
#define MACE_VIDEO_IN_CONTROL_INT_VSYNC_SHIFT        1 /* established */
#define MACE_VIDEO_IN_CONTROL_INT_VSYNC_MASK         0x1ull
#define MACE_VIDEO_IN_CONTROL_INT_VSYNC_INPLACE (MACE_VIDEO_IN_CONTROL_INT_VSYNC_MASK << MACE_VIDEO_IN_CONTROL_INT_VSYNC_SHIFT)
#define MACE_VIDEO_IN_CONTROL_DMA_ENABLE_SHIFT       0 /* established */
#define MACE_VIDEO_IN_CONTROL_DMA_ENABLE_MASK        0x1ull
#define MACE_VIDEO_IN_CONTROL_DMA_ENABLE_INPLACE (MACE_VIDEO_IN_CONTROL_DMA_ENABLE_MASK << MACE_VIDEO_IN_CONTROL_DMA_ENABLE_SHIFT)

/*
 * Reading returns the pending causes in bits 1 to 9 and clears exactly those;
 * bit 0 (DMA active) and bit 10 (sync present, the level of the HLOCK pin) are
 * live and are not cleared. A cause latches whether or not its enable is set
 * (inferred). The register summary calls the register read/write but every
 * field is read-only, so a write is taken to have no effect (printed pages 33,
 * 36 and 37, tables 5, 8 and 9).
 */
/* status: r64, space mace_video_in, reset 0x0 */
#define MACE_VIDEO_IN_STATUS_OFFSET                  0x8u /* established */
#define MACE_VIDEO_IN_STATUS_SYNC_PRESENT_SHIFT      10 /* established */
#define MACE_VIDEO_IN_STATUS_SYNC_PRESENT_MASK       0x1ull
#define MACE_VIDEO_IN_STATUS_SYNC_PRESENT_INPLACE (MACE_VIDEO_IN_STATUS_SYNC_PRESENT_MASK << MACE_VIDEO_IN_STATUS_SYNC_PRESENT_SHIFT)
#define MACE_VIDEO_IN_STATUS_GPIB_SHIFT              9 /* established */
#define MACE_VIDEO_IN_STATUS_GPIB_MASK               0x1ull
#define MACE_VIDEO_IN_STATUS_GPIB_INPLACE (MACE_VIDEO_IN_STATUS_GPIB_MASK << MACE_VIDEO_IN_STATUS_GPIB_SHIFT)
#define MACE_VIDEO_IN_STATUS_CRIME_ERROR_SHIFT       8 /* established */
#define MACE_VIDEO_IN_STATUS_CRIME_ERROR_MASK        0x1ull
#define MACE_VIDEO_IN_STATUS_CRIME_ERROR_INPLACE (MACE_VIDEO_IN_STATUS_CRIME_ERROR_MASK << MACE_VIDEO_IN_STATUS_CRIME_ERROR_SHIFT)
#define MACE_VIDEO_IN_STATUS_FIFO_OVERFLOW_SHIFT     7 /* established */
#define MACE_VIDEO_IN_STATUS_FIFO_OVERFLOW_MASK      0x1ull
#define MACE_VIDEO_IN_STATUS_FIFO_OVERFLOW_INPLACE (MACE_VIDEO_IN_STATUS_FIFO_OVERFLOW_MASK << MACE_VIDEO_IN_STATUS_FIFO_OVERFLOW_SHIFT)
#define MACE_VIDEO_IN_STATUS_V_OVERFLOW_SHIFT        6 /* established */
#define MACE_VIDEO_IN_STATUS_V_OVERFLOW_MASK         0x1ull
#define MACE_VIDEO_IN_STATUS_V_OVERFLOW_INPLACE (MACE_VIDEO_IN_STATUS_V_OVERFLOW_MASK << MACE_VIDEO_IN_STATUS_V_OVERFLOW_SHIFT)
#define MACE_VIDEO_IN_STATUS_H_OVERFLOW_SHIFT        5 /* established */
#define MACE_VIDEO_IN_STATUS_H_OVERFLOW_MASK         0x1ull
#define MACE_VIDEO_IN_STATUS_H_OVERFLOW_INPLACE (MACE_VIDEO_IN_STATUS_H_OVERFLOW_MASK << MACE_VIDEO_IN_STATUS_H_OVERFLOW_SHIFT)
#define MACE_VIDEO_IN_STATUS_BUFFER_SHIFT            4 /* established */
#define MACE_VIDEO_IN_STATUS_BUFFER_MASK             0x1ull
#define MACE_VIDEO_IN_STATUS_BUFFER_INPLACE (MACE_VIDEO_IN_STATUS_BUFFER_MASK << MACE_VIDEO_IN_STATUS_BUFFER_SHIFT)
#define MACE_VIDEO_IN_STATUS_LOST_SYNC_SHIFT         3 /* established */
#define MACE_VIDEO_IN_STATUS_LOST_SYNC_MASK          0x1ull
#define MACE_VIDEO_IN_STATUS_LOST_SYNC_INPLACE (MACE_VIDEO_IN_STATUS_LOST_SYNC_MASK << MACE_VIDEO_IN_STATUS_LOST_SYNC_SHIFT)
#define MACE_VIDEO_IN_STATUS_DMA_DONE_SHIFT          2 /* established */
#define MACE_VIDEO_IN_STATUS_DMA_DONE_MASK           0x1ull
#define MACE_VIDEO_IN_STATUS_DMA_DONE_INPLACE (MACE_VIDEO_IN_STATUS_DMA_DONE_MASK << MACE_VIDEO_IN_STATUS_DMA_DONE_SHIFT)
#define MACE_VIDEO_IN_STATUS_VSYNC_SHIFT             1 /* established */
#define MACE_VIDEO_IN_STATUS_VSYNC_MASK              0x1ull
#define MACE_VIDEO_IN_STATUS_VSYNC_INPLACE (MACE_VIDEO_IN_STATUS_VSYNC_MASK << MACE_VIDEO_IN_STATUS_VSYNC_SHIFT)
#define MACE_VIDEO_IN_STATUS_DMA_ACTIVE_SHIFT        0 /* established */
#define MACE_VIDEO_IN_STATUS_DMA_ACTIVE_MASK         0x1ull
#define MACE_VIDEO_IN_STATUS_DMA_ACTIVE_INPLACE (MACE_VIDEO_IN_STATUS_DMA_ACTIVE_MASK << MACE_VIDEO_IN_STATUS_DMA_ACTIVE_SHIFT)

/*
 * Bits 0 and 1 are enables, not resets: 0 holds the channel (bit 0) or the D1
 * decoder (bit 1) in reset and 1 lets it run, so the names below follow the
 * specification's field names with that polarity. The channel powers up in
 * reset, so bit 0 is 0 at power-up (printed page 37); the other bits have no
 * stated reset value. Software leaves the channel in reset while it changes any
 * other field.
 */
/* config: rw64, space mace_video_in, reset unknown */
#define MACE_VIDEO_IN_CONFIG_OFFSET                  0x10u /* established */
#define MACE_VIDEO_IN_CONFIG_INTERLEAVED_SHIFT       16 /* established */
#define MACE_VIDEO_IN_CONFIG_INTERLEAVED_MASK        0x1ull
#define MACE_VIDEO_IN_CONFIG_INTERLEAVED_INPLACE (MACE_VIDEO_IN_CONFIG_INTERLEAVED_MASK << MACE_VIDEO_IN_CONFIG_INTERLEAVED_SHIFT)
#define MACE_VIDEO_IN_CONFIG_MEM_MODE_SHIFT          14 /* established */
#define MACE_VIDEO_IN_CONFIG_MEM_MODE_MASK           0x3ull
#define MACE_VIDEO_IN_CONFIG_MEM_MODE_INPLACE (MACE_VIDEO_IN_CONFIG_MEM_MODE_MASK << MACE_VIDEO_IN_CONFIG_MEM_MODE_SHIFT)
#define MACE_VIDEO_IN_CONFIG_MEM_MODE_LINEAR         0 /* established */
#define MACE_VIDEO_IN_CONFIG_MEM_MODE_TILED          1 /* established */
#define MACE_VIDEO_IN_CONFIG_MEM_MODE_MIPMAP_512X128 2 /* established */
#define MACE_VIDEO_IN_CONFIG_MEM_MODE_MIPMAP_512X256 3 /* established */
#define MACE_VIDEO_IN_CONFIG_DITHER_SHIFT            13 /* established */
#define MACE_VIDEO_IN_CONFIG_DITHER_MASK             0x1ull
#define MACE_VIDEO_IN_CONFIG_DITHER_INPLACE (MACE_VIDEO_IN_CONFIG_DITHER_MASK << MACE_VIDEO_IN_CONFIG_DITHER_SHIFT)
#define MACE_VIDEO_IN_CONFIG_PIXEL_FORMAT_SHIFT      10 /* established */
#define MACE_VIDEO_IN_CONFIG_PIXEL_FORMAT_MASK       0x7ull
#define MACE_VIDEO_IN_CONFIG_PIXEL_FORMAT_INPLACE (MACE_VIDEO_IN_CONFIG_PIXEL_FORMAT_MASK << MACE_VIDEO_IN_CONFIG_PIXEL_FORMAT_SHIFT)
#define MACE_VIDEO_IN_CONFIG_PIXEL_FORMAT_RGBA32     0 /* established */
#define MACE_VIDEO_IN_CONFIG_PIXEL_FORMAT_RGBA5551   1 /* established */
#define MACE_VIDEO_IN_CONFIG_PIXEL_FORMAT_YUV422_8   2 /* established */
#define MACE_VIDEO_IN_CONFIG_PIXEL_FORMAT_YUV422_10  3 /* established */
#define MACE_VIDEO_IN_CONFIG_PIXEL_FORMAT_ABGR32     4 /* established */
#define MACE_VIDEO_IN_CONFIG_PIXEL_FORMAT_YUVA4224   5 /* established */
#define MACE_VIDEO_IN_CONFIG_SOF_COUNT_SHIFT         6 /* established */
#define MACE_VIDEO_IN_CONFIG_SOF_COUNT_MASK          0xfull
#define MACE_VIDEO_IN_CONFIG_SOF_COUNT_INPLACE (MACE_VIDEO_IN_CONFIG_SOF_COUNT_MASK << MACE_VIDEO_IN_CONFIG_SOF_COUNT_SHIFT)
#define MACE_VIDEO_IN_CONFIG_D1_ECC_SHIFT            5 /* established */
#define MACE_VIDEO_IN_CONFIG_D1_ECC_MASK             0x1ull
#define MACE_VIDEO_IN_CONFIG_D1_ECC_INPLACE (MACE_VIDEO_IN_CONFIG_D1_ECC_MASK << MACE_VIDEO_IN_CONFIG_D1_ECC_SHIFT)
#define MACE_VIDEO_IN_CONFIG_D1_PRECISION_SHIFT      4 /* established */
#define MACE_VIDEO_IN_CONFIG_D1_PRECISION_MASK       0x1ull
#define MACE_VIDEO_IN_CONFIG_D1_PRECISION_INPLACE (MACE_VIDEO_IN_CONFIG_D1_PRECISION_MASK << MACE_VIDEO_IN_CONFIG_D1_PRECISION_SHIFT)
#define MACE_VIDEO_IN_CONFIG_SOURCE_SHIFT            2 /* established */
#define MACE_VIDEO_IN_CONFIG_SOURCE_MASK             0x3ull
#define MACE_VIDEO_IN_CONFIG_SOURCE_INPLACE (MACE_VIDEO_IN_CONFIG_SOURCE_MASK << MACE_VIDEO_IN_CONFIG_SOURCE_SHIFT)
#define MACE_VIDEO_IN_CONFIG_SOURCE_PRIMARY          0 /* established */
#define MACE_VIDEO_IN_CONFIG_SOURCE_SECONDARY        1 /* established */
#define MACE_VIDEO_IN_CONFIG_SOURCE_LOOPBACK_E       2 /* established */
#define MACE_VIDEO_IN_CONFIG_SOURCE_LOOPBACK_F       3 /* established */
#define MACE_VIDEO_IN_CONFIG_D1_RESET_SHIFT          1 /* established */
#define MACE_VIDEO_IN_CONFIG_D1_RESET_MASK           0x1ull
#define MACE_VIDEO_IN_CONFIG_D1_RESET_INPLACE (MACE_VIDEO_IN_CONFIG_D1_RESET_MASK << MACE_VIDEO_IN_CONFIG_D1_RESET_SHIFT)
#define MACE_VIDEO_IN_CONFIG_CHANNEL_RESET_SHIFT     0 /* established */
#define MACE_VIDEO_IN_CONFIG_CHANNEL_RESET_MASK      0x1ull
#define MACE_VIDEO_IN_CONFIG_CHANNEL_RESET_INPLACE (MACE_VIDEO_IN_CONFIG_CHANNEL_RESET_MASK << MACE_VIDEO_IN_CONFIG_CHANNEL_RESET_SHIFT)

/*
 * The shipped IRIX video driver holds the physical address as a zero-extended
 * 32-bit word and ORs a flag byte into it; which bits carry the flag is not
 * stated.
 */
/* next_desc: rw64, space mace_video_in, reset unknown */
#define MACE_VIDEO_IN_NEXT_DESC_OFFSET               0x18u /* established */
#define MACE_VIDEO_IN_NEXT_DESC_TABLE_ADDRESS_SHIFT  6 /* established */
#define MACE_VIDEO_IN_NEXT_DESC_TABLE_ADDRESS_MASK   0x3ffffffull
#define MACE_VIDEO_IN_NEXT_DESC_TABLE_ADDRESS_INPLACE (MACE_VIDEO_IN_NEXT_DESC_TABLE_ADDRESS_MASK << MACE_VIDEO_IN_NEXT_DESC_TABLE_ADDRESS_SHIFT)
#define MACE_VIDEO_IN_NEXT_DESC_VALID_SHIFT          2 /* established */
#define MACE_VIDEO_IN_NEXT_DESC_VALID_MASK           0x1ull
#define MACE_VIDEO_IN_NEXT_DESC_VALID_INPLACE (MACE_VIDEO_IN_NEXT_DESC_VALID_MASK << MACE_VIDEO_IN_NEXT_DESC_VALID_SHIFT)
#define MACE_VIDEO_IN_NEXT_DESC_FIELD_SELECT_SHIFT   0 /* established */
#define MACE_VIDEO_IN_NEXT_DESC_FIELD_SELECT_MASK    0x3ull
#define MACE_VIDEO_IN_NEXT_DESC_FIELD_SELECT_INPLACE (MACE_VIDEO_IN_NEXT_DESC_FIELD_SELECT_MASK << MACE_VIDEO_IN_NEXT_DESC_FIELD_SELECT_SHIFT)
#define MACE_VIDEO_IN_NEXT_DESC_FIELD_SELECT_EITHER  0 /* established */
#define MACE_VIDEO_IN_NEXT_DESC_FIELD_SELECT_ODD     2 /* established */
#define MACE_VIDEO_IN_NEXT_DESC_FIELD_SELECT_EVEN    3 /* established */

/*
 * The shipped IRIX video driver writes the low halfword of a transfer-record
 * word here.
 */
/* fld_offset: rw64, space mace_video_in, reset unknown */
#define MACE_VIDEO_IN_FLD_OFFSET_OFFSET              0x20u /* established */
#define MACE_VIDEO_IN_FLD_OFFSET_BYTE_OFFSET_SHIFT   3 /* established */
#define MACE_VIDEO_IN_FLD_OFFSET_BYTE_OFFSET_MASK    0x1fffull
#define MACE_VIDEO_IN_FLD_OFFSET_BYTE_OFFSET_INPLACE (MACE_VIDEO_IN_FLD_OFFSET_BYTE_OFFSET_MASK << MACE_VIDEO_IN_FLD_OFFSET_BYTE_OFFSET_SHIFT)

/*
 * The shipped IRIX video driver's start-up writes it with a 64-bit store.
 */
/* line_width: rw64, space mace_video_in, reset unknown */
#define MACE_VIDEO_IN_LINE_WIDTH_OFFSET              0x28u /* established */
#define MACE_VIDEO_IN_LINE_WIDTH_BYTES_SHIFT         3 /* established */
#define MACE_VIDEO_IN_LINE_WIDTH_BYTES_MASK          0x1ffull
#define MACE_VIDEO_IN_LINE_WIDTH_BYTES_INPLACE (MACE_VIDEO_IN_LINE_WIDTH_BYTES_MASK << MACE_VIDEO_IN_LINE_WIDTH_BYTES_SHIFT)

/* hclip_odd: rw64, space mace_video_in, reset unknown */
#define MACE_VIDEO_IN_HCLIP_ODD_OFFSET               0x30u /* established */
#define MACE_VIDEO_IN_HCLIP_ODD_FILTER_MODE_SHIFT    39 /* established */
#define MACE_VIDEO_IN_HCLIP_ODD_FILTER_MODE_MASK     0x3ull
#define MACE_VIDEO_IN_HCLIP_ODD_FILTER_MODE_INPLACE (MACE_VIDEO_IN_HCLIP_ODD_FILTER_MODE_MASK << MACE_VIDEO_IN_HCLIP_ODD_FILTER_MODE_SHIFT)
#define MACE_VIDEO_IN_HCLIP_ODD_FILTER_MODE_NONE     0 /* established */
#define MACE_VIDEO_IN_HCLIP_ODD_FILTER_MODE_PAL_NONSQUARE 1 /* established */
#define MACE_VIDEO_IN_HCLIP_ODD_FILTER_MODE_NTSC_NONSQUARE 2 /* established */
#define MACE_VIDEO_IN_HCLIP_ODD_FILTER_MODE_HALF     3 /* established */
#define MACE_VIDEO_IN_HCLIP_ODD_SCALE_ON_SHIFT       38 /* established */
#define MACE_VIDEO_IN_HCLIP_ODD_SCALE_ON_MASK        0x1ull
#define MACE_VIDEO_IN_HCLIP_ODD_SCALE_ON_INPLACE (MACE_VIDEO_IN_HCLIP_ODD_SCALE_ON_MASK << MACE_VIDEO_IN_HCLIP_ODD_SCALE_ON_SHIFT)
#define MACE_VIDEO_IN_HCLIP_ODD_SCALE_RATIO_SHIFT    30 /* established */
#define MACE_VIDEO_IN_HCLIP_ODD_SCALE_RATIO_MASK     0xffull
#define MACE_VIDEO_IN_HCLIP_ODD_SCALE_RATIO_INPLACE (MACE_VIDEO_IN_HCLIP_ODD_SCALE_RATIO_MASK << MACE_VIDEO_IN_HCLIP_ODD_SCALE_RATIO_SHIFT)
#define MACE_VIDEO_IN_HCLIP_ODD_FILT_COUNT_SHIFT     20 /* established */
#define MACE_VIDEO_IN_HCLIP_ODD_FILT_COUNT_MASK      0x3ffull
#define MACE_VIDEO_IN_HCLIP_ODD_FILT_COUNT_INPLACE (MACE_VIDEO_IN_HCLIP_ODD_FILT_COUNT_MASK << MACE_VIDEO_IN_HCLIP_ODD_FILT_COUNT_SHIFT)
#define MACE_VIDEO_IN_HCLIP_ODD_END_SHIFT            10 /* established */
#define MACE_VIDEO_IN_HCLIP_ODD_END_MASK             0x3ffull
#define MACE_VIDEO_IN_HCLIP_ODD_END_INPLACE (MACE_VIDEO_IN_HCLIP_ODD_END_MASK << MACE_VIDEO_IN_HCLIP_ODD_END_SHIFT)
#define MACE_VIDEO_IN_HCLIP_ODD_START_SHIFT          0 /* established */
#define MACE_VIDEO_IN_HCLIP_ODD_START_MASK           0x3ffull
#define MACE_VIDEO_IN_HCLIP_ODD_START_INPLACE (MACE_VIDEO_IN_HCLIP_ODD_START_MASK << MACE_VIDEO_IN_HCLIP_ODD_START_SHIFT)

/* vclip_odd: rw64, space mace_video_in, reset unknown */
#define MACE_VIDEO_IN_VCLIP_ODD_OFFSET               0x38u /* established */
#define MACE_VIDEO_IN_VCLIP_ODD_SCALE_ON_SHIFT       38 /* established */
#define MACE_VIDEO_IN_VCLIP_ODD_SCALE_ON_MASK        0x1ull
#define MACE_VIDEO_IN_VCLIP_ODD_SCALE_ON_INPLACE (MACE_VIDEO_IN_VCLIP_ODD_SCALE_ON_MASK << MACE_VIDEO_IN_VCLIP_ODD_SCALE_ON_SHIFT)
#define MACE_VIDEO_IN_VCLIP_ODD_SCALE_RATIO_SHIFT    30 /* established */
#define MACE_VIDEO_IN_VCLIP_ODD_SCALE_RATIO_MASK     0xffull
#define MACE_VIDEO_IN_VCLIP_ODD_SCALE_RATIO_INPLACE (MACE_VIDEO_IN_VCLIP_ODD_SCALE_RATIO_MASK << MACE_VIDEO_IN_VCLIP_ODD_SCALE_RATIO_SHIFT)
#define MACE_VIDEO_IN_VCLIP_ODD_END_SHIFT            20 /* established */
#define MACE_VIDEO_IN_VCLIP_ODD_END_MASK             0x3ffull
#define MACE_VIDEO_IN_VCLIP_ODD_END_INPLACE (MACE_VIDEO_IN_VCLIP_ODD_END_MASK << MACE_VIDEO_IN_VCLIP_ODD_END_SHIFT)
#define MACE_VIDEO_IN_VCLIP_ODD_BLANK_END_SHIFT      10 /* established */
#define MACE_VIDEO_IN_VCLIP_ODD_BLANK_END_MASK       0x3ffull
#define MACE_VIDEO_IN_VCLIP_ODD_BLANK_END_INPLACE (MACE_VIDEO_IN_VCLIP_ODD_BLANK_END_MASK << MACE_VIDEO_IN_VCLIP_ODD_BLANK_END_SHIFT)
#define MACE_VIDEO_IN_VCLIP_ODD_START_SHIFT          0 /* established */
#define MACE_VIDEO_IN_VCLIP_ODD_START_MASK           0x3ffull
#define MACE_VIDEO_IN_VCLIP_ODD_START_INPLACE (MACE_VIDEO_IN_VCLIP_ODD_START_MASK << MACE_VIDEO_IN_VCLIP_ODD_START_SHIFT)

/*
 * Eight-bit alpha value placed in the alpha component of RGBA input pixels,
 * with one copy for each field so software can change it smoothly (printed page
 * 50, table 19). The register summary on printed page 33 calls the copies the
 * odd-line and even-line values; the text on page 50 says field, which this
 * entry follows. Figure 7 on printed page 22 shows it feeding the 32-bit and
 * 16-bit RGBA paths (formats 0 and 1); whether the ABGR format (4) takes it,
 * and how an 8-bit value becomes the one alpha bit of format 1, are not stated
 * (unknown; would be settled by a capture in each format with a known alpha
 * value). The shipped IRIX video driver writes 0xff.
 */
/* alpha_odd: rw64, space mace_video_in, reset unknown */
#define MACE_VIDEO_IN_ALPHA_ODD_OFFSET               0x40u /* established */
#define MACE_VIDEO_IN_ALPHA_ODD_VALUE_SHIFT          0 /* established */
#define MACE_VIDEO_IN_ALPHA_ODD_VALUE_MASK           0xffull
#define MACE_VIDEO_IN_ALPHA_ODD_VALUE_INPLACE (MACE_VIDEO_IN_ALPHA_ODD_VALUE_MASK << MACE_VIDEO_IN_ALPHA_ODD_VALUE_SHIFT)

/* hclip_even: rw64, space mace_video_in, reset unknown */
#define MACE_VIDEO_IN_HCLIP_EVEN_OFFSET              0x48u /* established */
#define MACE_VIDEO_IN_HCLIP_EVEN_FILTER_MODE_SHIFT   39 /* established */
#define MACE_VIDEO_IN_HCLIP_EVEN_FILTER_MODE_MASK    0x3ull
#define MACE_VIDEO_IN_HCLIP_EVEN_FILTER_MODE_INPLACE (MACE_VIDEO_IN_HCLIP_EVEN_FILTER_MODE_MASK << MACE_VIDEO_IN_HCLIP_EVEN_FILTER_MODE_SHIFT)
#define MACE_VIDEO_IN_HCLIP_EVEN_FILTER_MODE_NONE    0 /* established */
#define MACE_VIDEO_IN_HCLIP_EVEN_FILTER_MODE_PAL_NONSQUARE 1 /* established */
#define MACE_VIDEO_IN_HCLIP_EVEN_FILTER_MODE_NTSC_NONSQUARE 2 /* established */
#define MACE_VIDEO_IN_HCLIP_EVEN_FILTER_MODE_HALF    3 /* established */
#define MACE_VIDEO_IN_HCLIP_EVEN_SCALE_ON_SHIFT      38 /* established */
#define MACE_VIDEO_IN_HCLIP_EVEN_SCALE_ON_MASK       0x1ull
#define MACE_VIDEO_IN_HCLIP_EVEN_SCALE_ON_INPLACE (MACE_VIDEO_IN_HCLIP_EVEN_SCALE_ON_MASK << MACE_VIDEO_IN_HCLIP_EVEN_SCALE_ON_SHIFT)
#define MACE_VIDEO_IN_HCLIP_EVEN_SCALE_RATIO_SHIFT   30 /* established */
#define MACE_VIDEO_IN_HCLIP_EVEN_SCALE_RATIO_MASK    0xffull
#define MACE_VIDEO_IN_HCLIP_EVEN_SCALE_RATIO_INPLACE (MACE_VIDEO_IN_HCLIP_EVEN_SCALE_RATIO_MASK << MACE_VIDEO_IN_HCLIP_EVEN_SCALE_RATIO_SHIFT)
#define MACE_VIDEO_IN_HCLIP_EVEN_FILT_COUNT_SHIFT    20 /* established */
#define MACE_VIDEO_IN_HCLIP_EVEN_FILT_COUNT_MASK     0x3ffull
#define MACE_VIDEO_IN_HCLIP_EVEN_FILT_COUNT_INPLACE (MACE_VIDEO_IN_HCLIP_EVEN_FILT_COUNT_MASK << MACE_VIDEO_IN_HCLIP_EVEN_FILT_COUNT_SHIFT)
#define MACE_VIDEO_IN_HCLIP_EVEN_END_SHIFT           10 /* established */
#define MACE_VIDEO_IN_HCLIP_EVEN_END_MASK            0x3ffull
#define MACE_VIDEO_IN_HCLIP_EVEN_END_INPLACE (MACE_VIDEO_IN_HCLIP_EVEN_END_MASK << MACE_VIDEO_IN_HCLIP_EVEN_END_SHIFT)
#define MACE_VIDEO_IN_HCLIP_EVEN_START_SHIFT         0 /* established */
#define MACE_VIDEO_IN_HCLIP_EVEN_START_MASK          0x3ffull
#define MACE_VIDEO_IN_HCLIP_EVEN_START_INPLACE (MACE_VIDEO_IN_HCLIP_EVEN_START_MASK << MACE_VIDEO_IN_HCLIP_EVEN_START_SHIFT)

/* vclip_even: rw64, space mace_video_in, reset unknown */
#define MACE_VIDEO_IN_VCLIP_EVEN_OFFSET              0x50u /* established */
#define MACE_VIDEO_IN_VCLIP_EVEN_SCALE_ON_SHIFT      38 /* established */
#define MACE_VIDEO_IN_VCLIP_EVEN_SCALE_ON_MASK       0x1ull
#define MACE_VIDEO_IN_VCLIP_EVEN_SCALE_ON_INPLACE (MACE_VIDEO_IN_VCLIP_EVEN_SCALE_ON_MASK << MACE_VIDEO_IN_VCLIP_EVEN_SCALE_ON_SHIFT)
#define MACE_VIDEO_IN_VCLIP_EVEN_SCALE_RATIO_SHIFT   30 /* established */
#define MACE_VIDEO_IN_VCLIP_EVEN_SCALE_RATIO_MASK    0xffull
#define MACE_VIDEO_IN_VCLIP_EVEN_SCALE_RATIO_INPLACE (MACE_VIDEO_IN_VCLIP_EVEN_SCALE_RATIO_MASK << MACE_VIDEO_IN_VCLIP_EVEN_SCALE_RATIO_SHIFT)
#define MACE_VIDEO_IN_VCLIP_EVEN_END_SHIFT           20 /* established */
#define MACE_VIDEO_IN_VCLIP_EVEN_END_MASK            0x3ffull
#define MACE_VIDEO_IN_VCLIP_EVEN_END_INPLACE (MACE_VIDEO_IN_VCLIP_EVEN_END_MASK << MACE_VIDEO_IN_VCLIP_EVEN_END_SHIFT)
#define MACE_VIDEO_IN_VCLIP_EVEN_BLANK_END_SHIFT     10 /* established */
#define MACE_VIDEO_IN_VCLIP_EVEN_BLANK_END_MASK      0x3ffull
#define MACE_VIDEO_IN_VCLIP_EVEN_BLANK_END_INPLACE (MACE_VIDEO_IN_VCLIP_EVEN_BLANK_END_MASK << MACE_VIDEO_IN_VCLIP_EVEN_BLANK_END_SHIFT)
#define MACE_VIDEO_IN_VCLIP_EVEN_START_SHIFT         0 /* established */
#define MACE_VIDEO_IN_VCLIP_EVEN_START_MASK          0x3ffull
#define MACE_VIDEO_IN_VCLIP_EVEN_START_INPLACE (MACE_VIDEO_IN_VCLIP_EVEN_START_MASK << MACE_VIDEO_IN_VCLIP_EVEN_START_SHIFT)

/*
 * Even-field copy of alpha_odd (printed page 50, table 19).
 */
/* alpha_even: rw64, space mace_video_in, reset unknown */
#define MACE_VIDEO_IN_ALPHA_EVEN_OFFSET              0x58u /* established */
#define MACE_VIDEO_IN_ALPHA_EVEN_VALUE_SHIFT         0 /* established */
#define MACE_VIDEO_IN_ALPHA_EVEN_VALUE_MASK          0xffull
#define MACE_VIDEO_IN_ALPHA_EVEN_VALUE_INPLACE (MACE_VIDEO_IN_ALPHA_EVEN_VALUE_MASK << MACE_VIDEO_IN_ALPHA_EVEN_VALUE_SHIFT)

/*
 * One 64-byte descriptor of 32 sixteen-bit page numbers, four to each
 * doubleword with the lowest page in bits 63:48, each the upper 16 bits (31:16)
 * of a 64 KiB page address. In linear mode a zero entry ends the field and
 * raises the buffer overflow cause; in tiled mode it means that tile size is
 * not wanted (printed page 56, table 24).
 */
/* dma_desc: rw64, space mace_video_in, reset unknown */
#define MACE_VIDEO_IN_DMA_DESC_OFFSET                0x80u /* established */
#define MACE_VIDEO_IN_DMA_DESC_COUNT                 8
#define MACE_VIDEO_IN_DMA_DESC_STRIDE                8
#define MACE_VIDEO_IN_DMA_DESC_PAGE_A_SHIFT          48 /* established */
#define MACE_VIDEO_IN_DMA_DESC_PAGE_A_MASK           0xffffull
#define MACE_VIDEO_IN_DMA_DESC_PAGE_A_INPLACE (MACE_VIDEO_IN_DMA_DESC_PAGE_A_MASK << MACE_VIDEO_IN_DMA_DESC_PAGE_A_SHIFT)
#define MACE_VIDEO_IN_DMA_DESC_PAGE_B_SHIFT          32 /* established */
#define MACE_VIDEO_IN_DMA_DESC_PAGE_B_MASK           0xffffull
#define MACE_VIDEO_IN_DMA_DESC_PAGE_B_INPLACE (MACE_VIDEO_IN_DMA_DESC_PAGE_B_MASK << MACE_VIDEO_IN_DMA_DESC_PAGE_B_SHIFT)
#define MACE_VIDEO_IN_DMA_DESC_PAGE_C_SHIFT          16 /* established */
#define MACE_VIDEO_IN_DMA_DESC_PAGE_C_MASK           0xffffull
#define MACE_VIDEO_IN_DMA_DESC_PAGE_C_INPLACE (MACE_VIDEO_IN_DMA_DESC_PAGE_C_MASK << MACE_VIDEO_IN_DMA_DESC_PAGE_C_SHIFT)
#define MACE_VIDEO_IN_DMA_DESC_PAGE_D_SHIFT          0 /* established */
#define MACE_VIDEO_IN_DMA_DESC_PAGE_D_MASK           0xffffull
#define MACE_VIDEO_IN_DMA_DESC_PAGE_D_INPLACE (MACE_VIDEO_IN_DMA_DESC_PAGE_D_MASK << MACE_VIDEO_IN_DMA_DESC_PAGE_D_SHIFT)

/* established */
#define MACE_VIDEO_IN_BASE                           0x1f100000u
/* established */
#define MACE_VIDEO_IN_VIN2_BASE                      0x1f180000u

#endif /* MACE_VIDEO_IN_GEN_H */
