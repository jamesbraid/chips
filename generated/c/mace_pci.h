/* generated from devices/mace_pci/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 90e5bc9dee54bcc802bfa5b078bc6fc3a89e470cf1c7a7dbc7a90163f2459e1d */
/* O2 MACE PCI host bridge control registers */
#ifndef MACE_PCI_GEN_H
#define MACE_PCI_GEN_H

#include <stdint.h>


/*
 * Captured address of a PCI error. Valid only while one of the four Error
 * Address Type flags, bits 16 to 19 of the error flags register, is set
 * (established, printed page 162).
 */
/* error_addr: r32, reset 0x0; census: 5 sites, 4 routines */
#define MACE_PCI_ERROR_ADDR_OFFSET                   0x0u /* established */

/*
 * Error flags. Bits 23 to 31 and bit 4 clear when written as zero; writing one
 * preserves them (established, printed page 162). Each of bits 28 to 31 has an
 * address-valid partner at bits 16 to 19 (bit 28 with 16, through bit 31 with
 * 19). Clearing an error bit also clears its partner. The error address then
 * keeps its value but is invalid until another qualifying error (established,
 * printed pages 162 and 163).
 */
/* error_flags: rw32, reset 0x6; census: 32 sites, 17 routines */
#define MACE_PCI_ERROR_FLAGS_OFFSET                  0x4u /* established */
#define MACE_PCI_ERROR_FLAGS_MASTER_ABORT_SHIFT      31 /* established */
#define MACE_PCI_ERROR_FLAGS_MASTER_ABORT_MASK       0x1u
#define MACE_PCI_ERROR_FLAGS_MASTER_ABORT_INPLACE (MACE_PCI_ERROR_FLAGS_MASTER_ABORT_MASK << MACE_PCI_ERROR_FLAGS_MASTER_ABORT_SHIFT)
#define MACE_PCI_ERROR_FLAGS_TARGET_ABORT_SHIFT      30 /* established */
#define MACE_PCI_ERROR_FLAGS_TARGET_ABORT_MASK       0x1u
#define MACE_PCI_ERROR_FLAGS_TARGET_ABORT_INPLACE (MACE_PCI_ERROR_FLAGS_TARGET_ABORT_MASK << MACE_PCI_ERROR_FLAGS_TARGET_ABORT_SHIFT)
#define MACE_PCI_ERROR_FLAGS_DATA_PARITY_SHIFT       29 /* established */
#define MACE_PCI_ERROR_FLAGS_DATA_PARITY_MASK        0x1u
#define MACE_PCI_ERROR_FLAGS_DATA_PARITY_INPLACE (MACE_PCI_ERROR_FLAGS_DATA_PARITY_MASK << MACE_PCI_ERROR_FLAGS_DATA_PARITY_SHIFT)
#define MACE_PCI_ERROR_FLAGS_RETRY_SHIFT             28 /* established */
#define MACE_PCI_ERROR_FLAGS_RETRY_MASK              0x1u
#define MACE_PCI_ERROR_FLAGS_RETRY_INPLACE (MACE_PCI_ERROR_FLAGS_RETRY_MASK << MACE_PCI_ERROR_FLAGS_RETRY_SHIFT)
#define MACE_PCI_ERROR_FLAGS_ILLEGAL_HOST_TRANSACTION_SHIFT 27 /* established */
#define MACE_PCI_ERROR_FLAGS_ILLEGAL_HOST_TRANSACTION_MASK 0x1u
#define MACE_PCI_ERROR_FLAGS_ILLEGAL_HOST_TRANSACTION_INPLACE (MACE_PCI_ERROR_FLAGS_ILLEGAL_HOST_TRANSACTION_MASK << MACE_PCI_ERROR_FLAGS_ILLEGAL_HOST_TRANSACTION_SHIFT)
#define MACE_PCI_ERROR_FLAGS_SYSTEM_ERROR_SHIFT      26 /* established */
#define MACE_PCI_ERROR_FLAGS_SYSTEM_ERROR_MASK       0x1u
#define MACE_PCI_ERROR_FLAGS_SYSTEM_ERROR_INPLACE (MACE_PCI_ERROR_FLAGS_SYSTEM_ERROR_MASK << MACE_PCI_ERROR_FLAGS_SYSTEM_ERROR_SHIFT)
#define MACE_PCI_ERROR_FLAGS_INTERRUPT_TEST_SHIFT    25 /* established */
#define MACE_PCI_ERROR_FLAGS_INTERRUPT_TEST_MASK     0x1u
#define MACE_PCI_ERROR_FLAGS_INTERRUPT_TEST_INPLACE (MACE_PCI_ERROR_FLAGS_INTERRUPT_TEST_MASK << MACE_PCI_ERROR_FLAGS_INTERRUPT_TEST_SHIFT)
#define MACE_PCI_ERROR_FLAGS_PARITY_SHIFT            24 /* established */
#define MACE_PCI_ERROR_FLAGS_PARITY_MASK             0x1u
#define MACE_PCI_ERROR_FLAGS_PARITY_INPLACE (MACE_PCI_ERROR_FLAGS_PARITY_MASK << MACE_PCI_ERROR_FLAGS_PARITY_SHIFT)
#define MACE_PCI_ERROR_FLAGS_READ_BUFFER_OVERRUN_SHIFT 23 /* established */
#define MACE_PCI_ERROR_FLAGS_READ_BUFFER_OVERRUN_MASK 0x1u
#define MACE_PCI_ERROR_FLAGS_READ_BUFFER_OVERRUN_INPLACE (MACE_PCI_ERROR_FLAGS_READ_BUFFER_OVERRUN_MASK << MACE_PCI_ERROR_FLAGS_READ_BUFFER_OVERRUN_SHIFT)
#define MACE_PCI_ERROR_FLAGS_SIGNALED_SYSTEM_ERROR_SHIFT 22 /* established */
#define MACE_PCI_ERROR_FLAGS_SIGNALED_SYSTEM_ERROR_MASK 0x1u
#define MACE_PCI_ERROR_FLAGS_SIGNALED_SYSTEM_ERROR_INPLACE (MACE_PCI_ERROR_FLAGS_SIGNALED_SYSTEM_ERROR_MASK << MACE_PCI_ERROR_FLAGS_SIGNALED_SYSTEM_ERROR_SHIFT)
#define MACE_PCI_ERROR_FLAGS_MEMORY_SPACE_ADDR_SHIFT 21 /* established */
#define MACE_PCI_ERROR_FLAGS_MEMORY_SPACE_ADDR_MASK  0x1u
#define MACE_PCI_ERROR_FLAGS_MEMORY_SPACE_ADDR_INPLACE (MACE_PCI_ERROR_FLAGS_MEMORY_SPACE_ADDR_MASK << MACE_PCI_ERROR_FLAGS_MEMORY_SPACE_ADDR_SHIFT)
#define MACE_PCI_ERROR_FLAGS_CONFIG_SPACE_ADDR_SHIFT 20 /* established */
#define MACE_PCI_ERROR_FLAGS_CONFIG_SPACE_ADDR_MASK  0x1u
#define MACE_PCI_ERROR_FLAGS_CONFIG_SPACE_ADDR_INPLACE (MACE_PCI_ERROR_FLAGS_CONFIG_SPACE_ADDR_MASK << MACE_PCI_ERROR_FLAGS_CONFIG_SPACE_ADDR_SHIFT)
#define MACE_PCI_ERROR_FLAGS_MASTER_ABORT_ADDR_SHIFT 19 /* established */
#define MACE_PCI_ERROR_FLAGS_MASTER_ABORT_ADDR_MASK  0x1u
#define MACE_PCI_ERROR_FLAGS_MASTER_ABORT_ADDR_INPLACE (MACE_PCI_ERROR_FLAGS_MASTER_ABORT_ADDR_MASK << MACE_PCI_ERROR_FLAGS_MASTER_ABORT_ADDR_SHIFT)
#define MACE_PCI_ERROR_FLAGS_ERROR_ADDR_TARGET_ABORT_SHIFT 18 /* established */
#define MACE_PCI_ERROR_FLAGS_ERROR_ADDR_TARGET_ABORT_MASK 0x1u
#define MACE_PCI_ERROR_FLAGS_ERROR_ADDR_TARGET_ABORT_INPLACE (MACE_PCI_ERROR_FLAGS_ERROR_ADDR_TARGET_ABORT_MASK << MACE_PCI_ERROR_FLAGS_ERROR_ADDR_TARGET_ABORT_SHIFT)
#define MACE_PCI_ERROR_FLAGS_ERROR_ADDR_DATA_PARITY_SHIFT 17 /* established */
#define MACE_PCI_ERROR_FLAGS_ERROR_ADDR_DATA_PARITY_MASK 0x1u
#define MACE_PCI_ERROR_FLAGS_ERROR_ADDR_DATA_PARITY_INPLACE (MACE_PCI_ERROR_FLAGS_ERROR_ADDR_DATA_PARITY_MASK << MACE_PCI_ERROR_FLAGS_ERROR_ADDR_DATA_PARITY_SHIFT)
#define MACE_PCI_ERROR_FLAGS_ERROR_ADDR_RETRY_SHIFT  16 /* established */
#define MACE_PCI_ERROR_FLAGS_ERROR_ADDR_RETRY_MASK   0x1u
#define MACE_PCI_ERROR_FLAGS_ERROR_ADDR_RETRY_INPLACE (MACE_PCI_ERROR_FLAGS_ERROR_ADDR_RETRY_MASK << MACE_PCI_ERROR_FLAGS_ERROR_ADDR_RETRY_SHIFT)
#define MACE_PCI_ERROR_FLAGS_SIGNALED_TARGET_ABORT_SHIFT 4 /* established */
#define MACE_PCI_ERROR_FLAGS_SIGNALED_TARGET_ABORT_MASK 0x1u
#define MACE_PCI_ERROR_FLAGS_SIGNALED_TARGET_ABORT_INPLACE (MACE_PCI_ERROR_FLAGS_SIGNALED_TARGET_ABORT_MASK << MACE_PCI_ERROR_FLAGS_SIGNALED_TARGET_ABORT_SHIFT)
#define MACE_PCI_ERROR_FLAGS_DEVSEL_TIMING_SHIFT     2 /* established */
#define MACE_PCI_ERROR_FLAGS_DEVSEL_TIMING_MASK      0x3u
#define MACE_PCI_ERROR_FLAGS_DEVSEL_TIMING_INPLACE (MACE_PCI_ERROR_FLAGS_DEVSEL_TIMING_MASK << MACE_PCI_ERROR_FLAGS_DEVSEL_TIMING_SHIFT)
#define MACE_PCI_ERROR_FLAGS_FAST_BACK_TO_BACK_SHIFT 1 /* established */
#define MACE_PCI_ERROR_FLAGS_FAST_BACK_TO_BACK_MASK  0x1u
#define MACE_PCI_ERROR_FLAGS_FAST_BACK_TO_BACK_INPLACE (MACE_PCI_ERROR_FLAGS_FAST_BACK_TO_BACK_MASK << MACE_PCI_ERROR_FLAGS_FAST_BACK_TO_BACK_SHIFT)
#define MACE_PCI_ERROR_FLAGS_CAPABLE_66MHZ_SHIFT     0 /* established */
#define MACE_PCI_ERROR_FLAGS_CAPABLE_66MHZ_MASK      0x1u
#define MACE_PCI_ERROR_FLAGS_CAPABLE_66MHZ_INPLACE (MACE_PCI_ERROR_FLAGS_CAPABLE_66MHZ_MASK << MACE_PCI_ERROR_FLAGS_CAPABLE_66MHZ_SHIFT)

/*
 * Enables for the PCI inputs (bits 0 to 7), SERR_N signalling (bit 8),
 * parity-error response (bit 10) and the error interrupts (bits 24 to 31).
 * Every bit resets to zero (established, printed pages 164 and 165, Table 85).
 * Bit 9 is reserved on revision 0 and an arbiter control on revision 1. Input n
 * of bits 0 to 7 reaches CRIME bit 8 plus n, and PCI error conditions reach
 * CRIME bit 7 (established, printed page 179).
 */
/* control: rw32, reset 0x0; census: 9 sites, 5 routines */
#define MACE_PCI_CONTROL_OFFSET                      0x8u /* established */
#define MACE_PCI_CONTROL_ERROR_ENABLE_SHIFT          24 /* established */
#define MACE_PCI_CONTROL_ERROR_ENABLE_MASK           0xffu
#define MACE_PCI_CONTROL_ERROR_ENABLE_INPLACE (MACE_PCI_CONTROL_ERROR_ENABLE_MASK << MACE_PCI_CONTROL_ERROR_ENABLE_SHIFT)
#define MACE_PCI_CONTROL_READ_BUFFER_INVAL_SHIFT     16 /* established */
#define MACE_PCI_CONTROL_READ_BUFFER_INVAL_MASK      0xffu
#define MACE_PCI_CONTROL_READ_BUFFER_INVAL_INPLACE (MACE_PCI_CONTROL_READ_BUFFER_INVAL_MASK << MACE_PCI_CONTROL_READ_BUFFER_INVAL_SHIFT)
#define MACE_PCI_CONTROL_PARK_LAST_IN_USE_SHIFT      15 /* established */
#define MACE_PCI_CONTROL_PARK_LAST_IN_USE_MASK       0x1u
#define MACE_PCI_CONTROL_PARK_LAST_IN_USE_INPLACE (MACE_PCI_CONTROL_PARK_LAST_IN_USE_MASK << MACE_PCI_CONTROL_PARK_LAST_IN_USE_SHIFT)
#define MACE_PCI_CONTROL_ARB_N5_SHIFT                14 /* established */
#define MACE_PCI_CONTROL_ARB_N5_MASK                 0x1u
#define MACE_PCI_CONTROL_ARB_N5_INPLACE (MACE_PCI_CONTROL_ARB_N5_MASK << MACE_PCI_CONTROL_ARB_N5_SHIFT)
#define MACE_PCI_CONTROL_ARB_N4_SHIFT                13 /* established */
#define MACE_PCI_CONTROL_ARB_N4_MASK                 0x1u
#define MACE_PCI_CONTROL_ARB_N4_INPLACE (MACE_PCI_CONTROL_ARB_N4_MASK << MACE_PCI_CONTROL_ARB_N4_SHIFT)
#define MACE_PCI_CONTROL_ARB_N3_SHIFT                12 /* established */
#define MACE_PCI_CONTROL_ARB_N3_MASK                 0x1u
#define MACE_PCI_CONTROL_ARB_N3_INPLACE (MACE_PCI_CONTROL_ARB_N3_MASK << MACE_PCI_CONTROL_ARB_N3_SHIFT)
#define MACE_PCI_CONTROL_READ_MULTIPLE_SHIFT         11 /* established */
#define MACE_PCI_CONTROL_READ_MULTIPLE_MASK          0x1u
#define MACE_PCI_CONTROL_READ_MULTIPLE_INPLACE (MACE_PCI_CONTROL_READ_MULTIPLE_MASK << MACE_PCI_CONTROL_READ_MULTIPLE_SHIFT)
#define MACE_PCI_CONTROL_PARITY_RESPONSE_SHIFT       10 /* established */
#define MACE_PCI_CONTROL_PARITY_RESPONSE_MASK        0x1u
#define MACE_PCI_CONTROL_PARITY_RESPONSE_INPLACE (MACE_PCI_CONTROL_PARITY_RESPONSE_MASK << MACE_PCI_CONTROL_PARITY_RESPONSE_SHIFT)
#define MACE_PCI_CONTROL_ARB_N6_SHIFT                9 /* established */
#define MACE_PCI_CONTROL_ARB_N6_MASK                 0x1u
#define MACE_PCI_CONTROL_ARB_N6_INPLACE (MACE_PCI_CONTROL_ARB_N6_MASK << MACE_PCI_CONTROL_ARB_N6_SHIFT)
#define MACE_PCI_CONTROL_SERR_ENABLE_SHIFT           8 /* established */
#define MACE_PCI_CONTROL_SERR_ENABLE_MASK            0x1u
#define MACE_PCI_CONTROL_SERR_ENABLE_INPLACE (MACE_PCI_CONTROL_SERR_ENABLE_MASK << MACE_PCI_CONTROL_SERR_ENABLE_SHIFT)
#define MACE_PCI_CONTROL_IRQ_ENABLE_SHIFT            0 /* established */
#define MACE_PCI_CONTROL_IRQ_ENABLE_MASK             0xffu
#define MACE_PCI_CONTROL_IRQ_ENABLE_INPLACE (MACE_PCI_CONTROL_IRQ_ENABLE_MASK << MACE_PCI_CONTROL_IRQ_ENABLE_SHIFT)

/*
 * Read-buffer flush and revision. Reads return 1 for MACE 2.0 and 0 for the
 * first MACE, revision 1.0 (established, printed page 165). Any write requests
 * buffer invalidation, whatever value it carries (established, printed page
 * 165). Table 82 prints reset 0 for the register and table 86 prints "Rev.
 * Info"; a read returns the revision, so no reset value applies.
 */
/* rev: rw32, reset unknown; census: 4 sites, 4 routines */
#define MACE_PCI_REV_OFFSET                          0xcu /* established */

/*
 * Configuration address port, PCI mechanism 1, bus zero on the directly
 * attached bus. Write-only, word accesses only (established, printed page 162,
 * Table 82).
 */
/* config_addr: w32, reset unknown; census: 15 sites, 6 routines */
#define MACE_PCI_CONFIG_ADDR_OFFSET                  0xcf8u /* established */

/*
 * Configuration data port. Accepts 8-, 16-, 24- or 32-bit data access. A
 * missing device gives a master abort, and the specification gives no value to
 * return for it (established, printed pages 161 to 163).
 */
/* config_data: rw32, reset unknown; census: 25 sites, 6 routines */
#define MACE_PCI_CONFIG_DATA_OFFSET                  0xcfcu /* established */

/* established */
#define MACE_PCI_BASE                                0x1f080000u

#endif /* MACE_PCI_GEN_H */
