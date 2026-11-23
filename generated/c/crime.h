/* generated from devices/crime/registers.toml by defs-gen - do not edit, change
 * the source */
/* defs-gen 4 */
/* input sha256 58b20eb998c78691e4eab2ce0342021f50e858481284c08a1e2cc5e0c10916d4 */
/* CRIME (O2 memory controller, CPU interface and interrupts) */
#ifndef CRIME_GEN_H
#define CRIME_GEN_H

#include <stdint.h>


/*
 * ID-Revision. The specification's reset values are ID value 0xB and revision
 * 1, per field. Table 5-8 gives no reset for bits 63:8.
 */
/* crm_id: r64, space crime, reset unknown; CRIME 1.5 Specification, Table 5-8,
 * p. 5-26 */
#define CRIME_CRM_ID_OFFSET                          0x0u /* established */
#define CRIME_CRM_ID_ID_VALUE_SHIFT                  4 /* established */
#define CRIME_CRM_ID_ID_VALUE_MASK                   0xfull
#define CRIME_CRM_ID_ID_VALUE_INPLACE (CRIME_CRM_ID_ID_VALUE_MASK << CRIME_CRM_ID_ID_VALUE_SHIFT)
#define CRIME_CRM_ID_REVISION_SHIFT                  0 /* established */
#define CRIME_CRM_ID_REVISION_MASK                   0xfull
#define CRIME_CRM_ID_REVISION_INPLACE (CRIME_CRM_ID_REVISION_MASK << CRIME_CRM_ID_REVISION_SHIFT)

/*
 * CPU interface control. Bits 13, 12 and 10 are marked not used in CRIME 1.5.
 * Juice mode resets to 001 and endianness is read-only with no reset. Bit 11 is
 * set by software or the watchdog and cleared by hardware.
 */
/* crm_control: rw64, space crime, reset unknown; CRIME 1.5 Specification, Table
 * 5-9, pp. 5-26 to 5-27 */
#define CRIME_CRM_CONTROL_OFFSET                     0x8u /* established */
#define CRIME_CRM_CONTROL_R5000_SYSAD_PARITY_GEN_SHIFT 13 /* established */
#define CRIME_CRM_CONTROL_R5000_SYSAD_PARITY_GEN_MASK 0x1ull
#define CRIME_CRM_CONTROL_R5000_SYSAD_PARITY_GEN_INPLACE (CRIME_CRM_CONTROL_R5000_SYSAD_PARITY_GEN_MASK << CRIME_CRM_CONTROL_R5000_SYSAD_PARITY_GEN_SHIFT)
#define CRIME_CRM_CONTROL_CRIME_SYSAD_CHECK_SHIFT    12 /* established */
#define CRIME_CRM_CONTROL_CRIME_SYSAD_CHECK_MASK     0x1ull
#define CRIME_CRM_CONTROL_CRIME_SYSAD_CHECK_INPLACE (CRIME_CRM_CONTROL_CRIME_SYSAD_CHECK_MASK << CRIME_CRM_CONTROL_CRIME_SYSAD_CHECK_SHIFT)
#define CRIME_CRM_CONTROL_COLD_RESET_SHIFT           11 /* established */
#define CRIME_CRM_CONTROL_COLD_RESET_MASK            0x1ull
#define CRIME_CRM_CONTROL_COLD_RESET_INPLACE (CRIME_CRM_CONTROL_COLD_RESET_MASK << CRIME_CRM_CONTROL_COLD_RESET_SHIFT)
#define CRIME_CRM_CONTROL_SOFT_RESET_SHIFT           10 /* established */
#define CRIME_CRM_CONTROL_SOFT_RESET_MASK            0x1ull
#define CRIME_CRM_CONTROL_SOFT_RESET_INPLACE (CRIME_CRM_CONTROL_SOFT_RESET_MASK << CRIME_CRM_CONTROL_SOFT_RESET_SHIFT)
#define CRIME_CRM_CONTROL_WATCHDOG_ENABLE_SHIFT      9 /* established */
#define CRIME_CRM_CONTROL_WATCHDOG_ENABLE_MASK       0x1ull
#define CRIME_CRM_CONTROL_WATCHDOG_ENABLE_INPLACE (CRIME_CRM_CONTROL_WATCHDOG_ENABLE_MASK << CRIME_CRM_CONTROL_WATCHDOG_ENABLE_SHIFT)
#define CRIME_CRM_CONTROL_ENDIANNESS_SHIFT           8 /* established */
#define CRIME_CRM_CONTROL_ENDIANNESS_MASK            0x1ull
#define CRIME_CRM_CONTROL_ENDIANNESS_INPLACE (CRIME_CRM_CONTROL_ENDIANNESS_MASK << CRIME_CRM_CONTROL_ENDIANNESS_SHIFT)
#define CRIME_CRM_CONTROL_JUICE_MODE_SHIFT           5 /* established */
#define CRIME_CRM_CONTROL_JUICE_MODE_MASK            0x7ull
#define CRIME_CRM_CONTROL_JUICE_MODE_INPLACE (CRIME_CRM_CONTROL_JUICE_MODE_MASK << CRIME_CRM_CONTROL_JUICE_MODE_SHIFT)

/*
 * Interrupt status. Every field resets to 0.
 */
/* crm_intstat: r64, space crime, reset unknown; CRIME 1.5 Specification, Table
 * 5-10, p. 5-28 */
#define CRIME_CRM_INTSTAT_OFFSET                     0x10u /* established */
#define CRIME_CRM_INTSTAT_VICE_SHIFT                 31 /* established */
#define CRIME_CRM_INTSTAT_VICE_MASK                  0x1ull
#define CRIME_CRM_INTSTAT_VICE_INPLACE (CRIME_CRM_INTSTAT_VICE_MASK << CRIME_CRM_INTSTAT_VICE_SHIFT)
#define CRIME_CRM_INTSTAT_CPU_SYSCORERR_SHIFT        30 /* established */
#define CRIME_CRM_INTSTAT_CPU_SYSCORERR_MASK         0x1ull
#define CRIME_CRM_INTSTAT_CPU_SYSCORERR_INPLACE (CRIME_CRM_INTSTAT_CPU_SYSCORERR_MASK << CRIME_CRM_INTSTAT_CPU_SYSCORERR_SHIFT)
#define CRIME_CRM_INTSTAT_SOFTWARE_SHIFT             28 /* established */
#define CRIME_CRM_INTSTAT_SOFTWARE_MASK              0x3ull
#define CRIME_CRM_INTSTAT_SOFTWARE_INPLACE (CRIME_CRM_INTSTAT_SOFTWARE_MASK << CRIME_CRM_INTSTAT_SOFTWARE_SHIFT)
#define CRIME_CRM_INTSTAT_RE_IDLE_LEVEL_SHIFT        27 /* established */
#define CRIME_CRM_INTSTAT_RE_IDLE_LEVEL_MASK         0x1ull
#define CRIME_CRM_INTSTAT_RE_IDLE_LEVEL_INPLACE (CRIME_CRM_INTSTAT_RE_IDLE_LEVEL_MASK << CRIME_CRM_INTSTAT_RE_IDLE_LEVEL_SHIFT)
#define CRIME_CRM_INTSTAT_RE_FIFO_FULL_LEVEL_SHIFT   26 /* established */
#define CRIME_CRM_INTSTAT_RE_FIFO_FULL_LEVEL_MASK    0x1ull
#define CRIME_CRM_INTSTAT_RE_FIFO_FULL_LEVEL_INPLACE (CRIME_CRM_INTSTAT_RE_FIFO_FULL_LEVEL_MASK << CRIME_CRM_INTSTAT_RE_FIFO_FULL_LEVEL_SHIFT)
#define CRIME_CRM_INTSTAT_RE_FIFO_EMPTY_LEVEL_SHIFT  25 /* established */
#define CRIME_CRM_INTSTAT_RE_FIFO_EMPTY_LEVEL_MASK   0x1ull
#define CRIME_CRM_INTSTAT_RE_FIFO_EMPTY_LEVEL_INPLACE (CRIME_CRM_INTSTAT_RE_FIFO_EMPTY_LEVEL_MASK << CRIME_CRM_INTSTAT_RE_FIFO_EMPTY_LEVEL_SHIFT)
#define CRIME_CRM_INTSTAT_RE_IDLE_EDGE_SHIFT         24 /* established */
#define CRIME_CRM_INTSTAT_RE_IDLE_EDGE_MASK          0x1ull
#define CRIME_CRM_INTSTAT_RE_IDLE_EDGE_INPLACE (CRIME_CRM_INTSTAT_RE_IDLE_EDGE_MASK << CRIME_CRM_INTSTAT_RE_IDLE_EDGE_SHIFT)
#define CRIME_CRM_INTSTAT_RE_FIFO_FULL_EDGE_SHIFT    23 /* established */
#define CRIME_CRM_INTSTAT_RE_FIFO_FULL_EDGE_MASK     0x1ull
#define CRIME_CRM_INTSTAT_RE_FIFO_FULL_EDGE_INPLACE (CRIME_CRM_INTSTAT_RE_FIFO_FULL_EDGE_MASK << CRIME_CRM_INTSTAT_RE_FIFO_FULL_EDGE_SHIFT)
#define CRIME_CRM_INTSTAT_RE_FIFO_EMPTY_EDGE_SHIFT   22 /* established */
#define CRIME_CRM_INTSTAT_RE_FIFO_EMPTY_EDGE_MASK    0x1ull
#define CRIME_CRM_INTSTAT_RE_FIFO_EMPTY_EDGE_INPLACE (CRIME_CRM_INTSTAT_RE_FIFO_EMPTY_EDGE_MASK << CRIME_CRM_INTSTAT_RE_FIFO_EMPTY_EDGE_SHIFT)
#define CRIME_CRM_INTSTAT_MEMORY_ERROR_SHIFT         21 /* established */
#define CRIME_CRM_INTSTAT_MEMORY_ERROR_MASK          0x1ull
#define CRIME_CRM_INTSTAT_MEMORY_ERROR_INPLACE (CRIME_CRM_INTSTAT_MEMORY_ERROR_MASK << CRIME_CRM_INTSTAT_MEMORY_ERROR_SHIFT)
#define CRIME_CRM_INTSTAT_CPU_INTERFACE_ERROR_SHIFT  20 /* established */
#define CRIME_CRM_INTSTAT_CPU_INTERFACE_ERROR_MASK   0x1ull
#define CRIME_CRM_INTSTAT_CPU_INTERFACE_ERROR_INPLACE (CRIME_CRM_INTSTAT_CPU_INTERFACE_ERROR_MASK << CRIME_CRM_INTSTAT_CPU_INTERFACE_ERROR_SHIFT)
#define CRIME_CRM_INTSTAT_GBE_SHIFT                  16 /* established */
#define CRIME_CRM_INTSTAT_GBE_MASK                   0xfull
#define CRIME_CRM_INTSTAT_GBE_INPLACE (CRIME_CRM_INTSTAT_GBE_MASK << CRIME_CRM_INTSTAT_GBE_SHIFT)
#define CRIME_CRM_INTSTAT_MACE_SHIFT                 0 /* established */
#define CRIME_CRM_INTSTAT_MACE_MASK                  0xffffull
#define CRIME_CRM_INTSTAT_MACE_INPLACE (CRIME_CRM_INTSTAT_MACE_MASK << CRIME_CRM_INTSTAT_MACE_SHIFT)

/*
 * Interrupt enable, one bit per interrupt status bit: 1 enables it. Every bit
 * resets to 0.
 */
/* crm_intmask: rw64, space crime, reset unknown; CRIME 1.5 Specification, Table
 * 5-11, p. 5-29 */
#define CRIME_CRM_INTMASK_OFFSET                     0x18u /* established */
#define CRIME_CRM_INTMASK_ENABLE_SHIFT               0 /* established */
#define CRIME_CRM_INTMASK_ENABLE_MASK                0xffffffffull
#define CRIME_CRM_INTMASK_ENABLE_INPLACE (CRIME_CRM_INTMASK_ENABLE_MASK << CRIME_CRM_INTMASK_ENABLE_SHIFT)

/*
 * Software interrupt. The table also lists bits 31:30 with interrupt-style text
 * and no function name; they are not transcribed.
 */
/* crm_softint: rw64, space crime, reset unknown; CRIME 1.5 Specification, Table
 * 5-12, p. 5-29 */
#define CRIME_CRM_SOFTINT_OFFSET                     0x20u /* established */
#define CRIME_CRM_SOFTINT_SOFTWARE_SHIFT             28 /* established */
#define CRIME_CRM_SOFTINT_SOFTWARE_MASK              0x3ull
#define CRIME_CRM_SOFTINT_SOFTWARE_INPLACE (CRIME_CRM_SOFTINT_SOFTWARE_MASK << CRIME_CRM_SOFTINT_SOFTWARE_SHIFT)
#define CRIME_CRM_SOFTINT_INTERRUPTS_SHIFT           0 /* established */
#define CRIME_CRM_SOFTINT_INTERRUPTS_MASK            0x1ffffffull
#define CRIME_CRM_SOFTINT_INTERRUPTS_INPLACE (CRIME_CRM_SOFTINT_INTERRUPTS_MASK << CRIME_CRM_SOFTINT_INTERRUPTS_SHIFT)

/*
 * Hardware interrupt. The table gives access per field: 31, 27 to 25, 21, 20
 * and 15:0 are read-only; 30, 29:28, 24 to 22 and 19:16 are read/write. Every
 * field resets to 0. The access letter here is the register's combined access.
 */
/* crm_hardint: rw64, space crime, reset unknown; CRIME 1.5 Specification, Table
 * 5-13, pp. 5-29 to 5-30 */
#define CRIME_CRM_HARDINT_OFFSET                     0x28u /* established */
#define CRIME_CRM_HARDINT_VICE_SHIFT                 31 /* established */
#define CRIME_CRM_HARDINT_VICE_MASK                  0x1ull
#define CRIME_CRM_HARDINT_VICE_INPLACE (CRIME_CRM_HARDINT_VICE_MASK << CRIME_CRM_HARDINT_VICE_SHIFT)
#define CRIME_CRM_HARDINT_CPU_SYSCORERR_EDGE_SHIFT   30 /* established */
#define CRIME_CRM_HARDINT_CPU_SYSCORERR_EDGE_MASK    0x1ull
#define CRIME_CRM_HARDINT_CPU_SYSCORERR_EDGE_INPLACE (CRIME_CRM_HARDINT_CPU_SYSCORERR_EDGE_MASK << CRIME_CRM_HARDINT_CPU_SYSCORERR_EDGE_SHIFT)
#define CRIME_CRM_HARDINT_SOFTWARE_SHIFT             28 /* established */
#define CRIME_CRM_HARDINT_SOFTWARE_MASK              0x3ull
#define CRIME_CRM_HARDINT_SOFTWARE_INPLACE (CRIME_CRM_HARDINT_SOFTWARE_MASK << CRIME_CRM_HARDINT_SOFTWARE_SHIFT)
#define CRIME_CRM_HARDINT_RE_IDLE_LEVEL_SHIFT        27 /* established */
#define CRIME_CRM_HARDINT_RE_IDLE_LEVEL_MASK         0x1ull
#define CRIME_CRM_HARDINT_RE_IDLE_LEVEL_INPLACE (CRIME_CRM_HARDINT_RE_IDLE_LEVEL_MASK << CRIME_CRM_HARDINT_RE_IDLE_LEVEL_SHIFT)
#define CRIME_CRM_HARDINT_RE_FIFO_FULL_LEVEL_SHIFT   26 /* established */
#define CRIME_CRM_HARDINT_RE_FIFO_FULL_LEVEL_MASK    0x1ull
#define CRIME_CRM_HARDINT_RE_FIFO_FULL_LEVEL_INPLACE (CRIME_CRM_HARDINT_RE_FIFO_FULL_LEVEL_MASK << CRIME_CRM_HARDINT_RE_FIFO_FULL_LEVEL_SHIFT)
#define CRIME_CRM_HARDINT_RE_FIFO_EMPTY_LEVEL_SHIFT  25 /* established */
#define CRIME_CRM_HARDINT_RE_FIFO_EMPTY_LEVEL_MASK   0x1ull
#define CRIME_CRM_HARDINT_RE_FIFO_EMPTY_LEVEL_INPLACE (CRIME_CRM_HARDINT_RE_FIFO_EMPTY_LEVEL_MASK << CRIME_CRM_HARDINT_RE_FIFO_EMPTY_LEVEL_SHIFT)
#define CRIME_CRM_HARDINT_RE_IDLE_EDGE_SHIFT         24 /* established */
#define CRIME_CRM_HARDINT_RE_IDLE_EDGE_MASK          0x1ull
#define CRIME_CRM_HARDINT_RE_IDLE_EDGE_INPLACE (CRIME_CRM_HARDINT_RE_IDLE_EDGE_MASK << CRIME_CRM_HARDINT_RE_IDLE_EDGE_SHIFT)
#define CRIME_CRM_HARDINT_RE_FIFO_FULL_EDGE_SHIFT    23 /* established */
#define CRIME_CRM_HARDINT_RE_FIFO_FULL_EDGE_MASK     0x1ull
#define CRIME_CRM_HARDINT_RE_FIFO_FULL_EDGE_INPLACE (CRIME_CRM_HARDINT_RE_FIFO_FULL_EDGE_MASK << CRIME_CRM_HARDINT_RE_FIFO_FULL_EDGE_SHIFT)
#define CRIME_CRM_HARDINT_RE_FIFO_EMPTY_EDGE_SHIFT   22 /* established */
#define CRIME_CRM_HARDINT_RE_FIFO_EMPTY_EDGE_MASK    0x1ull
#define CRIME_CRM_HARDINT_RE_FIFO_EMPTY_EDGE_INPLACE (CRIME_CRM_HARDINT_RE_FIFO_EMPTY_EDGE_MASK << CRIME_CRM_HARDINT_RE_FIFO_EMPTY_EDGE_SHIFT)
#define CRIME_CRM_HARDINT_MEMORY_ERROR_SHIFT         21 /* established */
#define CRIME_CRM_HARDINT_MEMORY_ERROR_MASK          0x1ull
#define CRIME_CRM_HARDINT_MEMORY_ERROR_INPLACE (CRIME_CRM_HARDINT_MEMORY_ERROR_MASK << CRIME_CRM_HARDINT_MEMORY_ERROR_SHIFT)
#define CRIME_CRM_HARDINT_CPU_INTERFACE_ERROR_SHIFT  20 /* established */
#define CRIME_CRM_HARDINT_CPU_INTERFACE_ERROR_MASK   0x1ull
#define CRIME_CRM_HARDINT_CPU_INTERFACE_ERROR_INPLACE (CRIME_CRM_HARDINT_CPU_INTERFACE_ERROR_MASK << CRIME_CRM_HARDINT_CPU_INTERFACE_ERROR_SHIFT)
#define CRIME_CRM_HARDINT_GBE_EDGE_SHIFT             16 /* established */
#define CRIME_CRM_HARDINT_GBE_EDGE_MASK              0xfull
#define CRIME_CRM_HARDINT_GBE_EDGE_INPLACE (CRIME_CRM_HARDINT_GBE_EDGE_MASK << CRIME_CRM_HARDINT_GBE_EDGE_SHIFT)
#define CRIME_CRM_HARDINT_MACE_SHIFT                 0 /* established */
#define CRIME_CRM_HARDINT_MACE_MASK                  0xffffull
#define CRIME_CRM_HARDINT_MACE_INPLACE (CRIME_CRM_HARDINT_MACE_MASK << CRIME_CRM_HARDINT_MACE_SHIFT)

/*
 * Watchdog timer. For CRIME 1.5 the specification gives a hard reset at 1.0
 * second, with an internal flag at 0.5 seconds; the 0.5 second soft time-out is
 * the CRIME 1.1 behavior. The counter ticks every 64 cycles of the 66.7 MHz
 * clock. The timing text is a draft note in the specification, so only the
 * field layout is transcribed here.
 */
/* crm_watchdog: rw64, space crime, reset unknown; CRIME 1.5 Specification,
 * Table 5-14, p. 5-30 */
#define CRIME_CRM_WATCHDOG_OFFSET                    0x30u /* established */
#define CRIME_CRM_WATCHDOG_SOFT_TIMEOUT_SHIFT        20 /* established */
#define CRIME_CRM_WATCHDOG_SOFT_TIMEOUT_MASK         0x1ull
#define CRIME_CRM_WATCHDOG_SOFT_TIMEOUT_INPLACE (CRIME_CRM_WATCHDOG_SOFT_TIMEOUT_MASK << CRIME_CRM_WATCHDOG_SOFT_TIMEOUT_SHIFT)
#define CRIME_CRM_WATCHDOG_VALUE_SHIFT               0 /* established */
#define CRIME_CRM_WATCHDOG_VALUE_MASK                0xfffffull
#define CRIME_CRM_WATCHDOG_VALUE_INPLACE (CRIME_CRM_WATCHDOG_VALUE_MASK << CRIME_CRM_WATCHDOG_VALUE_SHIFT)

/*
 * Crime timer: a 32-bit value field that resets to 0.
 */
/* crm_timer: rw64, space crime, reset unknown; CRIME 1.5 Specification, Table
 * 5-15, p. 5-31 */
#define CRIME_CRM_TIMER_OFFSET                       0x38u /* established */
#define CRIME_CRM_TIMER_VALUE_SHIFT                  0 /* established */
#define CRIME_CRM_TIMER_VALUE_MASK                   0xffffffffull
#define CRIME_CRM_TIMER_VALUE_INPLACE (CRIME_CRM_TIMER_VALUE_MASK << CRIME_CRM_TIMER_VALUE_SHIFT)

/*
 * CPU error address. The field holds address bits 33:2 of a CPU programmed I/O
 * error, which the specification says is set on a SysAD parity error or an
 * invalid address. Resets to 0.
 */
/* crm_cpu_error_addr: r64, space crime, reset unknown; CRIME 1.5 Specification,
 * Table 5-16, p. 5-32 */
#define CRIME_CRM_CPU_ERROR_ADDR_OFFSET              0x40u /* established */
#define CRIME_CRM_CPU_ERROR_ADDR_ADDRESS_SHIFT       0 /* established */
#define CRIME_CRM_CPU_ERROR_ADDR_ADDRESS_MASK        0xffffffffull
#define CRIME_CRM_CPU_ERROR_ADDR_ADDRESS_INPLACE (CRIME_CRM_CPU_ERROR_ADDR_ADDRESS_MASK << CRIME_CRM_CPU_ERROR_ADDR_ADDRESS_SHIFT)

/*
 * CPU/VICE error status at the CRIME 1.1 location. The specification gives the
 * CRIME 1.5 address as 0x4048 and says the CRIME 1.1 address is 0x48. Which
 * chip revision the O2 carries is not settled by this unit. The field bits are
 * the CRIME 1.5 table's; that table marks bits 8:3 new in 1.5, so the 1.1
 * layout is unknown.
 */
/* crm_cpu_error_stat_1_1: rw64, space crime, reset unknown; CRIME 1.5
 * Specification, Table 5-17, p. 5-32; the 1.1 location per the note on Table
 * 5-7 */
#define CRIME_CRM_CPU_ERROR_STAT_1_1_OFFSET          0x48u /* established */
#define CRIME_CRM_CPU_ERROR_STAT_1_1_PIO_ADDRESS_39_34_SHIFT 3 /* unknown */
#define CRIME_CRM_CPU_ERROR_STAT_1_1_PIO_ADDRESS_39_34_MASK 0x3full
#define CRIME_CRM_CPU_ERROR_STAT_1_1_PIO_ADDRESS_39_34_INPLACE (CRIME_CRM_CPU_ERROR_STAT_1_1_PIO_ADDRESS_39_34_MASK << CRIME_CRM_CPU_ERROR_STAT_1_1_PIO_ADDRESS_39_34_SHIFT)
#define CRIME_CRM_CPU_ERROR_STAT_1_1_CPU_ILLEGAL_ADDRESS_SHIFT 2 /* unknown */
#define CRIME_CRM_CPU_ERROR_STAT_1_1_CPU_ILLEGAL_ADDRESS_MASK 0x1ull
#define CRIME_CRM_CPU_ERROR_STAT_1_1_CPU_ILLEGAL_ADDRESS_INPLACE (CRIME_CRM_CPU_ERROR_STAT_1_1_CPU_ILLEGAL_ADDRESS_MASK << CRIME_CRM_CPU_ERROR_STAT_1_1_CPU_ILLEGAL_ADDRESS_SHIFT)
#define CRIME_CRM_CPU_ERROR_STAT_1_1_VICE_WRITE_PARITY_SHIFT 1 /* unknown */
#define CRIME_CRM_CPU_ERROR_STAT_1_1_VICE_WRITE_PARITY_MASK 0x1ull
#define CRIME_CRM_CPU_ERROR_STAT_1_1_VICE_WRITE_PARITY_INPLACE (CRIME_CRM_CPU_ERROR_STAT_1_1_VICE_WRITE_PARITY_MASK << CRIME_CRM_CPU_ERROR_STAT_1_1_VICE_WRITE_PARITY_SHIFT)
#define CRIME_CRM_CPU_ERROR_STAT_1_1_CPU_WRITE_PARITY_SHIFT 0 /* unknown */
#define CRIME_CRM_CPU_ERROR_STAT_1_1_CPU_WRITE_PARITY_MASK 0x1ull
#define CRIME_CRM_CPU_ERROR_STAT_1_1_CPU_WRITE_PARITY_INPLACE (CRIME_CRM_CPU_ERROR_STAT_1_1_CPU_WRITE_PARITY_MASK << CRIME_CRM_CPU_ERROR_STAT_1_1_CPU_WRITE_PARITY_SHIFT)

/*
 * Not in the CRIME 1.5 map. The shipped code writes it and no read is seen, so
 * the access letter is write only. The name is a working label from the README
 * and is unchecked; the field layout is unknown.
 */
/* cpu_error_enable: w64, space crime, reset unknown; census: stored by the
 * shipped kernel and PROM; the specification has no register here */
#define CRIME_CPU_ERROR_ENABLE_OFFSET                0x50u /* inferred */

/*
 * Not in the CRIME 1.5 map. The shipped code reads it on a CPU bus error and
 * nothing tests its bits. The name is a working label from the README and is
 * unchecked; the field layout is unknown.
 */
/* vice_error_addr: r64, space crime, reset unknown; census: read by the shipped
 * exception handlers and monitor; the specification has no register here */
#define CRIME_VICE_ERROR_ADDR_OFFSET                 0x58u /* inferred */

/*
 * Memory controller status and control. Both bits reset to 0.
 */
/* mc_control: rw64, space crime, reset unknown; CRIME 1.5 Specification, Table
 * 6-13, p. 6-30 */
#define CRIME_MC_CONTROL_OFFSET                      0x200u /* established */
#define CRIME_MC_CONTROL_ECC_REPLACEMENT_SELECT_SHIFT 1 /* established */
#define CRIME_MC_CONTROL_ECC_REPLACEMENT_SELECT_MASK 0x1ull
#define CRIME_MC_CONTROL_ECC_REPLACEMENT_SELECT_INPLACE (CRIME_MC_CONTROL_ECC_REPLACEMENT_SELECT_MASK << CRIME_MC_CONTROL_ECC_REPLACEMENT_SELECT_SHIFT)
#define CRIME_MC_CONTROL_ECC_ENABLE_SHIFT            0 /* established */
#define CRIME_MC_CONTROL_ECC_ENABLE_MASK             0x1ull
#define CRIME_MC_CONTROL_ECC_ENABLE_INPLACE (CRIME_MC_CONTROL_ECC_ENABLE_MASK << CRIME_MC_CONTROL_ECC_ENABLE_SHIFT)

/*
 * Bank 0 to bank 7 control, eight registers at a stride of 8 bytes. Bits 4:0
 * reset to the bank number, so bank n resets to n. A 16 Mbit SDRAM compares
 * address bits 29:25 against bits 4:0, and a 64 Mbit SDRAM compares bits 29:27
 * against bits 4:2.
 */
/* mc_bank_control: rw64, space crime, reset unknown; CRIME 1.5 Specification,
 * Table 6-14, p. 6-32 */
#define CRIME_MC_BANK_CONTROL_OFFSET                 0x208u /* established */
#define CRIME_MC_BANK_CONTROL_COUNT                  8
#define CRIME_MC_BANK_CONTROL_STRIDE                 8
#define CRIME_MC_BANK_CONTROL_SDRAM_SIZE_SHIFT       8 /* established */
#define CRIME_MC_BANK_CONTROL_SDRAM_SIZE_MASK        0x1ull
#define CRIME_MC_BANK_CONTROL_SDRAM_SIZE_INPLACE (CRIME_MC_BANK_CONTROL_SDRAM_SIZE_MASK << CRIME_MC_BANK_CONTROL_SDRAM_SIZE_SHIFT)
#define CRIME_MC_BANK_CONTROL_BANK_SELECT_SHIFT      0 /* established */
#define CRIME_MC_BANK_CONTROL_BANK_SELECT_MASK       0x1full
#define CRIME_MC_BANK_CONTROL_BANK_SELECT_INPLACE (CRIME_MC_BANK_CONTROL_BANK_SELECT_MASK << CRIME_MC_BANK_CONTROL_BANK_SELECT_SHIFT)

/*
 * Refresh counter. The specification gives the reset as "count value" and no
 * number, so the reset is unknown.
 */
/* mc_refresh: rw64, space crime, reset unknown; CRIME 1.5 Specification, Table
 * 6-15, p. 6-32 */
#define CRIME_MC_REFRESH_OFFSET                      0x248u /* established */
#define CRIME_MC_REFRESH_REFRESH_COUNT_SHIFT         0 /* established */
#define CRIME_MC_REFRESH_REFRESH_COUNT_MASK          0x7ffull
#define CRIME_MC_REFRESH_REFRESH_COUNT_INPLACE (CRIME_MC_REFRESH_REFRESH_COUNT_MASK << CRIME_MC_REFRESH_REFRESH_COUNT_SHIFT)

/*
 * Memory error status. Set by hardware and cleared by software; a memory error
 * also raises the memory error interrupt. All bits are active high and reset to
 * 0. Bit 19 is reserved.
 */
/* mc_mem_error_stat: rw64, space crime, reset unknown; CRIME 1.5 Specification,
 * Table 6-16, pp. 6-32 to 6-33 */
#define CRIME_MC_MEM_ERROR_STAT_OFFSET               0x250u /* established */
#define CRIME_MC_MEM_ERROR_STAT_RMW_INVALID_ADDRESS_SHIFT 27 /* established */
#define CRIME_MC_MEM_ERROR_STAT_RMW_INVALID_ADDRESS_MASK 0x1ull
#define CRIME_MC_MEM_ERROR_STAT_RMW_INVALID_ADDRESS_INPLACE (CRIME_MC_MEM_ERROR_STAT_RMW_INVALID_ADDRESS_MASK << CRIME_MC_MEM_ERROR_STAT_RMW_INVALID_ADDRESS_SHIFT)
#define CRIME_MC_MEM_ERROR_STAT_WRITE_INVALID_ADDRESS_SHIFT 26 /* established */
#define CRIME_MC_MEM_ERROR_STAT_WRITE_INVALID_ADDRESS_MASK 0x1ull
#define CRIME_MC_MEM_ERROR_STAT_WRITE_INVALID_ADDRESS_INPLACE (CRIME_MC_MEM_ERROR_STAT_WRITE_INVALID_ADDRESS_MASK << CRIME_MC_MEM_ERROR_STAT_WRITE_INVALID_ADDRESS_SHIFT)
#define CRIME_MC_MEM_ERROR_STAT_READ_INVALID_ADDRESS_SHIFT 25 /* established */
#define CRIME_MC_MEM_ERROR_STAT_READ_INVALID_ADDRESS_MASK 0x1ull
#define CRIME_MC_MEM_ERROR_STAT_READ_INVALID_ADDRESS_INPLACE (CRIME_MC_MEM_ERROR_STAT_READ_INVALID_ADDRESS_MASK << CRIME_MC_MEM_ERROR_STAT_READ_INVALID_ADDRESS_SHIFT)
#define CRIME_MC_MEM_ERROR_STAT_RMW_ECC_READ_ERROR_SHIFT 24 /* established */
#define CRIME_MC_MEM_ERROR_STAT_RMW_ECC_READ_ERROR_MASK 0x1ull
#define CRIME_MC_MEM_ERROR_STAT_RMW_ECC_READ_ERROR_INPLACE (CRIME_MC_MEM_ERROR_STAT_RMW_ECC_READ_ERROR_MASK << CRIME_MC_MEM_ERROR_STAT_RMW_ECC_READ_ERROR_SHIFT)
#define CRIME_MC_MEM_ERROR_STAT_ECC_READ_ERROR_SHIFT 23 /* established */
#define CRIME_MC_MEM_ERROR_STAT_ECC_READ_ERROR_MASK  0x1ull
#define CRIME_MC_MEM_ERROR_STAT_ECC_READ_ERROR_INPLACE (CRIME_MC_MEM_ERROR_STAT_ECC_READ_ERROR_MASK << CRIME_MC_MEM_ERROR_STAT_ECC_READ_ERROR_SHIFT)
#define CRIME_MC_MEM_ERROR_STAT_MULTIPLE_HARD_ERRORS_SHIFT 22 /* established */
#define CRIME_MC_MEM_ERROR_STAT_MULTIPLE_HARD_ERRORS_MASK 0x1ull
#define CRIME_MC_MEM_ERROR_STAT_MULTIPLE_HARD_ERRORS_INPLACE (CRIME_MC_MEM_ERROR_STAT_MULTIPLE_HARD_ERRORS_MASK << CRIME_MC_MEM_ERROR_STAT_MULTIPLE_HARD_ERRORS_SHIFT)
#define CRIME_MC_MEM_ERROR_STAT_HARD_ERROR_SHIFT     21 /* established */
#define CRIME_MC_MEM_ERROR_STAT_HARD_ERROR_MASK      0x1ull
#define CRIME_MC_MEM_ERROR_STAT_HARD_ERROR_INPLACE (CRIME_MC_MEM_ERROR_STAT_HARD_ERROR_MASK << CRIME_MC_MEM_ERROR_STAT_HARD_ERROR_SHIFT)
#define CRIME_MC_MEM_ERROR_STAT_SOFT_ERROR_SHIFT     20 /* established */
#define CRIME_MC_MEM_ERROR_STAT_SOFT_ERROR_MASK      0x1ull
#define CRIME_MC_MEM_ERROR_STAT_SOFT_ERROR_INPLACE (CRIME_MC_MEM_ERROR_STAT_SOFT_ERROR_MASK << CRIME_MC_MEM_ERROR_STAT_SOFT_ERROR_SHIFT)
#define CRIME_MC_MEM_ERROR_STAT_CPU_ACCESS_SHIFT     18 /* established */
#define CRIME_MC_MEM_ERROR_STAT_CPU_ACCESS_MASK      0x1ull
#define CRIME_MC_MEM_ERROR_STAT_CPU_ACCESS_INPLACE (CRIME_MC_MEM_ERROR_STAT_CPU_ACCESS_MASK << CRIME_MC_MEM_ERROR_STAT_CPU_ACCESS_SHIFT)
#define CRIME_MC_MEM_ERROR_STAT_VICE_ACCESS_SHIFT    17 /* established */
#define CRIME_MC_MEM_ERROR_STAT_VICE_ACCESS_MASK     0x1ull
#define CRIME_MC_MEM_ERROR_STAT_VICE_ACCESS_INPLACE (CRIME_MC_MEM_ERROR_STAT_VICE_ACCESS_MASK << CRIME_MC_MEM_ERROR_STAT_VICE_ACCESS_SHIFT)
#define CRIME_MC_MEM_ERROR_STAT_GBE_ACCESS_SHIFT     16 /* established */
#define CRIME_MC_MEM_ERROR_STAT_GBE_ACCESS_MASK      0x1ull
#define CRIME_MC_MEM_ERROR_STAT_GBE_ACCESS_INPLACE (CRIME_MC_MEM_ERROR_STAT_GBE_ACCESS_MASK << CRIME_MC_MEM_ERROR_STAT_GBE_ACCESS_SHIFT)
#define CRIME_MC_MEM_ERROR_STAT_RE_ACCESS_SHIFT      15 /* established */
#define CRIME_MC_MEM_ERROR_STAT_RE_ACCESS_MASK       0x1ull
#define CRIME_MC_MEM_ERROR_STAT_RE_ACCESS_INPLACE (CRIME_MC_MEM_ERROR_STAT_RE_ACCESS_MASK << CRIME_MC_MEM_ERROR_STAT_RE_ACCESS_SHIFT)
#define CRIME_MC_MEM_ERROR_STAT_RE_SOURCE_ID_SHIFT   8 /* established */
#define CRIME_MC_MEM_ERROR_STAT_RE_SOURCE_ID_MASK    0x7full
#define CRIME_MC_MEM_ERROR_STAT_RE_SOURCE_ID_INPLACE (CRIME_MC_MEM_ERROR_STAT_RE_SOURCE_ID_MASK << CRIME_MC_MEM_ERROR_STAT_RE_SOURCE_ID_SHIFT)
#define CRIME_MC_MEM_ERROR_STAT_MACE_ACCESS_SHIFT    7 /* established */
#define CRIME_MC_MEM_ERROR_STAT_MACE_ACCESS_MASK     0x1ull
#define CRIME_MC_MEM_ERROR_STAT_MACE_ACCESS_INPLACE (CRIME_MC_MEM_ERROR_STAT_MACE_ACCESS_MASK << CRIME_MC_MEM_ERROR_STAT_MACE_ACCESS_SHIFT)
#define CRIME_MC_MEM_ERROR_STAT_MACE_SOURCE_ID_SHIFT 0 /* established */
#define CRIME_MC_MEM_ERROR_STAT_MACE_SOURCE_ID_MASK  0x7full
#define CRIME_MC_MEM_ERROR_STAT_MACE_SOURCE_ID_INPLACE (CRIME_MC_MEM_ERROR_STAT_MACE_SOURCE_ID_MASK << CRIME_MC_MEM_ERROR_STAT_MACE_SOURCE_ID_SHIFT)

/*
 * Memory error address. Resets to 0.
 */
/* mc_mem_error_addr: r64, space crime, reset unknown; CRIME 1.5 Specification,
 * Table 6-17, p. 6-34 */
#define CRIME_MC_MEM_ERROR_ADDR_OFFSET               0x258u /* established */
#define CRIME_MC_MEM_ERROR_ADDR_ADDRESS_SHIFT        0 /* established */
#define CRIME_MC_MEM_ERROR_ADDR_ADDRESS_MASK         0x3fffffffull
#define CRIME_MC_MEM_ERROR_ADDR_ADDRESS_INPLACE (CRIME_MC_MEM_ERROR_ADDR_ADDRESS_MASK << CRIME_MC_MEM_ERROR_ADDR_ADDRESS_SHIFT)

/*
 * ECC syndrome bits for the 256-bit memory word, one byte per 64-bit slice.
 * Resets to 0.
 */
/* mc_ecc_syndrome: r64, space crime, reset unknown; CRIME 1.5 Specification,
 * Table 6-18, p. 6-34 */
#define CRIME_MC_ECC_SYNDROME_OFFSET                 0x260u /* established */
#define CRIME_MC_ECC_SYNDROME_SYNDROME_255_192_SHIFT 24 /* established */
#define CRIME_MC_ECC_SYNDROME_SYNDROME_255_192_MASK  0xffull
#define CRIME_MC_ECC_SYNDROME_SYNDROME_255_192_INPLACE (CRIME_MC_ECC_SYNDROME_SYNDROME_255_192_MASK << CRIME_MC_ECC_SYNDROME_SYNDROME_255_192_SHIFT)
#define CRIME_MC_ECC_SYNDROME_SYNDROME_191_128_SHIFT 16 /* established */
#define CRIME_MC_ECC_SYNDROME_SYNDROME_191_128_MASK  0xffull
#define CRIME_MC_ECC_SYNDROME_SYNDROME_191_128_INPLACE (CRIME_MC_ECC_SYNDROME_SYNDROME_191_128_MASK << CRIME_MC_ECC_SYNDROME_SYNDROME_191_128_SHIFT)
#define CRIME_MC_ECC_SYNDROME_SYNDROME_127_64_SHIFT  8 /* established */
#define CRIME_MC_ECC_SYNDROME_SYNDROME_127_64_MASK   0xffull
#define CRIME_MC_ECC_SYNDROME_SYNDROME_127_64_INPLACE (CRIME_MC_ECC_SYNDROME_SYNDROME_127_64_MASK << CRIME_MC_ECC_SYNDROME_SYNDROME_127_64_SHIFT)
#define CRIME_MC_ECC_SYNDROME_SYNDROME_63_0_SHIFT    0 /* established */
#define CRIME_MC_ECC_SYNDROME_SYNDROME_63_0_MASK     0xffull
#define CRIME_MC_ECC_SYNDROME_SYNDROME_63_0_INPLACE (CRIME_MC_ECC_SYNDROME_SYNDROME_63_0_MASK << CRIME_MC_ECC_SYNDROME_SYNDROME_63_0_SHIFT)

/*
 * ECC check bits generated by the hardware for the 256-bit memory word, one
 * byte per 64-bit slice. Resets to 0.
 */
/* mc_ecc_check: r64, space crime, reset unknown; CRIME 1.5 Specification, Table
 * 6-19, p. 6-34 */
#define CRIME_MC_ECC_CHECK_OFFSET                    0x268u /* established */
#define CRIME_MC_ECC_CHECK_CHECK_255_192_SHIFT       24 /* established */
#define CRIME_MC_ECC_CHECK_CHECK_255_192_MASK        0xffull
#define CRIME_MC_ECC_CHECK_CHECK_255_192_INPLACE (CRIME_MC_ECC_CHECK_CHECK_255_192_MASK << CRIME_MC_ECC_CHECK_CHECK_255_192_SHIFT)
#define CRIME_MC_ECC_CHECK_CHECK_191_128_SHIFT       16 /* established */
#define CRIME_MC_ECC_CHECK_CHECK_191_128_MASK        0xffull
#define CRIME_MC_ECC_CHECK_CHECK_191_128_INPLACE (CRIME_MC_ECC_CHECK_CHECK_191_128_MASK << CRIME_MC_ECC_CHECK_CHECK_191_128_SHIFT)
#define CRIME_MC_ECC_CHECK_CHECK_127_64_SHIFT        8 /* established */
#define CRIME_MC_ECC_CHECK_CHECK_127_64_MASK         0xffull
#define CRIME_MC_ECC_CHECK_CHECK_127_64_INPLACE (CRIME_MC_ECC_CHECK_CHECK_127_64_MASK << CRIME_MC_ECC_CHECK_CHECK_127_64_SHIFT)
#define CRIME_MC_ECC_CHECK_CHECK_63_0_SHIFT          0 /* established */
#define CRIME_MC_ECC_CHECK_CHECK_63_0_MASK           0xffull
#define CRIME_MC_ECC_CHECK_CHECK_63_0_INPLACE (CRIME_MC_ECC_CHECK_CHECK_63_0_MASK << CRIME_MC_ECC_CHECK_CHECK_63_0_SHIFT)

/*
 * ECC replacement check bits, used in place of the generated check bits when
 * ecc_replacement_select is set. The one byte is replicated four times to make
 * the 32 check bits. Resets to 0.
 */
/* mc_ecc_replace: rw64, space crime, reset unknown; CRIME 1.5 Specification,
 * Table 6-20, p. 6-35 */
#define CRIME_MC_ECC_REPLACE_OFFSET                  0x270u /* established */
#define CRIME_MC_ECC_REPLACE_REPLACEMENT_CHECK_SHIFT 0 /* established */
#define CRIME_MC_ECC_REPLACE_REPLACEMENT_CHECK_MASK  0xffull
#define CRIME_MC_ECC_REPLACE_REPLACEMENT_CHECK_INPLACE (CRIME_MC_ECC_REPLACE_REPLACEMENT_CHECK_MASK << CRIME_MC_ECC_REPLACE_REPLACEMENT_CHECK_SHIFT)

/*
 * CPU/VICE error status at the CRIME 1.5 location, moved to its own 16K page so
 * that user programs can map it without the rest of the CPU interface. Set by
 * hardware and cleared by software. The write-parity flags are no longer
 * supported because SysADC is not used in CRIME 1.5. The address field is
 * marked as new in 1.5 if it can be implemented, and its reset is XX.
 */
/* crm_cpu_error_stat: rw64, space crime, reset unknown; CRIME 1.5
 * Specification, Table 5-17, p. 5-32, and the note on Table 5-7 */
#define CRIME_CRM_CPU_ERROR_STAT_OFFSET              0x4048u /* established */
#define CRIME_CRM_CPU_ERROR_STAT_PIO_ADDRESS_39_34_SHIFT 3 /* established */
#define CRIME_CRM_CPU_ERROR_STAT_PIO_ADDRESS_39_34_MASK 0x3full
#define CRIME_CRM_CPU_ERROR_STAT_PIO_ADDRESS_39_34_INPLACE (CRIME_CRM_CPU_ERROR_STAT_PIO_ADDRESS_39_34_MASK << CRIME_CRM_CPU_ERROR_STAT_PIO_ADDRESS_39_34_SHIFT)
#define CRIME_CRM_CPU_ERROR_STAT_CPU_ILLEGAL_ADDRESS_SHIFT 2 /* established */
#define CRIME_CRM_CPU_ERROR_STAT_CPU_ILLEGAL_ADDRESS_MASK 0x1ull
#define CRIME_CRM_CPU_ERROR_STAT_CPU_ILLEGAL_ADDRESS_INPLACE (CRIME_CRM_CPU_ERROR_STAT_CPU_ILLEGAL_ADDRESS_MASK << CRIME_CRM_CPU_ERROR_STAT_CPU_ILLEGAL_ADDRESS_SHIFT)
#define CRIME_CRM_CPU_ERROR_STAT_VICE_WRITE_PARITY_SHIFT 1 /* established */
#define CRIME_CRM_CPU_ERROR_STAT_VICE_WRITE_PARITY_MASK 0x1ull
#define CRIME_CRM_CPU_ERROR_STAT_VICE_WRITE_PARITY_INPLACE (CRIME_CRM_CPU_ERROR_STAT_VICE_WRITE_PARITY_MASK << CRIME_CRM_CPU_ERROR_STAT_VICE_WRITE_PARITY_SHIFT)
#define CRIME_CRM_CPU_ERROR_STAT_CPU_WRITE_PARITY_SHIFT 0 /* established */
#define CRIME_CRM_CPU_ERROR_STAT_CPU_WRITE_PARITY_MASK 0x1ull
#define CRIME_CRM_CPU_ERROR_STAT_CPU_WRITE_PARITY_INPLACE (CRIME_CRM_CPU_ERROR_STAT_CPU_WRITE_PARITY_MASK << CRIME_CRM_CPU_ERROR_STAT_CPU_WRITE_PARITY_SHIFT)

#endif /* CRIME_GEN_H */
