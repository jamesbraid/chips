/* generated from devices/isp1040/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 22f6b7c914bec1222ea700182e37a4f9f83f15fc4df5c733d766a1fca4965a5e */
/* QLogic ISP1040 family SCSI host adapter (PCI 1077:1020), register and mailbox
 * contract */
#ifndef ISP1040_GEN_H
#define ISP1040_GEN_H

#include <stdint.h>


/*
 * Low half of the identity word. The reset value is not stated by any source.
 */
/* id_l: r16, reset unknown; Linux qla1280 driver header device register layout
 */
#define ISP1040_ID_L_OFFSET                          0x0u /* established */

/*
 * High half of the identity word. The reset value is not stated by any source.
 */
/* id_h: r16, reset unknown; Linux qla1280 driver header device register layout
 */
#define ISP1040_ID_H_OFFSET                          0x2u /* established */

/*
 * Configuration 0. Its low four bits hold the hardware revision. Linux compares
 * that revision with the 1040A value only, to decide whether to set the FIFO
 * threshold. Linux does not use it to name the part.
 */
/* cfg_0: r16, reset unknown; Linux qla1280 driver header device register
 * layout; qla1280 driver hardware revision test */
#define ISP1040_CFG_0_OFFSET                         0x4u /* established */
#define ISP1040_CFG_0_HW_REVISION_SHIFT              0 /* established */
#define ISP1040_CFG_0_HW_REVISION_MASK               0xfu
#define ISP1040_CFG_0_HW_REVISION_INPLACE (ISP1040_CFG_0_HW_REVISION_MASK << ISP1040_CFG_0_HW_REVISION_SHIFT)

/*
 * Configuration 1: FIFO threshold, burst enable and the register-bank select,
 * written by the drivers at start-up. IRIX writes 0x44 (burst enable and a
 * 128-byte extended threshold).
 */
/* cfg_1: rw16, reset unknown; Linux qla1280 driver header device register
 * layout */
#define ISP1040_CFG_1_OFFSET                         0x6u /* established */
#define ISP1040_CFG_1_EXTENDED_FIFO_SHIFT            4 /* established */
#define ISP1040_CFG_1_EXTENDED_FIFO_MASK             0xfu
#define ISP1040_CFG_1_EXTENDED_FIFO_INPLACE (ISP1040_CFG_1_EXTENDED_FIFO_MASK << ISP1040_CFG_1_EXTENDED_FIFO_SHIFT)
#define ISP1040_CFG_1_SXP_SELECT_SHIFT               3 /* established */
#define ISP1040_CFG_1_SXP_SELECT_MASK                0x1u
#define ISP1040_CFG_1_SXP_SELECT_INPLACE (ISP1040_CFG_1_SXP_SELECT_MASK << ISP1040_CFG_1_SXP_SELECT_SHIFT)
#define ISP1040_CFG_1_BURST_ENABLE_SHIFT             2 /* established */
#define ISP1040_CFG_1_BURST_ENABLE_MASK              0x1u
#define ISP1040_CFG_1_BURST_ENABLE_INPLACE (ISP1040_CFG_1_BURST_ENABLE_MASK << ISP1040_CFG_1_BURST_ENABLE_SHIFT)
#define ISP1040_CFG_1_FIFO_CONTROL_SHIFT             0 /* established */
#define ISP1040_CFG_1_FIFO_CONTROL_MASK              0x3u
#define ISP1040_CFG_1_FIFO_CONTROL_INPLACE (ISP1040_CFG_1_FIFO_CONTROL_MASK << ISP1040_CFG_1_FIFO_CONTROL_SHIFT)

/*
 * Bus interface control. It holds the soft reset bit, the interrupt enables and
 * the flash BIOS controls.
 */
/* ictrl: rw16, reset unknown; Linux qla1280 driver header device register
 * layout and its use in qla1280 driver */
#define ISP1040_ICTRL_OFFSET                         0x8u /* established */
#define ISP1040_ICTRL_FLASH_UPPER_SHIFT              9 /* inferred */
#define ISP1040_ICTRL_FLASH_UPPER_MASK               0x1u
#define ISP1040_ICTRL_FLASH_UPPER_INPLACE (ISP1040_ICTRL_FLASH_UPPER_MASK << ISP1040_ICTRL_FLASH_UPPER_SHIFT)
#define ISP1040_ICTRL_FLASH_ENABLE_SHIFT             8 /* inferred */
#define ISP1040_ICTRL_FLASH_ENABLE_MASK              0x1u
#define ISP1040_ICTRL_FLASH_ENABLE_INPLACE (ISP1040_ICTRL_FLASH_ENABLE_MASK << ISP1040_ICTRL_FLASH_ENABLE_SHIFT)
#define ISP1040_ICTRL_RISC_INT_ENABLE_SHIFT          2 /* established */
#define ISP1040_ICTRL_RISC_INT_ENABLE_MASK           0x1u
#define ISP1040_ICTRL_RISC_INT_ENABLE_INPLACE (ISP1040_ICTRL_RISC_INT_ENABLE_MASK << ISP1040_ICTRL_RISC_INT_ENABLE_SHIFT)
#define ISP1040_ICTRL_INT_ENABLE_SHIFT               1 /* established */
#define ISP1040_ICTRL_INT_ENABLE_MASK                0x1u
#define ISP1040_ICTRL_INT_ENABLE_INPLACE (ISP1040_ICTRL_INT_ENABLE_MASK << ISP1040_ICTRL_INT_ENABLE_SHIFT)
#define ISP1040_ICTRL_SOFT_RESET_SHIFT               0 /* established */
#define ISP1040_ICTRL_SOFT_RESET_MASK                0x1u
#define ISP1040_ICTRL_SOFT_RESET_INPLACE (ISP1040_ICTRL_SOFT_RESET_MASK << ISP1040_ICTRL_SOFT_RESET_SHIFT)

/*
 * Interface status. Bit 2 is the RISC interrupt and bit 1 the PCI interrupt;
 * bit 3 is a SXP error interrupt named by IRIX. The interrupt line follows
 * these bits; other bits and the reset value are unknown.
 */
/* istatus: r16, reset unknown; Linux qla1280 driver header device register
 * layout */
#define ISP1040_ISTATUS_OFFSET                       0xau /* established */
#define ISP1040_ISTATUS_SXP_ERROR_INT_SHIFT          3 /* established */
#define ISP1040_ISTATUS_SXP_ERROR_INT_MASK           0x1u
#define ISP1040_ISTATUS_SXP_ERROR_INT_INPLACE (ISP1040_ISTATUS_SXP_ERROR_INT_MASK << ISP1040_ISTATUS_SXP_ERROR_INT_SHIFT)
#define ISP1040_ISTATUS_RISC_INT_SHIFT               2 /* established */
#define ISP1040_ISTATUS_RISC_INT_MASK                0x1u
#define ISP1040_ISTATUS_RISC_INT_INPLACE (ISP1040_ISTATUS_RISC_INT_MASK << ISP1040_ISTATUS_RISC_INT_SHIFT)
#define ISP1040_ISTATUS_PCI_INT_SHIFT                1 /* inferred */
#define ISP1040_ISTATUS_PCI_INT_MASK                 0x1u
#define ISP1040_ISTATUS_PCI_INT_INPLACE (ISP1040_ISTATUS_PCI_INT_MASK << ISP1040_ISTATUS_PCI_INT_SHIFT)

/*
 * Semaphore register. Bit 0 is the mailbox-result lock: set means mailbox 0
 * holds a posted status, and the interrupt handler writes 0 to release it. Bit
 * 1 is named by IRIX and its meaning is unknown.
 */
/* semaphore: rw16, reset unknown; Linux qla1280 driver header device register
 * layout */
#define ISP1040_SEMAPHORE_OFFSET                     0xcu /* established */
#define ISP1040_SEMAPHORE_STATUS_SHIFT               1 /* unknown */
#define ISP1040_SEMAPHORE_STATUS_MASK                0x1u
#define ISP1040_SEMAPHORE_STATUS_INPLACE (ISP1040_SEMAPHORE_STATUS_MASK << ISP1040_SEMAPHORE_STATUS_SHIFT)
#define ISP1040_SEMAPHORE_LOCK_SHIFT                 0 /* established */
#define ISP1040_SEMAPHORE_LOCK_MASK                  0x1u
#define ISP1040_SEMAPHORE_LOCK_INPLACE (ISP1040_SEMAPHORE_LOCK_MASK << ISP1040_SEMAPHORE_LOCK_SHIFT)

/*
 * Serial NVRAM interface register. Linux names its clock, select, data-out and
 * data-in bits.
 */
/* nvram: rw16, reset unknown; Linux qla1280 driver header device register
 * layout */
#define ISP1040_NVRAM_OFFSET                         0xeu /* established */

/*
 * Flash BIOS data. Linux and OpenBSD both name it for this part. The NetBSD
 * driver assigns the same offset to request-queue pointers for a later chip
 * generation, so the naming rests on two drivers and is not confirmed by a
 * manual.
 */
/* flash_data: rw16, reset unknown; Linux qla1280 driver header and OpenBSD qlw
 * driver header, both naming the flash data word */
#define ISP1040_FLASH_DATA_OFFSET                    0x10u /* inferred */

/*
 * Flash BIOS address. The same naming and the same two-driver footing as the
 * flash data word.
 */
/* flash_address: rw16, reset unknown; Linux qla1280 driver header and OpenBSD
 * qlw driver header, both naming the flash address word */
#define ISP1040_FLASH_ADDRESS_OFFSET                 0x12u /* inferred */

/*
 * Eight 16-bit mailbox registers, mailboxes 0 to 7 at 0x70 to 0x7e. Mailbox 0
 * carries the opcode of each command. The other mailboxes carry its operands
 * and results, and their meaning is given per opcode below.
 */
/* mailbox: rw16, reset unknown; Linux qla1280 driver header device register
 * layout (mailbox 0 at 0x70); OpenBSD QLW_MBOX_BASE_PCI */
#define ISP1040_MAILBOX_OFFSET                       0x70u /* established */
#define ISP1040_MAILBOX_COUNT                        8
#define ISP1040_MAILBOX_STRIDE                       2

/*
 * Host command and control. A write takes a command from bits 15:12: 1 reset
 * the RISC, 2 pause, 3 release, 5 set host interrupt, 7 clear the RISC
 * interrupt, 9 write-BIOS enable, A SRAM parity enable, E force a parity error.
 * A read returns state flags. The firmware load, the interrupt acknowledge and
 * the parity check go through it.
 */
/* hccr: rw16, reset unknown */
#define ISP1040_HCCR_OFFSET                          0xc0u /* established */
#define ISP1040_HCCR_COMMAND_SHIFT                   12 /* established */
#define ISP1040_HCCR_COMMAND_MASK                    0xfu
#define ISP1040_HCCR_COMMAND_INPLACE (ISP1040_HCCR_COMMAND_MASK << ISP1040_HCCR_COMMAND_SHIFT)
#define ISP1040_HCCR_PARITY_ERROR_SHIFT              10 /* established */
#define ISP1040_HCCR_PARITY_ERROR_MASK               0x1u
#define ISP1040_HCCR_PARITY_ERROR_INPLACE (ISP1040_HCCR_PARITY_ERROR_MASK << ISP1040_HCCR_PARITY_ERROR_SHIFT)
#define ISP1040_HCCR_HOST_INT_SHIFT                  7 /* established */
#define ISP1040_HCCR_HOST_INT_MASK                   0x1u
#define ISP1040_HCCR_HOST_INT_INPLACE (ISP1040_HCCR_HOST_INT_MASK << ISP1040_HCCR_HOST_INT_SHIFT)
#define ISP1040_HCCR_RISC_RESET_SHIFT                6 /* established */
#define ISP1040_HCCR_RISC_RESET_MASK                 0x1u
#define ISP1040_HCCR_RISC_RESET_INPLACE (ISP1040_HCCR_RISC_RESET_MASK << ISP1040_HCCR_RISC_RESET_SHIFT)
#define ISP1040_HCCR_RISC_PAUSED_SHIFT               5 /* established */
#define ISP1040_HCCR_RISC_PAUSED_MASK                0x1u
#define ISP1040_HCCR_RISC_PAUSED_INPLACE (ISP1040_HCCR_RISC_PAUSED_MASK << ISP1040_HCCR_RISC_PAUSED_SHIFT)

#define ISP1040_ASYNC_BUS_RESET                      0x8001u /* established */
#define ISP1040_BUSES                                0x1u /* inferred */
#define ISP1040_DRIVER_SELECTION_TIMEOUT_DEFAULT     0xfau /* inferred */
#define ISP1040_ENTRY_TYPE_COMMAND_A64               0x9u /* established */
#define ISP1040_ENTRY_TYPE_STATUS                    0x3u /* established */
#define ISP1040_OP_ABOUT_FIRMWARE                    0x8u /* established */
#define ISP1040_OP_BUS_RESET                         0x18u /* established */
#define ISP1040_OP_DUMP_RAM                          0x3u /* established */
#define ISP1040_OP_DUMP_RAM_64                       0xau /* inferred */
#define ISP1040_OP_EXEC_FIRMWARE                     0x2u /* established */
#define ISP1040_OP_GET_TARGET_PARAMS                 0x28u /* established */
#define ISP1040_OP_INIT_REQUEST_QUEUE_64             0x52u /* established */
#define ISP1040_OP_INIT_RESPONSE_QUEUE_64            0x53u /* established */
#define ISP1040_OP_LOAD_RAM                          0x1u /* established */
#define ISP1040_OP_LOAD_RAM_64                       0x9u /* inferred */
#define ISP1040_OP_MAILBOX_REG_TEST                  0x6u /* established */
#define ISP1040_OP_READ_RAM_WORD                     0x5u /* established */
#define ISP1040_OP_SET_RESET_DELAY_PARAMS            0x3au /* established */
#define ISP1040_OP_SET_RETRY_COUNT                   0x32u /* established */
#define ISP1040_OP_SET_SELECTION_TIMEOUT             0x31u /* established */
#define ISP1040_OP_SET_TARGET_PARAMS                 0x38u /* established */
#define ISP1040_OP_VERIFY_CHECKSUM                   0x7u /* established */
#define ISP1040_OP_WRITE_RAM_WORD                    0x4u /* established */
#define ISP1040_PCI_REV_1040                         0x2u /* inferred */
#define ISP1040_PCI_REV_1040A                        0x3u /* inferred */
#define ISP1040_PCI_REV_1040B                        0x4u /* inferred */
#define ISP1040_PCI_REV_1040C                        0x5u /* inferred */
#define ISP1040_SCSI2_SELECTION_ABORT_US             0xc8u /* established */
#define ISP1040_SCSI2_SELECTION_TIMEOUT_MS           0xfau /* established */
#define ISP1040_STATE_GOT_BUS                        0x100u /* established */
#define ISP1040_STATE_GOT_SENSE                      0x2000u /* inferred */
#define ISP1040_STATE_GOT_TARGET                     0x200u /* established */
#define ISP1040_STATUS_COMP_INCOMPLETE               0x1u /* established */
#define ISP1040_STATUS_COMP_RESET                    0x4u /* established */
#define ISP1040_STATUS_ENTRY_COMP_STATUS_OFFSET      0xau /* established */
#define ISP1040_STATUS_ENTRY_SENSE_LENGTH_OFFSET     0x12u /* established */
#define ISP1040_STATUS_ENTRY_STATE_FLAGS_OFFSET      0xcu /* established */
#define ISP1040_STATUS_ENTRY_STATUS_FLAGS_OFFSET     0xeu /* established */
#define ISP1040_STATUS_FLAG_SELECTION_TIMEOUT        0x40u /* inferred */

#endif /* ISP1040_GEN_H */
