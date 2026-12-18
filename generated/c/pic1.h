/* generated from devices/pic1/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 bf91b0063612355b1e21a171faaf335480757f2cb84aa7142451ebfff1505bd7 */
/* PIC1 processor interface controller (R3000 Indigo and Personal IRIS 4D/3x) */
#ifndef PIC1_GEN_H
#define PIC1_GEN_H

#include <stdint.h>


/*
 * Board control word. Software changes single bits by read-modify-write and
 * follows every store with a dummy read of this register (the PROM, kernel and
 * diagnostics all do), which a model may take as a write-buffer flush. The
 * PROM's first store is the whole word 0x0c00. Meanings are the shipped
 * header's comments, which the code agrees with where it uses a bit; the fields
 * say what only the header or NetBSD supplies. Reset value unknown: the first
 * PROM store is a whole-word write and no read precedes it. A qtest can
 * discriminate: write 0x0c00 then read back, set and clear bit 10, and the bit
 * 15 low-then-high pulse.
 */
/* cpuctrl: rw32, reset unknown */
#define PIC1_CPUCTRL_OFFSET                          0x0u /* established */
#define PIC1_CPUCTRL_GFX_RESET_N_SHIFT               15 /* established */
#define PIC1_CPUCTRL_GFX_RESET_N_MASK                0x1u
#define PIC1_CPUCTRL_GFX_RESET_N_INPLACE (PIC1_CPUCTRL_GFX_RESET_N_MASK << PIC1_CPUCTRL_GFX_RESET_N_SHIFT)
#define PIC1_CPUCTRL_WDOG_SHIFT                      14 /* established */
#define PIC1_CPUCTRL_WDOG_MASK                       0x1u
#define PIC1_CPUCTRL_WDOG_INPLACE (PIC1_CPUCTRL_WDOG_MASK << PIC1_CPUCTRL_WDOG_SHIFT)
#define PIC1_CPUCTRL_WPR_SHIFT                       13 /* established */
#define PIC1_CPUCTRL_WPR_MASK                        0x1u
#define PIC1_CPUCTRL_WPR_INPLACE (PIC1_CPUCTRL_WPR_MASK << PIC1_CPUCTRL_WPR_SHIFT)
#define PIC1_CPUCTRL_VMEARB_SHIFT                    12 /* established */
#define PIC1_CPUCTRL_VMEARB_MASK                     0x1u
#define PIC1_CPUCTRL_VMEARB_INPLACE (PIC1_CPUCTRL_VMEARB_MASK << PIC1_CPUCTRL_VMEARB_SHIFT)
#define PIC1_CPUCTRL_SLAVE_SHIFT                     11 /* established */
#define PIC1_CPUCTRL_SLAVE_MASK                      0x1u
#define PIC1_CPUCTRL_SLAVE_INPLACE (PIC1_CPUCTRL_SLAVE_MASK << PIC1_CPUCTRL_SLAVE_SHIFT)
#define PIC1_CPUCTRL_MPR_SHIFT                       10 /* established */
#define PIC1_CPUCTRL_MPR_MASK                        0x1u
#define PIC1_CPUCTRL_MPR_INPLACE (PIC1_CPUCTRL_MPR_MASK << PIC1_CPUCTRL_MPR_SHIFT)
#define PIC1_CPUCTRL_SYSRESET_SHIFT                  9 /* established */
#define PIC1_CPUCTRL_SYSRESET_MASK                   0x1u
#define PIC1_CPUCTRL_SYSRESET_INPLACE (PIC1_CPUCTRL_SYSRESET_MASK << PIC1_CPUCTRL_SYSRESET_SHIFT)
#define PIC1_CPUCTRL_GR2_MODE_SHIFT                  8 /* established */
#define PIC1_CPUCTRL_GR2_MODE_MASK                   0x1u
#define PIC1_CPUCTRL_GR2_MODE_INPLACE (PIC1_CPUCTRL_GR2_MODE_MASK << PIC1_CPUCTRL_GR2_MODE_SHIFT)
#define PIC1_CPUCTRL_FAST_REFRESH_OLD_SHIFT          7 /* established */
#define PIC1_CPUCTRL_FAST_REFRESH_OLD_MASK           0x1u
#define PIC1_CPUCTRL_FAST_REFRESH_OLD_INPLACE (PIC1_CPUCTRL_FAST_REFRESH_OLD_MASK << PIC1_CPUCTRL_FAST_REFRESH_OLD_SHIFT)
#define PIC1_CPUCTRL_FAST_REFRESH_SHIFT              6 /* established */
#define PIC1_CPUCTRL_FAST_REFRESH_MASK               0x1u
#define PIC1_CPUCTRL_FAST_REFRESH_INPLACE (PIC1_CPUCTRL_FAST_REFRESH_MASK << PIC1_CPUCTRL_FAST_REFRESH_SHIFT)
#define PIC1_CPUCTRL_GDMA_SYNC_SHIFT                 5 /* established */
#define PIC1_CPUCTRL_GDMA_SYNC_MASK                  0x1u
#define PIC1_CPUCTRL_GDMA_SYNC_INPLACE (PIC1_CPUCTRL_GDMA_SYNC_MASK << PIC1_CPUCTRL_GDMA_SYNC_SHIFT)
#define PIC1_CPUCTRL_GDMA_INTR_SHIFT                 4 /* established */
#define PIC1_CPUCTRL_GDMA_INTR_MASK                  0x1u
#define PIC1_CPUCTRL_GDMA_INTR_INPLACE (PIC1_CPUCTRL_GDMA_INTR_MASK << PIC1_CPUCTRL_GDMA_INTR_SHIFT)
#define PIC1_CPUCTRL_IBREFILL_SHIFT                  3 /* established */
#define PIC1_CPUCTRL_IBREFILL_MASK                   0x1u
#define PIC1_CPUCTRL_IBREFILL_INPLACE (PIC1_CPUCTRL_IBREFILL_MASK << PIC1_CPUCTRL_IBREFILL_SHIFT)
#define PIC1_CPUCTRL_DBREFILL_SHIFT                  2 /* established */
#define PIC1_CPUCTRL_DBREFILL_MASK                   0x1u
#define PIC1_CPUCTRL_DBREFILL_INPLACE (PIC1_CPUCTRL_DBREFILL_MASK << PIC1_CPUCTRL_DBREFILL_SHIFT)
#define PIC1_CPUCTRL_BIGENDIAN_SHIFT                 1 /* established */
#define PIC1_CPUCTRL_BIGENDIAN_MASK                  0x1u
#define PIC1_CPUCTRL_BIGENDIAN_INPLACE (PIC1_CPUCTRL_BIGENDIAN_MASK << PIC1_CPUCTRL_BIGENDIAN_SHIFT)
#define PIC1_CPUCTRL_REFRESH_SHIFT                   0 /* established */
#define PIC1_CPUCTRL_REFRESH_MASK                    0x1u
#define PIC1_CPUCTRL_REFRESH_INPLACE (PIC1_CPUCTRL_REFRESH_MASK << PIC1_CPUCTRL_REFRESH_SHIFT)

/*
 * System mode, which the header calls the reset configuration register and
 * marks read-only: block sizes and cache options of the R3000, presumably
 * strapped at reset. Only the low eight bits are used. No held software writes
 * it; the PROM reads it once to print it and the diagnostic saves it. A qtest
 * can discriminate: a word read returns without a bus error and a write does
 * not change it.
 */
/* mode: r32, reset unknown */
#define PIC1_MODE_OFFSET                             0x4u /* established */
#define PIC1_MODE_BUSDRIVE_SHIFT                     7 /* established */
#define PIC1_MODE_BUSDRIVE_MASK                      0x1u
#define PIC1_MODE_BUSDRIVE_INPLACE (PIC1_MODE_BUSDRIVE_MASK << PIC1_MODE_BUSDRIVE_SHIFT)
#define PIC1_MODE_STOREPARTIAL_SHIFT                 6 /* established */
#define PIC1_MODE_STOREPARTIAL_MASK                  0x1u
#define PIC1_MODE_STOREPARTIAL_INPLACE (PIC1_MODE_STOREPARTIAL_MASK << PIC1_MODE_STOREPARTIAL_SHIFT)
#define PIC1_MODE_NOCACHE_SHIFT                      5 /* established */
#define PIC1_MODE_NOCACHE_MASK                       0x1u
#define PIC1_MODE_NOCACHE_INPLACE (PIC1_MODE_NOCACHE_MASK << PIC1_MODE_NOCACHE_SHIFT)
#define PIC1_MODE_ISTREAM_SHIFT                      4 /* established */
#define PIC1_MODE_ISTREAM_MASK                       0x1u
#define PIC1_MODE_ISTREAM_INPLACE (PIC1_MODE_ISTREAM_MASK << PIC1_MODE_ISTREAM_SHIFT)
#define PIC1_MODE_IBSIZ_SHIFT                        2 /* established */
#define PIC1_MODE_IBSIZ_MASK                         0x3u
#define PIC1_MODE_IBSIZ_INPLACE (PIC1_MODE_IBSIZ_MASK << PIC1_MODE_IBSIZ_SHIFT)
#define PIC1_MODE_DBSIZ_SHIFT                        0 /* established */
#define PIC1_MODE_DBSIZ_MASK                         0x3u
#define PIC1_MODE_DBSIZ_INPLACE (PIC1_MODE_DBSIZ_MASK << PIC1_MODE_DBSIZ_SHIFT)

/*
 * Status and chip identity. Bit 0 is the R3010's FPPRES- pin level (set means
 * no FPU); bit 2 flags a graphics DMA error; bit 3 is the graphics DMA done
 * flag; bit 5 is set during a VME read-modify-write; bits 8:6 are the chip
 * revision that the PROM and IRIX copy into their hardware inventory. Other
 * bits are unknown. A qtest can discriminate: a word read returns a stable
 * revision field, and bit 3 rises after a write to gdma_start.
 */
/* sysid: r32, reset unknown */
#define PIC1_SYSID_OFFSET                            0x8u /* established */
#define PIC1_SYSID_REV_SHIFT                         6 /* established */
#define PIC1_SYSID_REV_MASK                          0x7u
#define PIC1_SYSID_REV_INPLACE (PIC1_SYSID_REV_MASK << PIC1_SYSID_REV_SHIFT)
#define PIC1_SYSID_VME_RMW_SHIFT                     5 /* inferred */
#define PIC1_SYSID_VME_RMW_MASK                      0x1u
#define PIC1_SYSID_VME_RMW_INPLACE (PIC1_SYSID_VME_RMW_MASK << PIC1_SYSID_VME_RMW_SHIFT)
#define PIC1_SYSID_GDMA_DONE_SHIFT                   3 /* established */
#define PIC1_SYSID_GDMA_DONE_MASK                    0x1u
#define PIC1_SYSID_GDMA_DONE_INPLACE (PIC1_SYSID_GDMA_DONE_MASK << PIC1_SYSID_GDMA_DONE_SHIFT)
#define PIC1_SYSID_GDMA_ERR_SHIFT                    2 /* established */
#define PIC1_SYSID_GDMA_ERR_MASK                     0x1u
#define PIC1_SYSID_GDMA_ERR_INPLACE (PIC1_SYSID_GDMA_ERR_MASK << PIC1_SYSID_GDMA_ERR_SHIFT)
#define PIC1_SYSID_FP_PIN_SHIFT                      0 /* established */
#define PIC1_SYSID_FP_PIN_MASK                       0x1u
#define PIC1_SYSID_FP_PIN_INPLACE (PIC1_SYSID_FP_PIN_MASK << PIC1_SYSID_FP_PIN_SHIFT)

/*
 * Configuration of banks 0 and 1. The high half is bank 0 and the low half bank
 * 1 (kernel helper 0x240c: for bank n it reads memcfg0 for n < 2, memcfg1
 * otherwise, and shifts right 16 when n is even). Each half is a bank
 * descriptor: bits 5:0 the bank's base address in 4 MiB units, bits 11:8 the
 * size minus one in 4 MiB units (the header's size codes 0, 1, 3, 7 and 0xf are
 * 4, 8, 16, 32 and 64 MiB), other bits not used by software (the PROM masks
 * them with 0xf3f). A half equal to 0x3f is the header's 'bad module' word, no
 * memory. The IRIX helpers also treat a bank other than 0 whose base equals
 * bank 0's as empty. Writes are whole-word read-modify-write followed by a
 * dummy read of cpuctrl. A qtest can discriminate: write 0x0f000f10 and read it
 * back, then check that an access at 64 MiB reaches bank 1.
 */
/* memcfg0: rw32, reset unknown */
#define PIC1_MEMCFG0_OFFSET                          0x10000u /* established */
#define PIC1_MEMCFG0_BANK0_SIZE_SHIFT                24 /* established */
#define PIC1_MEMCFG0_BANK0_SIZE_MASK                 0xfu
#define PIC1_MEMCFG0_BANK0_SIZE_INPLACE (PIC1_MEMCFG0_BANK0_SIZE_MASK << PIC1_MEMCFG0_BANK0_SIZE_SHIFT)
#define PIC1_MEMCFG0_BANK0_ADDR_SHIFT                16 /* established */
#define PIC1_MEMCFG0_BANK0_ADDR_MASK                 0x3fu
#define PIC1_MEMCFG0_BANK0_ADDR_INPLACE (PIC1_MEMCFG0_BANK0_ADDR_MASK << PIC1_MEMCFG0_BANK0_ADDR_SHIFT)
#define PIC1_MEMCFG0_BANK1_SIZE_SHIFT                8 /* established */
#define PIC1_MEMCFG0_BANK1_SIZE_MASK                 0xfu
#define PIC1_MEMCFG0_BANK1_SIZE_INPLACE (PIC1_MEMCFG0_BANK1_SIZE_MASK << PIC1_MEMCFG0_BANK1_SIZE_SHIFT)
#define PIC1_MEMCFG0_BANK1_ADDR_SHIFT                0 /* established */
#define PIC1_MEMCFG0_BANK1_ADDR_MASK                 0x3fu
#define PIC1_MEMCFG0_BANK1_ADDR_INPLACE (PIC1_MEMCFG0_BANK1_ADDR_MASK << PIC1_MEMCFG0_BANK1_ADDR_SHIFT)

/*
 * Configuration of banks 2 (high half) and 3 (low half), same layout as
 * memcfg0. The HP-1 board wires only three banks (schematic sheets 10 to 12;
 * the bank 3 select on sheet 8 has no net drawn), but the PROM and kernel size
 * all four and the IRIX diagnostic prints four.
 */
/* memcfg1: rw32, reset unknown */
#define PIC1_MEMCFG1_OFFSET                          0x10004u /* established */
#define PIC1_MEMCFG1_BANK2_SIZE_SHIFT                24 /* established */
#define PIC1_MEMCFG1_BANK2_SIZE_MASK                 0xfu
#define PIC1_MEMCFG1_BANK2_SIZE_INPLACE (PIC1_MEMCFG1_BANK2_SIZE_MASK << PIC1_MEMCFG1_BANK2_SIZE_SHIFT)
#define PIC1_MEMCFG1_BANK2_ADDR_SHIFT                16 /* established */
#define PIC1_MEMCFG1_BANK2_ADDR_MASK                 0x3fu
#define PIC1_MEMCFG1_BANK2_ADDR_INPLACE (PIC1_MEMCFG1_BANK2_ADDR_MASK << PIC1_MEMCFG1_BANK2_ADDR_SHIFT)
#define PIC1_MEMCFG1_BANK3_SIZE_SHIFT                8 /* established */
#define PIC1_MEMCFG1_BANK3_SIZE_MASK                 0xfu
#define PIC1_MEMCFG1_BANK3_SIZE_INPLACE (PIC1_MEMCFG1_BANK3_SIZE_MASK << PIC1_MEMCFG1_BANK3_SIZE_SHIFT)
#define PIC1_MEMCFG1_BANK3_ADDR_SHIFT                0 /* established */
#define PIC1_MEMCFG1_BANK3_ADDR_MASK                 0x3fu
#define PIC1_MEMCFG1_BANK3_ADDR_INPLACE (PIC1_MEMCFG1_BANK3_ADDR_MASK << PIC1_MEMCFG1_BANK3_ADDR_SHIFT)

/*
 * A write-only refresh timer, in the header and NetBSD. No held PROM, kernel or
 * diagnostic writes it, so the value and effect are unknown; software relies on
 * cpuctrl.refresh and the fast-refresh bits instead.
 */
/* refresh_timer: w32, reset unknown */
#define PIC1_REFRESH_TIMER_OFFSET                    0x10100u /* inferred */

/*
 * Latched cause of a memory parity or bus error. Only the low byte is used (the
 * header's mask is 0xff; the PROM stores it with a byte store). Bits 3:0 say
 * which master saw the error and bits 7:4 which byte lane; the address
 * registers below are latched with it. The register stays set until a write to
 * parity_clear. A qtest can discriminate: after a bad-parity write (cpuctrl bit
 * 13) and a read with cpuctrl bit 10 set, a bit in 3:0 and a lane bit rise and
 * parity_addr_cpu is non-zero, and a write to parity_clear drops them.
 */
/* parity_error: r32, reset unknown */
#define PIC1_PARITY_ERROR_OFFSET                     0x10200u /* established */
#define PIC1_PARITY_ERROR_BYTE0_SHIFT                7 /* established */
#define PIC1_PARITY_ERROR_BYTE0_MASK                 0x1u
#define PIC1_PARITY_ERROR_BYTE0_INPLACE (PIC1_PARITY_ERROR_BYTE0_MASK << PIC1_PARITY_ERROR_BYTE0_SHIFT)
#define PIC1_PARITY_ERROR_BYTE1_SHIFT                6 /* established */
#define PIC1_PARITY_ERROR_BYTE1_MASK                 0x1u
#define PIC1_PARITY_ERROR_BYTE1_INPLACE (PIC1_PARITY_ERROR_BYTE1_MASK << PIC1_PARITY_ERROR_BYTE1_SHIFT)
#define PIC1_PARITY_ERROR_BYTE2_SHIFT                5 /* established */
#define PIC1_PARITY_ERROR_BYTE2_MASK                 0x1u
#define PIC1_PARITY_ERROR_BYTE2_INPLACE (PIC1_PARITY_ERROR_BYTE2_MASK << PIC1_PARITY_ERROR_BYTE2_SHIFT)
#define PIC1_PARITY_ERROR_BYTE3_SHIFT                4 /* established */
#define PIC1_PARITY_ERROR_BYTE3_MASK                 0x1u
#define PIC1_PARITY_ERROR_BYTE3_INPLACE (PIC1_PARITY_ERROR_BYTE3_MASK << PIC1_PARITY_ERROR_BYTE3_SHIFT)
#define PIC1_PARITY_ERROR_VME_SHIFT                  3 /* established */
#define PIC1_PARITY_ERROR_VME_MASK                   0x1u
#define PIC1_PARITY_ERROR_VME_INPLACE (PIC1_PARITY_ERROR_VME_MASK << PIC1_PARITY_ERROR_VME_SHIFT)
#define PIC1_PARITY_ERROR_CPU_SHIFT                  2 /* established */
#define PIC1_PARITY_ERROR_CPU_MASK                   0x1u
#define PIC1_PARITY_ERROR_CPU_INPLACE (PIC1_PARITY_ERROR_CPU_MASK << PIC1_PARITY_ERROR_CPU_SHIFT)
#define PIC1_PARITY_ERROR_DMA_SHIFT                  1 /* established */
#define PIC1_PARITY_ERROR_DMA_MASK                   0x1u
#define PIC1_PARITY_ERROR_DMA_INPLACE (PIC1_PARITY_ERROR_DMA_MASK << PIC1_PARITY_ERROR_DMA_SHIFT)
#define PIC1_PARITY_ERROR_GDMA_SHIFT                 0 /* established */
#define PIC1_PARITY_ERROR_GDMA_MASK                  0x1u
#define PIC1_PARITY_ERROR_GDMA_INPLACE (PIC1_PARITY_ERROR_GDMA_MASK << PIC1_PARITY_ERROR_GDMA_SHIFT)

/*
 * Address latched with a CPU error. IRIX treats the word as the physical
 * address of a 4 MiB unit: it shifts it left 22 bits to find the bank, prints
 * the range from that to that plus 0x3fffff, and so prints 'Physical Addresses
 * 0x%x and 0x%x'. The PROM prints the raw word as an address. The two uses
 * disagree about whether the low 22 bits are present; this register is graded
 * inferred for that reason, and the first reading (a 4 MiB unit) is the
 * kernel's.
 */
/* parity_addr_cpu: r32, reset unknown */
#define PIC1_PARITY_ADDR_CPU_OFFSET                  0x10204u /* inferred */

/*
 * Address latched with a DMA error. For the HPC1 case the PROM prints bits 27:0
 * as the address and bits 31:28 as the 'device' number. IRIX instead shifts the
 * whole word left 22 bits, as it does for parity_addr_cpu, which drops bits
 * 31:10 and so cannot also be reading a 28-bit address. The two readings
 * conflict; see parity_addr_cpu.
 */
/* parity_addr_dma: r32, reset unknown */
#define PIC1_PARITY_ADDR_DMA_OFFSET                  0x10208u /* inferred */

/*
 * Any write clears parity_error and the latched addresses (the header calls the
 * address a write strobe). Both a word store of zero and a byte store of zero
 * are used. The PROM, the kernel's bus-error paths, the badaddr and wbadaddr
 * probes and the diagnostics write zero here before and after an access that
 * may fail, followed by a dummy read of cpuctrl. Whether the same write drops a
 * pending INT5 request is not shown by any code: the kernel's
 * wait-for-interrupt test (0x2794) writes this register first and then polls
 * Cause bit 15 for up to 100 rounds. A qtest can discriminate: the write drops
 * parity_error.
 */
/* parity_clear: w32, reset unknown */
#define PIC1_PARITY_CLEAR_OFFSET                     0x10210u /* established */

/*
 * GIO slot 0 arbitration configuration (the register the GIO specification
 * names as Slot 0's, physical 0x1FA20000). The kernel's setgioconfig stores its
 * argument unmodified; the diagnostic writes patterns and reads them back
 * through a mask of 3, so exactly bits 1:0 are implemented. Bit 0 marks a
 * slave-only board and bit 1 a long-burst board (clear means real-time), per
 * the shipped header's flag values; NetBSD and the specification's own
 * setgioconfig text say the same. The specification's figure 2-15 has the
 * opposite sense for bit 1 (1 means real-time) and calls bit 0 unused, which
 * the other three sources contradict. A qtest can discriminate: write 3 and
 * read 3, write 0xfffffffc and read 0.
 */
/* gio_slot0: rw32, reset unknown */
#define PIC1_GIO_SLOT0_OFFSET                        0x20000u /* established */
#define PIC1_GIO_SLOT0_LONG_BURST_SHIFT              1 /* established */
#define PIC1_GIO_SLOT0_LONG_BURST_MASK               0x1u
#define PIC1_GIO_SLOT0_LONG_BURST_INPLACE (PIC1_GIO_SLOT0_LONG_BURST_MASK << PIC1_GIO_SLOT0_LONG_BURST_SHIFT)
#define PIC1_GIO_SLOT0_SLAVE_ONLY_SHIFT              0 /* established */
#define PIC1_GIO_SLOT0_SLAVE_ONLY_MASK               0x1u
#define PIC1_GIO_SLOT0_SLAVE_ONLY_INPLACE (PIC1_GIO_SLOT0_SLAVE_ONLY_MASK << PIC1_GIO_SLOT0_SLAVE_ONLY_SHIFT)

/*
 * GIO slot 1 arbitration configuration, same two bits as gio_slot0.
 */
/* gio_slot1: rw32, reset unknown */
#define PIC1_GIO_SLOT1_OFFSET                        0x20004u /* established */
#define PIC1_GIO_SLOT1_LONG_BURST_SHIFT              1 /* established */
#define PIC1_GIO_SLOT1_LONG_BURST_MASK               0x1u
#define PIC1_GIO_SLOT1_LONG_BURST_INPLACE (PIC1_GIO_SLOT1_LONG_BURST_MASK << PIC1_GIO_SLOT1_LONG_BURST_SHIFT)
#define PIC1_GIO_SLOT1_SLAVE_ONLY_SHIFT              0 /* established */
#define PIC1_GIO_SLOT1_SLAVE_ONLY_MASK               0x1u
#define PIC1_GIO_SLOT1_SLAVE_ONLY_INPLACE (PIC1_GIO_SLOT1_SLAVE_ONLY_MASK << PIC1_GIO_SLOT1_SLAVE_ONLY_SHIFT)

/*
 * GIO arbiter burst register: the length of a long-burst bus tenure. The header
 * gives the period as the complement of the register value times 150 ns and
 * quotes 38.4 microseconds for the default of 1. Eight bits are implemented and
 * read back (the diagnostic tests through a mask of 0xff); that is established,
 * the 150 ns unit is inferred (see GIO_PERIOD_STEP_NS). Values written: the
 * PROM writes 1; the IRIX kernel writes the dma_burst variable (initially 0x5f)
 * when it leaves the interrupt path and i_dma_burst on interrupt entry; the
 * diagnostic writes 0xfd. Every write is followed by a dummy read of cpuctrl. A
 * qtest can discriminate: write 0xa5 and read 0xa5.
 */
/* gio_burst: rw32, reset unknown */
#define PIC1_GIO_BURST_OFFSET                        0x20008u /* established */

/*
 * GIO arbiter delay register: the period for which the bus is granted back to
 * real-time devices (the header's 'bus grant period', 2 microseconds for the
 * default 0xf2), in the same 150 ns units as gio_burst (the unit is inferred,
 * see GIO_PERIOD_STEP_NS). Same width and test. Values written: the PROM 0xf2;
 * the IRIX dma_delay variable (initially 0xf0), which mlreset also copies into
 * i_dma_burst; i_dma_delay, which mlreset sets to dma_burst or, on a VME-based
 * board (board id bit 15 clear and board revision 7 or more), to 0xaf.
 */
/* gio_delay: rw32, reset unknown */
#define PIC1_GIO_DELAY_OFFSET                        0x2000cu /* established */

/*
 * Trigger data for the 'three-way' transfer, a facility the header lists beside
 * the graphics DMA and no held code uses; schematic sheet 8 has the pins
 * CPU.3WAY- and GATED.3WAY-. Left inferred: only the header's names exist.
 */
/* tw_trig: w32, reset unknown */
#define PIC1_TW_TRIG_OFFSET                          0x70000u /* inferred */

/*
 * Three-way transfer status, read-only. The header defines bit 31 as arm
 * (active high) and bit 29 as start address valid, without saying which
 * register carries them.
 */
/* tw_status: r32, reset unknown */
#define PIC1_TW_STATUS_OFFSET                        0x80000u /* inferred */

/*
 * Three-way transfer start address, read-only.
 */
/* tw_start: r32, reset unknown */
#define PIC1_TW_START_OFFSET                         0x80004u /* inferred */

/*
 * Three-way transfer address mask. The diagnostic writes word patterns to it
 * and reads them back in full. Meaning beyond the header's name unknown.
 */
/* tw_mask: rw32, reset unknown */
#define PIC1_TW_MASK_OFFSET                          0x80008u /* inferred */

/*
 * Three-way transfer address substitute; tested like tw_mask.
 */
/* tw_subs: rw32, reset unknown */
#define PIC1_TW_SUBS_OFFSET                          0x8000cu /* inferred */

/*
 * An access here makes the chip turn the next read and write into one locked
 * read-modify-write cycle (the header's wording). The header's legend calls the
 * address a write strobe, but the kernel does a byte read here (lb), with
 * interrupts off, before each locked update of a bus word; the value read is
 * unused. sysid bit 5 shows the cycle in progress. A qtest can only check that
 * a byte read returns without a bus error.
 */
/* vme_rmw: r8, reset unknown */
#define PIC1_VME_RMW_OFFSET                          0x90000u /* established */

/*
 * Physical address of the first graphics-DMA descriptor, masked with 0x1fffffff
 * by every caller and stored as a whole word (the diagnostic reads it back in
 * its register test). The write only loads the pointer; the transfer begins at
 * gdma_start. A qtest can discriminate: write and read back.
 */
/* dabr: rw32, reset unknown */
#define PIC1_DABR_OFFSET                             0xa0000u /* established */

/*
 * The current descriptor's memory address as loaded by the chip: the first word
 * of a descriptor. Software never reads it; the header lists it read-only.
 */
/* gdma_bufadr: r32, reset unknown */
#define PIC1_GDMA_BUFADR_OFFSET                      0xa0004u /* inferred */

/*
 * The current descriptor's length-and-control word, the second word of a
 * descriptor. Bits 13:12 select the mode (00 host to graphics, 10 graphics to
 * host, 01 accumulate), bit 14 enables line increment, bit 15 marks the last
 * entry, bit 30 means a full 4096-byte page and bit 31 enables stride
 * increment; IRIX puts the byte count of a shorter segment in bits 11:0.
 */
/* gdma_buflen: r32, reset unknown */
#define PIC1_GDMA_BUFLEN_OFFSET                      0xa0008u /* inferred */

/*
 * The current descriptor's graphics-side address, the third word of a
 * descriptor.
 */
/* gdma_dest: r32, reset unknown */
#define PIC1_GDMA_DEST_OFFSET                        0xa000cu /* inferred */

/*
 * The current descriptor's stride and line count, the fourth word of a
 * descriptor: the shipped header's descriptor structure puts the stride in the
 * upper half-word and the line count in the lower. The IRIX LG1 builder
 * (lg1multistride at 0x360 in the LG1 DMA object, read in full) stores the
 * difference between its sixth and fifth arguments (the line pitch less the
 * per-line count that goes in word 1, if the arguments are as their use
 * suggests) in the upper half-word and the total divided by the pitch, less one
 * and at least zero, in the lower; the plain builders store zero in both. Those
 * stores are established; the chip's reading of them is not.
 */
/* gdma_stride: r32, reset unknown */
#define PIC1_GDMA_STRIDE_OFFSET                      0xa0010u /* inferred */

/*
 * The next-descriptor pointer, the fifth word of a descriptor: the physical
 * address of the following entry of the chain.
 */
/* gdma_nextdesc: r32, reset unknown */
#define PIC1_GDMA_NEXTDESC_OFFSET                    0xa0014u /* inferred */

/*
 * Starting the graphics DMA: a store of zero here (right after dabr) makes the
 * chip fetch the descriptor chain. The value written is zero in the PROM, the
 * IRIX drivers and the diagnostic. Software then polls sysid.gdma_done and
 * clears parity_error by writing parity_clear. A qtest can discriminate: after
 * the write sysid bit 3 sets once the chain ends.
 */
/* gdma_start: w32, reset unknown */
#define PIC1_GDMA_START_OFFSET                       0xa0100u /* established */

/* established */
#define PIC1_ADDR_MASK                               0x1fffffffu
#define PIC1_BANK_UNIT                               0x400000u /* established */
/* established */
#define PIC1_BASE                                    0x1fa00000u
#define PIC1_DESC_SIZE                               0x14u /* established */
#define PIC1_GDMA_ACCUM                              0x1000u /* established */
#define PIC1_GDMA_COUNT_MASK                         0xfffu /* established */
/* established */
#define PIC1_GDMA_FULLPG                             0x40000000u
#define PIC1_GDMA_GTOH                               0x2000u /* established */
#define PIC1_GDMA_LAST                               0x8000u /* established */
#define PIC1_GDMA_LINC                               0x4000u /* established */
#define PIC1_GDMA_MODE_MASK                          0x3000u /* established */
/* established */
#define PIC1_GDMA_SINC                               0x80000000u
#define PIC1_GIO_BURST_DEFAULT                       0x1u /* established */
#define PIC1_GIO_CONFIG_LONG                         0x2u /* established */
#define PIC1_GIO_CONFIG_SLAVE                        0x1u /* established */
#define PIC1_GIO_DELAY_DEFAULT                       0xf2u /* established */
#define PIC1_GIO_PERIOD_STEP_NS                      0x96u /* inferred */
/* established */
#define PIC1_MEMCFG_INIT0                            0xf000f10u
/* established */
#define PIC1_MEMCFG_INIT1                            0xf200f30u
#define PIC1_MEMCFG_NONE                             0x3fu /* established */
/* established */
#define PIC1_TW_ARM                                  0x80000000u
/* established */
#define PIC1_TW_STVALID                              0x20000000u

#endif /* PIC1_GEN_H */
