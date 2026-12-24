/* generated from devices/mace_timer/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 e75ffd010977b258f3cb4573494e456953392c328f411cb017435b57c83b982c */
/* O2 MACE free-running counter, three compare registers and audio and video
 * time stamps */
#ifndef MACE_TIMER_GEN_H
#define MACE_TIMER_GEN_H

#include <stdint.h>


/*
 * One 32-bit counter, clocked every 960 ns (the 33.333 MHz PCI clock divided by
 * 32). It starts at zero on power-on reset and wraps in 32 bits (established,
 * printed page 147). The prose calls it read-only while the register table
 * labels it read/write (printed page 148); the access is open
 * (questions/mace-register-conflicts.md).
 */
/* ust: rw64, reset 0x0; census: 1 sites, 1 routines */
#define MACE_TIMER_UST_OFFSET                        0x0u /* established */
#define MACE_TIMER_UST_COUNT_SHIFT                   0 /* established */
#define MACE_TIMER_UST_COUNT_MASK                    0xffffffffull
#define MACE_TIMER_UST_COUNT_INPLACE (MACE_TIMER_UST_COUNT_MASK << MACE_TIMER_UST_COUNT_SHIFT)

/*
 * 32-bit compare. Equality sets a level interrupt latch, and writing the
 * register clears it; the latch resets low. The reset value of the compare is
 * not stated (established, printed page 147). Pairing this register with latch
 * 0 and peripheral status bit 13 is by order (inferred): the specification
 * numbers the registers from 1 and the status bits from 0 and does not match
 * them.
 */
/* compare1: rw64, reset unknown; census: 1 sites, 1 routines */
#define MACE_TIMER_COMPARE1_OFFSET                   0x8u /* established */
#define MACE_TIMER_COMPARE1_VALUE_SHIFT              0 /* established */
#define MACE_TIMER_COMPARE1_VALUE_MASK               0xffffffffull
#define MACE_TIMER_COMPARE1_VALUE_INPLACE (MACE_TIMER_COMPARE1_VALUE_MASK << MACE_TIMER_COMPARE1_VALUE_SHIFT)

/*
 * 32-bit compare. Equality sets a level interrupt latch and writing clears it.
 * Reset value not stated (established, printed page 147). Paired with latch 1
 * and status bit 14 by order (inferred, as for compare1).
 */
/* compare2: rw64, reset unknown; census: 1 sites, 1 routines */
#define MACE_TIMER_COMPARE2_OFFSET                   0x10u /* established */
#define MACE_TIMER_COMPARE2_VALUE_SHIFT              0 /* established */
#define MACE_TIMER_COMPARE2_VALUE_MASK               0xffffffffull
#define MACE_TIMER_COMPARE2_VALUE_INPLACE (MACE_TIMER_COMPARE2_VALUE_MASK << MACE_TIMER_COMPARE2_VALUE_SHIFT)

/*
 * 32-bit compare. Equality sets a level interrupt latch and writing clears it.
 * Reset value not stated (established, printed page 147). Paired with latch 2
 * and status bit 15 by order (inferred, as for compare1).
 */
/* compare3: rw64, reset unknown; census: 2 sites, 1 routines */
#define MACE_TIMER_COMPARE3_OFFSET                   0x18u /* established */
#define MACE_TIMER_COMPARE3_VALUE_SHIFT              0 /* established */
#define MACE_TIMER_COMPARE3_VALUE_MASK               0xffffffffull
#define MACE_TIMER_COMPARE3_VALUE_INPLACE (MACE_TIMER_COMPARE3_VALUE_MASK << MACE_TIMER_COMPARE3_VALUE_SHIFT)

/*
 * Audio time stamp pair of the capture channel. A 64-bit read of a pair returns
 * UST in bits 63:32 and MSC in bits 31:0. UST is the 960 ns counter at the last
 * counted sample, and MSC is the sample pair count. MSC is writable so software
 * can clear it (established, printed page 63 and the register table on printed
 * page 148). Section 7.2.1 of the same chapter swaps the two offsets in its
 * prose; the table and the figure on page 63 agree with this layout.
 */
/* audio_in: rw64, reset unknown; census: 1 sites, 1 routines */
#define MACE_TIMER_AUDIO_IN_OFFSET                   0x20u /* established */
#define MACE_TIMER_AUDIO_IN_UST_SHIFT                32 /* established */
#define MACE_TIMER_AUDIO_IN_UST_MASK                 0xffffffffull
#define MACE_TIMER_AUDIO_IN_UST_INPLACE (MACE_TIMER_AUDIO_IN_UST_MASK << MACE_TIMER_AUDIO_IN_UST_SHIFT)
#define MACE_TIMER_AUDIO_IN_MSC_SHIFT                0 /* established */
#define MACE_TIMER_AUDIO_IN_MSC_MASK                 0xffffffffull
#define MACE_TIMER_AUDIO_IN_MSC_INPLACE (MACE_TIMER_AUDIO_IN_MSC_MASK << MACE_TIMER_AUDIO_IN_MSC_SHIFT)

/*
 * Audio time stamp pair of the playback 1 channel. A 64-bit read of a pair
 * returns UST in bits 63:32 and MSC in bits 31:0. UST is the 960 ns counter at
 * the last counted sample, and MSC is the sample pair count. MSC is writable so
 * software can clear it (established, printed page 63 and the register table on
 * printed page 148). Section 7.2.1 of the same chapter swaps the two offsets in
 * its prose; the table and the figure on page 63 agree with this layout.
 */
/* audio_out1: rw64, reset unknown; census: 1 sites, 1 routines */
#define MACE_TIMER_AUDIO_OUT1_OFFSET                 0x28u /* established */
#define MACE_TIMER_AUDIO_OUT1_UST_SHIFT              32 /* established */
#define MACE_TIMER_AUDIO_OUT1_UST_MASK               0xffffffffull
#define MACE_TIMER_AUDIO_OUT1_UST_INPLACE (MACE_TIMER_AUDIO_OUT1_UST_MASK << MACE_TIMER_AUDIO_OUT1_UST_SHIFT)
#define MACE_TIMER_AUDIO_OUT1_MSC_SHIFT              0 /* established */
#define MACE_TIMER_AUDIO_OUT1_MSC_MASK               0xffffffffull
#define MACE_TIMER_AUDIO_OUT1_MSC_INPLACE (MACE_TIMER_AUDIO_OUT1_MSC_MASK << MACE_TIMER_AUDIO_OUT1_MSC_SHIFT)

/*
 * Audio time stamp pair of the playback 2 channel. A 64-bit read of a pair
 * returns UST in bits 63:32 and MSC in bits 31:0. UST is the 960 ns counter at
 * the last counted sample, and MSC is the sample pair count. MSC is writable so
 * software can clear it (established, printed page 63 and the register table on
 * printed page 148). Section 7.2.1 of the same chapter swaps the two offsets in
 * its prose; the table and the figure on page 63 agree with this layout.
 */
/* audio_out2: rw64, reset unknown; census: 1 sites, 1 routines */
#define MACE_TIMER_AUDIO_OUT2_OFFSET                 0x30u /* established */
#define MACE_TIMER_AUDIO_OUT2_UST_SHIFT              32 /* established */
#define MACE_TIMER_AUDIO_OUT2_UST_MASK               0xffffffffull
#define MACE_TIMER_AUDIO_OUT2_UST_INPLACE (MACE_TIMER_AUDIO_OUT2_UST_MASK << MACE_TIMER_AUDIO_OUT2_UST_SHIFT)
#define MACE_TIMER_AUDIO_OUT2_MSC_SHIFT              0 /* established */
#define MACE_TIMER_AUDIO_OUT2_MSC_MASK               0xffffffffull
#define MACE_TIMER_AUDIO_OUT2_MSC_INPLACE (MACE_TIMER_AUDIO_OUT2_MSC_MASK << MACE_TIMER_AUDIO_OUT2_MSC_SHIFT)

/*
 * Video time stamp pair of input channel 1. A 64-bit aligned read returns UST
 * in bits 63:32 and the field count in bits 31:0, which holds the frame count
 * in bits 31:1 and the field ID in bit 0, zero for odd and one for even
 * (established, printed page 56, table 25). UST is the 960 ns counter captured
 * at field start. The count advances at field end while a video signal is
 * active, and software can write it to reset it (established, printed page 56).
 * The timer chapter's table on printed page 148 lists UST at the pair base and
 * MSC at base plus four, which on the big-endian link (printed page 170) is
 * this layout (inferred); only the prose of section 7.2.1 names the two offsets
 * the other way round. Whether 32-bit accesses to each half reach UST or MSC,
 * and how a partial access behaves, is not published. The shipped IRIX video
 * driver reads a timestamp snapshot doubleword per channel from the timer
 * block: input channel 1 at offset 0x38, input channel 2 at 0x40 and the output
 * channel at 0x48 (constants VIN1_MSC_UST_OFF, VIN2_MSC_UST_OFF and
 * VOUT_MSC_UST_OFF: the shipped IRIX MACE header names MACE_VIN1_MSC_UST,
 * MACE_VIN2_MSC_UST and MACE_VOUT_MSC_UST for the three addresses, without the
 * prefix and with an offset suffix).
 */
/* video_in1: rw64, reset unknown; published MACE 2.0 I/O ASIC specification
 * (printed pages 63, 147 and 148) and the public Linux mace_timers layout */
#define MACE_TIMER_VIDEO_IN1_OFFSET                  0x38u /* established */
#define MACE_TIMER_VIDEO_IN1_UST_SHIFT               32 /* established */
#define MACE_TIMER_VIDEO_IN1_UST_MASK                0xffffffffull
#define MACE_TIMER_VIDEO_IN1_UST_INPLACE (MACE_TIMER_VIDEO_IN1_UST_MASK << MACE_TIMER_VIDEO_IN1_UST_SHIFT)
#define MACE_TIMER_VIDEO_IN1_FRAME_COUNT_SHIFT       1 /* established */
#define MACE_TIMER_VIDEO_IN1_FRAME_COUNT_MASK        0x7fffffffull
#define MACE_TIMER_VIDEO_IN1_FRAME_COUNT_INPLACE (MACE_TIMER_VIDEO_IN1_FRAME_COUNT_MASK << MACE_TIMER_VIDEO_IN1_FRAME_COUNT_SHIFT)
#define MACE_TIMER_VIDEO_IN1_FIELD_ID_SHIFT          0 /* established */
#define MACE_TIMER_VIDEO_IN1_FIELD_ID_MASK           0x1ull
#define MACE_TIMER_VIDEO_IN1_FIELD_ID_INPLACE (MACE_TIMER_VIDEO_IN1_FIELD_ID_MASK << MACE_TIMER_VIDEO_IN1_FIELD_ID_SHIFT)

/*
 * Video time stamp pair of input channel 2. A 64-bit aligned read returns UST
 * in bits 63:32 and the field count in bits 31:0, which holds the frame count
 * in bits 31:1 and the field ID in bit 0, zero for odd and one for even
 * (established, printed page 56, table 25). UST is the 960 ns counter captured
 * at field start. The count advances at field end while a video signal is
 * active, and software can write it to reset it (established, printed page 56).
 * The timer chapter's table on printed page 148 lists UST at the pair base and
 * MSC at base plus four, which on the big-endian link (printed page 170) is
 * this layout (inferred); only the prose of section 7.2.1 names the two offsets
 * the other way round. Whether 32-bit accesses to each half reach UST or MSC,
 * and how a partial access behaves, is not published. The shipped IRIX video
 * driver reads a timestamp snapshot doubleword per channel from the timer
 * block: input channel 1 at offset 0x38, input channel 2 at 0x40 and the output
 * channel at 0x48 (constants VIN1_MSC_UST_OFF, VIN2_MSC_UST_OFF and
 * VOUT_MSC_UST_OFF: the shipped IRIX MACE header names MACE_VIN1_MSC_UST,
 * MACE_VIN2_MSC_UST and MACE_VOUT_MSC_UST for the three addresses, without the
 * prefix and with an offset suffix).
 */
/* video_in2: rw64, reset unknown; published MACE 2.0 I/O ASIC specification
 * (printed pages 63, 147 and 148) and the public Linux mace_timers layout */
#define MACE_TIMER_VIDEO_IN2_OFFSET                  0x40u /* established */
#define MACE_TIMER_VIDEO_IN2_UST_SHIFT               32 /* established */
#define MACE_TIMER_VIDEO_IN2_UST_MASK                0xffffffffull
#define MACE_TIMER_VIDEO_IN2_UST_INPLACE (MACE_TIMER_VIDEO_IN2_UST_MASK << MACE_TIMER_VIDEO_IN2_UST_SHIFT)
#define MACE_TIMER_VIDEO_IN2_FRAME_COUNT_SHIFT       1 /* established */
#define MACE_TIMER_VIDEO_IN2_FRAME_COUNT_MASK        0x7fffffffull
#define MACE_TIMER_VIDEO_IN2_FRAME_COUNT_INPLACE (MACE_TIMER_VIDEO_IN2_FRAME_COUNT_MASK << MACE_TIMER_VIDEO_IN2_FRAME_COUNT_SHIFT)
#define MACE_TIMER_VIDEO_IN2_FIELD_ID_SHIFT          0 /* established */
#define MACE_TIMER_VIDEO_IN2_FIELD_ID_MASK           0x1ull
#define MACE_TIMER_VIDEO_IN2_FIELD_ID_INPLACE (MACE_TIMER_VIDEO_IN2_FIELD_ID_MASK << MACE_TIMER_VIDEO_IN2_FIELD_ID_SHIFT)

/*
 * Video time stamp pair of the output channel. A 64-bit aligned read returns
 * UST in bits 63:32 and the field count in bits 31:0, which holds the frame
 * count in bits 31:1 and the field ID in bit 0, zero for odd and one for even
 * (established, printed page 56, table 25). UST is the 960 ns counter captured
 * at field start. The count advances at field end while a video signal is
 * active, and software can write it to reset it (established, printed page 56).
 * The timer chapter's table on printed page 148 lists UST at the pair base and
 * MSC at base plus four, which on the big-endian link (printed page 170) is
 * this layout (inferred); only the prose of section 7.2.1 names the two offsets
 * the other way round. Whether 32-bit accesses to each half reach UST or MSC,
 * and how a partial access behaves, is not published. The shipped IRIX video
 * driver reads a timestamp snapshot doubleword per channel from the timer
 * block: input channel 1 at offset 0x38, input channel 2 at 0x40 and the output
 * channel at 0x48 (constants VIN1_MSC_UST_OFF, VIN2_MSC_UST_OFF and
 * VOUT_MSC_UST_OFF: the shipped IRIX MACE header names MACE_VIN1_MSC_UST,
 * MACE_VIN2_MSC_UST and MACE_VOUT_MSC_UST for the three addresses, without the
 * prefix and with an offset suffix).
 */
/* video_out: rw64, reset unknown; published MACE 2.0 I/O ASIC specification
 * (printed pages 63, 147 and 148) and the public Linux mace_timers layout */
#define MACE_TIMER_VIDEO_OUT_OFFSET                  0x48u /* established */
#define MACE_TIMER_VIDEO_OUT_UST_SHIFT               32 /* established */
#define MACE_TIMER_VIDEO_OUT_UST_MASK                0xffffffffull
#define MACE_TIMER_VIDEO_OUT_UST_INPLACE (MACE_TIMER_VIDEO_OUT_UST_MASK << MACE_TIMER_VIDEO_OUT_UST_SHIFT)
#define MACE_TIMER_VIDEO_OUT_FRAME_COUNT_SHIFT       1 /* established */
#define MACE_TIMER_VIDEO_OUT_FRAME_COUNT_MASK        0x7fffffffull
#define MACE_TIMER_VIDEO_OUT_FRAME_COUNT_INPLACE (MACE_TIMER_VIDEO_OUT_FRAME_COUNT_MASK << MACE_TIMER_VIDEO_OUT_FRAME_COUNT_SHIFT)
#define MACE_TIMER_VIDEO_OUT_FIELD_ID_SHIFT          0 /* established */
#define MACE_TIMER_VIDEO_OUT_FIELD_ID_MASK           0x1ull
#define MACE_TIMER_VIDEO_OUT_FIELD_ID_INPLACE (MACE_TIMER_VIDEO_OUT_FIELD_ID_MASK << MACE_TIMER_VIDEO_OUT_FIELD_ID_SHIFT)

/* established */
#define MACE_TIMER_BASE                              0x1f340000u
/* established */
#define MACE_TIMER_COMPARE1_ALIAS                    0x1f350000u
/* established */
#define MACE_TIMER_COMPARE2_ALIAS                    0x1f360000u
/* established */
#define MACE_TIMER_COMPARE3_ALIAS                    0x1f370000u
#define MACE_TIMER_VIN1_MSC_UST_OFF                  0x38u /* established */
#define MACE_TIMER_VIN2_MSC_UST_OFF                  0x40u /* established */
#define MACE_TIMER_VOUT_MSC_UST_OFF                  0x48u /* established */

#endif /* MACE_TIMER_GEN_H */
