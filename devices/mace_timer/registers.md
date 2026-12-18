<!-- generated from devices/mace_timer/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 9c6036d99c3545babebfcfdcab92cf7eb9b7c0f6342fc018f30cf7727f5e7053 -->

# O2 MACE free-running counter, three compare registers and audio and video time stamps

MACE timer block: the 32-bit counter, the three 32-bit compare registers that set level interrupts, and the audio and video UST/MSC pairs. Offsets are from the block base (constant BASE). The compare registers are numbered 1 to 3, as the register table, Linux and NetBSD number them, while the status bits and latches count from 0: compare1 pairs with latch 0 (status bit 13), compare2 with latch 1 and compare3 with latch 2, by order and inferred (questions/mace-register-conflicts.md).

Unit `mace_timer`, macro prefix `MACE_TIMER`.
Default source: published MACE 2.0 I/O ASIC specification (printed pages 63, 147 and 148) and the public Linux mace_timers layout.

Every item has a grade: established, observed, software expectation, inferred, approximation or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `ust` | 0x0 | rw | 64 |  |  | 0x0 (MACE 2.0 I/O ASIC specification, timer chapter, power-up reset text (time base reset to zero)) | established | census: 1 sites, 1 routines |
| `compare1` | 0x8 | rw | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `compare2` | 0x10 | rw | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `compare3` | 0x18 | rw | 64 |  |  | unknown | established | census: 2 sites, 1 routines |
| `audio_in` | 0x20 | rw | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `audio_out1` | 0x28 | rw | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `audio_out2` | 0x30 | rw | 64 |  |  | unknown | established | census: 1 sites, 1 routines |
| `video_in1` | 0x38 | rw | 64 |  |  | unknown | established | published MACE 2.0 I/O ASIC specification (printed pages 63, 147 and 148) and the public Linux mace_timers layout |
| `video_in2` | 0x40 | rw | 64 |  |  | unknown | established | published MACE 2.0 I/O ASIC specification (printed pages 63, 147 and 148) and the public Linux mace_timers layout |
| `video_out` | 0x48 | rw | 64 |  |  | unknown | established | published MACE 2.0 I/O ASIC specification (printed pages 63, 147 and 148) and the public Linux mace_timers layout |

### Register `ust`

One 32-bit counter, clocked every 960 ns (the 33.333 MHz PCI clock divided by 32). It starts at zero on power-on reset and wraps in 32 bits (established, printed page 147). The prose calls it read-only while the register table labels it read/write (printed page 148); the access is open (questions/mace-register-conflicts.md).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `count` | established |  | census: 1 sites, 1 routines |  |

### Register `compare1`

32-bit compare. Equality sets a level interrupt latch, and writing the register clears it; the latch resets low. The reset value of the compare is not stated (established, printed page 147). Pairing this register with latch 0 and peripheral status bit 13 is by order (inferred): the specification numbers the registers from 1 and the status bits from 0 and does not match them.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `value` | established |  | census: 1 sites, 1 routines |  |

### Register `compare2`

32-bit compare. Equality sets a level interrupt latch and writing clears it. Reset value not stated (established, printed page 147). Paired with latch 1 and status bit 14 by order (inferred, as for compare1).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `value` | established |  | census: 1 sites, 1 routines |  |

### Register `compare3`

32-bit compare. Equality sets a level interrupt latch and writing clears it. Reset value not stated (established, printed page 147). Paired with latch 2 and status bit 15 by order (inferred, as for compare1).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `value` | established |  | census: 2 sites, 1 routines |  |

### Register `audio_in`

Audio time stamp pair of the capture channel. A 64-bit read of a pair returns UST in bits 63:32 and MSC in bits 31:0. UST is the 960 ns counter at the last counted sample, and MSC is the sample pair count. MSC is writable so software can clear it (established, printed page 63 and the table on printed page 147). Section 7.2.1 of the same chapter swaps the two offsets in its prose; the table and the figure on page 63 agree with this layout.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `ust` | established |  | census: 1 sites, 1 routines |  |
| 31:0 | `msc` | established |  | census: 1 sites, 1 routines |  |

### Register `audio_out1`

Audio time stamp pair of the playback 1 channel. A 64-bit read of a pair returns UST in bits 63:32 and MSC in bits 31:0. UST is the 960 ns counter at the last counted sample, and MSC is the sample pair count. MSC is writable so software can clear it (established, printed page 63 and the table on printed page 147). Section 7.2.1 of the same chapter swaps the two offsets in its prose; the table and the figure on page 63 agree with this layout.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `ust` | established |  | census: 1 sites, 1 routines |  |
| 31:0 | `msc` | established |  | census: 1 sites, 1 routines |  |

### Register `audio_out2`

Audio time stamp pair of the playback 2 channel. A 64-bit read of a pair returns UST in bits 63:32 and MSC in bits 31:0. UST is the 960 ns counter at the last counted sample, and MSC is the sample pair count. MSC is writable so software can clear it (established, printed page 63 and the table on printed page 147). Section 7.2.1 of the same chapter swaps the two offsets in its prose; the table and the figure on page 63 agree with this layout.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `ust` | established |  | census: 1 sites, 1 routines |  |
| 31:0 | `msc` | established |  | census: 1 sites, 1 routines |  |

### Register `video_in1`

Video time stamp pair of input channel 1. A 64-bit aligned read returns UST in bits 63:32 and the field count in bits 31:0, which holds the frame count in bits 31:1 and the field ID in bit 0, zero for odd and one for even (established, printed page 56, table 25). UST is the 960 ns counter captured at field start. The count advances at field end while a video signal is active, and software can write it to reset it (established, printed page 56). The timer chapter's table on printed page 148 lists UST at the pair base and MSC at base plus four, which on the big-endian link (printed page 170) is this layout (inferred); only the prose of section 7.2.1 names the two offsets the other way round. Whether 32-bit accesses to each half reach UST or MSC, and how a partial access behaves, is not published. The shipped IRIX video driver reads a timestamp snapshot doubleword per channel from the timer block: input channel 1 at offset 0x38, input channel 2 at 0x40 and the output channel at 0x48 (constants VIN1_MSC_UST_OFF, VIN2_MSC_UST_OFF and VOUT_MSC_UST_OFF: the shipped IRIX MACE header names MACE_VIN1_MSC_UST, MACE_VIN2_MSC_UST and MACE_VOUT_MSC_UST for the three addresses, without the prefix and with an offset suffix).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `ust` | established |  | published MACE 2.0 I/O ASIC specification (printed pages 63, 147 and 148) and the public Linux mace_timers layout |  |
| 31:1 | `frame_count` | established |  | published MACE 2.0 I/O ASIC specification (printed pages 63, 147 and 148) and the public Linux mace_timers layout |  |
| 0 | `field_id` | established |  | published MACE 2.0 I/O ASIC specification (printed pages 63, 147 and 148) and the public Linux mace_timers layout | Zero for odd, one for even (printed page 56, table 25). |

### Register `video_in2`

Video time stamp pair of input channel 2. A 64-bit aligned read returns UST in bits 63:32 and the field count in bits 31:0, which holds the frame count in bits 31:1 and the field ID in bit 0, zero for odd and one for even (established, printed page 56, table 25). UST is the 960 ns counter captured at field start. The count advances at field end while a video signal is active, and software can write it to reset it (established, printed page 56). The timer chapter's table on printed page 148 lists UST at the pair base and MSC at base plus four, which on the big-endian link (printed page 170) is this layout (inferred); only the prose of section 7.2.1 names the two offsets the other way round. Whether 32-bit accesses to each half reach UST or MSC, and how a partial access behaves, is not published. The shipped IRIX video driver reads a timestamp snapshot doubleword per channel from the timer block: input channel 1 at offset 0x38, input channel 2 at 0x40 and the output channel at 0x48 (constants VIN1_MSC_UST_OFF, VIN2_MSC_UST_OFF and VOUT_MSC_UST_OFF: the shipped IRIX MACE header names MACE_VIN1_MSC_UST, MACE_VIN2_MSC_UST and MACE_VOUT_MSC_UST for the three addresses, without the prefix and with an offset suffix).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `ust` | established |  | published MACE 2.0 I/O ASIC specification (printed pages 63, 147 and 148) and the public Linux mace_timers layout |  |
| 31:1 | `frame_count` | established |  | published MACE 2.0 I/O ASIC specification (printed pages 63, 147 and 148) and the public Linux mace_timers layout |  |
| 0 | `field_id` | established |  | published MACE 2.0 I/O ASIC specification (printed pages 63, 147 and 148) and the public Linux mace_timers layout | Zero for odd, one for even (printed page 56, table 25). |

### Register `video_out`

Video time stamp pair of the output channel. A 64-bit aligned read returns UST in bits 63:32 and the field count in bits 31:0, which holds the frame count in bits 31:1 and the field ID in bit 0, zero for odd and one for even (established, printed page 56, table 25). UST is the 960 ns counter captured at field start. The count advances at field end while a video signal is active, and software can write it to reset it (established, printed page 56). The timer chapter's table on printed page 148 lists UST at the pair base and MSC at base plus four, which on the big-endian link (printed page 170) is this layout (inferred); only the prose of section 7.2.1 names the two offsets the other way round. Whether 32-bit accesses to each half reach UST or MSC, and how a partial access behaves, is not published. The shipped IRIX video driver reads a timestamp snapshot doubleword per channel from the timer block: input channel 1 at offset 0x38, input channel 2 at 0x40 and the output channel at 0x48 (constants VIN1_MSC_UST_OFF, VIN2_MSC_UST_OFF and VOUT_MSC_UST_OFF: the shipped IRIX MACE header names MACE_VIN1_MSC_UST, MACE_VIN2_MSC_UST and MACE_VOUT_MSC_UST for the three addresses, without the prefix and with an offset suffix).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 63:32 | `ust` | established |  | published MACE 2.0 I/O ASIC specification (printed pages 63, 147 and 148) and the public Linux mace_timers layout |  |
| 31:1 | `frame_count` | established |  | published MACE 2.0 I/O ASIC specification (printed pages 63, 147 and 148) and the public Linux mace_timers layout |  |
| 0 | `field_id` | established |  | published MACE 2.0 I/O ASIC specification (printed pages 63, 147 and 148) and the public Linux mace_timers layout | Zero for odd, one for even (printed page 56, table 25). |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `BASE` | 0x1f340000 | established | published MACE 2.0 I/O ASIC specification (printed pages 63, 147 and 148) and the public Linux mace_timers layout | physical base of the timer block (printed page 147) |
| `COMPARE1_ALIAS` | 0x1f350000 | established | published MACE 2.0 I/O ASIC specification (printed pages 63, 147 and 148) and the public Linux mace_timers layout | alias of the compare register at offset 0x8, which the address map numbers #1 (printed page 181) |
| `COMPARE2_ALIAS` | 0x1f360000 | established | published MACE 2.0 I/O ASIC specification (printed pages 63, 147 and 148) and the public Linux mace_timers layout | alias of the compare register at offset 0x10, numbered #2 (printed page 181) |
| `COMPARE3_ALIAS` | 0x1f370000 | established | published MACE 2.0 I/O ASIC specification (printed pages 63, 147 and 148) and the public Linux mace_timers layout | alias of the compare register at offset 0x18, numbered #3 (printed page 181) |
| `VIN1_MSC_UST_OFF` | 0x38 | established |  | Timer snapshot doubleword for input channel 1, from the timer block base. |
| `VIN2_MSC_UST_OFF` | 0x40 | established |  | Timer snapshot doubleword for input channel 2, from the timer block base. |
| `VOUT_MSC_UST_OFF` | 0x48 | established |  | Timer snapshot doubleword for the output channel, from the timer block base. |
