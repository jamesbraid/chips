/* generated from devices/mace_isa/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 12b5ccc9119e2bd12f5053085aad9f3a4d6830fdad557def2cb34bd702359a28 */
/* O2 MACE ISA control block: ring base, miscellaneous control, interrupt status
 * and mask, DP-RAM and parallel DMA */
#ifndef MACE_ISA_GEN_H
#define MACE_ISA_GEN_H

#include <stdint.h>


/*
 * Bit 0 asserts the external serial and parallel controller reset; it resets to
 * one and writing zero releases it (established, printed page 123). That reset
 * drives the RstISA pin in the ISA pin group, not a PCI pin (established,
 * printed page 185). Bits 31:15 hold the 32 KiB-aligned base of the peripheral
 * DMA rings (established, printed page 123). Bits 14:1 are reserved, read-only
 * and read as zeros, and the base field resets to zero (established, printed
 * page 123, table 53). The shipped IRIX PS/2 attach routine nonetheless tests
 * bit 4 as a revision flag: questions/mace-register-conflicts.md.
 */
/* ringbase: rw64, reset 0x1; census: 9 sites, 6 routines */
#define MACE_ISA_RINGBASE_OFFSET                     0x0u /* established */
#define MACE_ISA_RINGBASE_DMA_RING_BASE_SHIFT        15 /* established */
#define MACE_ISA_RINGBASE_DMA_RING_BASE_MASK         0x1ffffull
#define MACE_ISA_RINGBASE_DMA_RING_BASE_INPLACE (MACE_ISA_RINGBASE_DMA_RING_BASE_MASK << MACE_ISA_RINGBASE_DMA_RING_BASE_SHIFT)
#define MACE_ISA_RINGBASE_EXT_RESET_SHIFT            0 /* established */
#define MACE_ISA_RINGBASE_EXT_RESET_MASK             0x1ull
#define MACE_ISA_RINGBASE_EXT_RESET_INPLACE (MACE_ISA_RINGBASE_EXT_RESET_MASK << MACE_ISA_RINGBASE_EXT_RESET_SHIFT)

/*
 * Flash-ROM, Number-In-a-Can line, LED, DP-RAM and test control. Bits 8:0 are
 * defined and the rest read zero (established, printed page 122). Reset is
 * 0x20: only the green LED disable bit is set (established, printed page 124).
 * Like the other registers in the block it is 64-bit aligned and read or
 * written by 64-bit programmed I/O. The specification does not say what a
 * narrower access does (unknown, printed page 122).
 */
/* misc: rw64, reset 0x20; census: 30 sites, 14 routines */
#define MACE_ISA_MISC_OFFSET                         0x8u /* established */
#define MACE_ISA_MISC_SA20_ENABLE_SHIFT              8 /* established */
#define MACE_ISA_MISC_SA20_ENABLE_MASK               0x1ull
#define MACE_ISA_MISC_SA20_ENABLE_INPLACE (MACE_ISA_MISC_SA20_ENABLE_MASK << MACE_ISA_MISC_SA20_ENABLE_SHIFT)
#define MACE_ISA_MISC_TEST_UST_TIMER_SHIFT           7 /* established */
#define MACE_ISA_MISC_TEST_UST_TIMER_MASK            0x1ull
#define MACE_ISA_MISC_TEST_UST_TIMER_INPLACE (MACE_ISA_MISC_TEST_UST_TIMER_MASK << MACE_ISA_MISC_TEST_UST_TIMER_SHIFT)
#define MACE_ISA_MISC_DP_RAM_ENABLE_SHIFT            6 /* established */
#define MACE_ISA_MISC_DP_RAM_ENABLE_MASK             0x1ull
#define MACE_ISA_MISC_DP_RAM_ENABLE_INPLACE (MACE_ISA_MISC_DP_RAM_ENABLE_MASK << MACE_ISA_MISC_DP_RAM_ENABLE_SHIFT)
#define MACE_ISA_MISC_LED_GREEN_SHIFT                5 /* established */
#define MACE_ISA_MISC_LED_GREEN_MASK                 0x1ull
#define MACE_ISA_MISC_LED_GREEN_INPLACE (MACE_ISA_MISC_LED_GREEN_MASK << MACE_ISA_MISC_LED_GREEN_SHIFT)
#define MACE_ISA_MISC_LED_RED_SHIFT                  4 /* established */
#define MACE_ISA_MISC_LED_RED_MASK                   0x1ull
#define MACE_ISA_MISC_LED_RED_INPLACE (MACE_ISA_MISC_LED_RED_MASK << MACE_ISA_MISC_LED_RED_SHIFT)
#define MACE_ISA_MISC_NIC_DATA_SHIFT                 3 /* established */
#define MACE_ISA_MISC_NIC_DATA_MASK                  0x1ull
#define MACE_ISA_MISC_NIC_DATA_INPLACE (MACE_ISA_MISC_NIC_DATA_MASK << MACE_ISA_MISC_NIC_DATA_SHIFT)
#define MACE_ISA_MISC_NIC_DEASSERT_SHIFT             2 /* established */
#define MACE_ISA_MISC_NIC_DEASSERT_MASK              0x1ull
#define MACE_ISA_MISC_NIC_DEASSERT_INPLACE (MACE_ISA_MISC_NIC_DEASSERT_MASK << MACE_ISA_MISC_NIC_DEASSERT_SHIFT)
#define MACE_ISA_MISC_PWD_CLEAR_SHIFT                1 /* established */
#define MACE_ISA_MISC_PWD_CLEAR_MASK                 0x1ull
#define MACE_ISA_MISC_PWD_CLEAR_INPLACE (MACE_ISA_MISC_PWD_CLEAR_MASK << MACE_ISA_MISC_PWD_CLEAR_SHIFT)
#define MACE_ISA_MISC_FLASH_WE_SHIFT                 0 /* established */
#define MACE_ISA_MISC_FLASH_WE_MASK                  0x1ull
#define MACE_ISA_MISC_FLASH_WE_INPLACE (MACE_ISA_MISC_FLASH_WE_MASK << MACE_ISA_MISC_FLASH_WE_SHIFT)

/*
 * Level sources summed into CRIME interrupt groups. Bits 16, 22 and 28 are
 * read/write for external parallel and serial-DMA edge requests; the other
 * listed sources are read-only (established, printed page 125). Timer compares
 * 0, 1 and 2 are bits 13, 14 and 15, the RTC is bit 8, serial device A is bit
 * 20 and serial device B is bit 26 (established, printed page 125). Status bits
 * 0 to 7 OR into CRIME bit 6, bits 8 to 15 into CRIME bit 5 and bits 16 to 31
 * into CRIME bit 4. A group signals CRIME whenever its level changes
 * (established, printed page 179).
 */
/* int_status: rw64, reset unknown; census: 9 sites, 7 routines */
#define MACE_ISA_INT_STATUS_OFFSET                   0x10u /* established */
#define MACE_ISA_INT_STATUS_SERIAL_B_RX_OVERRUN_SHIFT 31 /* established */
#define MACE_ISA_INT_STATUS_SERIAL_B_RX_OVERRUN_MASK 0x1ull
#define MACE_ISA_INT_STATUS_SERIAL_B_RX_OVERRUN_INPLACE (MACE_ISA_INT_STATUS_SERIAL_B_RX_OVERRUN_MASK << MACE_ISA_INT_STATUS_SERIAL_B_RX_OVERRUN_SHIFT)
#define MACE_ISA_INT_STATUS_SERIAL_B_RX_THRESHOLD_SHIFT 30 /* established */
#define MACE_ISA_INT_STATUS_SERIAL_B_RX_THRESHOLD_MASK 0x1ull
#define MACE_ISA_INT_STATUS_SERIAL_B_RX_THRESHOLD_INPLACE (MACE_ISA_INT_STATUS_SERIAL_B_RX_THRESHOLD_MASK << MACE_ISA_INT_STATUS_SERIAL_B_RX_THRESHOLD_SHIFT)
#define MACE_ISA_INT_STATUS_SERIAL_B_TX_ERROR_SHIFT  29 /* established */
#define MACE_ISA_INT_STATUS_SERIAL_B_TX_ERROR_MASK   0x1ull
#define MACE_ISA_INT_STATUS_SERIAL_B_TX_ERROR_INPLACE (MACE_ISA_INT_STATUS_SERIAL_B_TX_ERROR_MASK << MACE_ISA_INT_STATUS_SERIAL_B_TX_ERROR_SHIFT)
#define MACE_ISA_INT_STATUS_SERIAL_B_TX_PAIR_SHIFT   28 /* established */
#define MACE_ISA_INT_STATUS_SERIAL_B_TX_PAIR_MASK    0x1ull
#define MACE_ISA_INT_STATUS_SERIAL_B_TX_PAIR_INPLACE (MACE_ISA_INT_STATUS_SERIAL_B_TX_PAIR_MASK << MACE_ISA_INT_STATUS_SERIAL_B_TX_PAIR_SHIFT)
#define MACE_ISA_INT_STATUS_SERIAL_B_TX_THRESHOLD_SHIFT 27 /* established */
#define MACE_ISA_INT_STATUS_SERIAL_B_TX_THRESHOLD_MASK 0x1ull
#define MACE_ISA_INT_STATUS_SERIAL_B_TX_THRESHOLD_INPLACE (MACE_ISA_INT_STATUS_SERIAL_B_TX_THRESHOLD_MASK << MACE_ISA_INT_STATUS_SERIAL_B_TX_THRESHOLD_SHIFT)
#define MACE_ISA_INT_STATUS_SERIAL_B_SHIFT           26 /* established */
#define MACE_ISA_INT_STATUS_SERIAL_B_MASK            0x1ull
#define MACE_ISA_INT_STATUS_SERIAL_B_INPLACE (MACE_ISA_INT_STATUS_SERIAL_B_MASK << MACE_ISA_INT_STATUS_SERIAL_B_SHIFT)
#define MACE_ISA_INT_STATUS_SERIAL_A_RX_OVERRUN_SHIFT 25 /* established */
#define MACE_ISA_INT_STATUS_SERIAL_A_RX_OVERRUN_MASK 0x1ull
#define MACE_ISA_INT_STATUS_SERIAL_A_RX_OVERRUN_INPLACE (MACE_ISA_INT_STATUS_SERIAL_A_RX_OVERRUN_MASK << MACE_ISA_INT_STATUS_SERIAL_A_RX_OVERRUN_SHIFT)
#define MACE_ISA_INT_STATUS_SERIAL_A_RX_THRESHOLD_SHIFT 24 /* established */
#define MACE_ISA_INT_STATUS_SERIAL_A_RX_THRESHOLD_MASK 0x1ull
#define MACE_ISA_INT_STATUS_SERIAL_A_RX_THRESHOLD_INPLACE (MACE_ISA_INT_STATUS_SERIAL_A_RX_THRESHOLD_MASK << MACE_ISA_INT_STATUS_SERIAL_A_RX_THRESHOLD_SHIFT)
#define MACE_ISA_INT_STATUS_SERIAL_A_TX_ERROR_SHIFT  23 /* established */
#define MACE_ISA_INT_STATUS_SERIAL_A_TX_ERROR_MASK   0x1ull
#define MACE_ISA_INT_STATUS_SERIAL_A_TX_ERROR_INPLACE (MACE_ISA_INT_STATUS_SERIAL_A_TX_ERROR_MASK << MACE_ISA_INT_STATUS_SERIAL_A_TX_ERROR_SHIFT)
#define MACE_ISA_INT_STATUS_SERIAL_A_TX_PAIR_SHIFT   22 /* established */
#define MACE_ISA_INT_STATUS_SERIAL_A_TX_PAIR_MASK    0x1ull
#define MACE_ISA_INT_STATUS_SERIAL_A_TX_PAIR_INPLACE (MACE_ISA_INT_STATUS_SERIAL_A_TX_PAIR_MASK << MACE_ISA_INT_STATUS_SERIAL_A_TX_PAIR_SHIFT)
#define MACE_ISA_INT_STATUS_SERIAL_A_TX_THRESHOLD_SHIFT 21 /* established */
#define MACE_ISA_INT_STATUS_SERIAL_A_TX_THRESHOLD_MASK 0x1ull
#define MACE_ISA_INT_STATUS_SERIAL_A_TX_THRESHOLD_INPLACE (MACE_ISA_INT_STATUS_SERIAL_A_TX_THRESHOLD_MASK << MACE_ISA_INT_STATUS_SERIAL_A_TX_THRESHOLD_SHIFT)
#define MACE_ISA_INT_STATUS_SERIAL_A_SHIFT           20 /* established */
#define MACE_ISA_INT_STATUS_SERIAL_A_MASK            0x1ull
#define MACE_ISA_INT_STATUS_SERIAL_A_INPLACE (MACE_ISA_INT_STATUS_SERIAL_A_MASK << MACE_ISA_INT_STATUS_SERIAL_A_SHIFT)
#define MACE_ISA_INT_STATUS_PARALLEL_DMA_ERROR_SHIFT 19 /* established */
#define MACE_ISA_INT_STATUS_PARALLEL_DMA_ERROR_MASK  0x1ull
#define MACE_ISA_INT_STATUS_PARALLEL_DMA_ERROR_INPLACE (MACE_ISA_INT_STATUS_PARALLEL_DMA_ERROR_MASK << MACE_ISA_INT_STATUS_PARALLEL_DMA_ERROR_SHIFT)
#define MACE_ISA_INT_STATUS_PARALLEL_DMA_B_DONE_SHIFT 18 /* established */
#define MACE_ISA_INT_STATUS_PARALLEL_DMA_B_DONE_MASK 0x1ull
#define MACE_ISA_INT_STATUS_PARALLEL_DMA_B_DONE_INPLACE (MACE_ISA_INT_STATUS_PARALLEL_DMA_B_DONE_MASK << MACE_ISA_INT_STATUS_PARALLEL_DMA_B_DONE_SHIFT)
#define MACE_ISA_INT_STATUS_PARALLEL_DMA_A_DONE_SHIFT 17 /* established */
#define MACE_ISA_INT_STATUS_PARALLEL_DMA_A_DONE_MASK 0x1ull
#define MACE_ISA_INT_STATUS_PARALLEL_DMA_A_DONE_INPLACE (MACE_ISA_INT_STATUS_PARALLEL_DMA_A_DONE_MASK << MACE_ISA_INT_STATUS_PARALLEL_DMA_A_DONE_SHIFT)
#define MACE_ISA_INT_STATUS_PARALLEL_IRQ_SHIFT       16 /* established */
#define MACE_ISA_INT_STATUS_PARALLEL_IRQ_MASK        0x1ull
#define MACE_ISA_INT_STATUS_PARALLEL_IRQ_INPLACE (MACE_ISA_INT_STATUS_PARALLEL_IRQ_MASK << MACE_ISA_INT_STATUS_PARALLEL_IRQ_SHIFT)
#define MACE_ISA_INT_STATUS_TIMER_COMPARE2_SHIFT     15 /* established */
#define MACE_ISA_INT_STATUS_TIMER_COMPARE2_MASK      0x1ull
#define MACE_ISA_INT_STATUS_TIMER_COMPARE2_INPLACE (MACE_ISA_INT_STATUS_TIMER_COMPARE2_MASK << MACE_ISA_INT_STATUS_TIMER_COMPARE2_SHIFT)
#define MACE_ISA_INT_STATUS_TIMER_COMPARE1_SHIFT     14 /* established */
#define MACE_ISA_INT_STATUS_TIMER_COMPARE1_MASK      0x1ull
#define MACE_ISA_INT_STATUS_TIMER_COMPARE1_INPLACE (MACE_ISA_INT_STATUS_TIMER_COMPARE1_MASK << MACE_ISA_INT_STATUS_TIMER_COMPARE1_SHIFT)
#define MACE_ISA_INT_STATUS_TIMER_COMPARE0_SHIFT     13 /* established */
#define MACE_ISA_INT_STATUS_TIMER_COMPARE0_MASK      0x1ull
#define MACE_ISA_INT_STATUS_TIMER_COMPARE0_INPLACE (MACE_ISA_INT_STATUS_TIMER_COMPARE0_MASK << MACE_ISA_INT_STATUS_TIMER_COMPARE0_SHIFT)
#define MACE_ISA_INT_STATUS_PS2_MOUSE_POLL_SHIFT     12 /* established */
#define MACE_ISA_INT_STATUS_PS2_MOUSE_POLL_MASK      0x1ull
#define MACE_ISA_INT_STATUS_PS2_MOUSE_POLL_INPLACE (MACE_ISA_INT_STATUS_PS2_MOUSE_POLL_MASK << MACE_ISA_INT_STATUS_PS2_MOUSE_POLL_SHIFT)
#define MACE_ISA_INT_STATUS_PS2_MOUSE_IRQ_SHIFT      11 /* established */
#define MACE_ISA_INT_STATUS_PS2_MOUSE_IRQ_MASK       0x1ull
#define MACE_ISA_INT_STATUS_PS2_MOUSE_IRQ_INPLACE (MACE_ISA_INT_STATUS_PS2_MOUSE_IRQ_MASK << MACE_ISA_INT_STATUS_PS2_MOUSE_IRQ_SHIFT)
#define MACE_ISA_INT_STATUS_PS2_KBD_POLL_SHIFT       10 /* established */
#define MACE_ISA_INT_STATUS_PS2_KBD_POLL_MASK        0x1ull
#define MACE_ISA_INT_STATUS_PS2_KBD_POLL_INPLACE (MACE_ISA_INT_STATUS_PS2_KBD_POLL_MASK << MACE_ISA_INT_STATUS_PS2_KBD_POLL_SHIFT)
#define MACE_ISA_INT_STATUS_PS2_KBD_IRQ_SHIFT        9 /* established */
#define MACE_ISA_INT_STATUS_PS2_KBD_IRQ_MASK         0x1ull
#define MACE_ISA_INT_STATUS_PS2_KBD_IRQ_INPLACE (MACE_ISA_INT_STATUS_PS2_KBD_IRQ_MASK << MACE_ISA_INT_STATUS_PS2_KBD_IRQ_SHIFT)
#define MACE_ISA_INT_STATUS_RTC_SHIFT                8 /* established */
#define MACE_ISA_INT_STATUS_RTC_MASK                 0x1ull
#define MACE_ISA_INT_STATUS_RTC_INPLACE (MACE_ISA_INT_STATUS_RTC_MASK << MACE_ISA_INT_STATUS_RTC_SHIFT)
#define MACE_ISA_INT_STATUS_AUDIO_PLAYBACK2_ERROR_SHIFT 7 /* established */
#define MACE_ISA_INT_STATUS_AUDIO_PLAYBACK2_ERROR_MASK 0x1ull
#define MACE_ISA_INT_STATUS_AUDIO_PLAYBACK2_ERROR_INPLACE (MACE_ISA_INT_STATUS_AUDIO_PLAYBACK2_ERROR_MASK << MACE_ISA_INT_STATUS_AUDIO_PLAYBACK2_ERROR_SHIFT)
#define MACE_ISA_INT_STATUS_AUDIO_PLAYBACK2_THRESHOLD_SHIFT 6 /* established */
#define MACE_ISA_INT_STATUS_AUDIO_PLAYBACK2_THRESHOLD_MASK 0x1ull
#define MACE_ISA_INT_STATUS_AUDIO_PLAYBACK2_THRESHOLD_INPLACE (MACE_ISA_INT_STATUS_AUDIO_PLAYBACK2_THRESHOLD_MASK << MACE_ISA_INT_STATUS_AUDIO_PLAYBACK2_THRESHOLD_SHIFT)
#define MACE_ISA_INT_STATUS_AUDIO_PLAYBACK1_ERROR_SHIFT 5 /* established */
#define MACE_ISA_INT_STATUS_AUDIO_PLAYBACK1_ERROR_MASK 0x1ull
#define MACE_ISA_INT_STATUS_AUDIO_PLAYBACK1_ERROR_INPLACE (MACE_ISA_INT_STATUS_AUDIO_PLAYBACK1_ERROR_MASK << MACE_ISA_INT_STATUS_AUDIO_PLAYBACK1_ERROR_SHIFT)
#define MACE_ISA_INT_STATUS_AUDIO_PLAYBACK1_THRESHOLD_SHIFT 4 /* established */
#define MACE_ISA_INT_STATUS_AUDIO_PLAYBACK1_THRESHOLD_MASK 0x1ull
#define MACE_ISA_INT_STATUS_AUDIO_PLAYBACK1_THRESHOLD_INPLACE (MACE_ISA_INT_STATUS_AUDIO_PLAYBACK1_THRESHOLD_MASK << MACE_ISA_INT_STATUS_AUDIO_PLAYBACK1_THRESHOLD_SHIFT)
#define MACE_ISA_INT_STATUS_AUDIO_CAPTURE_OVERFLOW_SHIFT 3 /* established */
#define MACE_ISA_INT_STATUS_AUDIO_CAPTURE_OVERFLOW_MASK 0x1ull
#define MACE_ISA_INT_STATUS_AUDIO_CAPTURE_OVERFLOW_INPLACE (MACE_ISA_INT_STATUS_AUDIO_CAPTURE_OVERFLOW_MASK << MACE_ISA_INT_STATUS_AUDIO_CAPTURE_OVERFLOW_SHIFT)
#define MACE_ISA_INT_STATUS_AUDIO_CAPTURE_THRESHOLD_SHIFT 2 /* established */
#define MACE_ISA_INT_STATUS_AUDIO_CAPTURE_THRESHOLD_MASK 0x1ull
#define MACE_ISA_INT_STATUS_AUDIO_CAPTURE_THRESHOLD_INPLACE (MACE_ISA_INT_STATUS_AUDIO_CAPTURE_THRESHOLD_MASK << MACE_ISA_INT_STATUS_AUDIO_CAPTURE_THRESHOLD_SHIFT)
#define MACE_ISA_INT_STATUS_AUDIO_VOLUME_SHIFT       1 /* established */
#define MACE_ISA_INT_STATUS_AUDIO_VOLUME_MASK        0x1ull
#define MACE_ISA_INT_STATUS_AUDIO_VOLUME_INPLACE (MACE_ISA_INT_STATUS_AUDIO_VOLUME_MASK << MACE_ISA_INT_STATUS_AUDIO_VOLUME_SHIFT)
#define MACE_ISA_INT_STATUS_AUDIO_CODEC_MASK_SHIFT   0 /* established */
#define MACE_ISA_INT_STATUS_AUDIO_CODEC_MASK_MASK    0x1ull
#define MACE_ISA_INT_STATUS_AUDIO_CODEC_MASK_INPLACE (MACE_ISA_INT_STATUS_AUDIO_CODEC_MASK_MASK << MACE_ISA_INT_STATUS_AUDIO_CODEC_MASK_SHIFT)

/*
 * Gates delivery of the status bits. Page 147 has the timer condition cleared
 * by writing its compare register and the mask handled separately, so a mask
 * bit is read as not clearing the condition behind a status bit (inferred; the
 * specification does not state it). Reset value not stated.
 */
/* int_mask: rw64, reset unknown; census: 24 sites, 12 routines */
#define MACE_ISA_INT_MASK_OFFSET                     0x18u /* established */

/*
 * DP-RAM, programmed I/O access. The specification's register map gives the
 * range 0x312000 to 0x313ff8 (printed page 122, table 52), 1024 doublewords.
 * Writes need the DP-RAM enable bit of misc (established for the range and the
 * enable, printed page 124). What the memory holds after reset is not stated
 * (unknown). No PROM or IRIX code that reads or writes it was found (inferred).
 */
/* dp_ram: rw64, reset unknown; published MACE 2.0 I/O ASIC specification
 * (printed pages 121 to 135, 147, 167, 170, 179 and 181), public Linux O2
 * interrupt code, and OpenBSD and NetBSD O2 MACE drivers */
#define MACE_ISA_DP_RAM_OFFSET                       0x2000u /* established */
#define MACE_ISA_DP_RAM_COUNT                        1024
#define MACE_ISA_DP_RAM_STRIDE                       8

/*
 * Parallel DMA buffer context A. The hardware consumes it and sets the matching
 * valid bit in par_cntl_stat (established, printed page 132, table 65). The
 * reset value is printed as unknown (X). The length field holds the byte count
 * minus one and a buffer must not cross a 4 KiB page boundary. Output buffers
 * may start on any byte, input buffers must be 64-byte aligned (printed page
 * 132). The standalone diagnostic walks single bits through bit 63, bits 43 to
 * 32 and bits 31 to 0 of both context registers and expects each to read back
 * (established, diagnostic binary).
 */
/* par_context_a: rw64, reset unknown; published MACE 2.0 I/O ASIC specification
 * (printed pages 121 to 135, 147, 167, 170, 179 and 181), public Linux O2
 * interrupt code, and OpenBSD and NetBSD O2 MACE drivers */
#define MACE_ISA_PAR_CONTEXT_A_OFFSET                0x4000u /* established */
#define MACE_ISA_PAR_CONTEXT_A_LAST_SHIFT            63 /* established */
#define MACE_ISA_PAR_CONTEXT_A_LAST_MASK             0x1ull
#define MACE_ISA_PAR_CONTEXT_A_LAST_INPLACE (MACE_ISA_PAR_CONTEXT_A_LAST_MASK << MACE_ISA_PAR_CONTEXT_A_LAST_SHIFT)
#define MACE_ISA_PAR_CONTEXT_A_LENGTH_SHIFT          32 /* established */
#define MACE_ISA_PAR_CONTEXT_A_LENGTH_MASK           0xfffull
#define MACE_ISA_PAR_CONTEXT_A_LENGTH_INPLACE (MACE_ISA_PAR_CONTEXT_A_LENGTH_MASK << MACE_ISA_PAR_CONTEXT_A_LENGTH_SHIFT)
#define MACE_ISA_PAR_CONTEXT_A_BASE_ADDRESS_SHIFT    0 /* established */
#define MACE_ISA_PAR_CONTEXT_A_BASE_ADDRESS_MASK     0xffffffffull
#define MACE_ISA_PAR_CONTEXT_A_BASE_ADDRESS_INPLACE (MACE_ISA_PAR_CONTEXT_A_BASE_ADDRESS_MASK << MACE_ISA_PAR_CONTEXT_A_BASE_ADDRESS_SHIFT)

/*
 * Parallel DMA buffer context B, same layout as context A (established, printed
 * page 132, table 65). The reset value is printed as unknown (X).
 */
/* par_context_b: rw64, reset unknown; published MACE 2.0 I/O ASIC specification
 * (printed pages 121 to 135, 147, 167, 170, 179 and 181), public Linux O2
 * interrupt code, and OpenBSD and NetBSD O2 MACE drivers */
#define MACE_ISA_PAR_CONTEXT_B_OFFSET                0x4008u /* established */
#define MACE_ISA_PAR_CONTEXT_B_LAST_SHIFT            63 /* established */
#define MACE_ISA_PAR_CONTEXT_B_LAST_MASK             0x1ull
#define MACE_ISA_PAR_CONTEXT_B_LAST_INPLACE (MACE_ISA_PAR_CONTEXT_B_LAST_MASK << MACE_ISA_PAR_CONTEXT_B_LAST_SHIFT)
#define MACE_ISA_PAR_CONTEXT_B_LENGTH_SHIFT          32 /* established */
#define MACE_ISA_PAR_CONTEXT_B_LENGTH_MASK           0xfffull
#define MACE_ISA_PAR_CONTEXT_B_LENGTH_INPLACE (MACE_ISA_PAR_CONTEXT_B_LENGTH_MASK << MACE_ISA_PAR_CONTEXT_B_LENGTH_SHIFT)
#define MACE_ISA_PAR_CONTEXT_B_BASE_ADDRESS_SHIFT    0 /* established */
#define MACE_ISA_PAR_CONTEXT_B_BASE_ADDRESS_MASK     0xffffffffull
#define MACE_ISA_PAR_CONTEXT_B_BASE_ADDRESS_INPLACE (MACE_ISA_PAR_CONTEXT_B_BASE_ADDRESS_MASK << MACE_ISA_PAR_CONTEXT_B_BASE_ADDRESS_SHIFT)

/*
 * Parallel DMA control and status, bits 4:0. Only the reset bit is set after
 * reset, so the channel starts held in reset (established, printed page 132,
 * table 66). Bits 4 and 3 are read-only.
 */
/* par_cntl_stat: rw64, reset 0x4; census: 23 sites, 6 routines */
#define MACE_ISA_PAR_CNTL_STAT_OFFSET                0x4010u /* established */
#define MACE_ISA_PAR_CNTL_STAT_CONTEXT_A_VALID_SHIFT 4 /* established */
#define MACE_ISA_PAR_CNTL_STAT_CONTEXT_A_VALID_MASK  0x1ull
#define MACE_ISA_PAR_CNTL_STAT_CONTEXT_A_VALID_INPLACE (MACE_ISA_PAR_CNTL_STAT_CONTEXT_A_VALID_MASK << MACE_ISA_PAR_CNTL_STAT_CONTEXT_A_VALID_SHIFT)
#define MACE_ISA_PAR_CNTL_STAT_CONTEXT_B_VALID_SHIFT 3 /* established */
#define MACE_ISA_PAR_CNTL_STAT_CONTEXT_B_VALID_MASK  0x1ull
#define MACE_ISA_PAR_CNTL_STAT_CONTEXT_B_VALID_INPLACE (MACE_ISA_PAR_CNTL_STAT_CONTEXT_B_VALID_MASK << MACE_ISA_PAR_CNTL_STAT_CONTEXT_B_VALID_SHIFT)
#define MACE_ISA_PAR_CNTL_STAT_RESET_SHIFT           2 /* established */
#define MACE_ISA_PAR_CNTL_STAT_RESET_MASK            0x1ull
#define MACE_ISA_PAR_CNTL_STAT_RESET_INPLACE (MACE_ISA_PAR_CNTL_STAT_RESET_MASK << MACE_ISA_PAR_CNTL_STAT_RESET_SHIFT)
#define MACE_ISA_PAR_CNTL_STAT_DMA_ENABLE_SHIFT      1 /* established */
#define MACE_ISA_PAR_CNTL_STAT_DMA_ENABLE_MASK       0x1ull
#define MACE_ISA_PAR_CNTL_STAT_DMA_ENABLE_INPLACE (MACE_ISA_PAR_CNTL_STAT_DMA_ENABLE_MASK << MACE_ISA_PAR_CNTL_STAT_DMA_ENABLE_SHIFT)
#define MACE_ISA_PAR_CNTL_STAT_DIRECTION_SHIFT       0 /* established */
#define MACE_ISA_PAR_CNTL_STAT_DIRECTION_MASK        0x1ull
#define MACE_ISA_PAR_CNTL_STAT_DIRECTION_INPLACE (MACE_ISA_PAR_CNTL_STAT_DIRECTION_MASK << MACE_ISA_PAR_CNTL_STAT_DIRECTION_SHIFT)

/*
 * Parallel DMA diagnostic, bits 13:0, read-only (established, printed page 132,
 * table 67).
 */
/* par_diagnostic: r64, reset 0x0; census: 5 sites, 2 routines */
#define MACE_ISA_PAR_DIAGNOSTIC_OFFSET               0x4018u /* established */
#define MACE_ISA_PAR_DIAGNOSTIC_COUNTER_SHIFT        2 /* established */
#define MACE_ISA_PAR_DIAGNOSTIC_COUNTER_MASK         0xfffull
#define MACE_ISA_PAR_DIAGNOSTIC_COUNTER_INPLACE (MACE_ISA_PAR_DIAGNOSTIC_COUNTER_MASK << MACE_ISA_PAR_DIAGNOSTIC_COUNTER_SHIFT)
#define MACE_ISA_PAR_DIAGNOSTIC_CONTEXT_ACTIVE_SHIFT 1 /* established */
#define MACE_ISA_PAR_DIAGNOSTIC_CONTEXT_ACTIVE_MASK  0x1ull
#define MACE_ISA_PAR_DIAGNOSTIC_CONTEXT_ACTIVE_INPLACE (MACE_ISA_PAR_DIAGNOSTIC_CONTEXT_ACTIVE_MASK << MACE_ISA_PAR_DIAGNOSTIC_CONTEXT_ACTIVE_SHIFT)
#define MACE_ISA_PAR_DIAGNOSTIC_CONTEXT_IN_USE_SHIFT 0 /* established */
#define MACE_ISA_PAR_DIAGNOSTIC_CONTEXT_IN_USE_MASK  0x1ull
#define MACE_ISA_PAR_DIAGNOSTIC_CONTEXT_IN_USE_INPLACE (MACE_ISA_PAR_DIAGNOSTIC_CONTEXT_IN_USE_MASK << MACE_ISA_PAR_DIAGNOSTIC_CONTEXT_IN_USE_SHIFT)

/* established */
#define MACE_ISA_BASE                                0x1f310000u

#endif /* MACE_ISA_GEN_H */
