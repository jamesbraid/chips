<!-- generated from devices/hal2/registers-extra.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 4f01ccd5a441bb631bbb0aff33abf56458b93bd3ff156b39fd2e883ccbfaeb27 -->

# HPC3 registers used by the HAL2 audio path (peripheral-bus DMA, PIO timing, interrupt status)

The registers of the Indy and Indigo2 HPC3 that the audio path programs: the eight peripheral-bus DMA channels (audio uses channels 0 to 3), their DMA and PIO timing registers, the DMA interrupt status and the descriptor-endian bit. Offsets are bytes from the first HPC3's I/O space (physical 0x1fb80000). This is not a full HPC3 map: SCSI, Ethernet and the general registers are out of scope, and a general HPC3 unit may absorb these entries later.

Unit `hal2_hpc3`, macro prefix `HAL2_HPC3`.
Default source: HPC3 Chip Specification, revision 1.4, 22 January 1993 (printed pages 23 to 27, 36 to 37 and 52 to 54); IRIX 6.5 IP22 a2_dd.o (SHA-256 fec2b34d5e93b0565412c16f9ddb466c8628606e156382c853c6e73e97fea516); IP22 PROM 5.3 Rev E (070-1367-012, SHA-256 7b3eb33889bcc40c3dadc7093c06d3e221b6e2a5073acc556f62932b08b6cd8a); IRIX 6.5.7 source: the HPC3 header and the peripheral-bus header; public Linux sound/mips/hal2.c and arch/mips/include/asm/sgi/hpc3.h at db2ddb871435; public NetBSD sys/arch/sgimips/hpc/haltwo.c and hpcreg.h at 07004b2a9dac.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `pbus_bp` | 0x0 | r | 32 | 8 |  | unknown | established | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.bp); IRIX 6.5.7 source: the HPC3 header; public Linux hal2.c (pbdma_bptr read for the playback and capture pointer) |
| `pbus_dp` | 0x4 | rw | 32 | 8 |  | unknown | established | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.dp); IRIX 6.5 IP22 a2_dd.o hal2_start_dma .text 0x13f4-0x15f0 (the descriptor's physical address is stored here before the control write); public Linux hal2_start_dac; public NetBSD haltwo_trigger_output |
| `pbus_ctrl` | 0x1000 | rw | 32 | 8 |  | unknown | established | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.ctrl, page 53); IRIX 6.5 IP22 a2_dd.o hal2_start_dma .text 0x1538-0x15f8 (word built), hal2_stop_dma .text 0x17c8 and 0x1810; IRIX 6.5.7 source: the HPC3 header; public Linux hal2.c; public NetBSD haltwo.c |
| `intstat` | 0x30000 | r | 32 |  |  | unknown | established | HPC3 Chip Specification rev 1.4 section 3.1 (intstat, with the read-back bug note); IRIX 6.5.7 source: the IP22 kernel board code hpcdma_intr |
| `misc` | 0x30004 | rw | 32 |  |  | unknown | established | HPC3 Chip Specification rev 1.4 section 3.1 (misc); IP22 PROM 5.3 Rev E 0xbfc00964-0xbfc00980 (sets bit 0, clears bit 1) |
| `intstat_hi` | 0x3000c | r | 32 |  |  | unknown | established | HPC3 Chip Specification rev 1.4 section 3.1 (intstat bug note); IRIX 6.5.7 source: the IP22 kernel board code hpcdma_intr (mask 0x3e0) |
| `cfgdma` | 0x5c000 | rw | 32 | 8 |  | unknown | established | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.cfgdma, pages 52 and 53); IRIX 6.5 IP22 a2_dd.o hal2_configure_dma .text 0x3320-0x3470; IRIX 6.5.7 source: the HPC3 header |
| `cfgpio` | 0x5d000 | rw | 32 | 10 |  | unknown | established | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.cfgpio, pages 53 and 54); IRIX 6.5 IP22 a2_dd.o hal2_configure_pio .text 0x3634-0x3810 with its table at .data 0x26a8; IP22 PROM 5.3 Rev E 0xbfc009d8-0xbfc00a74 |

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
| 29:24 | `fifo_end` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.ctrl, page 53); IRIX 6.5 IP22 a2_dd.o hal2_start_dma .text 0x1538-0x15f8 (word built), hal2_stop_dma .text 0x17c8 and 0x1810; IRIX 6.5.7 source: the HPC3 header; public Linux hal2.c; public NetBSD haltwo.c | End row of the channel's FIFO, 0 to 47. |
| 21:16 | `fifo_beg` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.ctrl, page 53); IRIX 6.5 IP22 a2_dd.o hal2_start_dma .text 0x1538-0x15f8 (word built), hal2_stop_dma .text 0x17c8 and 0x1810; IRIX 6.5.7 source: the HPC3 header; public Linux hal2.c; public NetBSD haltwo.c | First row of the channel's FIFO in the shared RAM, 0 to 47. |
| 15:8 | `highwater` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.ctrl, page 53); IRIX 6.5 IP22 a2_dd.o hal2_start_dma .text 0x1538-0x15f8 (word built), hal2_stop_dma .text 0x17c8 and 0x1810; IRIX 6.5.7 source: the HPC3 header; public Linux hal2.c; public NetBSD haltwo.c | Level at which the channel asks for GIO service, in halfwords (twice this many bytes). |
| 6 | `real_time` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.ctrl, page 53); IRIX 6.5 IP22 a2_dd.o hal2_start_dma .text 0x1538-0x15f8 (word built), hal2_stop_dma .text 0x17c8 and 0x1810; IRIX 6.5.7 source: the HPC3 header; public Linux hal2.c; public NetBSD haltwo.c | Real-time service on the GIO bus; the specification asks for it on audio channels when the machine uses the GIO time-out. |
| 5 | `ch_act_ld` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.ctrl, page 53); IRIX 6.5 IP22 a2_dd.o hal2_start_dma .text 0x1538-0x15f8 (word built), hal2_stop_dma .text 0x17c8 and 0x1810; IRIX 6.5.7 source: the HPC3 header; public Linux hal2.c; public NetBSD haltwo.c | Load enable for ch_act. When 1 the written ch_act takes effect; when 0 ch_act is left alone, so flush can be written by itself (HPC3 specification section 3.4). |
| 4 | `ch_act` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.ctrl, page 53); IRIX 6.5 IP22 a2_dd.o hal2_start_dma .text 0x1538-0x15f8 (word built), hal2_stop_dma .text 0x17c8 and 0x1810; IRIX 6.5.7 source: the HPC3 header; public Linux hal2.c; public NetBSD haltwo.c | Start the channel (when ch_act_ld is also set). |
| 3 | `flush` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.ctrl, page 53); IRIX 6.5 IP22 a2_dd.o hal2_start_dma .text 0x1538-0x15f8 (word built), hal2_stop_dma .text 0x17c8 and 0x1810; IRIX 6.5.7 source: the HPC3 header; public Linux hal2.c; public NetBSD haltwo.c | Flush the FIFO on a receive channel. |
| 2 | `receive` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.ctrl, page 53); IRIX 6.5 IP22 a2_dd.o hal2_start_dma .text 0x1538-0x15f8 (word built), hal2_stop_dma .text 0x17c8 and 0x1810; IRIX 6.5.7 source: the HPC3 header; public Linux hal2.c; public NetBSD haltwo.c | 1 for a device-to-memory (record) channel. |
| 1 | `little` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.ctrl, page 53); IRIX 6.5 IP22 a2_dd.o hal2_start_dma .text 0x1538-0x15f8 (word built), hal2_stop_dma .text 0x17c8 and 0x1810; IRIX 6.5.7 source: the HPC3 header; public Linux hal2.c; public NetBSD haltwo.c | 1 little-endian DMA data, 0 big. Every shipped sequence (kernel driver, PROM, diagnostics, Linux, NetBSD) writes 0. |

### Register `intstat`

DMA interrupt status of every channel except Ethernet: bits 7:0 the peripheral-bus channels, bit 8 and 9 the two SCSI channels. Reading it changes nothing. The register cannot be read in one piece: bits 4:0 are correct at this offset and bits 9:5 at intstat_hi, and the other bits of each read are indeterminate. The kernel interrupt dispatcher reads both and merges them. The status bits are also visible in each channel's own control register.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4:0 | `pbus` | established |  | HPC3 Chip Specification rev 1.4 section 3.1 (intstat, with the read-back bug note); IRIX 6.5.7 source: the IP22 kernel board code hpcdma_intr | Peripheral-bus channels 0 to 4 (the rest are in intstat_hi). |

### Register `misc`

Miscellaneous bits. The PROM sets en_real_time and clears des_endian at start. The reset value is not stated by the specification.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `des_endian` | established |  | HPC3 Chip Specification rev 1.4 section 3.1 (misc); IP22 PROM 5.3 Rev E 0xbfc00964-0xbfc00980 (sets bit 0, clears bit 1) | Descriptor byte order for every channel: 1 little endian, 0 big. |
| 0 | `en_real_time` | established |  | HPC3 Chip Specification rev 1.4 section 3.1 (misc); IP22 PROM 5.3 Rev E 0xbfc00964-0xbfc00980 (sets bit 0, clears bit 1) | Lets real-time devices stay on the bus as long as they need service. |

### Register `intstat_hi`

Second read window of the DMA interrupt status: bits 9:5 are valid here (peripheral-bus channels 5 to 7 and the two SCSI channels), the rest indeterminate.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 9:5 | `upper` | established |  | HPC3 Chip Specification rev 1.4 section 3.1 (intstat bug note); IRIX 6.5.7 source: the IP22 kernel board code hpcdma_intr (mask 0x3e0) | Status of channels 5 to 7 and SCSI 0 and 1. |

### Register `cfgdma`

Timing and data format of the device behind each DMA channel, a whole word per channel at a 0x200 stride. A cycle count of zero in a four-bit field means 16 cycles; D3 is two cycles when 0 and three when 1. The kernel driver builds the word from a table, writes it with a K1 store and reads it back to compare. The PROM sets channels 1 to 4 and leaves 0 alone; the kernel sets channels 0 to 3.

Array of 8 registers, stride 512.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27 | `drq_live` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.cfgdma, pages 52 and 53); IRIX 6.5 IP22 a2_dd.o hal2_configure_dma .text 0x3320-0x3470; IRIX 6.5.7 source: the HPC3 header | Use the unsynchronised request line for the trailing edge. |
| 26:22 | `burst_count` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.cfgdma, pages 52 and 53); IRIX 6.5 IP22 a2_dd.o hal2_configure_dma .text 0x3320-0x3470; IRIX 6.5.7 source: the HPC3 header | Burst count for a general (non real-time) device. |
| 21 | `real_time` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.cfgdma, pages 52 and 53); IRIX 6.5 IP22 a2_dd.o hal2_configure_dma .text 0x3320-0x3470; IRIX 6.5.7 source: the HPC3 header | Real-time DMA device (not preemptible). |
| 19 | `even_high` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.cfgdma, pages 52 and 53); IRIX 6.5 IP22 a2_dd.o hal2_configure_dma .text 0x3320-0x3470; IRIX 6.5.7 source: the HPC3 header | For a 16-bit device, 1 puts even-address bytes on bus bits 15:8; for an 8-bit device, 1 puts the device on bits 15:8. |
| 18 | `ds_16` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.cfgdma, pages 52 and 53); IRIX 6.5 IP22 a2_dd.o hal2_configure_dma .text 0x3320-0x3470; IRIX 6.5.7 source: the HPC3 header | 1 for a 16-bit device, 0 for an 8-bit device. The specification says transfers of 8 bits to a 16-bit device are not supported. |
| 17:14 | `wr_d5` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.cfgdma, pages 52 and 53); IRIX 6.5 IP22 a2_dd.o hal2_configure_dma .text 0x3320-0x3470; IRIX 6.5.7 source: the HPC3 header | Cycles in D5 for DMA writes. |
| 13:10 | `wr_d4` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.cfgdma, pages 52 and 53); IRIX 6.5 IP22 a2_dd.o hal2_configure_dma .text 0x3320-0x3470; IRIX 6.5.7 source: the HPC3 header | Cycles in D4 for DMA writes. |
| 9 | `wr_d3` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.cfgdma, pages 52 and 53); IRIX 6.5 IP22 a2_dd.o hal2_configure_dma .text 0x3320-0x3470; IRIX 6.5.7 source: the HPC3 header | Cycles in D3 for DMA writes: 0 is two, 1 is three. |
| 8:5 | `rd_d5` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.cfgdma, pages 52 and 53); IRIX 6.5 IP22 a2_dd.o hal2_configure_dma .text 0x3320-0x3470; IRIX 6.5.7 source: the HPC3 header | Cycles in D5 for DMA reads. |
| 4:1 | `rd_d4` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.cfgdma, pages 52 and 53); IRIX 6.5 IP22 a2_dd.o hal2_configure_dma .text 0x3320-0x3470; IRIX 6.5.7 source: the HPC3 header | Cycles in D4 for DMA reads. |
| 0 | `rd_d3` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.cfgdma, pages 52 and 53); IRIX 6.5 IP22 a2_dd.o hal2_configure_dma .text 0x3320-0x3470; IRIX 6.5.7 source: the HPC3 header | Cycles in state D3 for DMA reads: 0 is two, 1 is three. |

### Register `cfgpio`

PIO timing and data format of each of the ten peripheral-bus PIO windows, a word per window at a 0x100 stride. A count of zero in the P3 and P4 fields means 16 cycles; P2 is two cycles when 0 and one when 1 (HPC3 specification section 3.4). The audio windows are 0 (HAL2 control, 16-bit), 1 (AES chips, 8-bit on bits 15:8), 2 (volume, 8-bit) and 3 (synth, 16-bit with even bytes high). The kernel driver writes them from a table and reads them back to compare; the PROM writes the same four values.

Array of 10 registers, stride 256.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19 | `even_high` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.cfgpio, pages 53 and 54); IRIX 6.5 IP22 a2_dd.o hal2_configure_pio .text 0x3634-0x3810 with its table at .data 0x26a8; IP22 PROM 5.3 Rev E 0xbfc009d8-0xbfc00a74 | Byte position on the bus, as in cfgdma. |
| 18 | `ds_16` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.cfgpio, pages 53 and 54); IRIX 6.5 IP22 a2_dd.o hal2_configure_pio .text 0x3634-0x3810 with its table at .data 0x26a8; IP22 PROM 5.3 Rev E 0xbfc009d8-0xbfc00a74 | 1 for a 16-bit device. |
| 17:14 | `wr_p4` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.cfgpio, pages 53 and 54); IRIX 6.5 IP22 a2_dd.o hal2_configure_pio .text 0x3634-0x3810 with its table at .data 0x26a8; IP22 PROM 5.3 Rev E 0xbfc009d8-0xbfc00a74 | Cycles in P4 for PIO writes. |
| 13:10 | `wr_p3` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.cfgpio, pages 53 and 54); IRIX 6.5 IP22 a2_dd.o hal2_configure_pio .text 0x3634-0x3810 with its table at .data 0x26a8; IP22 PROM 5.3 Rev E 0xbfc009d8-0xbfc00a74 | Cycles in P3 for PIO writes. |
| 9 | `wr_p2` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.cfgpio, pages 53 and 54); IRIX 6.5 IP22 a2_dd.o hal2_configure_pio .text 0x3634-0x3810 with its table at .data 0x26a8; IP22 PROM 5.3 Rev E 0xbfc009d8-0xbfc00a74 | Cycles in P2 for PIO writes. |
| 8:5 | `rd_p4` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.cfgpio, pages 53 and 54); IRIX 6.5 IP22 a2_dd.o hal2_configure_pio .text 0x3634-0x3810 with its table at .data 0x26a8; IP22 PROM 5.3 Rev E 0xbfc009d8-0xbfc00a74 | Cycles in P4 for PIO reads. |
| 4:1 | `rd_p3` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.cfgpio, pages 53 and 54); IRIX 6.5 IP22 a2_dd.o hal2_configure_pio .text 0x3634-0x3810 with its table at .data 0x26a8; IP22 PROM 5.3 Rev E 0xbfc009d8-0xbfc00a74 | Cycles in P3 for PIO reads. |
| 0 | `rd_p2` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.cfgpio, pages 53 and 54); IRIX 6.5 IP22 a2_dd.o hal2_configure_pio .text 0x3634-0x3810 with its table at .data 0x26a8; IP22 PROM 5.3 Rev E 0xbfc009d8-0xbfc00a74 | Cycles in P2 for PIO reads: 0 is two, 1 is one. |

## Words

| Word | Width | Grade | Source |
|---|---|---|---|
| `DMA_DESC_COUNT` | 32 | established | HPC3 Chip Specification rev 1.4 section 2.2 (descriptor); IRIX 6.5.7 source: the HPC3 header (the descriptor structure); IRIX 6.5 IP22 a2_dd.o hal2_init_descriptor .text 0x97c-0x9d8 |
| `PBUS_CTRL_READ` | 32 | established | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.ctrl read, page 53); IRIX 6.5 IP22 a2_dd.o hal2_start_dma .text 0x1400 (tests bit 1); public Linux asm/sgi/hpc3.h (HPC3_PDMACTRL_INT and HPC3_PDMACTRL_ISACT) |

### Word `DMA_DESC_COUNT`

Second word of a DMA descriptor (the first is the buffer address, the third the next-descriptor address, the fourth padding to 16 bytes). The kernel driver writes a 14-bit byte count and sets end-of-transfer only on a descriptor with no successor, and leaves interrupt-on-completion clear; Linux sets it on every 1 KiB block and NetBSD on the descriptor that ends each interrupt block. A descriptor carries no endian bit: byte order comes from misc and the channel's control word.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `eox` | established |  | HPC3 Chip Specification rev 1.4 section 2.2 (descriptor); IRIX 6.5.7 source: the HPC3 header (the descriptor structure); IRIX 6.5 IP22 a2_dd.o hal2_init_descriptor .text 0x97c-0x9d8 | Last descriptor of the chain. |
| 29 | `xie` | established |  | HPC3 Chip Specification rev 1.4 section 2.2 (descriptor); IRIX 6.5.7 source: the HPC3 header (the descriptor structure); IRIX 6.5 IP22 a2_dd.o hal2_init_descriptor .text 0x97c-0x9d8 | Raise the DMA interrupt when this descriptor completes. |
| 13:0 | `byte_count` | established |  | HPC3 Chip Specification rev 1.4 section 2.2 (descriptor); IRIX 6.5.7 source: the HPC3 header (the descriptor structure); IRIX 6.5 IP22 a2_dd.o hal2_init_descriptor .text 0x97c-0x9d8 | Bytes in this buffer. |

### Word `PBUS_CTRL_READ`

What a read of pbus_ctrl returns. The interrupt flag clears after the read, which is the only acknowledgement the audio path has: the Linux and NetBSD handlers read the channel's control register and test bit 0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `active` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.ctrl read, page 53); IRIX 6.5 IP22 a2_dd.o hal2_start_dma .text 0x1400 (tests bit 1); public Linux asm/sgi/hpc3.h (HPC3_PDMACTRL_INT and HPC3_PDMACTRL_ISACT) | Channel still running. The kernel driver polls it with a 1 tick delay before it restarts a channel, then waits 20 ms. |
| 0 | `interrupt` | established |  | HPC3 Chip Specification rev 1.4 section 3.4 (pbus.ctrl read, page 53); IRIX 6.5 IP22 a2_dd.o hal2_start_dma .text 0x1400 (tests bit 1); public Linux asm/sgi/hpc3.h (HPC3_PDMACTRL_INT and HPC3_PDMACTRL_ISACT) | Interrupt pending; cleared by this read. |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `AUDIO_FIFO_ROWS` | 0x30 | established | HPC3 Chip Specification rev 1.4 section 2.6.2 (one 384-byte RAM of 48 doubleword rows shared by every peripheral-bus channel) | Rows of 8 bytes in the shared peripheral-bus FIFO RAM; fifo_beg and fifo_end index it |
| `CFGDMA_AUDIO_PUBLIC_DRIVERS` | 0x8208844 | established | Linux hal2 driver hal2_create (comment: ignore the specification, use the value that works in practice); NetBSD haltwo_attach (copied from Linux) | The word the Linux and NetBSD drivers write to channels 0 and 1. It equals CFGDMA_AUDIO_SPEC with the data-size bit (bit 18) clear. Which of the two the chip needs is not settled: both drivers run on real Indys, and no shipped software uses this one |
| `CFGDMA_AUDIO_SPEC` | 0x8248844 | established | HPC3 Chip Specification rev 1.4 section 2.6.4 (the value to use for the audio DMA channels); IRIX 6.5 IP22 a2_dd.o hal2_configure_dma .text 0x3320-0x3470 with its table at .data 0x2678 (read back and checked); IP22 PROM 5.3 Rev E 0xbfc00a7c-0xbfc00ab0 (channels 1 to 4); IRIX 6.5.7 source: the peripheral-bus header and the standalone diagnostic source (HAL2 peripheral-bus DMA test) | Peripheral-bus DMA configuration word for the audio channels. The kernel driver, the PROM, the diagnostics and the chip specification all use it. Decode in the cfgdma tests |
| `HPC3_IO_BASE` | 0x1fb80000 | established | HPC3 Chip Specification rev 1.4 section 3.0 (first chip I/O space) | Physical address of the first HPC3's I/O space, the origin of every offset in this unit |
| `INT3_LOCAL1_HPC3_BIT` | 0x10 | established | IRIX 6.5.7 source: the IP22 board header (local I/O status 1, HPC3 bit); public Linux asm/sgi/ip22.h (SGI_HPCDMA_IRQ is local 1 bit 4) | Bit of the interrupt controller's local 1 status that the HPC3's shared DMA interrupt drives. The same bit on the Indy's INT3 and the Indigo2's INT2 |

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
