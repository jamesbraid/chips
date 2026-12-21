/* generated from devices/isp12160/registers.toml by defs-gen - do not edit,
 * change the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 2fb2e82a3b5d0e16e8a9229792591273e1043d0c73d8f29b2d032b65cfa93952 */
/* QLogic ISP12160 dual-channel Ultra3 SCSI host adapter (PCI 1077:1216), host
 * registers, mailbox protocol and queue entry formats */
#ifndef ISP12160_GEN_H
#define ISP12160_GEN_H

#include <stdint.h>


/*
 * Low half of the identity word. Reset value and contents are not stated by any
 * source read; no driver uses it.
 */
/* id_l: r16, reset unknown; Linux qla1280 driver header and driver; NetBSD isp
 * driver header; OpenBSD qlw driver header (the first 16-bit register of the
 * bus block, named id_l or BIU_ID_LO) */
#define ISP12160_ID_L_OFFSET                         0x0u /* inferred */

/*
 * High half of the identity word. Same footing as the low half.
 */
/* id_h: r16, reset unknown; Linux qla1280 driver header and driver; NetBSD isp
 * driver header; OpenBSD qlw driver header */
#define ISP12160_ID_H_OFFSET                         0x2u /* inferred */

/*
 * Configuration 0. For the ISP1040 family its low four bits are a revision. No
 * source says what they hold on the ISP12160, and no driver reads them there.
 */
/* cfg_0: r16, reset unknown; Linux qla1280 driver header and driver; NetBSD isp
 * driver header; OpenBSD qlw driver header; Linux and NetBSD read its low four
 * bits as the hardware revision of the ISP1040 family */
#define ISP12160_CFG_0_OFFSET                        0x4u /* inferred */

/*
 * Configuration 1: burst enable, PCI FIFO threshold and the register bank
 * select. IRIX writes 0x44 here (burst and the 128-byte threshold) with the
 * RISC paused, after a reset.
 */
/* cfg_1: rw16, reset unknown; IRIX 6.5 SCSI driver source; IRIX 6.5
 * Bedrock-class controller object ql_reset_interface; OpenBSD qlw and NetBSD
 * isp (burst, FIFO threshold and bank select) */
#define ISP12160_CFG_1_OFFSET                        0x6u /* established */
#define ISP12160_CFG_1_BANK_SELECT_SHIFT             8 /* inferred */
#define ISP12160_CFG_1_BANK_SELECT_MASK              0x3u
#define ISP12160_CFG_1_BANK_SELECT_INPLACE (ISP12160_CFG_1_BANK_SELECT_MASK << ISP12160_CFG_1_BANK_SELECT_SHIFT)
#define ISP12160_CFG_1_FIFO_THRESHOLD_SHIFT          4 /* established */
#define ISP12160_CFG_1_FIFO_THRESHOLD_MASK           0x7u
#define ISP12160_CFG_1_FIFO_THRESHOLD_INPLACE (ISP12160_CFG_1_FIFO_THRESHOLD_MASK << ISP12160_CFG_1_FIFO_THRESHOLD_SHIFT)
#define ISP12160_CFG_1_BURST_ENABLE_SHIFT            2 /* established */
#define ISP12160_CFG_1_BURST_ENABLE_MASK             0x1u
#define ISP12160_CFG_1_BURST_ENABLE_INPLACE (ISP12160_CFG_1_BURST_ENABLE_MASK << ISP12160_CFG_1_BURST_ENABLE_SHIFT)

/*
 * Bus interface control: soft reset and interrupt enables.
 */
/* ictrl: rw16, reset unknown; IRIX 6.5 SCSI driver source; Linux qla1280 driver
 * header and driver; NetBSD isp driver header; OpenBSD qlw driver header */
#define ISP12160_ICTRL_OFFSET                        0x8u /* established */
#define ISP12160_ICTRL_RISC_INT_ENABLE_SHIFT         2 /* established */
#define ISP12160_ICTRL_RISC_INT_ENABLE_MASK          0x1u
#define ISP12160_ICTRL_RISC_INT_ENABLE_INPLACE (ISP12160_ICTRL_RISC_INT_ENABLE_MASK << ISP12160_ICTRL_RISC_INT_ENABLE_SHIFT)
#define ISP12160_ICTRL_INT_ENABLE_SHIFT              1 /* established */
#define ISP12160_ICTRL_INT_ENABLE_MASK               0x1u
#define ISP12160_ICTRL_INT_ENABLE_INPLACE (ISP12160_ICTRL_INT_ENABLE_MASK << ISP12160_ICTRL_INT_ENABLE_SHIFT)
#define ISP12160_ICTRL_SOFT_RESET_SHIFT              0 /* established */
#define ISP12160_ICTRL_SOFT_RESET_MASK               0x1u
#define ISP12160_ICTRL_SOFT_RESET_INPLACE (ISP12160_ICTRL_SOFT_RESET_MASK << ISP12160_ICTRL_SOFT_RESET_SHIFT)

/*
 * Bus interface status: pending interrupt sources.
 */
/* istatus: r16, reset unknown; IRIX 6.5 SCSI driver source; Linux qla1280
 * driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header
 */
#define ISP12160_ISTATUS_OFFSET                      0xau /* established */
#define ISP12160_ISTATUS_PCI_64BIT_SLOT_SHIFT        14 /* inferred */
#define ISP12160_ISTATUS_PCI_64BIT_SLOT_MASK         0x1u
#define ISP12160_ISTATUS_PCI_64BIT_SLOT_INPLACE (ISP12160_ISTATUS_PCI_64BIT_SLOT_MASK << ISP12160_ISTATUS_PCI_64BIT_SLOT_SHIFT)
#define ISP12160_ISTATUS_RISC_INT_SHIFT              2 /* established */
#define ISP12160_ISTATUS_RISC_INT_MASK               0x1u
#define ISP12160_ISTATUS_RISC_INT_INPLACE (ISP12160_ISTATUS_RISC_INT_MASK << ISP12160_ISTATUS_RISC_INT_SHIFT)
#define ISP12160_ISTATUS_PCI_INT_SHIFT               1 /* established */
#define ISP12160_ISTATUS_PCI_INT_MASK                0x1u
#define ISP12160_ISTATUS_PCI_INT_INPLACE (ISP12160_ISTATUS_PCI_INT_MASK << ISP12160_ISTATUS_PCI_INT_SHIFT)

/*
 * Mailbox semaphore. The RISC sets bit 0 when it owns the mailbox registers for
 * a completion or asynchronous event; the host reads it in the interrupt
 * handler and writes zero to release the registers.
 */
/* semaphore: rw16, reset unknown; IRIX 6.5 SCSI driver source; Linux qla1280
 * driver header and driver; NetBSD isp driver header; OpenBSD qlw driver header
 */
#define ISP12160_SEMAPHORE_OFFSET                    0xcu /* established */
#define ISP12160_SEMAPHORE_STATUS_SHIFT              1 /* inferred */
#define ISP12160_SEMAPHORE_STATUS_MASK               0x1u
#define ISP12160_SEMAPHORE_STATUS_INPLACE (ISP12160_SEMAPHORE_STATUS_MASK << ISP12160_SEMAPHORE_STATUS_SHIFT)
#define ISP12160_SEMAPHORE_LOCK_SHIFT                0 /* established */
#define ISP12160_SEMAPHORE_LOCK_MASK                 0x1u
#define ISP12160_SEMAPHORE_LOCK_INPLACE (ISP12160_SEMAPHORE_LOCK_MASK << ISP12160_SEMAPHORE_LOCK_SHIFT)

/*
 * Serial NVRAM bit-bang interface: clock bit 0, chip select bit 1, data out bit
 * 2 (host to NVRAM), data in bit 3. OpenBSD reads a 256-byte image with the
 * Microwire read command 6 and a 10-bit address phase.
 */
/* nvram: rw16, reset unknown; Linux qla1280 driver header and driver; NetBSD
 * isp driver header; OpenBSD qlw driver header */
#define ISP12160_NVRAM_OFFSET                        0xeu /* established */

/*
 * Flash BIOS data (named by Linux and OpenBSD). The firmware-less host driver
 * here does not use it.
 */
/* flash_data: rw16, reset unknown; Linux qla1280 driver header and driver;
 * NetBSD isp driver header; OpenBSD qlw driver header */
#define ISP12160_FLASH_DATA_OFFSET                   0x10u /* inferred */

/*
 * Flash BIOS address. Same footing as the data word.
 */
/* flash_address: rw16, reset unknown; Linux qla1280 driver header and driver;
 * NetBSD isp driver header; OpenBSD qlw driver header */
#define ISP12160_FLASH_ADDRESS_OFFSET                0x12u /* inferred */

/*
 * Eight 16-bit mailbox registers at 0x70 to 0x7e. Mailbox 0 carries the opcode
 * in and the status out. Mailbox 4 doubles as the request queue in-pointer
 * (host writes) and out-pointer (chip updates), and mailbox 5 as the response
 * queue out-pointer (host writes) and in-pointer (chip updates); both survive
 * between commands, so a command that does not use them must not write them.
 */
/* mailbox: rw16, reset unknown; IRIX 6.5 SCSI driver source; IRIX 6.5
 * Bedrock-class controller object; Linux qla1280 driver header and driver;
 * NetBSD isp driver header; OpenBSD qlw driver header */
#define ISP12160_MAILBOX_OFFSET                      0x70u /* established */
#define ISP12160_MAILBOX_COUNT                       8
#define ISP12160_MAILBOX_STRIDE                      2

/*
 * Host command and control register in the default bank. A write carries a
 * command in bits 15:12 (see the HC_ constants) and, for some, a data bit in
 * bit 0. A read returns status bits: host interrupt set (bit 7), RISC reset in
 * progress (bit 6) and RISC paused (bit 5).
 */
/* hccr: rw16, reset unknown; IRIX 6.5 SCSI driver source; IRIX 6.5
 * Bedrock-class controller object ql_download_fw and ql_reset_interface; Linux
 * qla1280 driver header and driver; NetBSD isp driver header; OpenBSD qlw
 * driver header */
#define ISP12160_HCCR_OFFSET                         0xc0u /* established */
#define ISP12160_HCCR_HOST_INT_SHIFT                 7 /* established */
#define ISP12160_HCCR_HOST_INT_MASK                  0x1u
#define ISP12160_HCCR_HOST_INT_INPLACE (ISP12160_HCCR_HOST_INT_MASK << ISP12160_HCCR_HOST_INT_SHIFT)
#define ISP12160_HCCR_RISC_RESET_SHIFT               6 /* established */
#define ISP12160_HCCR_RISC_RESET_MASK                0x1u
#define ISP12160_HCCR_RISC_RESET_INPLACE (ISP12160_HCCR_RISC_RESET_MASK << ISP12160_HCCR_RISC_RESET_SHIFT)
#define ISP12160_HCCR_RISC_PAUSED_SHIFT              5 /* established */
#define ISP12160_HCCR_RISC_PAUSED_MASK               0x1u
#define ISP12160_HCCR_RISC_PAUSED_INPLACE (ISP12160_HCCR_RISC_PAUSED_MASK << ISP12160_HCCR_RISC_PAUSED_SHIFT)
#define ISP12160_HCCR_BIOS_ENABLE_SHIFT              0 /* inferred */
#define ISP12160_HCCR_BIOS_ENABLE_MASK               0x1u
#define ISP12160_HCCR_BIOS_ENABLE_INPLACE (ISP12160_HCCR_BIOS_ENABLE_MASK << ISP12160_HCCR_BIOS_ENABLE_SHIFT)

/*
 * General purpose I/O data. Named by Linux and OpenBSD. Linux writes the SCSI
 * termination controls here on the parts after the ISP1040 (bus 0 control in
 * bits 3:2, bus 1 control in bits 1:0, auto-termination support in bit 7); no
 * IRIX driver uses it.
 */
/* gpio_data: rw16, reset unknown; Linux qla1280 driver header; OpenBSD qlw
 * driver header */
#define ISP12160_GPIO_DATA_OFFSET                    0xccu /* inferred */

/*
 * General purpose I/O output enable. Linux writes 0x8f here (bit 7 and bits
 * 3:0) before setting the termination controls. Same footing.
 */
/* gpio_enable: rw16, reset unknown; Linux qla1280 driver header; OpenBSD qlw
 * driver header */
#define ISP12160_GPIO_ENABLE_OFFSET                  0xceu /* inferred */

/*
 * Command DMA channel configuration, visible only with cfg_1 bank select 3. Bit
 * 1 enables bus bursts (OpenBSD and IRIX set it); bit 0 is the direction, bit 2
 * interrupts to the RISC and bit 3 SXP-to-DMA (NetBSD and Linux names).
 */
/* cdma_cfg: rw16, space dma_bank, reset unknown; OpenBSD qlw
 * (QLW_CDMA_CFG_1080); NetBSD isp (CDMA_CONF at DMA bank offset 0x20 from the
 * 0x60 base); IRIX 6.5 Bedrock-class controller object ql_reset_interface */
#define ISP12160_CDMA_CFG_OFFSET                     0x80u /* established */

/*
 * Command DMA channel control. IRIX writes 0xe (clear channel 8, clear FIFO 4,
 * reset interrupt 2) to it during reset; bit 0 starts a transfer and bit 4
 * suspends (NetBSD).
 */
/* cdma_control: rw16, space dma_bank, reset unknown; NetBSD isp (CDMA_CONTROL);
 * IRIX 6.5 Bedrock-class controller object ql_reset_interface */
#define ISP12160_CDMA_CONTROL_OFFSET                 0x82u /* established */

/*
 * Data DMA channel 0 configuration, bank 3 only. Same bits as the command
 * channel. Inferred because only the two public drivers, which share ancestry,
 * touch it: IRIX sets the burst bit in the command channel and in the register
 * at 0xc0 and leaves this one alone.
 */
/* ddma0_cfg: rw16, space dma_bank, reset unknown; OpenBSD qlw
 * (QLW_DDMA_CFG_1080); NetBSD isp (DDMA_CONF) */
#define ISP12160_DDMA0_CFG_OFFSET                    0xa0u /* inferred */

/*
 * Data DMA channel 0 control, bank 3 only. IRIX writes 0xe during reset.
 */
/* ddma0_control: rw16, space dma_bank, reset unknown; NetBSD isp
 * (DDMA_CONTROL); IRIX 6.5 Bedrock-class controller object ql_reset_interface
 */
#define ISP12160_DDMA0_CONTROL_OFFSET                0xa2u /* established */

/*
 * Data DMA channel 1 configuration, bank 3 only. Neither OpenBSD nor NetBSD
 * touches it; IRIX does. That it is the second data channel (one per SCSI bus)
 * is inferred from the data sheet's three channels.
 */
/* ddma1_cfg: rw16, space dma_bank, reset unknown; IRIX 6.5 Bedrock-class
 * controller object ql_reset_interface writes the same burst bit at this offset
 * in bank 3; the data sheet calls the DMA controller triple-channel */
#define ISP12160_DDMA1_CFG_OFFSET                    0xc0u /* inferred */

/*
 * Data DMA channel 1 control, bank 3 only. IRIX writes 0xe during reset.
 */
/* ddma1_control: rw16, space dma_bank, reset unknown; IRIX 6.5 Bedrock-class
 * controller object ql_reset_interface */
#define ISP12160_DDMA1_CONTROL_OFFSET                0xc2u /* inferred */

#define ISP12160_BUSES                               0x2u /* established */
#define ISP12160_BUS_RESET_DELAY_DEFAULT_S           0x5u /* established */
#define ISP12160_BUS_RESET_DELAY_MAX_S               0xfu /* established */
#define ISP12160_CMD_CDB_LENGTH_OFFSET               0xau /* established */
#define ISP12160_CMD_CDB_OFFSET                      0x14u /* established */
#define ISP12160_CMD_CONTROL_FLAGS_OFFSET            0xcu /* established */
#define ISP12160_CMD_LUN_OFFSET                      0x8u /* established */
#define ISP12160_CMD_SEGMENTS_OFFSET                 0x20u /* established */
#define ISP12160_CMD_SEGMENT_COUNT_OFFSET            0x12u /* established */
#define ISP12160_CMD_TIMEOUT_OFFSET                  0x10u /* established */
#define ISP12160_CONTROLLER_PROGRAM_WORDS            0x361du /* inferred */
#define ISP12160_CONT_SEGMENTS_OFFSET                0x4u /* established */
#define ISP12160_DRIVER_SELECTION_TIMEOUT_DEFAULT    0xfau /* inferred */
#define ISP12160_ENTRY_HANDLE_OFFSET                 0x4u /* established */
#define ISP12160_ENTRY_HDR_COUNT_OFFSET              0x1u /* established */
#define ISP12160_ENTRY_SIZE                          0x40u /* established */
#define ISP12160_ENTRY_TYPE_COMMAND                  0x1u /* established */
#define ISP12160_ENTRY_TYPE_COMMAND_A64              0x9u /* established */
#define ISP12160_ENTRY_TYPE_CONTINUATION             0x2u /* established */
#define ISP12160_ENTRY_TYPE_CONTINUATION_A64         0xau /* established */
#define ISP12160_ENTRY_TYPE_MARKER                   0x4u /* established */
#define ISP12160_ENTRY_TYPE_STATUS                   0x3u /* established */
#define ISP12160_FIRMWARE_LOAD_ADDRESS               0x1000u /* established */
#define ISP12160_HC_BIOS                             0x9000u /* established */
#define ISP12160_HC_CLR_HOST_INT                     0x6000u /* established */
#define ISP12160_HC_CLR_RISC_INT                     0x7000u /* established */
#define ISP12160_HC_PAUSE_RISC                       0x2000u /* established */
#define ISP12160_HC_RELEASE_RISC                     0x3000u /* established */
#define ISP12160_HC_RESET_RISC                       0x1000u /* established */
#define ISP12160_HC_SET_HOST_INT                     0x5000u /* established */
#define ISP12160_MARKER_MODIFIER_OFFSET              0xau /* established */
#define ISP12160_MBA_BUS_MODE_CHANGE                 0x800eu /* established */
#define ISP12160_MBA_BUS_RESET                       0x8001u /* established */
#define ISP12160_MBA_EXEC_TIMEOUT_RESET              0x8006u /* established */
#define ISP12160_MBA_FAST_POST                       0x8020u /* established */
#define ISP12160_MBA_REQ_QUEUE_WAKEUP                0x8005u /* established */
#define ISP12160_MBA_REQ_TRANSFER_ERROR              0x8003u /* established */
#define ISP12160_MBA_RSP_TRANSFER_ERROR              0x8004u /* established */
#define ISP12160_MBA_SYSTEM_ERROR                    0x8002u /* established */
#define ISP12160_MBS_BUSY                            0x4u /* established */
#define ISP12160_MBS_CMD_ERROR                       0x4005u /* established */
#define ISP12160_MBS_COMPLETE                        0x4000u /* established */
#define ISP12160_MBS_HOST_IF_ERROR                   0x4002u /* established */
#define ISP12160_MBS_INVALID                         0x4001u /* established */
#define ISP12160_MBS_PARAM_ERROR                     0x4006u /* established */
#define ISP12160_MBS_TEST_FAILED                     0x4003u /* established */
#define ISP12160_OP_ABORT_DEVICE                     0x16u /* inferred */
#define ISP12160_OP_ABOUT_FIRMWARE                   0x8u /* established */
#define ISP12160_OP_BUS_RESET                        0x18u /* inferred */
#define ISP12160_OP_DUMP_RAM                         0x3u /* established */
#define ISP12160_OP_DUMP_RAM_A64                     0xau /* inferred */
#define ISP12160_OP_EXEC_FIRMWARE                    0x2u /* established */
#define ISP12160_OP_GET_FIRMWARE_STATUS              0x1fu /* established */
#define ISP12160_OP_INIT_REQ_QUEUE                   0x10u /* established */
#define ISP12160_OP_INIT_REQ_QUEUE_A64               0x52u /* established */
#define ISP12160_OP_INIT_RSP_QUEUE                   0x11u /* established */
#define ISP12160_OP_INIT_RSP_QUEUE_A64               0x53u /* established */
#define ISP12160_OP_LOAD_RAM                         0x1u /* established */
#define ISP12160_OP_LOAD_RAM_A64                     0x9u /* established */
#define ISP12160_OP_NOP                              0x0u /* established */
#define ISP12160_OP_READ_RAM_WORD                    0x5u /* established */
#define ISP12160_OP_REGISTER_TEST                    0x6u /* established */
#define ISP12160_OP_SET_CLOCK_RATE                   0x34u /* established */
#define ISP12160_OP_SET_DATA_OVERRUN_RECOVERY        0x5au /* inferred */
#define ISP12160_OP_SET_FIRMWARE_FEATURES            0x4au /* established */
#define ISP12160_OP_SET_INITIATOR_ID                 0x30u /* established */
#define ISP12160_OP_SET_PCI_CONTROL                  0x37u /* inferred */
#define ISP12160_OP_SET_SELECTION_TIMEOUT            0x31u /* inferred */
#define ISP12160_OP_SET_SYSTEM_PARAMETER             0x45u /* inferred */
#define ISP12160_OP_VERIFY_CHECKSUM                  0x7u /* established */
#define ISP12160_OP_WRITE_RAM_WORD                   0x4u /* established */
#define ISP12160_PCI_BUS_WIDTH_BITS                  0x40u /* established */
#define ISP12160_PCI_CLOCK_MHZ                       0x42u /* established */
#define ISP12160_PCI_DEVICE_ID                       0x1216u /* established */
#define ISP12160_QUEUE_ENTRIES_IRIX                  0x100u /* established */
#define ISP12160_STATUS_COMPLETION_OFFSET            0xau /* established */
#define ISP12160_STATUS_FLAGS_OFFSET                 0xeu /* established */
#define ISP12160_STATUS_RESIDUAL_OFFSET              0x14u /* established */
#define ISP12160_STATUS_SCSI_STATUS_OFFSET           0x8u /* established */
#define ISP12160_STATUS_SENSE_LENGTH_OFFSET          0x12u /* established */
#define ISP12160_STATUS_SENSE_OFFSET                 0x20u /* established */
#define ISP12160_STATUS_STATE_FLAGS_OFFSET           0xcu /* established */

#endif /* ISP12160_GEN_H */
