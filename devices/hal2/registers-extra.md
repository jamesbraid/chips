<!-- generated from devices/hal2/registers-extra.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 4f01ccd5a441bb631bbb0aff33abf56458b93bd3ff156b39fd2e883ccbfaeb27 -->

# HPC3 registers used by the HAL2 audio path (peripheral-bus DMA, PIO timing, interrupt status)

The registers of the Indy and Indigo2 HPC3 that the audio path programs: the eight peripheral-bus DMA channels (audio uses channels 0 to 3), their DMA and PIO timing registers, the DMA interrupt status and the descriptor-endian bit. Offsets are bytes from the first HPC3's I/O space (physical 0x1fb80000). This is not a full HPC3 map: SCSI, Ethernet and the general registers are out of scope, and a general HPC3 unit may absorb these entries later.

Unit `hal2_hpc3`, macro prefix `HAL2_HPC3`.

Every item has a grade: established, observed, software expectation, inferred, approximation or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `pbus_bp` | 0x0 | r | 32 | 8 |  | unknown | established |  |
| `pbus_dp` | 0x4 | rw | 32 | 8 |  | unknown | established |  |
| `pbus_ctrl` | 0x1000 | rw | 32 | 8 |  | unknown | established |  |
| `intstat` | 0x30000 | r | 32 |  |  | unknown | established |  |
| `misc` | 0x30004 | rw | 32 |  |  | unknown | established |  |
| `intstat_hi` | 0x3000c | r | 32 |  |  | unknown | established |  |
| `cfgdma` | 0x5c000 | rw | 32 | 8 |  | unknown | established |  |
| `cfgpio` | 0x5d000 | rw | 32 | 10 |  | unknown | established |  |

### Register `pbus_bp`

Current buffer pointer of peripheral-bus channel n (channels 0 to 7 are 0x2000 apart). The audio drivers of Linux read it to track the DMA position.

Array of 8 registers, stride 8192.

### Register `pbus_dp`

Descriptor pointer of channel n: the physical address of the first descriptor. Software writes it, then writes the control register to start the channel. The kernel driver reads it back twice before the write as a synchronisation step.

Array of 8 registers, stride 8192.

### Register `pbus_ctrl`

Channel n control. The layout below is the write layout. A read returns a different layout (word PBUS_CTRL_READ): the interrupt flag in bit 0, which clears when read, and the channel-active flag in bit 1. Software starts a channel with ch_act and ch_act_ld set and stops it by writing only ch_act_ld. The kernel driver builds the word with real_time, ch_act_ld and ch_act set, the receive bit set for input, the flush bit clear, and the little-endian bit clear.

Array of 8 registers, stride 8192.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29:24 | `fifo_end` | established |  |  | End row of the channel's FIFO, 0 to 47. |
| 21:16 | `fifo_beg` | established |  |  | First row of the channel's FIFO in the shared RAM, 0 to 47. |
| 15:8 | `highwater` | established |  |  | Level at which the channel asks for GIO service, in halfwords (twice this many bytes). |
| 6 | `real_time` | established |  |  | Real-time service on the GIO bus; the specification asks for it on audio channels when the machine uses the GIO time-out. |
| 5 | `ch_act_ld` | established |  |  | Load enable for ch_act. When 1 the written ch_act takes effect; when 0 ch_act is left alone, so flush can be written by itself (HPC3 specification section 3.4). |
| 4 | `ch_act` | established |  |  | Start the channel (when ch_act_ld is also set). |
| 3 | `flush` | established |  |  | Flush the FIFO on a receive channel. |
| 2 | `receive` | established |  |  | 1 for a device-to-memory (record) channel. |
| 1 | `little` | established |  |  | 1 little-endian DMA data, 0 big. Every shipped sequence (kernel driver, PROM, diagnostics, Linux, NetBSD) writes 0. |

### Register `intstat`

DMA interrupt status of every channel except Ethernet: bits 7:0 the peripheral-bus channels, bit 8 and 9 the two SCSI channels. Reading it changes nothing. The register cannot be read in one piece: bits 4:0 are correct at this offset and bits 9:5 at intstat_hi, and the other bits of each read are indeterminate. The kernel interrupt dispatcher reads both and merges them. The status bits are also visible in each channel's own control register.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4:0 | `pbus` | established |  |  | Peripheral-bus channels 0 to 4 (the rest are in intstat_hi). |

### Register `misc`

Miscellaneous bits. The PROM sets en_real_time and clears des_endian at start. The reset value is not stated by the specification.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `des_endian` | established |  |  | Descriptor byte order for every channel: 1 little endian, 0 big. |
| 0 | `en_real_time` | established |  |  | Lets real-time devices stay on the bus as long as they need service. |

### Register `intstat_hi`

Second read window of the DMA interrupt status: bits 9:5 are valid here (peripheral-bus channels 5 to 7 and the two SCSI channels), the rest indeterminate.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 9:5 | `upper` | established |  |  | Status of channels 5 to 7 and SCSI 0 and 1. |

### Register `cfgdma`

Timing and data format of the device behind each DMA channel, a whole word per channel at a 0x200 stride. A cycle count of zero in a four-bit field means 16 cycles; D3 is two cycles when 0 and three when 1. The kernel driver builds the word from a table, writes it with a K1 store and reads it back to compare. The PROM sets channels 1 to 4 and leaves 0 alone; the kernel sets channels 0 to 3.

Array of 8 registers, stride 512.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27 | `drq_live` | established |  |  | Use the unsynchronised request line for the trailing edge. |
| 26:22 | `burst_count` | established |  |  | Burst count for a general (non real-time) device. |
| 21 | `real_time` | established |  |  | Real-time DMA device (not preemptible). |
| 19 | `even_high` | established |  |  | For a 16-bit device, 1 puts even-address bytes on bus bits 15:8; for an 8-bit device, 1 puts the device on bits 15:8. |
| 18 | `ds_16` | established |  |  | 1 for a 16-bit device, 0 for an 8-bit device. The specification says transfers of 8 bits to a 16-bit device are not supported. |
| 17:14 | `wr_d5` | established |  |  | Cycles in D5 for DMA writes. |
| 13:10 | `wr_d4` | established |  |  | Cycles in D4 for DMA writes. |
| 9 | `wr_d3` | established |  |  | Cycles in D3 for DMA writes: 0 is two, 1 is three. |
| 8:5 | `rd_d5` | established |  |  | Cycles in D5 for DMA reads. |
| 4:1 | `rd_d4` | established |  |  | Cycles in D4 for DMA reads. |
| 0 | `rd_d3` | established |  |  | Cycles in state D3 for DMA reads: 0 is two, 1 is three. |

### Register `cfgpio`

PIO timing and data format of each of the ten peripheral-bus PIO windows, a word per window at a 0x100 stride. A count of zero in the P3 and P4 fields means 16 cycles; P2 is two cycles when 0 and one when 1 (HPC3 specification section 3.4). The audio windows are 0 (HAL2 control, 16-bit), 1 (AES chips, 8-bit on bits 15:8), 2 (volume, 8-bit) and 3 (synth, 16-bit with even bytes high). The kernel driver writes them from a table and reads them back to compare; the PROM writes the same four values.

Array of 10 registers, stride 256.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19 | `even_high` | established |  |  | Byte position on the bus, as in cfgdma. |
| 18 | `ds_16` | established |  |  | 1 for a 16-bit device. |
| 17:14 | `wr_p4` | established |  |  | Cycles in P4 for PIO writes. |
| 13:10 | `wr_p3` | established |  |  | Cycles in P3 for PIO writes. |
| 9 | `wr_p2` | established |  |  | Cycles in P2 for PIO writes. |
| 8:5 | `rd_p4` | established |  |  | Cycles in P4 for PIO reads. |
| 4:1 | `rd_p3` | established |  |  | Cycles in P3 for PIO reads. |
| 0 | `rd_p2` | established |  |  | Cycles in P2 for PIO reads: 0 is two, 1 is one. |

## Words

| Word | Width | Grade | Source |
|---|---|---|---|
| `DMA_DESC_COUNT` | 32 | established |  |
| `PBUS_CTRL_READ` | 32 | established |  |

### Word `DMA_DESC_COUNT`

Second word of a DMA descriptor (the first is the buffer address, the third the next-descriptor address, the fourth padding to 16 bytes). The kernel driver writes a 14-bit byte count and sets end-of-transfer only on a descriptor with no successor, and leaves interrupt-on-completion clear; Linux sets it on every 1 KiB block and NetBSD on the descriptor that ends each interrupt block. A descriptor carries no endian bit: byte order comes from misc and the channel's control word.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `eox` | established |  |  | Last descriptor of the chain. |
| 29 | `xie` | established |  |  | Raise the DMA interrupt when this descriptor completes. |
| 13:0 | `byte_count` | established |  |  | Bytes in this buffer. |

### Word `PBUS_CTRL_READ`

What a read of pbus_ctrl returns. The interrupt flag clears after the read, which is the only acknowledgement the audio path has: the Linux and NetBSD handlers read the channel's control register and test bit 0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `active` | established |  |  | Channel still running. The kernel driver polls it with a 1 tick delay before it restarts a channel, then waits 20 ms. |
| 0 | `interrupt` | established |  |  | Interrupt pending; cleared by this read. |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `AUDIO_FIFO_ROWS` | 0x30 | established |  | Rows of 8 bytes in the shared peripheral-bus FIFO RAM; fifo_beg and fifo_end index it |
| `CFGDMA_AUDIO_PUBLIC_DRIVERS` | 0x8208844 | established |  | The word the Linux and NetBSD drivers write to channels 0 and 1. It equals CFGDMA_AUDIO_SPEC with the data-size bit (bit 18) clear. Which of the two the chip needs is not settled: both drivers run on real Indys, and no shipped software uses this one |
| `CFGDMA_AUDIO_SPEC` | 0x8248844 | established |  | Peripheral-bus DMA configuration word for the audio channels. The kernel driver, the PROM, the diagnostics and the chip specification all use it. Decode in the cfgdma tests |
| `HPC3_IO_BASE` | 0x1fb80000 | established |  | Physical address of the first HPC3's I/O space, the origin of every offset in this unit |
| `INT3_LOCAL1_HPC3_BIT` | 0x10 | established |  | Bit of the interrupt controller's local 1 status that the HPC3's shared DMA interrupt drives. The same bit on the Indy's INT3 and the Indigo2's INT2 |

## Test vectors

A vector is a value recorded from a source. An example only shows the layout.

| Target | Value | Kind | Decoded |
|---|---|---|---|
| `pbus_ctrl` | 0x8011070 | example | little=0, receive=0, flush=0, ch_act=1, ch_act_ld=1, real_time=1, highwater=16, fifo_beg=1, fifo_end=8 |
| `cfgdma` | 0x8208844 | vector | rd_d3=0, rd_d4=2, rd_d5=2, wr_d3=0, wr_d4=2, wr_d5=2, ds_16=0, even_high=0, real_time=1, burst_count=0, drq_live=1 |
| `cfgdma` | 0x8248844 | vector | rd_d3=0, rd_d4=2, rd_d5=2, wr_d3=0, wr_d4=2, wr_d5=2, ds_16=1, even_high=0, real_time=1, burst_count=0, drq_live=1 |
| `cfgpio` | 0x11289 | example | rd_p2=1, rd_p3=4, rd_p4=4, wr_p2=1, wr_p3=4, wr_p4=4, ds_16=0, even_high=0 |
| `cfgpio` | 0x48a45 | example | rd_p2=1, rd_p3=2, rd_p4=2, wr_p2=1, wr_p3=2, wr_p4=2, ds_16=1, even_high=0 |
| `cfgpio` | 0x88e47 | example | rd_p2=1, rd_p3=3, rd_p4=2, wr_p2=1, wr_p3=3, wr_p4=2, ds_16=0, even_high=1 |
| `cfgpio` | 0xc4a25 | example | rd_p2=1, rd_p3=2, rd_p4=1, wr_p2=1, wr_p3=2, wr_p4=1, ds_16=1, even_high=1 |
