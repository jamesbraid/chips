<!-- generated from devices/mace_audio/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 5ab07766c536a6ae2de9bc3191c97932fcf40fd41e5eb4de04f6aa4234bef575 -->

# O2 MACE audio interface: codec command, stereo DMA ring control and pointers

MACE audio block: the codec reset, presence and command registers, and the three stereo DMA channels (one input, two output) with their ring control, read and write pointers and depth. Offsets are from the block base (constant BASE). The codec's own registers are in the [AD1843 page](../ad1843/README.md), the MSC/UST pairs are on the [MACE timer page](../mace_timer/README.md) and the audio interrupt causes are on the [MACE ISA page](../mace_isa/README.md). Channel index 0 is the capture channel, 1 is playback 1 (block 0x40) and 2 is playback 2 (block 0x60).

Unit `mace_audio`, macro prefix `MACE_AUDIO`.
Default source: published MACE 2.0 I/O ASIC specification: audio chapter (printed pages 61-66), register tables 26-35, the sub-address map (printed page 179).

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `control` | 0x0 | rw | 64 |  |  | 0x1 (MACE 2.0 I/O ASIC specification, Table 27) | established | census: 12 sites, 7 routines |
| `codec_control` | 0x8 | rw | 64 |  |  | 0x10000 (MACE 2.0 I/O ASIC specification, Table 28) | established | census: 4 sites, 4 routines |
| `codec_mask` | 0x10 | rw | 64 |  |  | 0x0 (MACE 2.0 I/O ASIC specification, Table 29) | established | census: 3 sites, 2 routines |
| `codec_read` | 0x18 | r | 64 |  |  | 0x0 (MACE 2.0 I/O ASIC specification, Table 30) | established | census: at the register: 3 sites, 3 routines; at its repeat 16 KiB above: 3 sites, 1 routines |
| `channel_control` | 0x20 | rw | 64 | 3 |  | 0x400 (MACE 2.0 I/O ASIC specification, Table 33) | established | census: channel 1: 1 sites, 1 routines; channel 2: 1 sites, 1 routines; channel 3: 1 sites, 1 routines |
| `channel_read_ptr` | 0x28 | rw | 64 | 3 |  | 0x0 (MACE 2.0 I/O ASIC specification, Table 31) | established | census: channel 1: 1 sites, 1 routines; channel 2: 1 sites, 1 routines; channel 3: 1 sites, 1 routines |
| `channel_write_ptr` | 0x30 | rw | 64 | 3 |  | 0x0 (MACE 2.0 I/O ASIC specification, Table 32) | established | census: channel 1: 1 sites, 1 routines; channel 2: 1 sites, 1 routines; channel 3: 1 sites, 1 routines |
| `channel_depth` | 0x38 | r | 64 | 3 |  | 0x0 (MACE 2.0 I/O ASIC specification, Table 34) | established | census: channel 1: 1 sites, 1 routines; channel 2: 1 sites, 1 routines; channel 3: 1 sites, 1 routines |

### Register `control`

Codec reset and presence, the mirrored ring pointers of the three engines (the capture write pointer and the two playback read pointers) and the two volume-button latches. Bits not listed read zero (established, printed page 62, table 27 and table 26).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 24 | `volume_edge_24` | established |  | census: 12 sites, 7 routines | Latched on a rising edge of the second external volume push button (the IRIX volume timer treats this bit as volume up; established). Clear by writing zero (established); writing one keeps the latch (inferred). |
| 23 | `volume_edge_23` | established |  | census: 12 sites, 7 routines | Latched on a rising edge of an external volume push button (the IRIX volume timer treats this bit as volume down; established). Clear by writing zero to the bit (established, table 27); that writing one keeps the latch is inferred from the bit being read/write. The two latches are ORed into one level-sensitive interrupt cause. The table does not name the button. |
| 22:16 | `playback2_read_alias` | established |  | census: 12 sites, 7 routines | Read-only alias of the playback 2 read pointer. |
| 15:9 | `playback1_read_alias` | established |  | census: 12 sites, 7 routines | Read-only alias of the playback 1 read pointer. |
| 8:2 | `capture_write_alias` | established |  | census: 12 sites, 7 routines | Read-only alias of the capture channel write pointer, in 32-byte blocks. |
| 1 | `codec_present` | established |  | census: 12 sites, 7 routines | Read-only. 1 when a codec is detected on the serial bus, that is when its serial clock runs. |
| 0 | `codec_reset` | established |  | census: 12 sites, 7 routines | 1 holds the codec's reset input active. Resets to 1. |

### Register `codec_control`

Codec register access. The word written here is sent to the codec on every serial frame and repeats until it is replaced. A read request makes the codec's answer appear in codec_read. The reset value is a read request with the address field zero. The address field should be left at the codec's channel status word register when software is not reprogramming the codec, so the status word keeps arriving (established, printed page 63, table 28).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:17 | `codec_address` | established |  | census: 4 sites, 4 routines | Codec register number, seven bits wide (established, MACE 2.0 specification table 28). The AD1843 control word has a five-bit address, IA4:0, with the two bits above it reserved (established, AD1843 REV.0 page 22); what the codec does with a nonzero value there is unknown. |
| 16 | `codec_direction` | established | codec_direction (write=0, read=1) | census: 4 sites, 4 routines | 0 writes the data field to the register, 1 reads the register. |
| 15:0 | `codec_word` | established |  | census: 4 sites, 4 routines | Data word for a write. |

### Register `codec_mask`

Mask applied to the last codec response. The codec-response interrupt cause is set when any masked bit of the response is one (established, printed page 63, table 29, and printed page 125, slot 6 index 0).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `mask` | established |  | census: 3 sites, 2 routines |  |

### Register `codec_read`

The most recent 16-bit register word the codec returned, whichever register was addressed (established, printed page 63, table 30). The table describes no codec access or status change on read, so none is assumed (inferred). The block's 64 KiB window repeats these registers, and the shipped Ethernet driver's flush routine reaches this register through the repeat 16 KiB above it (inferred; devices/mace/coverage.md).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `word` | established |  | census: at the register: 3 sites, 3 routines; at its repeat 16 KiB above: 3 sites, 1 routines |  |

### Register `channel_control`

Control of the three stereo DMA channels, in order: capture at 0x20, playback 1 at 0x40 and playback 2 at 0x60. Writable bits are 10, 9 and 7:5. Bit 8 and bits 4:0 read zero and ignore writes (established, printed page 64, table 33).

Array of 3 registers, stride 32.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10 | `channel_reset` | established |  | census: channel 1: 1 sites, 1 routines; channel 2: 1 sites, 1 routines; channel 3: 1 sites, 1 routines | 1 holds the channel in reset: the pointers and depth go to zero, the FIFO is flushed, the fatal latch and the channel interrupt clear and MSC does not count. Other writes are ignored while it is held. Resets to 1. |
| 9 | `dma_enable` | established |  | census: channel 1: 1 sites, 1 routines; channel 2: 1 sites, 1 routines; channel 3: 1 sites, 1 routines | 1 enables DMA. Clearing it freezes the channel's pointers and state without changing them. |
| 7:5 | `threshold` | established | ring_threshold (off=0, depth_quarter=1, depth_half=2, depth_three_quarter=3, empty=4, not_empty=5, full=6, not_full=7) | census: channel 1: 1 sites, 1 routines; channel 2: 1 sites, 1 routines; channel 3: 1 sites, 1 routines | Interrupt condition, see the ring_threshold enum. |

### Register `channel_read_ptr`

Read pointer of each channel, in 32-byte blocks. The playback engines own it, so software owns it only on the capture channel. The printed register tables mark it read/write for every channel, but the ownership text makes the engine's pointer read-only. Whether the engine ignores software writes to that pointer while DMA runs is unknown (established for the ownership text, printed page 66; unknown for the writes).

Array of 3 registers, stride 32.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:5 | `block_index` | established |  | census: channel 1: 1 sites, 1 routines; channel 2: 1 sites, 1 routines; channel 3: 1 sites, 1 routines | Position in 32-byte blocks within the 4 KiB ring. Bits 4:0 and 15:12 read zero. |

### Register `channel_write_ptr`

Write pointer of each channel, in 32-byte blocks. The capture engine owns it, so software owns it on the two playback channels. The same table and text conflict as channel_read_ptr applies (established for the ownership text, printed page 66; unknown for the writes).

Array of 3 registers, stride 32.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:5 | `block_index` | established |  | census: channel 1: 1 sites, 1 routines; channel 2: 1 sites, 1 routines; channel 3: 1 sites, 1 routines | Position in 32-byte blocks within the 4 KiB ring. Bits 4:0 and 15:12 read zero. |

### Register `channel_depth`

Blocks of ring data in use, computed as write pointer minus read pointer. Zero is empty and 127 is full, so one of the 128 blocks is never used (established, printed page 64, table 34, and printed page 66).

Array of 3 registers, stride 32.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:5 | `blocks` | established |  | census: channel 1: 1 sites, 1 routines; channel 2: 1 sites, 1 routines; channel 3: 1 sites, 1 routines |  |

## Enums

### Enum `codec_direction`

Direction of a codec register access.

| Label | Value | Grade | Source |
|---|---|---|---|
| `write` | 0 | established | published MACE 2.0 I/O ASIC specification: audio chapter (printed pages 61-66), register tables 26-35, the sub-address map (printed page 179) |
| `read` | 1 | established | published MACE 2.0 I/O ASIC specification: audio chapter (printed pages 61-66), register tables 26-35, the sub-address map (printed page 179) |

### Enum `ring_threshold`

Interrupt threshold of a DMA channel. The level numbers are block counts out of 128: 32, 64 and 96 blocks are one quarter, one half and three quarters of the 4 KiB ring. For values 1 to 3 the capture channel raises its cause at or above the level and the playback channels below it (established, printed page 64, table 33).

| Label | Value | Grade | Source |
|---|---|---|---|
| `off` | 0 | established | published MACE 2.0 I/O ASIC specification: audio chapter (printed pages 61-66), register tables 26-35, the sub-address map (printed page 179) |
| `depth_quarter` | 1 | established | published MACE 2.0 I/O ASIC specification: audio chapter (printed pages 61-66), register tables 26-35, the sub-address map (printed page 179) |
| `depth_half` | 2 | established | published MACE 2.0 I/O ASIC specification: audio chapter (printed pages 61-66), register tables 26-35, the sub-address map (printed page 179) |
| `depth_three_quarter` | 3 | established | published MACE 2.0 I/O ASIC specification: audio chapter (printed pages 61-66), register tables 26-35, the sub-address map (printed page 179) |
| `empty` | 4 | established | published MACE 2.0 I/O ASIC specification: audio chapter (printed pages 61-66), register tables 26-35, the sub-address map (printed page 179) |
| `not_empty` | 5 | established | published MACE 2.0 I/O ASIC specification: audio chapter (printed pages 61-66), register tables 26-35, the sub-address map (printed page 179) |
| `full` | 6 | established | published MACE 2.0 I/O ASIC specification: audio chapter (printed pages 61-66), register tables 26-35, the sub-address map (printed page 179) |
| `not_full` | 7 | established | published MACE 2.0 I/O ASIC specification: audio chapter (printed pages 61-66), register tables 26-35, the sub-address map (printed page 179) |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `BASE` | 0x1f300000 | established | published MACE 2.0 I/O ASIC specification: audio chapter (printed pages 61-66), register tables 26-35, the sub-address map (printed page 179) | physical base of the audio interface registers (printed page 179, sub-address map, block 000) |
