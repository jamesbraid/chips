<!-- generated from devices/mace_video_in/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 729f41ac6829cd2b0bc553e346789a0ef4b6b5cd9b0b4a3967076bc40d96fd77 -->

# O2 MACE video input channel registers

MACE video input channel registers.

Unit `mace_video_in`, macro prefix `MACE_VIDEO_IN`.

Every item has a grade: established, observed, software expectation, inferred, approximation or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| mace_video_in | byte |  |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `control` | 0x0 | rw | 64 |  | mace_video_in | 0x0 (MACE 2.0 I/O ASIC specification, section 2.3.5.1 (video channel control register, all bits reset to 0)) | established |  |
| `status` | 0x8 | r | 64 |  | mace_video_in | 0x0 (MACE 2.0 I/O ASIC specification, section 2.3.5.2 (video DMA status register, all bits reset to 0)) | established |  |
| `config` | 0x10 | rw | 64 |  | mace_video_in | unknown | established |  |
| `next_desc` | 0x18 | rw | 64 |  | mace_video_in | unknown | established |  |
| `fld_offset` | 0x20 | rw | 64 |  | mace_video_in | unknown | established |  |
| `line_width` | 0x28 | rw | 64 |  | mace_video_in | unknown | established |  |
| `hclip_odd` | 0x30 | rw | 64 |  | mace_video_in | unknown | established |  |
| `vclip_odd` | 0x38 | rw | 64 |  | mace_video_in | unknown | established |  |
| `alpha_odd` | 0x40 | rw | 64 |  | mace_video_in | unknown | established |  |
| `hclip_even` | 0x48 | rw | 64 |  | mace_video_in | unknown | established |  |
| `vclip_even` | 0x50 | rw | 64 |  | mace_video_in | unknown | established |  |
| `alpha_even` | 0x58 | rw | 64 |  | mace_video_in | unknown | established |  |
| `dma_desc` | 0x80 | rw | 64 | 8 | mace_video_in | unknown | established |  |

### Register `control`

Bit 0 enables the DMA engine and writing 0 stops DMA and resets the engine; bits 1 to 9 enable the interrupt of the status bit with the same number. All bits reset to 0 (printed pages 34 and 35, table 6). The shipped IRIX video driver writes the whole word, changing only its low nine bits.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 9 | `int_gpib` | established |  |  |  |
| 8 | `int_crime_error` | established |  |  |  |
| 7 | `int_fifo_overflow` | established |  |  |  |
| 6 | `int_v_overflow` | established |  |  |  |
| 5 | `int_h_overflow` | established |  |  |  |
| 4 | `int_buffer` | established |  |  |  |
| 3 | `int_lost_sync` | established |  |  |  |
| 2 | `int_dma_done` | established |  |  |  |
| 1 | `int_vsync` | established |  |  |  |
| 0 | `dma_enable` | established |  |  |  |

### Register `status`

Reading returns the pending causes in bits 1 to 9 and clears exactly those; bit 0 (DMA active) and bit 10 (sync present, the level of the HLOCK pin) are live and are not cleared. A cause latches whether or not its enable is set (inferred). The register summary calls the register read/write but every field is read-only, so a write is taken to have no effect (printed pages 33, 36 and 37, tables 5, 8 and 9).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `sync_present` | established |  |  |  |
| 9 | `gpib` | established |  |  |  |
| 8 | `crime_error` | established |  |  |  |
| 7 | `fifo_overflow` | established |  |  |  |
| 6 | `v_overflow` | established |  |  |  |
| 5 | `h_overflow` | established |  |  |  |
| 4 | `buffer` | established |  |  |  |
| 3 | `lost_sync` | established |  |  |  |
| 2 | `dma_done` | established |  |  |  |
| 1 | `vsync` | established |  |  |  |
| 0 | `dma_active` | established |  |  |  |

### Register `config`

Bits 0 and 1 are enables, not resets: 0 holds the channel (bit 0) or the D1 decoder (bit 1) in reset and 1 lets it run, so the names below follow the specification's field names with that polarity. The channel powers up in reset, so bit 0 is 0 at power-up (printed page 37); the other bits have no stated reset value. Software leaves the channel in reset while it changes any other field.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16 | `interleaved` | established |  |  |  |
| 15:14 | `mem_mode` | established | linear=0, tiled=1, mipmap_512x128=2, mipmap_512x256=3 |  |  |
| 13 | `dither` | established |  |  |  |
| 12:10 | `pixel_format` | established | rgba32=0, rgba5551=1, yuv422_8=2, yuv422_10=3, abgr32=4, yuva4224=5 |  |  |
| 9:6 | `sof_count` | established |  |  |  |
| 5 | `d1_ecc` | established |  |  |  |
| 4 | `d1_precision` | established |  |  |  |
| 3:2 | `source` | established | primary=0, secondary=1, loopback_e=2, loopback_f=3 |  |  |
| 1 | `d1_reset` | established |  |  | D1 reset in the specification's name. 0 holds the D1 decoding circuitry in reset, 1 enables it; software holds it in reset while changing the source select in the hardware configuration register (printed pages 37 and 38). |
| 0 | `channel_reset` | established |  |  | Channel reset in the specification's name. 0 resets processing for the channel, 1 enables it; it does not reset the DMA section. Clear at power-up (printed page 37). |

### Register `next_desc`

The shipped IRIX video driver holds the physical address as a zero-extended 32-bit word and ORs a flag byte into it; which bits carry the flag is not stated.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:6 | `table_address` | established |  |  | Physical address of the 64-byte descriptor table (printed page 44, table 12). |
| 2 | `valid` | established |  |  | Software sets it to queue a descriptor. Hardware clears it after copying the descriptor. A clear bit skips the next field (printed pages 44 and 45, tables 12 and 13). |
| 1:0 | `field_select` | established | either=0, odd=2, even=3 |  | Field the queued descriptor starts on. Values 0 and 1 both take either field ID, 2 waits for an odd field and 3 waits for an even field (printed page 44, table 12). |

### Register `fld_offset`

The shipped IRIX video driver writes the low halfword of a transfer-record word here.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:3 | `byte_offset` | established |  |  | Byte offset of the first pixel within the first 64 KiB page, stored literally with no adjustment (printed page 45, table 14). |

### Register `line_width`

The shipped IRIX video driver's start-up writes it with a 64-bit store.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:3 | `bytes` | established |  |  | Input line width in bytes, a multiple of eight, stored literally. It is neither a pixel count nor minus one (printed page 45, table 15). |

### Register `hclip_odd`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 40:39 | `filter_mode` | established | none=0, pal_nonsquare=1, ntsc_nonsquare=2, half=3 |  | Non-square to square filter. The table prints the range as 39:40 (printed pages 46 and 47, table 17). The table prints the PAL ratio as 7868/720, a misprint of 786/720; see devices/mace_video_out/mace-video.md. |
| 38 | `scale_on` | established |  |  | One enables horizontal down-scaling, zero is no scaling (printed pages 46 and 47, table 17). |
| 37:30 | `scale_ratio` | established |  |  | Eight-bit horizontal ratio: the scaled-down size times 256, used only when scaling is on. The table prints the range as 30:37 (printed pages 46 and 47, table 17). |
| 29:20 | `filt_count` | established |  |  | Pixels per line at the output of the non-square filter. The table uses it only with that filter and says it must be even (printed pages 46 and 47, table 17). |
| 19:10 | `end` | established |  |  | Stored end. The captured pixel count is end minus start plus 1 (printed pages 46 and 47, table 17). |
| 9:0 | `start` | established |  |  | Stored start. The first captured pixel is start plus 2, counted from the first pixel after the EAV code (printed pages 46 and 47, table 17). |

### Register `vclip_odd`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 38 | `scale_on` | established |  |  | One enables vertical down-scaling, zero is no scaling (printed pages 48 and 49, table 18). |
| 37:30 | `scale_ratio` | established |  |  | Eight-bit vertical ratio: the scaled-down size times 256, used only when scaling is on (printed pages 48 and 49, table 18). |
| 29:20 | `end` | established |  |  | Last captured line, inclusive. The captured line count is end minus start plus 1 (printed pages 48 and 49, table 18). |
| 19:10 | `blank_end` | established |  |  | Leading black-fill boundary in lines. Lines from start up to this value are forced to black when it exceeds start, and zero adds no black lines (printed page 48). |
| 9:0 | `start` | established |  |  | First captured line, counted from the first line after decoded start of field (printed pages 48 and 49, table 18). |

### Register `alpha_odd`

Eight-bit alpha value placed in the alpha component of RGBA input pixels, with one copy for each field so software can change it smoothly (printed page 50, table 19). The register summary on printed page 33 calls the copies the odd-line and even-line values; the text on page 50 says field, which this entry follows. Figure 7 on printed page 22 shows it feeding the 32-bit and 16-bit RGBA paths (formats 0 and 1); whether the ABGR format (4) takes it, and how an 8-bit value becomes the one alpha bit of format 1, are not stated (unknown; would be settled by a capture in each format with a known alpha value). The shipped IRIX video driver writes 0xff.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `value` | established |  |  |  |

### Register `hclip_even`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 40:39 | `filter_mode` | established | none=0, pal_nonsquare=1, ntsc_nonsquare=2, half=3 |  | Non-square to square filter. The table prints the range as 39:40 (printed pages 46 and 47, table 17). The table prints the PAL ratio as 7868/720, a misprint of 786/720; see devices/mace_video_out/mace-video.md. |
| 38 | `scale_on` | established |  |  | One enables horizontal down-scaling, zero is no scaling (printed pages 46 and 47, table 17). |
| 37:30 | `scale_ratio` | established |  |  | Eight-bit horizontal ratio: the scaled-down size times 256, used only when scaling is on. The table prints the range as 30:37 (printed pages 46 and 47, table 17). |
| 29:20 | `filt_count` | established |  |  | Pixels per line at the output of the non-square filter. The table uses it only with that filter and says it must be even (printed pages 46 and 47, table 17). |
| 19:10 | `end` | established |  |  | Stored end. The captured pixel count is end minus start plus 1 (printed pages 46 and 47, table 17). |
| 9:0 | `start` | established |  |  | Stored start. The first captured pixel is start plus 2, counted from the first pixel after the EAV code (printed pages 46 and 47, table 17). |

### Register `vclip_even`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 38 | `scale_on` | established |  |  | One enables vertical down-scaling, zero is no scaling (printed pages 48 and 49, table 18). |
| 37:30 | `scale_ratio` | established |  |  | Eight-bit vertical ratio: the scaled-down size times 256, used only when scaling is on (printed pages 48 and 49, table 18). |
| 29:20 | `end` | established |  |  | Last captured line, inclusive. The captured line count is end minus start plus 1 (printed pages 48 and 49, table 18). |
| 19:10 | `blank_end` | established |  |  | Leading black-fill boundary in lines. Lines from start up to this value are forced to black when it exceeds start, and zero adds no black lines (printed page 48). |
| 9:0 | `start` | established |  |  | First captured line, counted from the first line after decoded start of field (printed pages 48 and 49, table 18). |

### Register `alpha_even`

Even-field copy of alpha_odd (printed page 50, table 19).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:0 | `value` | established |  |  |  |

### Register `dma_desc`

One 64-byte descriptor of 32 sixteen-bit page numbers, four to each doubleword with the lowest page in bits 63:48, each the upper 16 bits (31:16) of a 64 KiB page address. In linear mode a zero entry ends the field and raises the buffer overflow cause; in tiled mode it means that tile size is not wanted (printed page 56, table 24).

Array of 8 registers, stride 8.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:48 | `page_a` | established |  |  | Page number 4n of doubleword n. |
| 47:32 | `page_b` | established |  |  | Page number 4n+1. |
| 31:16 | `page_c` | established |  |  | Page number 4n+2. |
| 15:0 | `page_d` | established |  |  | Page number 4n+3. |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `BASE` | 0x1f100000 | established |  | Physical base of video input channel 1. |
| `VIN2_BASE` | 0x1f180000 | established |  | Physical base of video input channel 2, 0x80000 above channel 1. The two input channels share this layout. |
