/* generated from devices/tpu/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 162d70e78801a8cf2afed4e789ef8d8108ea662a9434ed7a6806ea9c09b81408 */
/* SGI Tensor Processing Unit (TPU) XIO board: widget, address translation, DMA
 * and sequencer registers */
#ifndef TPU_GEN_H
#define TPU_GEN_H

#include <stdint.h>


/*
 * Widget identification: revision, part number and manufacturer number. The
 * driver registers for part 0xc202, manufacturer 0x24, and reads the revision
 * nibble to tell the first ASIC revision (0) from later ones. Bit 0 is set in
 * the header's revision-0 value, as in other Crosstalk widgets.
 */
/* id: r32, reset unknown; shipped register header and shipped driver objects,
 * read in full */
#define TPU_ID                                       0x000004 /* established */
#define TPU_ID_REV_SHIFT                             28 /* established */
#define TPU_ID_REV_MASK                              0xfu
#define TPU_ID_REV_INPLACE (TPU_ID_REV_MASK << TPU_ID_REV_SHIFT)
#define TPU_ID_PART_SHIFT                            12 /* established */
#define TPU_ID_PART_MASK                             0xffffu
#define TPU_ID_PART_INPLACE (TPU_ID_PART_MASK << TPU_ID_PART_SHIFT)
#define TPU_ID_MFG_SHIFT                             1 /* established */
#define TPU_ID_MFG_MASK                              0x7ffu
#define TPU_ID_MFG_INPLACE (TPU_ID_MFG_MASK << TPU_ID_MFG_SHIFT)
#define TPU_ID_ONE_SHIFT                             0 /* inferred */
#define TPU_ID_ONE_MASK                              0x1u
#define TPU_ID_ONE_INPLACE (TPU_ID_ONE_MASK << TPU_ID_ONE_SHIFT)

/*
 * Crosstalk widget status. The shipped driver only copies it into a register
 * dump (the TPU_REGS ioctl); no code branches on any bit.
 */
/* status: r32, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_STATUS                                   0x00000c /* established */
#define TPU_STATUS_LLP_REC_CNT_SHIFT                 24 /* established */
#define TPU_STATUS_LLP_REC_CNT_MASK                  0xffu
#define TPU_STATUS_LLP_REC_CNT_INPLACE (TPU_STATUS_LLP_REC_CNT_MASK << TPU_STATUS_LLP_REC_CNT_SHIFT)
#define TPU_STATUS_LLP_TX_CNT_SHIFT                  16 /* established */
#define TPU_STATUS_LLP_TX_CNT_MASK                   0xffu
#define TPU_STATUS_LLP_TX_CNT_INPLACE (TPU_STATUS_LLP_TX_CNT_MASK << TPU_STATUS_LLP_TX_CNT_SHIFT)
#define TPU_STATUS_TX_CREDIT_CNT_SHIFT               12 /* established */
#define TPU_STATUS_TX_CREDIT_CNT_MASK                0xfu
#define TPU_STATUS_TX_CREDIT_CNT_INPLACE (TPU_STATUS_TX_CREDIT_CNT_MASK << TPU_STATUS_TX_CREDIT_CNT_SHIFT)
#define TPU_STATUS_RX_CREDIT_CNT_SHIFT               10 /* established */
#define TPU_STATUS_RX_CREDIT_CNT_MASK                0x3u
#define TPU_STATUS_RX_CREDIT_CNT_INPLACE (TPU_STATUS_RX_CREDIT_CNT_MASK << TPU_STATUS_RX_CREDIT_CNT_SHIFT)
#define TPU_STATUS_LLP_BITMODE_8_SHIFT               6 /* established */
#define TPU_STATUS_LLP_BITMODE_8_MASK                0x1u
#define TPU_STATUS_LLP_BITMODE_8_INPLACE (TPU_STATUS_LLP_BITMODE_8_MASK << TPU_STATUS_LLP_BITMODE_8_SHIFT)
#define TPU_STATUS_LDI_ENABLE_SHIFT                  5 /* established */
#define TPU_STATUS_LDI_ENABLE_MASK                   0x1u
#define TPU_STATUS_LDI_ENABLE_INPLACE (TPU_STATUS_LDI_ENABLE_MASK << TPU_STATUS_LDI_ENABLE_SHIFT)
#define TPU_STATUS_PENDING_SHIFT                     0 /* established */
#define TPU_STATUS_PENDING_MASK                      0x1fu
#define TPU_STATUS_PENDING_INPLACE (TPU_STATUS_PENDING_MASK << TPU_STATUS_PENDING_SHIFT)

/*
 * Error address, upper part (bits 47:32 of the address in the low 16 bits).
 * Read only in the register dump.
 */
/* err_upper_addr: r32, reset unknown; shipped register header and shipped
 * driver objects, read in full */
#define TPU_ERR_UPPER_ADDR                           0x000014 /* established */
#define TPU_ERR_UPPER_ADDR_ADDR_SHIFT                0 /* established */
#define TPU_ERR_UPPER_ADDR_ADDR_MASK                 0xffffu
#define TPU_ERR_UPPER_ADDR_ADDR_INPLACE (TPU_ERR_UPPER_ADDR_ADDR_MASK << TPU_ERR_UPPER_ADDR_ADDR_SHIFT)

/*
 * Error address, lower 32 bits. Read only in the register dump.
 */
/* err_lower_addr: r32, reset unknown; shipped register header and shipped
 * driver objects, read in full */
#define TPU_ERR_LOWER_ADDR                           0x00001c /* established */

/*
 * Crosstalk widget control. The driver pulses soft_reset (set, clear, read
 * back) to stop the sequencer, writes the widget id nibble, and at attach
 * writes xbar_credit (default 4, or the DRIVER_ADMIN value; the installation
 * guide says 3), tag_mode, sys_end and max_trans = 31 while clearing every
 * other bit but the id. The boot firmware writes the id nibble, and in the
 * Origin 3000 firmware tag_mode and max_trans = 31 as well.
 */
/* control: rw32, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_CONTROL                                  0x000024 /* established */
#define TPU_CONTROL_LLP_XBAR_CREDIT_SHIFT            24 /* established */
#define TPU_CONTROL_LLP_XBAR_CREDIT_MASK             0xffu
#define TPU_CONTROL_LLP_XBAR_CREDIT_INPLACE (TPU_CONTROL_LLP_XBAR_CREDIT_MASK << TPU_CONTROL_LLP_XBAR_CREDIT_SHIFT)
#define TPU_CONTROL_SOFT_RESET_SHIFT                 20 /* established */
#define TPU_CONTROL_SOFT_RESET_MASK                  0x1u
#define TPU_CONTROL_SOFT_RESET_INPLACE (TPU_CONTROL_SOFT_RESET_MASK << TPU_CONTROL_SOFT_RESET_SHIFT)
#define TPU_CONTROL_TAG_MODE_SHIFT                   19 /* established */
#define TPU_CONTROL_TAG_MODE_MASK                    0x1u
#define TPU_CONTROL_TAG_MODE_INPLACE (TPU_CONTROL_TAG_MODE_MASK << TPU_CONTROL_TAG_MODE_SHIFT)
#define TPU_CONTROL_GBR_MODE_SHIFT                   18 /* established */
#define TPU_CONTROL_GBR_MODE_MASK                    0x1u
#define TPU_CONTROL_GBR_MODE_INPLACE (TPU_CONTROL_GBR_MODE_MASK << TPU_CONTROL_GBR_MODE_SHIFT)
#define TPU_CONTROL_WR_RESP_MODE_SHIFT               17 /* established */
#define TPU_CONTROL_WR_RESP_MODE_MASK                0x1u
#define TPU_CONTROL_WR_RESP_MODE_INPLACE (TPU_CONTROL_WR_RESP_MODE_MASK << TPU_CONTROL_WR_RESP_MODE_SHIFT)
#define TPU_CONTROL_FORCE_BAD_PKT_SHIFT              16 /* established */
#define TPU_CONTROL_FORCE_BAD_PKT_MASK               0x1u
#define TPU_CONTROL_FORCE_BAD_PKT_INPLACE (TPU_CONTROL_FORCE_BAD_PKT_MASK << TPU_CONTROL_FORCE_BAD_PKT_SHIFT)
#define TPU_CONTROL_CLR_RLLP_CNT_SHIFT               11 /* established */
#define TPU_CONTROL_CLR_RLLP_CNT_MASK                0x1u
#define TPU_CONTROL_CLR_RLLP_CNT_INPLACE (TPU_CONTROL_CLR_RLLP_CNT_MASK << TPU_CONTROL_CLR_RLLP_CNT_SHIFT)
#define TPU_CONTROL_CLR_TLLP_CNT_SHIFT               10 /* established */
#define TPU_CONTROL_CLR_TLLP_CNT_MASK                0x1u
#define TPU_CONTROL_CLR_TLLP_CNT_INPLACE (TPU_CONTROL_CLR_TLLP_CNT_MASK << TPU_CONTROL_CLR_TLLP_CNT_SHIFT)
#define TPU_CONTROL_SYS_END_SHIFT                    9 /* established */
#define TPU_CONTROL_SYS_END_MASK                     0x1u
#define TPU_CONTROL_SYS_END_INPLACE (TPU_CONTROL_SYS_END_MASK << TPU_CONTROL_SYS_END_SHIFT)
#define TPU_CONTROL_MAX_TRANS_SHIFT                  4 /* established */
#define TPU_CONTROL_MAX_TRANS_MASK                   0x1fu
#define TPU_CONTROL_MAX_TRANS_INPLACE (TPU_CONTROL_MAX_TRANS_MASK << TPU_CONTROL_MAX_TRANS_SHIFT)
#define TPU_CONTROL_WIDGET_ID_SHIFT                  0 /* established */
#define TPU_CONTROL_WIDGET_ID_MASK                   0xfu
#define TPU_CONTROL_WIDGET_ID_INPLACE (TPU_CONTROL_WIDGET_ID_MASK << TPU_CONTROL_WIDGET_ID_SHIFT)

/*
 * Request time-out value. Read only in the register dump; the driver never
 * writes it.
 */
/* req_timeout: r32, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_REQ_TIMEOUT                              0x00002c /* established */
#define TPU_REQ_TIMEOUT_VALUE_SHIFT                  0 /* established */
#define TPU_REQ_TIMEOUT_VALUE_MASK                   0xfffffu
#define TPU_REQ_TIMEOUT_VALUE_INPLACE (TPU_REQ_TIMEOUT_VALUE_MASK << TPU_REQ_TIMEOUT_VALUE_SHIFT)

/*
 * Interrupt destination, upper word, for the widget (DMA error) interrupt:
 * vector, target widget id and address bits 47:32. Written by the interrupt
 * connect callback for that interrupt.
 */
/* intdest_upper_addr: w32, reset unknown; shipped register header and shipped
 * driver objects, read in full */
#define TPU_INTDEST_UPPER_ADDR                       0x000034 /* established */
#define TPU_INTDEST_UPPER_ADDR_VECTOR_SHIFT          24 /* established */
#define TPU_INTDEST_UPPER_ADDR_VECTOR_MASK           0xffu
#define TPU_INTDEST_UPPER_ADDR_VECTOR_INPLACE (TPU_INTDEST_UPPER_ADDR_VECTOR_MASK << TPU_INTDEST_UPPER_ADDR_VECTOR_SHIFT)
#define TPU_INTDEST_UPPER_ADDR_TARGET_ID_SHIFT       16 /* established */
#define TPU_INTDEST_UPPER_ADDR_TARGET_ID_MASK        0xfu
#define TPU_INTDEST_UPPER_ADDR_TARGET_ID_INPLACE (TPU_INTDEST_UPPER_ADDR_TARGET_ID_MASK << TPU_INTDEST_UPPER_ADDR_TARGET_ID_SHIFT)
#define TPU_INTDEST_UPPER_ADDR_ADDR_UPPER_SHIFT      0 /* established */
#define TPU_INTDEST_UPPER_ADDR_ADDR_UPPER_MASK       0xffffu
#define TPU_INTDEST_UPPER_ADDR_ADDR_UPPER_INPLACE (TPU_INTDEST_UPPER_ADDR_ADDR_UPPER_MASK << TPU_INTDEST_UPPER_ADDR_ADDR_UPPER_SHIFT)

/*
 * Interrupt destination, lower 32 address bits, for the widget (DMA error)
 * interrupt.
 */
/* intdest_lower_addr: w32, reset unknown; shipped register header and shipped
 * driver objects, read in full */
#define TPU_INTDEST_LOWER_ADDR                       0x00003c /* established */

/*
 * Error command word (low word of a 64-bit register). The header places a
 * 32-bit data-enable field above bit 31, so that field is in the word at offset
 * 0x40; the driver never reads it. Read only in the register dump.
 */
/* err_cmd_word: r32, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_ERR_CMD_WORD                             0x000044 /* established */
#define TPU_ERR_CMD_WORD_DIDN_SHIFT                  28 /* established */
#define TPU_ERR_CMD_WORD_DIDN_MASK                   0xfu
#define TPU_ERR_CMD_WORD_DIDN_INPLACE (TPU_ERR_CMD_WORD_DIDN_MASK << TPU_ERR_CMD_WORD_DIDN_SHIFT)
#define TPU_ERR_CMD_WORD_SIDN_SHIFT                  24 /* established */
#define TPU_ERR_CMD_WORD_SIDN_MASK                   0xfu
#define TPU_ERR_CMD_WORD_SIDN_INPLACE (TPU_ERR_CMD_WORD_SIDN_MASK << TPU_ERR_CMD_WORD_SIDN_SHIFT)
#define TPU_ERR_CMD_WORD_PACTYP_SHIFT                20 /* established */
#define TPU_ERR_CMD_WORD_PACTYP_MASK                 0xfu
#define TPU_ERR_CMD_WORD_PACTYP_INPLACE (TPU_ERR_CMD_WORD_PACTYP_MASK << TPU_ERR_CMD_WORD_PACTYP_SHIFT)
#define TPU_ERR_CMD_WORD_TNUM_SHIFT                  15 /* established */
#define TPU_ERR_CMD_WORD_TNUM_MASK                   0x1fu
#define TPU_ERR_CMD_WORD_TNUM_INPLACE (TPU_ERR_CMD_WORD_TNUM_MASK << TPU_ERR_CMD_WORD_TNUM_SHIFT)
#define TPU_ERR_CMD_WORD_COHERENT_SHIFT              14 /* established */
#define TPU_ERR_CMD_WORD_COHERENT_MASK               0x1u
#define TPU_ERR_CMD_WORD_COHERENT_INPLACE (TPU_ERR_CMD_WORD_COHERENT_MASK << TPU_ERR_CMD_WORD_COHERENT_SHIFT)
#define TPU_ERR_CMD_WORD_DS_SHIFT                    12 /* established */
#define TPU_ERR_CMD_WORD_DS_MASK                     0x3u
#define TPU_ERR_CMD_WORD_DS_INPLACE (TPU_ERR_CMD_WORD_DS_MASK << TPU_ERR_CMD_WORD_DS_SHIFT)
#define TPU_ERR_CMD_WORD_GBR_SHIFT                   11 /* established */
#define TPU_ERR_CMD_WORD_GBR_MASK                    0x1u
#define TPU_ERR_CMD_WORD_GBR_INPLACE (TPU_ERR_CMD_WORD_GBR_MASK << TPU_ERR_CMD_WORD_GBR_SHIFT)
#define TPU_ERR_CMD_WORD_VBPM_SHIFT                  10 /* inferred */
#define TPU_ERR_CMD_WORD_VBPM_MASK                   0x1u
#define TPU_ERR_CMD_WORD_VBPM_INPLACE (TPU_ERR_CMD_WORD_VBPM_MASK << TPU_ERR_CMD_WORD_VBPM_SHIFT)
#define TPU_ERR_CMD_WORD_ERROR_SHIFT                 9 /* established */
#define TPU_ERR_CMD_WORD_ERROR_MASK                  0x1u
#define TPU_ERR_CMD_WORD_ERROR_INPLACE (TPU_ERR_CMD_WORD_ERROR_MASK << TPU_ERR_CMD_WORD_ERROR_SHIFT)
#define TPU_ERR_CMD_WORD_BARRIER_SHIFT               8 /* established */
#define TPU_ERR_CMD_WORD_BARRIER_MASK                0x1u
#define TPU_ERR_CMD_WORD_BARRIER_INPLACE (TPU_ERR_CMD_WORD_BARRIER_MASK << TPU_ERR_CMD_WORD_BARRIER_SHIFT)

/*
 * LLP configuration. Read only in the register dump.
 */
/* llp_cfg: r32, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_LLP_CFG                                  0x00004c /* established */
#define TPU_LLP_CFG_MAX_RETRY_SHIFT                  16 /* established */
#define TPU_LLP_CFG_MAX_RETRY_MASK                   0x3ffu
#define TPU_LLP_CFG_MAX_RETRY_INPLACE (TPU_LLP_CFG_MAX_RETRY_MASK << TPU_LLP_CFG_MAX_RETRY_SHIFT)
#define TPU_LLP_CFG_NULL_TO_SHIFT                    10 /* established */
#define TPU_LLP_CFG_NULL_TO_MASK                     0x3fu
#define TPU_LLP_CFG_NULL_TO_INPLACE (TPU_LLP_CFG_NULL_TO_MASK << TPU_LLP_CFG_NULL_TO_SHIFT)
#define TPU_LLP_CFG_MAX_BURST_SHIFT                  0 /* established */
#define TPU_LLP_CFG_MAX_BURST_MASK                   0x3ffu
#define TPU_LLP_CFG_MAX_BURST_INPLACE (TPU_LLP_CFG_MAX_BURST_MASK << TPU_LLP_CFG_MAX_BURST_SHIFT)

/*
 * Target flush. The header defines an empty mask and the driver never touches
 * it.
 */
/* tflush: rw32, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_TFLUSH                                   0x000054 /* established */

/*
 * Number-in-a-can (serial identification chip) access register. Software
 * bit-bangs it to read the board's identification string, which carries Part,
 * Name and Laser tokens; the PROM stores the string in the KLCONFIG record and
 * the kernel matches the Part token to classify the board. The bit-level
 * protocol is the same register used by other Crosstalk boards and is not
 * re-derived here.
 */
/* nic: rw32, reset unknown; shipped register header and shipped driver objects,
 * read in full */
#define TPU_NIC                                      0x00005c /* established */
#define TPU_NIC_BMP_SHIFT                            10 /* established */
#define TPU_NIC_BMP_MASK                             0x3ffu
#define TPU_NIC_BMP_INPLACE (TPU_NIC_BMP_MASK << TPU_NIC_BMP_SHIFT)
#define TPU_NIC_OFFSET_SHIFT                         2 /* established */
#define TPU_NIC_OFFSET_MASK                          0xffu
#define TPU_NIC_OFFSET_INPLACE (TPU_NIC_OFFSET_MASK << TPU_NIC_OFFSET_SHIFT)
#define TPU_NIC_DATA_VALID_SHIFT                     1 /* established */
#define TPU_NIC_DATA_VALID_MASK                      0x1u
#define TPU_NIC_DATA_VALID_INPLACE (TPU_NIC_DATA_VALID_MASK << TPU_NIC_DATA_VALID_SHIFT)
#define TPU_NIC_DATA_SHIFT                           0 /* established */
#define TPU_NIC_DATA_MASK                            0x1u
#define TPU_NIC_DATA_INPLACE (TPU_NIC_DATA_MASK << TPU_NIC_DATA_SHIFT)

/*
 * Error data enable. Read only in the register dump.
 */
/* ede: r32, reset unknown; shipped register header and shipped driver objects,
 * read in full */
#define TPU_EDE                                      0x000064 /* established */
#define TPU_EDE_VALUE_SHIFT                          0 /* established */
#define TPU_EDE_VALUE_MASK                           0xffffffffu
#define TPU_EDE_VALUE_INPLACE (TPU_EDE_VALUE_MASK << TPU_EDE_VALUE_SHIFT)

/*
 * Interrupt status. aux_int_0 is the sequencer barrier interrupt, aux_int_1 the
 * sequencer error interrupt and aux_int_2 the DMA channel error interrupt, each
 * delivered through its own aux address register; the other defined bits are
 * widget and DMA errors reported through the widget interrupt destination. Bits
 * 3 to 6 are never used by the driver.
 */
/* int_status: r32, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_INT_STATUS                               0x000104 /* established */
#define TPU_INT_STATUS_LINK_RESET_SHIFT              30 /* established */
#define TPU_INT_STATUS_LINK_RESET_MASK               0x1u
#define TPU_INT_STATUS_LINK_RESET_INPLACE (TPU_INT_STATUS_LINK_RESET_MASK << TPU_INT_STATUS_LINK_RESET_SHIFT)
#define TPU_INT_STATUS_UNEXP_RESP_SHIFT              29 /* established */
#define TPU_INT_STATUS_UNEXP_RESP_MASK               0x1u
#define TPU_INT_STATUS_UNEXP_RESP_INPLACE (TPU_INT_STATUS_UNEXP_RESP_MASK << TPU_INT_STATUS_UNEXP_RESP_SHIFT)
#define TPU_INT_STATUS_BAD_XRSP_PKT_SHIFT            28 /* established */
#define TPU_INT_STATUS_BAD_XRSP_PKT_MASK             0x1u
#define TPU_INT_STATUS_BAD_XRSP_PKT_INPLACE (TPU_INT_STATUS_BAD_XRSP_PKT_MASK << TPU_INT_STATUS_BAD_XRSP_PKT_SHIFT)
#define TPU_INT_STATUS_BAD_XREQ_PKT_SHIFT            27 /* established */
#define TPU_INT_STATUS_BAD_XREQ_PKT_MASK             0x1u
#define TPU_INT_STATUS_BAD_XREQ_PKT_INPLACE (TPU_INT_STATUS_BAD_XREQ_PKT_MASK << TPU_INT_STATUS_BAD_XREQ_PKT_SHIFT)
#define TPU_INT_STATUS_RESP_ERR_SHIFT                26 /* established */
#define TPU_INT_STATUS_RESP_ERR_MASK                 0x1u
#define TPU_INT_STATUS_RESP_ERR_INPLACE (TPU_INT_STATUS_RESP_ERR_MASK << TPU_INT_STATUS_RESP_ERR_SHIFT)
#define TPU_INT_STATUS_REQ_ERR_SHIFT                 25 /* established */
#define TPU_INT_STATUS_REQ_ERR_MASK                  0x1u
#define TPU_INT_STATUS_REQ_ERR_INPLACE (TPU_INT_STATUS_REQ_ERR_MASK << TPU_INT_STATUS_REQ_ERR_SHIFT)
#define TPU_INT_STATUS_BAD_ADDR_SHIFT                24 /* established */
#define TPU_INT_STATUS_BAD_ADDR_MASK                 0x1u
#define TPU_INT_STATUS_BAD_ADDR_INPLACE (TPU_INT_STATUS_BAD_ADDR_MASK << TPU_INT_STATUS_BAD_ADDR_SHIFT)
#define TPU_INT_STATUS_UNS_XOP_SHIFT                 23 /* established */
#define TPU_INT_STATUS_UNS_XOP_MASK                  0x1u
#define TPU_INT_STATUS_UNS_XOP_INPLACE (TPU_INT_STATUS_UNS_XOP_MASK << TPU_INT_STATUS_UNS_XOP_SHIFT)
#define TPU_INT_STATUS_XREQ_OFLOW_SHIFT              22 /* established */
#define TPU_INT_STATUS_XREQ_OFLOW_MASK               0x1u
#define TPU_INT_STATUS_XREQ_OFLOW_INPLACE (TPU_INT_STATUS_XREQ_OFLOW_MASK << TPU_INT_STATUS_XREQ_OFLOW_SHIFT)
#define TPU_INT_STATUS_LLP_REC_SN_ERR_SHIFT          21 /* established */
#define TPU_INT_STATUS_LLP_REC_SN_ERR_MASK           0x1u
#define TPU_INT_STATUS_LLP_REC_SN_ERR_INPLACE (TPU_INT_STATUS_LLP_REC_SN_ERR_MASK << TPU_INT_STATUS_LLP_REC_SN_ERR_SHIFT)
#define TPU_INT_STATUS_LLP_REC_CB_ERR_SHIFT          20 /* established */
#define TPU_INT_STATUS_LLP_REC_CB_ERR_MASK           0x1u
#define TPU_INT_STATUS_LLP_REC_CB_ERR_INPLACE (TPU_INT_STATUS_LLP_REC_CB_ERR_MASK << TPU_INT_STATUS_LLP_REC_CB_ERR_SHIFT)
#define TPU_INT_STATUS_LLP_RR_CNT_INT_SHIFT          19 /* established */
#define TPU_INT_STATUS_LLP_RR_CNT_INT_MASK           0x1u
#define TPU_INT_STATUS_LLP_RR_CNT_INT_INPLACE (TPU_INT_STATUS_LLP_RR_CNT_INT_MASK << TPU_INT_STATUS_LLP_RR_CNT_INT_SHIFT)
#define TPU_INT_STATUS_LLP_TX_RETRY_SHIFT            18 /* established */
#define TPU_INT_STATUS_LLP_TX_RETRY_MASK             0x1u
#define TPU_INT_STATUS_LLP_TX_RETRY_INPLACE (TPU_INT_STATUS_LLP_TX_RETRY_MASK << TPU_INT_STATUS_LLP_TX_RETRY_SHIFT)
#define TPU_INT_STATUS_LLP_TR_CNT_INT_SHIFT          17 /* established */
#define TPU_INT_STATUS_LLP_TR_CNT_INT_MASK           0x1u
#define TPU_INT_STATUS_LLP_TR_CNT_INT_INPLACE (TPU_INT_STATUS_LLP_TR_CNT_INT_MASK << TPU_INT_STATUS_LLP_TR_CNT_INT_SHIFT)
#define TPU_INT_STATUS_XLATE_ERR_SHIFT               14 /* established */
#define TPU_INT_STATUS_XLATE_ERR_MASK                0x1u
#define TPU_INT_STATUS_XLATE_ERR_INPLACE (TPU_INT_STATUS_XLATE_ERR_MASK << TPU_INT_STATUS_XLATE_ERR_SHIFT)
#define TPU_INT_STATUS_DMA1_ERR_SHIFT                13 /* established */
#define TPU_INT_STATUS_DMA1_ERR_MASK                 0x1u
#define TPU_INT_STATUS_DMA1_ERR_INPLACE (TPU_INT_STATUS_DMA1_ERR_MASK << TPU_INT_STATUS_DMA1_ERR_SHIFT)
#define TPU_INT_STATUS_DMA0_ERR_SHIFT                12 /* established */
#define TPU_INT_STATUS_DMA0_ERR_MASK                 0x1u
#define TPU_INT_STATUS_DMA0_ERR_INPLACE (TPU_INT_STATUS_DMA0_ERR_MASK << TPU_INT_STATUS_DMA0_ERR_SHIFT)
#define TPU_INT_STATUS_XRD_REQ_TO_SHIFT              9 /* established */
#define TPU_INT_STATUS_XRD_REQ_TO_MASK               0x1u
#define TPU_INT_STATUS_XRD_REQ_TO_INPLACE (TPU_INT_STATUS_XRD_REQ_TO_MASK << TPU_INT_STATUS_XRD_REQ_TO_SHIFT)
#define TPU_INT_STATUS_XWR_REQ_TO_SHIFT              8 /* established */
#define TPU_INT_STATUS_XWR_REQ_TO_MASK               0x1u
#define TPU_INT_STATUS_XWR_REQ_TO_INPLACE (TPU_INT_STATUS_XWR_REQ_TO_MASK << TPU_INT_STATUS_XWR_REQ_TO_SHIFT)
#define TPU_INT_STATUS_AUX_INT_6_SHIFT               6 /* established */
#define TPU_INT_STATUS_AUX_INT_6_MASK                0x1u
#define TPU_INT_STATUS_AUX_INT_6_INPLACE (TPU_INT_STATUS_AUX_INT_6_MASK << TPU_INT_STATUS_AUX_INT_6_SHIFT)
#define TPU_INT_STATUS_AUX_INT_5_SHIFT               5 /* established */
#define TPU_INT_STATUS_AUX_INT_5_MASK                0x1u
#define TPU_INT_STATUS_AUX_INT_5_INPLACE (TPU_INT_STATUS_AUX_INT_5_MASK << TPU_INT_STATUS_AUX_INT_5_SHIFT)
#define TPU_INT_STATUS_AUX_INT_4_SHIFT               4 /* established */
#define TPU_INT_STATUS_AUX_INT_4_MASK                0x1u
#define TPU_INT_STATUS_AUX_INT_4_INPLACE (TPU_INT_STATUS_AUX_INT_4_MASK << TPU_INT_STATUS_AUX_INT_4_SHIFT)
#define TPU_INT_STATUS_AUX_INT_3_SHIFT               3 /* established */
#define TPU_INT_STATUS_AUX_INT_3_MASK                0x1u
#define TPU_INT_STATUS_AUX_INT_3_INPLACE (TPU_INT_STATUS_AUX_INT_3_MASK << TPU_INT_STATUS_AUX_INT_3_SHIFT)
#define TPU_INT_STATUS_AUX_INT_2_SHIFT               2 /* established */
#define TPU_INT_STATUS_AUX_INT_2_MASK                0x1u
#define TPU_INT_STATUS_AUX_INT_2_INPLACE (TPU_INT_STATUS_AUX_INT_2_MASK << TPU_INT_STATUS_AUX_INT_2_SHIFT)
#define TPU_INT_STATUS_AUX_INT_1_SHIFT               1 /* established */
#define TPU_INT_STATUS_AUX_INT_1_MASK                0x1u
#define TPU_INT_STATUS_AUX_INT_1_INPLACE (TPU_INT_STATUS_AUX_INT_1_MASK << TPU_INT_STATUS_AUX_INT_1_SHIFT)
#define TPU_INT_STATUS_AUX_INT_0_SHIFT               0 /* established */
#define TPU_INT_STATUS_AUX_INT_0_MASK                0x1u
#define TPU_INT_STATUS_AUX_INT_0_INPLACE (TPU_INT_STATUS_AUX_INT_0_MASK << TPU_INT_STATUS_AUX_INT_0_SHIFT)

/*
 * Interrupt enable. The driver never writes it and the three aux interrupts it
 * relies on fire without it, so the reset value or the board default enables at
 * least aux_int_0 to aux_int_2. The header's mask for this register excludes
 * link_reset and the seven aux bits. Same bit layout as int_status.
 */
/* int_enable: r32, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_INT_ENABLE                               0x00010c /* established */
#define TPU_INT_ENABLE_LINK_RESET_SHIFT              30 /* established */
#define TPU_INT_ENABLE_LINK_RESET_MASK               0x1u
#define TPU_INT_ENABLE_LINK_RESET_INPLACE (TPU_INT_ENABLE_LINK_RESET_MASK << TPU_INT_ENABLE_LINK_RESET_SHIFT)
#define TPU_INT_ENABLE_UNEXP_RESP_SHIFT              29 /* established */
#define TPU_INT_ENABLE_UNEXP_RESP_MASK               0x1u
#define TPU_INT_ENABLE_UNEXP_RESP_INPLACE (TPU_INT_ENABLE_UNEXP_RESP_MASK << TPU_INT_ENABLE_UNEXP_RESP_SHIFT)
#define TPU_INT_ENABLE_BAD_XRSP_PKT_SHIFT            28 /* established */
#define TPU_INT_ENABLE_BAD_XRSP_PKT_MASK             0x1u
#define TPU_INT_ENABLE_BAD_XRSP_PKT_INPLACE (TPU_INT_ENABLE_BAD_XRSP_PKT_MASK << TPU_INT_ENABLE_BAD_XRSP_PKT_SHIFT)
#define TPU_INT_ENABLE_BAD_XREQ_PKT_SHIFT            27 /* established */
#define TPU_INT_ENABLE_BAD_XREQ_PKT_MASK             0x1u
#define TPU_INT_ENABLE_BAD_XREQ_PKT_INPLACE (TPU_INT_ENABLE_BAD_XREQ_PKT_MASK << TPU_INT_ENABLE_BAD_XREQ_PKT_SHIFT)
#define TPU_INT_ENABLE_RESP_ERR_SHIFT                26 /* established */
#define TPU_INT_ENABLE_RESP_ERR_MASK                 0x1u
#define TPU_INT_ENABLE_RESP_ERR_INPLACE (TPU_INT_ENABLE_RESP_ERR_MASK << TPU_INT_ENABLE_RESP_ERR_SHIFT)
#define TPU_INT_ENABLE_REQ_ERR_SHIFT                 25 /* established */
#define TPU_INT_ENABLE_REQ_ERR_MASK                  0x1u
#define TPU_INT_ENABLE_REQ_ERR_INPLACE (TPU_INT_ENABLE_REQ_ERR_MASK << TPU_INT_ENABLE_REQ_ERR_SHIFT)
#define TPU_INT_ENABLE_BAD_ADDR_SHIFT                24 /* established */
#define TPU_INT_ENABLE_BAD_ADDR_MASK                 0x1u
#define TPU_INT_ENABLE_BAD_ADDR_INPLACE (TPU_INT_ENABLE_BAD_ADDR_MASK << TPU_INT_ENABLE_BAD_ADDR_SHIFT)
#define TPU_INT_ENABLE_UNS_XOP_SHIFT                 23 /* established */
#define TPU_INT_ENABLE_UNS_XOP_MASK                  0x1u
#define TPU_INT_ENABLE_UNS_XOP_INPLACE (TPU_INT_ENABLE_UNS_XOP_MASK << TPU_INT_ENABLE_UNS_XOP_SHIFT)
#define TPU_INT_ENABLE_XREQ_OFLOW_SHIFT              22 /* established */
#define TPU_INT_ENABLE_XREQ_OFLOW_MASK               0x1u
#define TPU_INT_ENABLE_XREQ_OFLOW_INPLACE (TPU_INT_ENABLE_XREQ_OFLOW_MASK << TPU_INT_ENABLE_XREQ_OFLOW_SHIFT)
#define TPU_INT_ENABLE_LLP_REC_SN_ERR_SHIFT          21 /* established */
#define TPU_INT_ENABLE_LLP_REC_SN_ERR_MASK           0x1u
#define TPU_INT_ENABLE_LLP_REC_SN_ERR_INPLACE (TPU_INT_ENABLE_LLP_REC_SN_ERR_MASK << TPU_INT_ENABLE_LLP_REC_SN_ERR_SHIFT)
#define TPU_INT_ENABLE_LLP_REC_CB_ERR_SHIFT          20 /* established */
#define TPU_INT_ENABLE_LLP_REC_CB_ERR_MASK           0x1u
#define TPU_INT_ENABLE_LLP_REC_CB_ERR_INPLACE (TPU_INT_ENABLE_LLP_REC_CB_ERR_MASK << TPU_INT_ENABLE_LLP_REC_CB_ERR_SHIFT)
#define TPU_INT_ENABLE_LLP_RR_CNT_INT_SHIFT          19 /* established */
#define TPU_INT_ENABLE_LLP_RR_CNT_INT_MASK           0x1u
#define TPU_INT_ENABLE_LLP_RR_CNT_INT_INPLACE (TPU_INT_ENABLE_LLP_RR_CNT_INT_MASK << TPU_INT_ENABLE_LLP_RR_CNT_INT_SHIFT)
#define TPU_INT_ENABLE_LLP_TX_RETRY_SHIFT            18 /* established */
#define TPU_INT_ENABLE_LLP_TX_RETRY_MASK             0x1u
#define TPU_INT_ENABLE_LLP_TX_RETRY_INPLACE (TPU_INT_ENABLE_LLP_TX_RETRY_MASK << TPU_INT_ENABLE_LLP_TX_RETRY_SHIFT)
#define TPU_INT_ENABLE_LLP_TR_CNT_INT_SHIFT          17 /* established */
#define TPU_INT_ENABLE_LLP_TR_CNT_INT_MASK           0x1u
#define TPU_INT_ENABLE_LLP_TR_CNT_INT_INPLACE (TPU_INT_ENABLE_LLP_TR_CNT_INT_MASK << TPU_INT_ENABLE_LLP_TR_CNT_INT_SHIFT)
#define TPU_INT_ENABLE_XLATE_ERR_SHIFT               14 /* established */
#define TPU_INT_ENABLE_XLATE_ERR_MASK                0x1u
#define TPU_INT_ENABLE_XLATE_ERR_INPLACE (TPU_INT_ENABLE_XLATE_ERR_MASK << TPU_INT_ENABLE_XLATE_ERR_SHIFT)
#define TPU_INT_ENABLE_DMA1_ERR_SHIFT                13 /* established */
#define TPU_INT_ENABLE_DMA1_ERR_MASK                 0x1u
#define TPU_INT_ENABLE_DMA1_ERR_INPLACE (TPU_INT_ENABLE_DMA1_ERR_MASK << TPU_INT_ENABLE_DMA1_ERR_SHIFT)
#define TPU_INT_ENABLE_DMA0_ERR_SHIFT                12 /* established */
#define TPU_INT_ENABLE_DMA0_ERR_MASK                 0x1u
#define TPU_INT_ENABLE_DMA0_ERR_INPLACE (TPU_INT_ENABLE_DMA0_ERR_MASK << TPU_INT_ENABLE_DMA0_ERR_SHIFT)
#define TPU_INT_ENABLE_XRD_REQ_TO_SHIFT              9 /* established */
#define TPU_INT_ENABLE_XRD_REQ_TO_MASK               0x1u
#define TPU_INT_ENABLE_XRD_REQ_TO_INPLACE (TPU_INT_ENABLE_XRD_REQ_TO_MASK << TPU_INT_ENABLE_XRD_REQ_TO_SHIFT)
#define TPU_INT_ENABLE_XWR_REQ_TO_SHIFT              8 /* established */
#define TPU_INT_ENABLE_XWR_REQ_TO_MASK               0x1u
#define TPU_INT_ENABLE_XWR_REQ_TO_INPLACE (TPU_INT_ENABLE_XWR_REQ_TO_MASK << TPU_INT_ENABLE_XWR_REQ_TO_SHIFT)
#define TPU_INT_ENABLE_AUX_INT_6_SHIFT               6 /* established */
#define TPU_INT_ENABLE_AUX_INT_6_MASK                0x1u
#define TPU_INT_ENABLE_AUX_INT_6_INPLACE (TPU_INT_ENABLE_AUX_INT_6_MASK << TPU_INT_ENABLE_AUX_INT_6_SHIFT)
#define TPU_INT_ENABLE_AUX_INT_5_SHIFT               5 /* established */
#define TPU_INT_ENABLE_AUX_INT_5_MASK                0x1u
#define TPU_INT_ENABLE_AUX_INT_5_INPLACE (TPU_INT_ENABLE_AUX_INT_5_MASK << TPU_INT_ENABLE_AUX_INT_5_SHIFT)
#define TPU_INT_ENABLE_AUX_INT_4_SHIFT               4 /* established */
#define TPU_INT_ENABLE_AUX_INT_4_MASK                0x1u
#define TPU_INT_ENABLE_AUX_INT_4_INPLACE (TPU_INT_ENABLE_AUX_INT_4_MASK << TPU_INT_ENABLE_AUX_INT_4_SHIFT)
#define TPU_INT_ENABLE_AUX_INT_3_SHIFT               3 /* established */
#define TPU_INT_ENABLE_AUX_INT_3_MASK                0x1u
#define TPU_INT_ENABLE_AUX_INT_3_INPLACE (TPU_INT_ENABLE_AUX_INT_3_MASK << TPU_INT_ENABLE_AUX_INT_3_SHIFT)
#define TPU_INT_ENABLE_AUX_INT_2_SHIFT               2 /* established */
#define TPU_INT_ENABLE_AUX_INT_2_MASK                0x1u
#define TPU_INT_ENABLE_AUX_INT_2_INPLACE (TPU_INT_ENABLE_AUX_INT_2_MASK << TPU_INT_ENABLE_AUX_INT_2_SHIFT)
#define TPU_INT_ENABLE_AUX_INT_1_SHIFT               1 /* established */
#define TPU_INT_ENABLE_AUX_INT_1_MASK                0x1u
#define TPU_INT_ENABLE_AUX_INT_1_INPLACE (TPU_INT_ENABLE_AUX_INT_1_MASK << TPU_INT_ENABLE_AUX_INT_1_SHIFT)
#define TPU_INT_ENABLE_AUX_INT_0_SHIFT               0 /* established */
#define TPU_INT_ENABLE_AUX_INT_0_MASK                0x1u
#define TPU_INT_ENABLE_AUX_INT_0_INPLACE (TPU_INT_ENABLE_AUX_INT_0_MASK << TPU_INT_ENABLE_AUX_INT_0_SHIFT)

/*
 * Interrupt status reset: writing a bit acknowledges it. The driver writes the
 * full defined mask at attach, 1 to acknowledge the barrier interrupt, 2 for
 * the sequencer error interrupt and the saved status for the widget and channel
 * error interrupts, so aux bits are writable here although the header's mask
 * for this register excludes them. Same bit layout as int_status.
 */
/* int_status_reset: w32, reset unknown; shipped register header and shipped
 * driver objects, read in full */
#define TPU_INT_STATUS_RESET                         0x000114 /* established */
#define TPU_INT_STATUS_RESET_LINK_RESET_SHIFT        30 /* established */
#define TPU_INT_STATUS_RESET_LINK_RESET_MASK         0x1u
#define TPU_INT_STATUS_RESET_LINK_RESET_INPLACE (TPU_INT_STATUS_RESET_LINK_RESET_MASK << TPU_INT_STATUS_RESET_LINK_RESET_SHIFT)
#define TPU_INT_STATUS_RESET_UNEXP_RESP_SHIFT        29 /* established */
#define TPU_INT_STATUS_RESET_UNEXP_RESP_MASK         0x1u
#define TPU_INT_STATUS_RESET_UNEXP_RESP_INPLACE (TPU_INT_STATUS_RESET_UNEXP_RESP_MASK << TPU_INT_STATUS_RESET_UNEXP_RESP_SHIFT)
#define TPU_INT_STATUS_RESET_BAD_XRSP_PKT_SHIFT      28 /* established */
#define TPU_INT_STATUS_RESET_BAD_XRSP_PKT_MASK       0x1u
#define TPU_INT_STATUS_RESET_BAD_XRSP_PKT_INPLACE (TPU_INT_STATUS_RESET_BAD_XRSP_PKT_MASK << TPU_INT_STATUS_RESET_BAD_XRSP_PKT_SHIFT)
#define TPU_INT_STATUS_RESET_BAD_XREQ_PKT_SHIFT      27 /* established */
#define TPU_INT_STATUS_RESET_BAD_XREQ_PKT_MASK       0x1u
#define TPU_INT_STATUS_RESET_BAD_XREQ_PKT_INPLACE (TPU_INT_STATUS_RESET_BAD_XREQ_PKT_MASK << TPU_INT_STATUS_RESET_BAD_XREQ_PKT_SHIFT)
#define TPU_INT_STATUS_RESET_RESP_ERR_SHIFT          26 /* established */
#define TPU_INT_STATUS_RESET_RESP_ERR_MASK           0x1u
#define TPU_INT_STATUS_RESET_RESP_ERR_INPLACE (TPU_INT_STATUS_RESET_RESP_ERR_MASK << TPU_INT_STATUS_RESET_RESP_ERR_SHIFT)
#define TPU_INT_STATUS_RESET_REQ_ERR_SHIFT           25 /* established */
#define TPU_INT_STATUS_RESET_REQ_ERR_MASK            0x1u
#define TPU_INT_STATUS_RESET_REQ_ERR_INPLACE (TPU_INT_STATUS_RESET_REQ_ERR_MASK << TPU_INT_STATUS_RESET_REQ_ERR_SHIFT)
#define TPU_INT_STATUS_RESET_BAD_ADDR_SHIFT          24 /* established */
#define TPU_INT_STATUS_RESET_BAD_ADDR_MASK           0x1u
#define TPU_INT_STATUS_RESET_BAD_ADDR_INPLACE (TPU_INT_STATUS_RESET_BAD_ADDR_MASK << TPU_INT_STATUS_RESET_BAD_ADDR_SHIFT)
#define TPU_INT_STATUS_RESET_UNS_XOP_SHIFT           23 /* established */
#define TPU_INT_STATUS_RESET_UNS_XOP_MASK            0x1u
#define TPU_INT_STATUS_RESET_UNS_XOP_INPLACE (TPU_INT_STATUS_RESET_UNS_XOP_MASK << TPU_INT_STATUS_RESET_UNS_XOP_SHIFT)
#define TPU_INT_STATUS_RESET_XREQ_OFLOW_SHIFT        22 /* established */
#define TPU_INT_STATUS_RESET_XREQ_OFLOW_MASK         0x1u
#define TPU_INT_STATUS_RESET_XREQ_OFLOW_INPLACE (TPU_INT_STATUS_RESET_XREQ_OFLOW_MASK << TPU_INT_STATUS_RESET_XREQ_OFLOW_SHIFT)
#define TPU_INT_STATUS_RESET_LLP_REC_SN_ERR_SHIFT    21 /* established */
#define TPU_INT_STATUS_RESET_LLP_REC_SN_ERR_MASK     0x1u
#define TPU_INT_STATUS_RESET_LLP_REC_SN_ERR_INPLACE (TPU_INT_STATUS_RESET_LLP_REC_SN_ERR_MASK << TPU_INT_STATUS_RESET_LLP_REC_SN_ERR_SHIFT)
#define TPU_INT_STATUS_RESET_LLP_REC_CB_ERR_SHIFT    20 /* established */
#define TPU_INT_STATUS_RESET_LLP_REC_CB_ERR_MASK     0x1u
#define TPU_INT_STATUS_RESET_LLP_REC_CB_ERR_INPLACE (TPU_INT_STATUS_RESET_LLP_REC_CB_ERR_MASK << TPU_INT_STATUS_RESET_LLP_REC_CB_ERR_SHIFT)
#define TPU_INT_STATUS_RESET_LLP_RR_CNT_INT_SHIFT    19 /* established */
#define TPU_INT_STATUS_RESET_LLP_RR_CNT_INT_MASK     0x1u
#define TPU_INT_STATUS_RESET_LLP_RR_CNT_INT_INPLACE (TPU_INT_STATUS_RESET_LLP_RR_CNT_INT_MASK << TPU_INT_STATUS_RESET_LLP_RR_CNT_INT_SHIFT)
#define TPU_INT_STATUS_RESET_LLP_TX_RETRY_SHIFT      18 /* established */
#define TPU_INT_STATUS_RESET_LLP_TX_RETRY_MASK       0x1u
#define TPU_INT_STATUS_RESET_LLP_TX_RETRY_INPLACE (TPU_INT_STATUS_RESET_LLP_TX_RETRY_MASK << TPU_INT_STATUS_RESET_LLP_TX_RETRY_SHIFT)
#define TPU_INT_STATUS_RESET_LLP_TR_CNT_INT_SHIFT    17 /* established */
#define TPU_INT_STATUS_RESET_LLP_TR_CNT_INT_MASK     0x1u
#define TPU_INT_STATUS_RESET_LLP_TR_CNT_INT_INPLACE (TPU_INT_STATUS_RESET_LLP_TR_CNT_INT_MASK << TPU_INT_STATUS_RESET_LLP_TR_CNT_INT_SHIFT)
#define TPU_INT_STATUS_RESET_XLATE_ERR_SHIFT         14 /* established */
#define TPU_INT_STATUS_RESET_XLATE_ERR_MASK          0x1u
#define TPU_INT_STATUS_RESET_XLATE_ERR_INPLACE (TPU_INT_STATUS_RESET_XLATE_ERR_MASK << TPU_INT_STATUS_RESET_XLATE_ERR_SHIFT)
#define TPU_INT_STATUS_RESET_DMA1_ERR_SHIFT          13 /* established */
#define TPU_INT_STATUS_RESET_DMA1_ERR_MASK           0x1u
#define TPU_INT_STATUS_RESET_DMA1_ERR_INPLACE (TPU_INT_STATUS_RESET_DMA1_ERR_MASK << TPU_INT_STATUS_RESET_DMA1_ERR_SHIFT)
#define TPU_INT_STATUS_RESET_DMA0_ERR_SHIFT          12 /* established */
#define TPU_INT_STATUS_RESET_DMA0_ERR_MASK           0x1u
#define TPU_INT_STATUS_RESET_DMA0_ERR_INPLACE (TPU_INT_STATUS_RESET_DMA0_ERR_MASK << TPU_INT_STATUS_RESET_DMA0_ERR_SHIFT)
#define TPU_INT_STATUS_RESET_XRD_REQ_TO_SHIFT        9 /* established */
#define TPU_INT_STATUS_RESET_XRD_REQ_TO_MASK         0x1u
#define TPU_INT_STATUS_RESET_XRD_REQ_TO_INPLACE (TPU_INT_STATUS_RESET_XRD_REQ_TO_MASK << TPU_INT_STATUS_RESET_XRD_REQ_TO_SHIFT)
#define TPU_INT_STATUS_RESET_XWR_REQ_TO_SHIFT        8 /* established */
#define TPU_INT_STATUS_RESET_XWR_REQ_TO_MASK         0x1u
#define TPU_INT_STATUS_RESET_XWR_REQ_TO_INPLACE (TPU_INT_STATUS_RESET_XWR_REQ_TO_MASK << TPU_INT_STATUS_RESET_XWR_REQ_TO_SHIFT)
#define TPU_INT_STATUS_RESET_AUX_INT_6_SHIFT         6 /* established */
#define TPU_INT_STATUS_RESET_AUX_INT_6_MASK          0x1u
#define TPU_INT_STATUS_RESET_AUX_INT_6_INPLACE (TPU_INT_STATUS_RESET_AUX_INT_6_MASK << TPU_INT_STATUS_RESET_AUX_INT_6_SHIFT)
#define TPU_INT_STATUS_RESET_AUX_INT_5_SHIFT         5 /* established */
#define TPU_INT_STATUS_RESET_AUX_INT_5_MASK          0x1u
#define TPU_INT_STATUS_RESET_AUX_INT_5_INPLACE (TPU_INT_STATUS_RESET_AUX_INT_5_MASK << TPU_INT_STATUS_RESET_AUX_INT_5_SHIFT)
#define TPU_INT_STATUS_RESET_AUX_INT_4_SHIFT         4 /* established */
#define TPU_INT_STATUS_RESET_AUX_INT_4_MASK          0x1u
#define TPU_INT_STATUS_RESET_AUX_INT_4_INPLACE (TPU_INT_STATUS_RESET_AUX_INT_4_MASK << TPU_INT_STATUS_RESET_AUX_INT_4_SHIFT)
#define TPU_INT_STATUS_RESET_AUX_INT_3_SHIFT         3 /* established */
#define TPU_INT_STATUS_RESET_AUX_INT_3_MASK          0x1u
#define TPU_INT_STATUS_RESET_AUX_INT_3_INPLACE (TPU_INT_STATUS_RESET_AUX_INT_3_MASK << TPU_INT_STATUS_RESET_AUX_INT_3_SHIFT)
#define TPU_INT_STATUS_RESET_AUX_INT_2_SHIFT         2 /* established */
#define TPU_INT_STATUS_RESET_AUX_INT_2_MASK          0x1u
#define TPU_INT_STATUS_RESET_AUX_INT_2_INPLACE (TPU_INT_STATUS_RESET_AUX_INT_2_MASK << TPU_INT_STATUS_RESET_AUX_INT_2_SHIFT)
#define TPU_INT_STATUS_RESET_AUX_INT_1_SHIFT         1 /* established */
#define TPU_INT_STATUS_RESET_AUX_INT_1_MASK          0x1u
#define TPU_INT_STATUS_RESET_AUX_INT_1_INPLACE (TPU_INT_STATUS_RESET_AUX_INT_1_MASK << TPU_INT_STATUS_RESET_AUX_INT_1_SHIFT)
#define TPU_INT_STATUS_RESET_AUX_INT_0_SHIFT         0 /* established */
#define TPU_INT_STATUS_RESET_AUX_INT_0_MASK          0x1u
#define TPU_INT_STATUS_RESET_AUX_INT_0_INPLACE (TPU_INT_STATUS_RESET_AUX_INT_0_MASK << TPU_INT_STATUS_RESET_AUX_INT_0_SHIFT)

/*
 * Auxiliary interrupt destination, one per aux interrupt (0 to 6, stride 8).
 * Holds address bits 47:32 in bits 23:8 (address bits 31:24 are not carried)
 * and the vector in bits 7:0; the target widget is not in this register. The
 * driver programs 0 (barrier), 1 (sequencer error) and 2 (channel error), and
 * leaves 3 to 6 at the invalid value 0x00ffffff written at attach.
 */
/* int_addr: w32, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_INT_ADDR                                 0x000134 /* established */
#define TPU_INT_ADDR_COUNT                           7
#define TPU_INT_ADDR_STRIDE                          8
#define TPU_INT_ADDR_ADDR_SHIFT                      8 /* established */
#define TPU_INT_ADDR_ADDR_MASK                       0xffffu
#define TPU_INT_ADDR_ADDR_INPLACE (TPU_INT_ADDR_ADDR_MASK << TPU_INT_ADDR_ADDR_SHIFT)
#define TPU_INT_ADDR_VECTOR_SHIFT                    0 /* established */
#define TPU_INT_ADDR_VECTOR_MASK                     0xffu
#define TPU_INT_ADDR_VECTOR_INPLACE (TPU_INT_ADDR_VECTOR_MASK << TPU_INT_ADDR_VECTOR_SHIFT)

/*
 * User definable sense pins, eight external test pins. Read only in the
 * register dump.
 */
/* sense: r32, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_SENSE                                    0x000184 /* established */
#define TPU_SENSE_PIN_SHIFT                          0 /* established */
#define TPU_SENSE_PIN_MASK                           0xffu
#define TPU_SENSE_PIN_INPLACE (TPU_SENSE_PIN_MASK << TPU_SENSE_PIN_SHIFT)

/*
 * User definable enable for the eight external test pins (the header names them
 * LED drivers). The driver writes 0xffffff00 at attach to gate a constant zero
 * onto the pins, and the privileged external-test ioctl writes an arbitrary
 * pattern.
 */
/* leds: rw32, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_LEDS                                     0x00018c /* established */
#define TPU_LEDS_SELECT_SHIFT                        8 /* established */
#define TPU_LEDS_SELECT_MASK                         0xffffffu
#define TPU_LEDS_SELECT_INPLACE (TPU_LEDS_SELECT_MASK << TPU_LEDS_SELECT_SHIFT)
#define TPU_LEDS_PIN_ENABLE_SHIFT                    0 /* established */
#define TPU_LEDS_PIN_ENABLE_MASK                     0xffu
#define TPU_LEDS_PIN_ENABLE_INPLACE (TPU_LEDS_PIN_ENABLE_MASK << TPU_LEDS_PIN_ENABLE_SHIFT)

/*
 * Address translation configuration: page size code and a per-DMA-engine
 * enable. The driver writes both enables and the page size code of the run
 * before loading the table.
 */
/* att_config: rw32, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_ATT_CONFIG                               0x080004 /* established */
#define TPU_ATT_CONFIG_ENABLE_1_SHIFT                5 /* inferred */
#define TPU_ATT_CONFIG_ENABLE_1_MASK                 0x1u
#define TPU_ATT_CONFIG_ENABLE_1_INPLACE (TPU_ATT_CONFIG_ENABLE_1_MASK << TPU_ATT_CONFIG_ENABLE_1_SHIFT)
#define TPU_ATT_CONFIG_ENABLE_0_SHIFT                4 /* inferred */
#define TPU_ATT_CONFIG_ENABLE_0_MASK                 0x1u
#define TPU_ATT_CONFIG_ENABLE_0_INPLACE (TPU_ATT_CONFIG_ENABLE_0_MASK << TPU_ATT_CONFIG_ENABLE_0_SHIFT)
#define TPU_ATT_CONFIG_PAGE_SIZE_SHIFT               0 /* established */
#define TPU_ATT_CONFIG_PAGE_SIZE_MASK                0x7u
#define TPU_ATT_CONFIG_PAGE_SIZE_INPLACE (TPU_ATT_CONFIG_PAGE_SIZE_MASK << TPU_ATT_CONFIG_PAGE_SIZE_SHIFT)

/*
 * Address translation diagnostic. The driver writes 0.
 */
/* att_diag: rw32, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_ATT_DIAG                                 0x08000c /* established */
#define TPU_ATT_DIAG_PARITY_FORCE_SHIFT              4 /* established */
#define TPU_ATT_DIAG_PARITY_FORCE_MASK               0x1u
#define TPU_ATT_DIAG_PARITY_FORCE_INPLACE (TPU_ATT_DIAG_PARITY_FORCE_MASK << TPU_ATT_DIAG_PARITY_FORCE_SHIFT)

/*
 * Translation table, 128 entries, one per page of the run. Entry i translates
 * the TPU-side address range [i * page size, (i + 1) * page size). The driver
 * writes the page's DMA address OR valid for each page of the run and zeroes
 * the entries after the run and at attach. The page_addr field is bits 47:14,
 * so 16 KB is the smallest granule.
 */
/* att_entry: rw64, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_ATT_ENTRY                                0x080400 /* established */
#define TPU_ATT_ENTRY_COUNT                          128
#define TPU_ATT_ENTRY_STRIDE                         8
#define TPU_ATT_ENTRY_PE_SHIFT                       50 /* inferred */
#define TPU_ATT_ENTRY_PE_MASK                        0xfull
#define TPU_ATT_ENTRY_PE_INPLACE (TPU_ATT_ENTRY_PE_MASK << TPU_ATT_ENTRY_PE_SHIFT)
#define TPU_ATT_ENTRY_VALID_SHIFT                    49 /* established */
#define TPU_ATT_ENTRY_VALID_MASK                     0x1ull
#define TPU_ATT_ENTRY_VALID_INPLACE (TPU_ATT_ENTRY_VALID_MASK << TPU_ATT_ENTRY_VALID_SHIFT)
#define TPU_ATT_ENTRY_RO_SHIFT                       48 /* inferred */
#define TPU_ATT_ENTRY_RO_MASK                        0x1ull
#define TPU_ATT_ENTRY_RO_INPLACE (TPU_ATT_ENTRY_RO_MASK << TPU_ATT_ENTRY_RO_SHIFT)
#define TPU_ATT_ENTRY_PAGE_ADDR_SHIFT                14 /* established */
#define TPU_ATT_ENTRY_PAGE_ADDR_MASK                 0x3ffffffffull
#define TPU_ATT_ENTRY_PAGE_ADDR_INPLACE (TPU_ATT_ENTRY_PAGE_ADDR_MASK << TPU_ATT_ENTRY_PAGE_ADDR_SHIFT)

/*
 * DMA engine configuration 0 (engine 0 base 0x100000, engine 1 base 0x200000,
 * same layout). The driver writes 0x100000 at attach and later rewrites bits
 * 19:16 with the target widget of the interrupt, so DMA data follows the same
 * path as the interrupt. Bit 20 is the coherent-transaction bit by the driver
 * author's comment.
 */
/* dma_config0: rw64, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_DMA_CONFIG0                              0x100000 /* established */
#define TPU_DMA_CONFIG0_COUNT                        2
#define TPU_DMA_CONFIG0_STRIDE                       1048576
#define TPU_DMA_CONFIG0_COHERENT_SHIFT               20 /* inferred */
#define TPU_DMA_CONFIG0_COHERENT_MASK                0x1ull
#define TPU_DMA_CONFIG0_COHERENT_INPLACE (TPU_DMA_CONFIG0_COHERENT_MASK << TPU_DMA_CONFIG0_COHERENT_SHIFT)
#define TPU_DMA_CONFIG0_TARGET_ID_SHIFT              16 /* established */
#define TPU_DMA_CONFIG0_TARGET_ID_MASK               0xfull
#define TPU_DMA_CONFIG0_TARGET_ID_INPLACE (TPU_DMA_CONFIG0_TARGET_ID_MASK << TPU_DMA_CONFIG0_TARGET_ID_SHIFT)

/*
 * DMA engine configuration 1. Initialised and updated exactly like dma_config0;
 * what the two registers separate (read and write direction is the obvious
 * guess) is unknown.
 */
/* dma_config1: rw64, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_DMA_CONFIG1                              0x100008 /* established */
#define TPU_DMA_CONFIG1_COUNT                        2
#define TPU_DMA_CONFIG1_STRIDE                       1048576
#define TPU_DMA_CONFIG1_COHERENT_SHIFT               20 /* inferred */
#define TPU_DMA_CONFIG1_COHERENT_MASK                0x1ull
#define TPU_DMA_CONFIG1_COHERENT_INPLACE (TPU_DMA_CONFIG1_COHERENT_MASK << TPU_DMA_CONFIG1_COHERENT_SHIFT)
#define TPU_DMA_CONFIG1_TARGET_ID_SHIFT              16 /* established */
#define TPU_DMA_CONFIG1_TARGET_ID_MASK               0xfull
#define TPU_DMA_CONFIG1_TARGET_ID_INPLACE (TPU_DMA_CONFIG1_TARGET_ID_MASK << TPU_DMA_CONFIG1_TARGET_ID_SHIFT)

/*
 * DMA engine status, read by the interrupt handlers and returned to the user
 * after each run. Field names are the header's; the bit effects are not
 * exercised by driver code.
 */
/* dma_status: r64, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_DMA_STATUS                               0x100010 /* established */
#define TPU_DMA_STATUS_COUNT                         2
#define TPU_DMA_STATUS_STRIDE                        1048576
#define TPU_DMA_STATUS_XLATE_OOB_SHIFT               26 /* established */
#define TPU_DMA_STATUS_XLATE_OOB_MASK                0x1ull
#define TPU_DMA_STATUS_XLATE_OOB_INPLACE (TPU_DMA_STATUS_XLATE_OOB_MASK << TPU_DMA_STATUS_XLATE_OOB_SHIFT)
#define TPU_DMA_STATUS_XLATE_INV_SHIFT               25 /* established */
#define TPU_DMA_STATUS_XLATE_INV_MASK                0x1ull
#define TPU_DMA_STATUS_XLATE_INV_INPLACE (TPU_DMA_STATUS_XLATE_INV_MASK << TPU_DMA_STATUS_XLATE_INV_SHIFT)
#define TPU_DMA_STATUS_XLATE_PE_SHIFT                24 /* established */
#define TPU_DMA_STATUS_XLATE_PE_MASK                 0x1ull
#define TPU_DMA_STATUS_XLATE_PE_INPLACE (TPU_DMA_STATUS_XLATE_PE_MASK << TPU_DMA_STATUS_XLATE_PE_SHIFT)
#define TPU_DMA_STATUS_PROT_ERR_SHIFT                22 /* established */
#define TPU_DMA_STATUS_PROT_ERR_MASK                 0x1ull
#define TPU_DMA_STATUS_PROT_ERR_INPLACE (TPU_DMA_STATUS_PROT_ERR_MASK << TPU_DMA_STATUS_PROT_ERR_SHIFT)
#define TPU_DMA_STATUS_WR_REQ_TO_SHIFT               21 /* established */
#define TPU_DMA_STATUS_WR_REQ_TO_MASK                0x1ull
#define TPU_DMA_STATUS_WR_REQ_TO_INPLACE (TPU_DMA_STATUS_WR_REQ_TO_MASK << TPU_DMA_STATUS_WR_REQ_TO_SHIFT)
#define TPU_DMA_STATUS_RD_REQ_TO_SHIFT               20 /* established */
#define TPU_DMA_STATUS_RD_REQ_TO_MASK                0x1ull
#define TPU_DMA_STATUS_RD_REQ_TO_INPLACE (TPU_DMA_STATUS_RD_REQ_TO_MASK << TPU_DMA_STATUS_RD_REQ_TO_SHIFT)
#define TPU_DMA_STATUS_PBUF_UFLOW_SHIFT              19 /* established */
#define TPU_DMA_STATUS_PBUF_UFLOW_MASK               0x1ull
#define TPU_DMA_STATUS_PBUF_UFLOW_INPLACE (TPU_DMA_STATUS_PBUF_UFLOW_MASK << TPU_DMA_STATUS_PBUF_UFLOW_SHIFT)
#define TPU_DMA_STATUS_XPKT_ERR_SHIFT                18 /* established */
#define TPU_DMA_STATUS_XPKT_ERR_MASK                 0x1ull
#define TPU_DMA_STATUS_XPKT_ERR_INPLACE (TPU_DMA_STATUS_XPKT_ERR_MASK << TPU_DMA_STATUS_XPKT_ERR_SHIFT)
#define TPU_DMA_STATUS_PBUF_OFLOW_SHIFT              17 /* established */
#define TPU_DMA_STATUS_PBUF_OFLOW_MASK               0x1ull
#define TPU_DMA_STATUS_PBUF_OFLOW_INPLACE (TPU_DMA_STATUS_PBUF_OFLOW_MASK << TPU_DMA_STATUS_PBUF_OFLOW_SHIFT)
#define TPU_DMA_STATUS_RESP_ERR_SHIFT                16 /* established */
#define TPU_DMA_STATUS_RESP_ERR_MASK                 0x1ull
#define TPU_DMA_STATUS_RESP_ERR_INPLACE (TPU_DMA_STATUS_RESP_ERR_MASK << TPU_DMA_STATUS_RESP_ERR_SHIFT)
#define TPU_DMA_STATUS_STALE_PKT_SHIFT               13 /* established */
#define TPU_DMA_STATUS_STALE_PKT_MASK                0x1ull
#define TPU_DMA_STATUS_STALE_PKT_INPLACE (TPU_DMA_STATUS_STALE_PKT_MASK << TPU_DMA_STATUS_STALE_PKT_SHIFT)
#define TPU_DMA_STATUS_PPG_PE_SHIFT                  12 /* established */
#define TPU_DMA_STATUS_PPG_PE_MASK                   0x1ull
#define TPU_DMA_STATUS_PPG_PE_INPLACE (TPU_DMA_STATUS_PPG_PE_MASK << TPU_DMA_STATUS_PPG_PE_SHIFT)
#define TPU_DMA_STATUS_PBUF_PE_SHIFT                 8 /* established */
#define TPU_DMA_STATUS_PBUF_PE_MASK                  0xfull
#define TPU_DMA_STATUS_PBUF_PE_INPLACE (TPU_DMA_STATUS_PBUF_PE_MASK << TPU_DMA_STATUS_PBUF_PE_SHIFT)
#define TPU_DMA_STATUS_CREDIT_CNT_SHIFT              4 /* established */
#define TPU_DMA_STATUS_CREDIT_CNT_MASK               0xfull
#define TPU_DMA_STATUS_CREDIT_CNT_INPLACE (TPU_DMA_STATUS_CREDIT_CNT_MASK << TPU_DMA_STATUS_CREDIT_CNT_SHIFT)
#define TPU_DMA_STATUS_REQ_OUT_SHIFT                 0 /* established */
#define TPU_DMA_STATUS_REQ_OUT_MASK                  0xfull
#define TPU_DMA_STATUS_REQ_OUT_INPLACE (TPU_DMA_STATUS_REQ_OUT_MASK << TPU_DMA_STATUS_REQ_OUT_SHIFT)

/*
 * DMA engine diagnostic mode. The driver writes 0 at attach.
 */
/* dma_diag_mode: rw64, reset unknown; shipped register header and shipped
 * driver objects, read in full */
#define TPU_DMA_DIAG_MODE                            0x100018 /* established */
#define TPU_DMA_DIAG_MODE_COUNT                      2
#define TPU_DMA_DIAG_MODE_STRIDE                     1048576

/*
 * DMA engine performance timer, reset to 0 before each run. The driver and its
 * debug code treat one tick as 10 ns (the debug output computes MB/s from words
 * and ticks).
 */
/* dma_perf_timer: rw64, reset unknown; shipped register header and shipped
 * driver objects, read in full */
#define TPU_DMA_PERF_TIMER                           0x100020 /* established */
#define TPU_DMA_PERF_TIMER_COUNT                     2
#define TPU_DMA_PERF_TIMER_STRIDE                    1048576

/*
 * DMA engine performance counter, reset to 0 before each run; counts 8-byte
 * words moved (the debug output multiplies by 8). Engine 0 is the host-to-TPU
 * direction and engine 1 the TPU-to-host direction by the driver's statistics
 * names.
 */
/* dma_perf_count: rw64, reset unknown; shipped register header and shipped
 * driver objects, read in full */
#define TPU_DMA_PERF_COUNT                           0x100028 /* established */
#define TPU_DMA_PERF_COUNT_COUNT                     2
#define TPU_DMA_PERF_COUNT_STRIDE                    1048576

/*
 * DMA engine performance configuration. The driver writes 0x1d at attach and
 * before every run; the fields are not decoded anywhere.
 */
/* dma_perf_config: rw64, reset unknown; shipped register header and shipped
 * driver objects, read in full */
#define TPU_DMA_PERF_CONFIG                          0x100030 /* established */
#define TPU_DMA_PERF_CONFIG_COUNT                    2
#define TPU_DMA_PERF_CONFIG_STRIDE                   1048576

/*
 * Sequencer register 0 (register address 92). Host loaded instruction. Cleared
 * by the driver at attach; every run writes 0xfff to it before the boot
 * sequence.
 */
/* ldi_risc_i_opcode: rw64, reset unknown; shipped register header and shipped
 * driver objects, read in full */
#define TPU_LDI_RISC_I_OPCODE                        0x3002e0 /* established */
#define TPU_LDI_RISC_I_OPCODE_MSW_SHIFT              32 /* established */
#define TPU_LDI_RISC_I_OPCODE_MSW_MASK               0xffffffffull
#define TPU_LDI_RISC_I_OPCODE_MSW_INPLACE (TPU_LDI_RISC_I_OPCODE_MSW_MASK << TPU_LDI_RISC_I_OPCODE_MSW_SHIFT)
#define TPU_LDI_RISC_I_OPCODE_LSW_SHIFT              0 /* established */
#define TPU_LDI_RISC_I_OPCODE_LSW_MASK               0xffffffffull
#define TPU_LDI_RISC_I_OPCODE_LSW_INPLACE (TPU_LDI_RISC_I_OPCODE_LSW_MASK << TPU_LDI_RISC_I_OPCODE_LSW_SHIFT)

/*
 * Sequencer register 1 (register address 93). Mode and barrier control of the
 * sequencer's two data ports. Cleared by the driver at attach and before each
 * run; the fields are the header's, and no driver code sets any of them.
 */
/* ldi_risc_mode: rw64, reset unknown; shipped register header and shipped
 * driver objects, read in full */
#define TPU_LDI_RISC_MODE                            0x3002e8 /* established */
#define TPU_LDI_RISC_MODE_S_RISC_MODE_SHIFT          63 /* established */
#define TPU_LDI_RISC_MODE_S_RISC_MODE_MASK           0x1ull
#define TPU_LDI_RISC_MODE_S_RISC_MODE_INPLACE (TPU_LDI_RISC_MODE_S_RISC_MODE_MASK << TPU_LDI_RISC_MODE_S_RISC_MODE_SHIFT)
#define TPU_LDI_RISC_MODE_X_RISC_OPCODE_SHIFT        59 /* established */
#define TPU_LDI_RISC_MODE_X_RISC_OPCODE_MASK         0xfull
#define TPU_LDI_RISC_MODE_X_RISC_OPCODE_INPLACE (TPU_LDI_RISC_MODE_X_RISC_OPCODE_MASK << TPU_LDI_RISC_MODE_X_RISC_OPCODE_SHIFT)
#define TPU_LDI_RISC_MODE_X_RISC_I_CODE_SHIFT        55 /* established */
#define TPU_LDI_RISC_MODE_X_RISC_I_CODE_MASK         0xfull
#define TPU_LDI_RISC_MODE_X_RISC_I_CODE_INPLACE (TPU_LDI_RISC_MODE_X_RISC_I_CODE_MASK << TPU_LDI_RISC_MODE_X_RISC_I_CODE_SHIFT)
#define TPU_LDI_RISC_MODE_X_PORT_BIT_SHIFT           54 /* established */
#define TPU_LDI_RISC_MODE_X_PORT_BIT_MASK            0x1ull
#define TPU_LDI_RISC_MODE_X_PORT_BIT_INPLACE (TPU_LDI_RISC_MODE_X_PORT_BIT_MASK << TPU_LDI_RISC_MODE_X_PORT_BIT_SHIFT)
#define TPU_LDI_RISC_MODE_R_PORT_BIT_SHIFT           53 /* established */
#define TPU_LDI_RISC_MODE_R_PORT_BIT_MASK            0x1ull
#define TPU_LDI_RISC_MODE_R_PORT_BIT_INPLACE (TPU_LDI_RISC_MODE_R_PORT_BIT_MASK << TPU_LDI_RISC_MODE_R_PORT_BIT_SHIFT)
#define TPU_LDI_RISC_MODE_S_RESET_MSK_SHIFT          52 /* established */
#define TPU_LDI_RISC_MODE_S_RESET_MSK_MASK           0x1ull
#define TPU_LDI_RISC_MODE_S_RESET_MSK_INPLACE (TPU_LDI_RISC_MODE_S_RESET_MSK_MASK << TPU_LDI_RISC_MODE_S_RESET_MSK_SHIFT)
#define TPU_LDI_RISC_MODE_S_SEL_TP_SHIFT             50 /* established */
#define TPU_LDI_RISC_MODE_S_SEL_TP_MASK              0x3ull
#define TPU_LDI_RISC_MODE_S_SEL_TP_INPLACE (TPU_LDI_RISC_MODE_S_SEL_TP_MASK << TPU_LDI_RISC_MODE_S_SEL_TP_SHIFT)
#define TPU_LDI_RISC_MODE_BARRIER_R_DONE_SHIFT       48 /* established */
#define TPU_LDI_RISC_MODE_BARRIER_R_DONE_MASK        0x1ull
#define TPU_LDI_RISC_MODE_BARRIER_R_DONE_INPLACE (TPU_LDI_RISC_MODE_BARRIER_R_DONE_MASK << TPU_LDI_RISC_MODE_BARRIER_R_DONE_SHIFT)
#define TPU_LDI_RISC_MODE_BARRIER_X_DONE_SHIFT       47 /* established */
#define TPU_LDI_RISC_MODE_BARRIER_X_DONE_MASK        0x1ull
#define TPU_LDI_RISC_MODE_BARRIER_X_DONE_INPLACE (TPU_LDI_RISC_MODE_BARRIER_X_DONE_MASK << TPU_LDI_RISC_MODE_BARRIER_X_DONE_SHIFT)
#define TPU_LDI_RISC_MODE_BARRIER_SINGLE_CYCLE_SHIFT 46 /* established */
#define TPU_LDI_RISC_MODE_BARRIER_SINGLE_CYCLE_MASK  0x1ull
#define TPU_LDI_RISC_MODE_BARRIER_SINGLE_CYCLE_INPLACE (TPU_LDI_RISC_MODE_BARRIER_SINGLE_CYCLE_MASK << TPU_LDI_RISC_MODE_BARRIER_SINGLE_CYCLE_SHIFT)
#define TPU_LDI_RISC_MODE_BARRIER_RISC_SHIFT         45 /* established */
#define TPU_LDI_RISC_MODE_BARRIER_RISC_MASK          0x1ull
#define TPU_LDI_RISC_MODE_BARRIER_RISC_INPLACE (TPU_LDI_RISC_MODE_BARRIER_RISC_MASK << TPU_LDI_RISC_MODE_BARRIER_RISC_SHIFT)
#define TPU_LDI_RISC_MODE_BARRIER_INTERRUPT_SHIFT    44 /* established */
#define TPU_LDI_RISC_MODE_BARRIER_INTERRUPT_MASK     0x1ull
#define TPU_LDI_RISC_MODE_BARRIER_INTERRUPT_INPLACE (TPU_LDI_RISC_MODE_BARRIER_INTERRUPT_MASK << TPU_LDI_RISC_MODE_BARRIER_INTERRUPT_SHIFT)
#define TPU_LDI_RISC_MODE_BARRIER_CLEAR_SELECT_SHIFT 43 /* established */
#define TPU_LDI_RISC_MODE_BARRIER_CLEAR_SELECT_MASK  0x1ull
#define TPU_LDI_RISC_MODE_BARRIER_CLEAR_SELECT_INPLACE (TPU_LDI_RISC_MODE_BARRIER_CLEAR_SELECT_MASK << TPU_LDI_RISC_MODE_BARRIER_CLEAR_SELECT_SHIFT)
#define TPU_LDI_RISC_MODE_BARRIER_CND_SELECT_SHIFT   42 /* established */
#define TPU_LDI_RISC_MODE_BARRIER_CND_SELECT_MASK    0x1ull
#define TPU_LDI_RISC_MODE_BARRIER_CND_SELECT_INPLACE (TPU_LDI_RISC_MODE_BARRIER_CND_SELECT_MASK << TPU_LDI_RISC_MODE_BARRIER_CND_SELECT_SHIFT)
#define TPU_LDI_RISC_MODE_BARRIER_LSP_PEND_SHIFT     41 /* established */
#define TPU_LDI_RISC_MODE_BARRIER_LSP_PEND_MASK      0x1ull
#define TPU_LDI_RISC_MODE_BARRIER_LSP_PEND_INPLACE (TPU_LDI_RISC_MODE_BARRIER_LSP_PEND_MASK << TPU_LDI_RISC_MODE_BARRIER_LSP_PEND_SHIFT)
#define TPU_LDI_RISC_MODE_BARRIER_LSP_SHIFT          40 /* established */
#define TPU_LDI_RISC_MODE_BARRIER_LSP_MASK           0x1ull
#define TPU_LDI_RISC_MODE_BARRIER_LSP_INPLACE (TPU_LDI_RISC_MODE_BARRIER_LSP_MASK << TPU_LDI_RISC_MODE_BARRIER_LSP_SHIFT)
#define TPU_LDI_RISC_MODE_BARRIER_STATUS_CODE_SHIFT  32 /* established */
#define TPU_LDI_RISC_MODE_BARRIER_STATUS_CODE_MASK   0xffull
#define TPU_LDI_RISC_MODE_BARRIER_STATUS_CODE_INPLACE (TPU_LDI_RISC_MODE_BARRIER_STATUS_CODE_MASK << TPU_LDI_RISC_MODE_BARRIER_STATUS_CODE_SHIFT)
#define TPU_LDI_RISC_MODE_S_C_DONE_CODE_SHIFT        24 /* established */
#define TPU_LDI_RISC_MODE_S_C_DONE_CODE_MASK         0xffull
#define TPU_LDI_RISC_MODE_S_C_DONE_CODE_INPLACE (TPU_LDI_RISC_MODE_S_C_DONE_CODE_MASK << TPU_LDI_RISC_MODE_S_C_DONE_CODE_SHIFT)
#define TPU_LDI_RISC_MODE_X_RISC_BLK_SIZE_SHIFT      0 /* established */
#define TPU_LDI_RISC_MODE_X_RISC_BLK_SIZE_MASK       0x3fffffull
#define TPU_LDI_RISC_MODE_X_RISC_BLK_SIZE_INPLACE (TPU_LDI_RISC_MODE_X_RISC_BLK_SIZE_MASK << TPU_LDI_RISC_MODE_X_RISC_BLK_SIZE_SHIFT)

/*
 * Sequencer register 2 (register address 94). Start address of the transmit
 * port plus test controls. The driver sets read_back here (and p_override in
 * the flag register) while it reads the instruction memory back.
 */
/* ldi_x_risc_sadr: rw64, reset unknown; shipped register header and shipped
 * driver objects, read in full */
#define TPU_LDI_X_RISC_SADR                          0x3002f0 /* established */
#define TPU_LDI_X_RISC_SADR_X_RISC_S_ADR_SHIFT       32 /* established */
#define TPU_LDI_X_RISC_SADR_X_RISC_S_ADR_MASK        0x1fffffffull
#define TPU_LDI_X_RISC_SADR_X_RISC_S_ADR_INPLACE (TPU_LDI_X_RISC_SADR_X_RISC_S_ADR_MASK << TPU_LDI_X_RISC_SADR_X_RISC_S_ADR_SHIFT)
#define TPU_LDI_X_RISC_SADR_S_PAR_FORCE_LSP_SHIFT    31 /* established */
#define TPU_LDI_X_RISC_SADR_S_PAR_FORCE_LSP_MASK     0x1ull
#define TPU_LDI_X_RISC_SADR_S_PAR_FORCE_LSP_INPLACE (TPU_LDI_X_RISC_SADR_S_PAR_FORCE_LSP_MASK << TPU_LDI_X_RISC_SADR_S_PAR_FORCE_LSP_SHIFT)
#define TPU_LDI_X_RISC_SADR_S_PAR_FORCE_I_SHIFT      30 /* established */
#define TPU_LDI_X_RISC_SADR_S_PAR_FORCE_I_MASK       0x1ull
#define TPU_LDI_X_RISC_SADR_S_PAR_FORCE_I_INPLACE (TPU_LDI_X_RISC_SADR_S_PAR_FORCE_I_MASK << TPU_LDI_X_RISC_SADR_S_PAR_FORCE_I_SHIFT)
#define TPU_LDI_X_RISC_SADR_S_READ_BACK_SHIFT        29 /* established */
#define TPU_LDI_X_RISC_SADR_S_READ_BACK_MASK         0x1ull
#define TPU_LDI_X_RISC_SADR_S_READ_BACK_INPLACE (TPU_LDI_X_RISC_SADR_S_READ_BACK_MASK << TPU_LDI_X_RISC_SADR_S_READ_BACK_SHIFT)
#define TPU_LDI_X_RISC_SADR_S_LOOP_BACK_SHIFT        28 /* established */
#define TPU_LDI_X_RISC_SADR_S_LOOP_BACK_MASK         0x1ull
#define TPU_LDI_X_RISC_SADR_S_LOOP_BACK_INPLACE (TPU_LDI_X_RISC_SADR_S_LOOP_BACK_MASK << TPU_LDI_X_RISC_SADR_S_LOOP_BACK_SHIFT)
#define TPU_LDI_X_RISC_SADR_S_IEE_SHIFT              20 /* established */
#define TPU_LDI_X_RISC_SADR_S_IEE_MASK               0x1ull
#define TPU_LDI_X_RISC_SADR_S_IEE_INPLACE (TPU_LDI_X_RISC_SADR_S_IEE_MASK << TPU_LDI_X_RISC_SADR_S_IEE_SHIFT)
#define TPU_LDI_X_RISC_SADR_S_PAR_FORCE_X_SHIFT      16 /* established */
#define TPU_LDI_X_RISC_SADR_S_PAR_FORCE_X_MASK       0xfull
#define TPU_LDI_X_RISC_SADR_S_PAR_FORCE_X_INPLACE (TPU_LDI_X_RISC_SADR_S_PAR_FORCE_X_MASK << TPU_LDI_X_RISC_SADR_S_PAR_FORCE_X_SHIFT)
#define TPU_LDI_X_RISC_SADR_S_X_PORT_OFF_SHIFT       0 /* established */
#define TPU_LDI_X_RISC_SADR_S_X_PORT_OFF_MASK        0xffffull
#define TPU_LDI_X_RISC_SADR_S_X_PORT_OFF_INPLACE (TPU_LDI_X_RISC_SADR_S_X_PORT_OFF_MASK << TPU_LDI_X_RISC_SADR_S_X_PORT_OFF_SHIFT)

/*
 * Sequencer register 3 (register address 95). Coefficient block size and two
 * jump codes.
 */
/* ldi_coef_bs: rw64, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_LDI_COEF_BS                              0x3002f8 /* established */
#define TPU_LDI_COEF_BS_S_BK_DMP_CODE_SHIFT          56 /* established */
#define TPU_LDI_COEF_BS_S_BK_DMP_CODE_MASK           0xffull
#define TPU_LDI_COEF_BS_S_BK_DMP_CODE_INPLACE (TPU_LDI_COEF_BS_S_BK_DMP_CODE_MASK << TPU_LDI_COEF_BS_S_BK_DMP_CODE_SHIFT)
#define TPU_LDI_COEF_BS_S_COEF_BS_2_SHIFT            32 /* established */
#define TPU_LDI_COEF_BS_S_COEF_BS_2_MASK             0x3fffffull
#define TPU_LDI_COEF_BS_S_COEF_BS_2_INPLACE (TPU_LDI_COEF_BS_S_COEF_BS_2_MASK << TPU_LDI_COEF_BS_S_COEF_BS_2_SHIFT)
#define TPU_LDI_COEF_BS_S_JUMP_CODE_7_SHIFT          22 /* established */
#define TPU_LDI_COEF_BS_S_JUMP_CODE_7_MASK           0xffull
#define TPU_LDI_COEF_BS_S_JUMP_CODE_7_INPLACE (TPU_LDI_COEF_BS_S_JUMP_CODE_7_MASK << TPU_LDI_COEF_BS_S_JUMP_CODE_7_SHIFT)
#define TPU_LDI_COEF_BS_S_COEF_BS_1_SHIFT            0 /* established */
#define TPU_LDI_COEF_BS_S_COEF_BS_1_MASK             0x3fffffull
#define TPU_LDI_COEF_BS_S_COEF_BS_1_INPLACE (TPU_LDI_COEF_BS_S_COEF_BS_1_MASK << TPU_LDI_COEF_BS_S_COEF_BS_1_SHIFT)

/*
 * Sequencer register 4 (register address 96). Coefficient incrementer.
 */
/* ldi_coef_inc: rw64, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_LDI_COEF_INC                             0x300300 /* established */
#define TPU_LDI_COEF_INC_S_COEF_INC_2_SHIFT          32 /* established */
#define TPU_LDI_COEF_INC_S_COEF_INC_2_MASK           0x1fffffffull
#define TPU_LDI_COEF_INC_S_COEF_INC_2_INPLACE (TPU_LDI_COEF_INC_S_COEF_INC_2_MASK << TPU_LDI_COEF_INC_S_COEF_INC_2_SHIFT)
#define TPU_LDI_COEF_INC_S_COEF_INC_1_SHIFT          0 /* established */
#define TPU_LDI_COEF_INC_S_COEF_INC_1_MASK           0x1fffffffull
#define TPU_LDI_COEF_INC_S_COEF_INC_1_INPLACE (TPU_LDI_COEF_INC_S_COEF_INC_1_MASK << TPU_LDI_COEF_INC_S_COEF_INC_1_SHIFT)

/*
 * Sequencer register 5 (register address 97). Coefficient initial value.
 */
/* ldi_coef_init: rw64, reset unknown; shipped register header and shipped
 * driver objects, read in full */
#define TPU_LDI_COEF_INIT                            0x300308 /* established */
#define TPU_LDI_COEF_INIT_S_COEF_INIT_2_SHIFT        32 /* established */
#define TPU_LDI_COEF_INIT_S_COEF_INIT_2_MASK         0x1fffffffull
#define TPU_LDI_COEF_INIT_S_COEF_INIT_2_INPLACE (TPU_LDI_COEF_INIT_S_COEF_INIT_2_MASK << TPU_LDI_COEF_INIT_S_COEF_INIT_2_SHIFT)
#define TPU_LDI_COEF_INIT_S_COEF_INIT_1_SHIFT        0 /* established */
#define TPU_LDI_COEF_INIT_S_COEF_INIT_1_MASK         0x1fffffffull
#define TPU_LDI_COEF_INIT_S_COEF_INIT_1_INPLACE (TPU_LDI_COEF_INIT_S_COEF_INIT_1_MASK << TPU_LDI_COEF_INIT_S_COEF_INIT_1_SHIFT)

/*
 * Sequencer register 6 (register address 98). Data block size.
 */
/* ldi_data_bs: rw64, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_LDI_DATA_BS                              0x300310 /* established */
#define TPU_LDI_DATA_BS_S_X_PEN_CODE_SHIFT           56 /* established */
#define TPU_LDI_DATA_BS_S_X_PEN_CODE_MASK            0xffull
#define TPU_LDI_DATA_BS_S_X_PEN_CODE_INPLACE (TPU_LDI_DATA_BS_S_X_PEN_CODE_MASK << TPU_LDI_DATA_BS_S_X_PEN_CODE_SHIFT)
#define TPU_LDI_DATA_BS_S_DATA_BS_2_SHIFT            32 /* established */
#define TPU_LDI_DATA_BS_S_DATA_BS_2_MASK             0x3fffffull
#define TPU_LDI_DATA_BS_S_DATA_BS_2_INPLACE (TPU_LDI_DATA_BS_S_DATA_BS_2_MASK << TPU_LDI_DATA_BS_S_DATA_BS_2_SHIFT)
#define TPU_LDI_DATA_BS_S_DATA_BS_1_SHIFT            0 /* established */
#define TPU_LDI_DATA_BS_S_DATA_BS_1_MASK             0x3fffffull
#define TPU_LDI_DATA_BS_S_DATA_BS_1_INPLACE (TPU_LDI_DATA_BS_S_DATA_BS_1_MASK << TPU_LDI_DATA_BS_S_DATA_BS_1_SHIFT)

/*
 * Sequencer register 7 (register address 99). Start address block incrementer.
 */
/* ldi_sa_blk_inc: rw64, reset unknown; shipped register header and shipped
 * driver objects, read in full */
#define TPU_LDI_SA_BLK_INC                           0x300318 /* established */
#define TPU_LDI_SA_BLK_INC_S_SA_BLK_INC_2_SHIFT      32 /* established */
#define TPU_LDI_SA_BLK_INC_S_SA_BLK_INC_2_MASK       0x1fffffffull
#define TPU_LDI_SA_BLK_INC_S_SA_BLK_INC_2_INPLACE (TPU_LDI_SA_BLK_INC_S_SA_BLK_INC_2_MASK << TPU_LDI_SA_BLK_INC_S_SA_BLK_INC_2_SHIFT)
#define TPU_LDI_SA_BLK_INC_S_SA_BLK_INC_1_SHIFT      0 /* established */
#define TPU_LDI_SA_BLK_INC_S_SA_BLK_INC_1_MASK       0x1fffffffull
#define TPU_LDI_SA_BLK_INC_S_SA_BLK_INC_1_INPLACE (TPU_LDI_SA_BLK_INC_S_SA_BLK_INC_1_MASK << TPU_LDI_SA_BLK_INC_S_SA_BLK_INC_1_SHIFT)

/*
 * Sequencer register 8 (register address 100). Start address block size.
 */
/* ldi_sa_blk_size: rw64, reset unknown; shipped register header and shipped
 * driver objects, read in full */
#define TPU_LDI_SA_BLK_SIZE                          0x300320 /* established */
#define TPU_LDI_SA_BLK_SIZE_S_SA_BLK_SIZE_2_SHIFT    32 /* established */
#define TPU_LDI_SA_BLK_SIZE_S_SA_BLK_SIZE_2_MASK     0x1fffffffull
#define TPU_LDI_SA_BLK_SIZE_S_SA_BLK_SIZE_2_INPLACE (TPU_LDI_SA_BLK_SIZE_S_SA_BLK_SIZE_2_MASK << TPU_LDI_SA_BLK_SIZE_S_SA_BLK_SIZE_2_SHIFT)
#define TPU_LDI_SA_BLK_SIZE_S_SA_BLK_SIZE_1_SHIFT    0 /* established */
#define TPU_LDI_SA_BLK_SIZE_S_SA_BLK_SIZE_1_MASK     0x1fffffffull
#define TPU_LDI_SA_BLK_SIZE_S_SA_BLK_SIZE_1_INPLACE (TPU_LDI_SA_BLK_SIZE_S_SA_BLK_SIZE_1_MASK << TPU_LDI_SA_BLK_SIZE_S_SA_BLK_SIZE_1_SHIFT)

/*
 * Sequencer register 9 (register address 101). Start address block initial
 * value.
 */
/* ldi_sa_blk_init: rw64, reset unknown; shipped register header and shipped
 * driver objects, read in full */
#define TPU_LDI_SA_BLK_INIT                          0x300328 /* established */
#define TPU_LDI_SA_BLK_INIT_S_SA_BLK_INIT_2_SHIFT    32 /* established */
#define TPU_LDI_SA_BLK_INIT_S_SA_BLK_INIT_2_MASK     0x1fffffffull
#define TPU_LDI_SA_BLK_INIT_S_SA_BLK_INIT_2_INPLACE (TPU_LDI_SA_BLK_INIT_S_SA_BLK_INIT_2_MASK << TPU_LDI_SA_BLK_INIT_S_SA_BLK_INIT_2_SHIFT)
#define TPU_LDI_SA_BLK_INIT_S_SA_BLK_INIT_1_SHIFT    0 /* established */
#define TPU_LDI_SA_BLK_INIT_S_SA_BLK_INIT_1_MASK     0x1fffffffull
#define TPU_LDI_SA_BLK_INIT_S_SA_BLK_INIT_1_INPLACE (TPU_LDI_SA_BLK_INIT_S_SA_BLK_INIT_1_MASK << TPU_LDI_SA_BLK_INIT_S_SA_BLK_INIT_1_SHIFT)

/*
 * Sequencer register 10 (register address 102). Status readback; the driver
 * reads it in every sequencer interrupt and returns it to the user. The header
 * defines one status layout beside register 15 and no layout of its own for
 * this register, so applying it here is a reading of the header; the driver
 * never tests a bit. Eight memories A to H carry two parity bits each.
 */
/* ldi_status: r64, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_LDI_STATUS                               0x300330 /* established */
#define TPU_LDI_STATUS_DIAG_SET_SHIFT                63 /* established */
#define TPU_LDI_STATUS_DIAG_SET_MASK                 0x1ull
#define TPU_LDI_STATUS_DIAG_SET_INPLACE (TPU_LDI_STATUS_DIAG_SET_MASK << TPU_LDI_STATUS_DIAG_SET_SHIFT)
#define TPU_LDI_STATUS_WRT_ERR_INST_SHIFT            60 /* established */
#define TPU_LDI_STATUS_WRT_ERR_INST_MASK             0x1ull
#define TPU_LDI_STATUS_WRT_ERR_INST_INPLACE (TPU_LDI_STATUS_WRT_ERR_INST_MASK << TPU_LDI_STATUS_WRT_ERR_INST_SHIFT)
#define TPU_LDI_STATUS_R_WARNING_SHIFT               59 /* established */
#define TPU_LDI_STATUS_R_WARNING_MASK                0x1ull
#define TPU_LDI_STATUS_R_WARNING_INPLACE (TPU_LDI_STATUS_R_WARNING_MASK << TPU_LDI_STATUS_R_WARNING_SHIFT)
#define TPU_LDI_STATUS_X_WARNING_SHIFT               58 /* established */
#define TPU_LDI_STATUS_X_WARNING_MASK                0x1ull
#define TPU_LDI_STATUS_X_WARNING_INPLACE (TPU_LDI_STATUS_X_WARNING_MASK << TPU_LDI_STATUS_X_WARNING_SHIFT)
#define TPU_LDI_STATUS_X_FIFO_OVERFLOW_SHIFT         57 /* established */
#define TPU_LDI_STATUS_X_FIFO_OVERFLOW_MASK          0x1ull
#define TPU_LDI_STATUS_X_FIFO_OVERFLOW_INPLACE (TPU_LDI_STATUS_X_FIFO_OVERFLOW_MASK << TPU_LDI_STATUS_X_FIFO_OVERFLOW_SHIFT)
#define TPU_LDI_STATUS_X_FIFO_UNDERFLOW_SHIFT        56 /* established */
#define TPU_LDI_STATUS_X_FIFO_UNDERFLOW_MASK         0x1ull
#define TPU_LDI_STATUS_X_FIFO_UNDERFLOW_INPLACE (TPU_LDI_STATUS_X_FIFO_UNDERFLOW_MASK << TPU_LDI_STATUS_X_FIFO_UNDERFLOW_SHIFT)
#define TPU_LDI_STATUS_R_FIFO_OVERFLOW_SHIFT         55 /* established */
#define TPU_LDI_STATUS_R_FIFO_OVERFLOW_MASK          0x1ull
#define TPU_LDI_STATUS_R_FIFO_OVERFLOW_INPLACE (TPU_LDI_STATUS_R_FIFO_OVERFLOW_MASK << TPU_LDI_STATUS_R_FIFO_OVERFLOW_SHIFT)
#define TPU_LDI_STATUS_R_FIFO_UNDERFLOW_SHIFT        54 /* established */
#define TPU_LDI_STATUS_R_FIFO_UNDERFLOW_MASK         0x1ull
#define TPU_LDI_STATUS_R_FIFO_UNDERFLOW_INPLACE (TPU_LDI_STATUS_R_FIFO_UNDERFLOW_MASK << TPU_LDI_STATUS_R_FIFO_UNDERFLOW_SHIFT)
#define TPU_LDI_STATUS_PC_OVERFLOW_SHIFT             53 /* established */
#define TPU_LDI_STATUS_PC_OVERFLOW_MASK              0x1ull
#define TPU_LDI_STATUS_PC_OVERFLOW_INPLACE (TPU_LDI_STATUS_PC_OVERFLOW_MASK << TPU_LDI_STATUS_PC_OVERFLOW_SHIFT)
#define TPU_LDI_STATUS_XMIT_PE_SHIFT                 49 /* established */
#define TPU_LDI_STATUS_XMIT_PE_MASK                  0xfull
#define TPU_LDI_STATUS_XMIT_PE_INPLACE (TPU_LDI_STATUS_XMIT_PE_MASK << TPU_LDI_STATUS_XMIT_PE_SHIFT)
#define TPU_LDI_STATUS_LSP_IN_PE_SHIFT               48 /* established */
#define TPU_LDI_STATUS_LSP_IN_PE_MASK                0x1ull
#define TPU_LDI_STATUS_LSP_IN_PE_INPLACE (TPU_LDI_STATUS_LSP_IN_PE_MASK << TPU_LDI_STATUS_LSP_IN_PE_SHIFT)
#define TPU_LDI_STATUS_RD_ERR_INST_SHIFT             47 /* established */
#define TPU_LDI_STATUS_RD_ERR_INST_MASK              0x1ull
#define TPU_LDI_STATUS_RD_ERR_INST_INPLACE (TPU_LDI_STATUS_RD_ERR_INST_MASK << TPU_LDI_STATUS_RD_ERR_INST_SHIFT)
#define TPU_LDI_STATUS_INST_PE_SHIFT                 46 /* established */
#define TPU_LDI_STATUS_INST_PE_MASK                  0x1ull
#define TPU_LDI_STATUS_INST_PE_INPLACE (TPU_LDI_STATUS_INST_PE_MASK << TPU_LDI_STATUS_INST_PE_SHIFT)
#define TPU_LDI_STATUS_R_ERR_SHIFT                   45 /* established */
#define TPU_LDI_STATUS_R_ERR_MASK                    0x1ull
#define TPU_LDI_STATUS_R_ERR_INPLACE (TPU_LDI_STATUS_R_ERR_MASK << TPU_LDI_STATUS_R_ERR_SHIFT)
#define TPU_LDI_STATUS_X_ERR_SHIFT                   44 /* established */
#define TPU_LDI_STATUS_X_ERR_MASK                    0x1ull
#define TPU_LDI_STATUS_X_ERR_INPLACE (TPU_LDI_STATUS_X_ERR_MASK << TPU_LDI_STATUS_X_ERR_SHIFT)
#define TPU_LDI_STATUS_FORCE_PE_SHIFT                43 /* established */
#define TPU_LDI_STATUS_FORCE_PE_MASK                 0x1ull
#define TPU_LDI_STATUS_FORCE_PE_INPLACE (TPU_LDI_STATUS_FORCE_PE_MASK << TPU_LDI_STATUS_FORCE_PE_SHIFT)
#define TPU_LDI_STATUS_DISABLE_PARITY_SHIFT          42 /* established */
#define TPU_LDI_STATUS_DISABLE_PARITY_MASK           0x1ull
#define TPU_LDI_STATUS_DISABLE_PARITY_INPLACE (TPU_LDI_STATUS_DISABLE_PARITY_MASK << TPU_LDI_STATUS_DISABLE_PARITY_SHIFT)
#define TPU_LDI_STATUS_CPF_DONE_SHIFT                41 /* established */
#define TPU_LDI_STATUS_CPF_DONE_MASK                 0x1ull
#define TPU_LDI_STATUS_CPF_DONE_INPLACE (TPU_LDI_STATUS_CPF_DONE_MASK << TPU_LDI_STATUS_CPF_DONE_SHIFT)
#define TPU_LDI_STATUS_BULK_MEM_DUMP_READY_SHIFT     40 /* established */
#define TPU_LDI_STATUS_BULK_MEM_DUMP_READY_MASK      0x1ull
#define TPU_LDI_STATUS_BULK_MEM_DUMP_READY_INPLACE (TPU_LDI_STATUS_BULK_MEM_DUMP_READY_MASK << TPU_LDI_STATUS_BULK_MEM_DUMP_READY_SHIFT)
#define TPU_LDI_STATUS_INPUT_OPCODE_ERR_SHIFT        39 /* established */
#define TPU_LDI_STATUS_INPUT_OPCODE_ERR_MASK         0x1ull
#define TPU_LDI_STATUS_INPUT_OPCODE_ERR_INPLACE (TPU_LDI_STATUS_INPUT_OPCODE_ERR_MASK << TPU_LDI_STATUS_INPUT_OPCODE_ERR_SHIFT)
#define TPU_LDI_STATUS_INPUT_IEEE_ERR_SHIFT          38 /* established */
#define TPU_LDI_STATUS_INPUT_IEEE_ERR_MASK           0x1ull
#define TPU_LDI_STATUS_INPUT_IEEE_ERR_INPLACE (TPU_LDI_STATUS_INPUT_IEEE_ERR_MASK << TPU_LDI_STATUS_INPUT_IEEE_ERR_SHIFT)
#define TPU_LDI_STATUS_INPUT_PE_SHIFT                37 /* established */
#define TPU_LDI_STATUS_INPUT_PE_MASK                 0x1ull
#define TPU_LDI_STATUS_INPUT_PE_INPLACE (TPU_LDI_STATUS_INPUT_PE_MASK << TPU_LDI_STATUS_INPUT_PE_SHIFT)
#define TPU_LDI_STATUS_U_MEM_ODD_PE_SHIFT            36 /* established */
#define TPU_LDI_STATUS_U_MEM_ODD_PE_MASK             0x1ull
#define TPU_LDI_STATUS_U_MEM_ODD_PE_INPLACE (TPU_LDI_STATUS_U_MEM_ODD_PE_MASK << TPU_LDI_STATUS_U_MEM_ODD_PE_SHIFT)
#define TPU_LDI_STATUS_MEM_A_UPPER_PE_SHIFT          35 /* established */
#define TPU_LDI_STATUS_MEM_A_UPPER_PE_MASK           0x1ull
#define TPU_LDI_STATUS_MEM_A_UPPER_PE_INPLACE (TPU_LDI_STATUS_MEM_A_UPPER_PE_MASK << TPU_LDI_STATUS_MEM_A_UPPER_PE_SHIFT)
#define TPU_LDI_STATUS_MEM_A_LOWER_PE_SHIFT          34 /* established */
#define TPU_LDI_STATUS_MEM_A_LOWER_PE_MASK           0x1ull
#define TPU_LDI_STATUS_MEM_A_LOWER_PE_INPLACE (TPU_LDI_STATUS_MEM_A_LOWER_PE_MASK << TPU_LDI_STATUS_MEM_A_LOWER_PE_SHIFT)
#define TPU_LDI_STATUS_MEM_B_UPPER_PE_SHIFT          33 /* established */
#define TPU_LDI_STATUS_MEM_B_UPPER_PE_MASK           0x1ull
#define TPU_LDI_STATUS_MEM_B_UPPER_PE_INPLACE (TPU_LDI_STATUS_MEM_B_UPPER_PE_MASK << TPU_LDI_STATUS_MEM_B_UPPER_PE_SHIFT)
#define TPU_LDI_STATUS_MEM_B_LOWER_PE_SHIFT          32 /* established */
#define TPU_LDI_STATUS_MEM_B_LOWER_PE_MASK           0x1ull
#define TPU_LDI_STATUS_MEM_B_LOWER_PE_INPLACE (TPU_LDI_STATUS_MEM_B_LOWER_PE_MASK << TPU_LDI_STATUS_MEM_B_LOWER_PE_SHIFT)
#define TPU_LDI_STATUS_MEM_C_UPPER_PE_SHIFT          31 /* established */
#define TPU_LDI_STATUS_MEM_C_UPPER_PE_MASK           0x1ull
#define TPU_LDI_STATUS_MEM_C_UPPER_PE_INPLACE (TPU_LDI_STATUS_MEM_C_UPPER_PE_MASK << TPU_LDI_STATUS_MEM_C_UPPER_PE_SHIFT)
#define TPU_LDI_STATUS_MEM_C_LOWER_PE_SHIFT          30 /* established */
#define TPU_LDI_STATUS_MEM_C_LOWER_PE_MASK           0x1ull
#define TPU_LDI_STATUS_MEM_C_LOWER_PE_INPLACE (TPU_LDI_STATUS_MEM_C_LOWER_PE_MASK << TPU_LDI_STATUS_MEM_C_LOWER_PE_SHIFT)
#define TPU_LDI_STATUS_MEM_D_UPPER_PE_SHIFT          29 /* established */
#define TPU_LDI_STATUS_MEM_D_UPPER_PE_MASK           0x1ull
#define TPU_LDI_STATUS_MEM_D_UPPER_PE_INPLACE (TPU_LDI_STATUS_MEM_D_UPPER_PE_MASK << TPU_LDI_STATUS_MEM_D_UPPER_PE_SHIFT)
#define TPU_LDI_STATUS_MEM_D_LOWER_PE_SHIFT          28 /* established */
#define TPU_LDI_STATUS_MEM_D_LOWER_PE_MASK           0x1ull
#define TPU_LDI_STATUS_MEM_D_LOWER_PE_INPLACE (TPU_LDI_STATUS_MEM_D_LOWER_PE_MASK << TPU_LDI_STATUS_MEM_D_LOWER_PE_SHIFT)
#define TPU_LDI_STATUS_MEM_E_UPPER_PE_SHIFT          27 /* established */
#define TPU_LDI_STATUS_MEM_E_UPPER_PE_MASK           0x1ull
#define TPU_LDI_STATUS_MEM_E_UPPER_PE_INPLACE (TPU_LDI_STATUS_MEM_E_UPPER_PE_MASK << TPU_LDI_STATUS_MEM_E_UPPER_PE_SHIFT)
#define TPU_LDI_STATUS_MEM_E_LOWER_PE_SHIFT          26 /* established */
#define TPU_LDI_STATUS_MEM_E_LOWER_PE_MASK           0x1ull
#define TPU_LDI_STATUS_MEM_E_LOWER_PE_INPLACE (TPU_LDI_STATUS_MEM_E_LOWER_PE_MASK << TPU_LDI_STATUS_MEM_E_LOWER_PE_SHIFT)
#define TPU_LDI_STATUS_MEM_F_UPPER_PE_SHIFT          25 /* established */
#define TPU_LDI_STATUS_MEM_F_UPPER_PE_MASK           0x1ull
#define TPU_LDI_STATUS_MEM_F_UPPER_PE_INPLACE (TPU_LDI_STATUS_MEM_F_UPPER_PE_MASK << TPU_LDI_STATUS_MEM_F_UPPER_PE_SHIFT)
#define TPU_LDI_STATUS_MEM_F_LOWER_PE_SHIFT          24 /* established */
#define TPU_LDI_STATUS_MEM_F_LOWER_PE_MASK           0x1ull
#define TPU_LDI_STATUS_MEM_F_LOWER_PE_INPLACE (TPU_LDI_STATUS_MEM_F_LOWER_PE_MASK << TPU_LDI_STATUS_MEM_F_LOWER_PE_SHIFT)
#define TPU_LDI_STATUS_MEM_G_UPPER_PE_SHIFT          23 /* established */
#define TPU_LDI_STATUS_MEM_G_UPPER_PE_MASK           0x1ull
#define TPU_LDI_STATUS_MEM_G_UPPER_PE_INPLACE (TPU_LDI_STATUS_MEM_G_UPPER_PE_MASK << TPU_LDI_STATUS_MEM_G_UPPER_PE_SHIFT)
#define TPU_LDI_STATUS_MEM_G_LOWER_PE_SHIFT          22 /* established */
#define TPU_LDI_STATUS_MEM_G_LOWER_PE_MASK           0x1ull
#define TPU_LDI_STATUS_MEM_G_LOWER_PE_INPLACE (TPU_LDI_STATUS_MEM_G_LOWER_PE_MASK << TPU_LDI_STATUS_MEM_G_LOWER_PE_SHIFT)
#define TPU_LDI_STATUS_MEM_H_UPPER_PE_SHIFT          21 /* established */
#define TPU_LDI_STATUS_MEM_H_UPPER_PE_MASK           0x1ull
#define TPU_LDI_STATUS_MEM_H_UPPER_PE_INPLACE (TPU_LDI_STATUS_MEM_H_UPPER_PE_MASK << TPU_LDI_STATUS_MEM_H_UPPER_PE_SHIFT)
#define TPU_LDI_STATUS_MEM_H_LOWER_PE_SHIFT          20 /* established */
#define TPU_LDI_STATUS_MEM_H_LOWER_PE_MASK           0x1ull
#define TPU_LDI_STATUS_MEM_H_LOWER_PE_INPLACE (TPU_LDI_STATUS_MEM_H_LOWER_PE_MASK << TPU_LDI_STATUS_MEM_H_LOWER_PE_SHIFT)
#define TPU_LDI_STATUS_FP_A_OVERFLOW_ERR_SHIFT       17 /* established */
#define TPU_LDI_STATUS_FP_A_OVERFLOW_ERR_MASK        0x7ull
#define TPU_LDI_STATUS_FP_A_OVERFLOW_ERR_INPLACE (TPU_LDI_STATUS_FP_A_OVERFLOW_ERR_MASK << TPU_LDI_STATUS_FP_A_OVERFLOW_ERR_SHIFT)
#define TPU_LDI_STATUS_FP_B_OVERFLOW_ERR_SHIFT       14 /* established */
#define TPU_LDI_STATUS_FP_B_OVERFLOW_ERR_MASK        0x7ull
#define TPU_LDI_STATUS_FP_B_OVERFLOW_ERR_INPLACE (TPU_LDI_STATUS_FP_B_OVERFLOW_ERR_MASK << TPU_LDI_STATUS_FP_B_OVERFLOW_ERR_SHIFT)
#define TPU_LDI_STATUS_FX_ADD_OVERFLOW_ERR_SHIFT     13 /* established */
#define TPU_LDI_STATUS_FX_ADD_OVERFLOW_ERR_MASK      0x1ull
#define TPU_LDI_STATUS_FX_ADD_OVERFLOW_ERR_INPLACE (TPU_LDI_STATUS_FX_ADD_OVERFLOW_ERR_MASK << TPU_LDI_STATUS_FX_ADD_OVERFLOW_ERR_SHIFT)
#define TPU_LDI_STATUS_PORT_1_OVERFLOW_ERR_SHIFT     12 /* established */
#define TPU_LDI_STATUS_PORT_1_OVERFLOW_ERR_MASK      0x1ull
#define TPU_LDI_STATUS_PORT_1_OVERFLOW_ERR_INPLACE (TPU_LDI_STATUS_PORT_1_OVERFLOW_ERR_MASK << TPU_LDI_STATUS_PORT_1_OVERFLOW_ERR_SHIFT)
#define TPU_LDI_STATUS_PORT_2_OVERFLOW_ERR_SHIFT     11 /* established */
#define TPU_LDI_STATUS_PORT_2_OVERFLOW_ERR_MASK      0x1ull
#define TPU_LDI_STATUS_PORT_2_OVERFLOW_ERR_INPLACE (TPU_LDI_STATUS_PORT_2_OVERFLOW_ERR_MASK << TPU_LDI_STATUS_PORT_2_OVERFLOW_ERR_SHIFT)
#define TPU_LDI_STATUS_SM_STATUS_SHIFT               0 /* established */
#define TPU_LDI_STATUS_SM_STATUS_MASK                0x7ffull
#define TPU_LDI_STATUS_SM_STATUS_INPLACE (TPU_LDI_STATUS_SM_STATUS_MASK << TPU_LDI_STATUS_SM_STATUS_SHIFT)

/*
 * Sequencer register 11 (register address 103). Receive sample initial value.
 */
/* ldi_samp_init: rw64, reset unknown; shipped register header and shipped
 * driver objects, read in full */
#define TPU_LDI_SAMP_INIT                            0x300338 /* established */
#define TPU_LDI_SAMP_INIT_R_SAMP_INIT_2_SHIFT        32 /* established */
#define TPU_LDI_SAMP_INIT_R_SAMP_INIT_2_MASK         0x1fffffffull
#define TPU_LDI_SAMP_INIT_R_SAMP_INIT_2_INPLACE (TPU_LDI_SAMP_INIT_R_SAMP_INIT_2_MASK << TPU_LDI_SAMP_INIT_R_SAMP_INIT_2_SHIFT)
#define TPU_LDI_SAMP_INIT_R_SAMP_INIT_1_SHIFT        0 /* established */
#define TPU_LDI_SAMP_INIT_R_SAMP_INIT_1_MASK         0x1fffffffull
#define TPU_LDI_SAMP_INIT_R_SAMP_INIT_1_INPLACE (TPU_LDI_SAMP_INIT_R_SAMP_INIT_1_MASK << TPU_LDI_SAMP_INIT_R_SAMP_INIT_1_SHIFT)

/*
 * Sequencer register 12 (register address 104). Receive vector initial
 * incrementer.
 */
/* ldi_vect_init_inc: rw64, reset unknown; shipped register header and shipped
 * driver objects, read in full */
#define TPU_LDI_VECT_INIT_INC                        0x300340 /* established */
#define TPU_LDI_VECT_INIT_INC_R_VECT_INIT_INC_2_SHIFT 32 /* established */
#define TPU_LDI_VECT_INIT_INC_R_VECT_INIT_INC_2_MASK 0x1fffffffull
#define TPU_LDI_VECT_INIT_INC_R_VECT_INIT_INC_2_INPLACE (TPU_LDI_VECT_INIT_INC_R_VECT_INIT_INC_2_MASK << TPU_LDI_VECT_INIT_INC_R_VECT_INIT_INC_2_SHIFT)
#define TPU_LDI_VECT_INIT_INC_R_VECT_INIT_INC_1_SHIFT 0 /* established */
#define TPU_LDI_VECT_INIT_INC_R_VECT_INIT_INC_1_MASK 0x1fffffffull
#define TPU_LDI_VECT_INIT_INC_R_VECT_INIT_INC_1_INPLACE (TPU_LDI_VECT_INIT_INC_R_VECT_INIT_INC_1_MASK << TPU_LDI_VECT_INIT_INC_R_VECT_INIT_INC_1_SHIFT)

/*
 * Sequencer register 13 (register address 105). Receive vector initial value.
 */
/* ldi_vect_init: rw64, reset unknown; shipped register header and shipped
 * driver objects, read in full */
#define TPU_LDI_VECT_INIT                            0x300348 /* established */
#define TPU_LDI_VECT_INIT_R_VECT_INIT_2_SHIFT        32 /* established */
#define TPU_LDI_VECT_INIT_R_VECT_INIT_2_MASK         0x1fffffffull
#define TPU_LDI_VECT_INIT_R_VECT_INIT_2_INPLACE (TPU_LDI_VECT_INIT_R_VECT_INIT_2_MASK << TPU_LDI_VECT_INIT_R_VECT_INIT_2_SHIFT)
#define TPU_LDI_VECT_INIT_R_VECT_INIT_1_SHIFT        0 /* established */
#define TPU_LDI_VECT_INIT_R_VECT_INIT_1_MASK         0x1fffffffull
#define TPU_LDI_VECT_INIT_R_VECT_INIT_1_INPLACE (TPU_LDI_VECT_INIT_R_VECT_INIT_1_MASK << TPU_LDI_VECT_INIT_R_VECT_INIT_1_SHIFT)

/*
 * Sequencer register 14 (register address 106). Receive vector incrementer.
 */
/* ldi_vect_inc: rw64, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_LDI_VECT_INC                             0x300350 /* established */
#define TPU_LDI_VECT_INC_R_VECT_INC_2_SHIFT          32 /* established */
#define TPU_LDI_VECT_INC_R_VECT_INC_2_MASK           0x1fffffffull
#define TPU_LDI_VECT_INC_R_VECT_INC_2_INPLACE (TPU_LDI_VECT_INC_R_VECT_INC_2_MASK << TPU_LDI_VECT_INC_R_VECT_INC_2_SHIFT)
#define TPU_LDI_VECT_INC_R_VECT_INC_1_SHIFT          0 /* established */
#define TPU_LDI_VECT_INC_R_VECT_INC_1_MASK           0x1fffffffull
#define TPU_LDI_VECT_INC_R_VECT_INC_1_INPLACE (TPU_LDI_VECT_INC_R_VECT_INC_1_MASK << TPU_LDI_VECT_INC_R_VECT_INC_1_SHIFT)

/*
 * Sequencer register 15 (register address 107). Error interrupt mask, cleared
 * by the driver; same layout as the status register. The header's mask for it
 * omits diag_set.
 */
/* ldi_error_mask: rw64, reset unknown; shipped register header and shipped
 * driver objects, read in full */
#define TPU_LDI_ERROR_MASK                           0x300358 /* established */
#define TPU_LDI_ERROR_MASK_DIAG_SET_SHIFT            63 /* established */
#define TPU_LDI_ERROR_MASK_DIAG_SET_MASK             0x1ull
#define TPU_LDI_ERROR_MASK_DIAG_SET_INPLACE (TPU_LDI_ERROR_MASK_DIAG_SET_MASK << TPU_LDI_ERROR_MASK_DIAG_SET_SHIFT)
#define TPU_LDI_ERROR_MASK_WRT_ERR_INST_SHIFT        60 /* established */
#define TPU_LDI_ERROR_MASK_WRT_ERR_INST_MASK         0x1ull
#define TPU_LDI_ERROR_MASK_WRT_ERR_INST_INPLACE (TPU_LDI_ERROR_MASK_WRT_ERR_INST_MASK << TPU_LDI_ERROR_MASK_WRT_ERR_INST_SHIFT)
#define TPU_LDI_ERROR_MASK_R_WARNING_SHIFT           59 /* established */
#define TPU_LDI_ERROR_MASK_R_WARNING_MASK            0x1ull
#define TPU_LDI_ERROR_MASK_R_WARNING_INPLACE (TPU_LDI_ERROR_MASK_R_WARNING_MASK << TPU_LDI_ERROR_MASK_R_WARNING_SHIFT)
#define TPU_LDI_ERROR_MASK_X_WARNING_SHIFT           58 /* established */
#define TPU_LDI_ERROR_MASK_X_WARNING_MASK            0x1ull
#define TPU_LDI_ERROR_MASK_X_WARNING_INPLACE (TPU_LDI_ERROR_MASK_X_WARNING_MASK << TPU_LDI_ERROR_MASK_X_WARNING_SHIFT)
#define TPU_LDI_ERROR_MASK_X_FIFO_OVERFLOW_SHIFT     57 /* established */
#define TPU_LDI_ERROR_MASK_X_FIFO_OVERFLOW_MASK      0x1ull
#define TPU_LDI_ERROR_MASK_X_FIFO_OVERFLOW_INPLACE (TPU_LDI_ERROR_MASK_X_FIFO_OVERFLOW_MASK << TPU_LDI_ERROR_MASK_X_FIFO_OVERFLOW_SHIFT)
#define TPU_LDI_ERROR_MASK_X_FIFO_UNDERFLOW_SHIFT    56 /* established */
#define TPU_LDI_ERROR_MASK_X_FIFO_UNDERFLOW_MASK     0x1ull
#define TPU_LDI_ERROR_MASK_X_FIFO_UNDERFLOW_INPLACE (TPU_LDI_ERROR_MASK_X_FIFO_UNDERFLOW_MASK << TPU_LDI_ERROR_MASK_X_FIFO_UNDERFLOW_SHIFT)
#define TPU_LDI_ERROR_MASK_R_FIFO_OVERFLOW_SHIFT     55 /* established */
#define TPU_LDI_ERROR_MASK_R_FIFO_OVERFLOW_MASK      0x1ull
#define TPU_LDI_ERROR_MASK_R_FIFO_OVERFLOW_INPLACE (TPU_LDI_ERROR_MASK_R_FIFO_OVERFLOW_MASK << TPU_LDI_ERROR_MASK_R_FIFO_OVERFLOW_SHIFT)
#define TPU_LDI_ERROR_MASK_R_FIFO_UNDERFLOW_SHIFT    54 /* established */
#define TPU_LDI_ERROR_MASK_R_FIFO_UNDERFLOW_MASK     0x1ull
#define TPU_LDI_ERROR_MASK_R_FIFO_UNDERFLOW_INPLACE (TPU_LDI_ERROR_MASK_R_FIFO_UNDERFLOW_MASK << TPU_LDI_ERROR_MASK_R_FIFO_UNDERFLOW_SHIFT)
#define TPU_LDI_ERROR_MASK_PC_OVERFLOW_SHIFT         53 /* established */
#define TPU_LDI_ERROR_MASK_PC_OVERFLOW_MASK          0x1ull
#define TPU_LDI_ERROR_MASK_PC_OVERFLOW_INPLACE (TPU_LDI_ERROR_MASK_PC_OVERFLOW_MASK << TPU_LDI_ERROR_MASK_PC_OVERFLOW_SHIFT)
#define TPU_LDI_ERROR_MASK_XMIT_PE_SHIFT             49 /* established */
#define TPU_LDI_ERROR_MASK_XMIT_PE_MASK              0xfull
#define TPU_LDI_ERROR_MASK_XMIT_PE_INPLACE (TPU_LDI_ERROR_MASK_XMIT_PE_MASK << TPU_LDI_ERROR_MASK_XMIT_PE_SHIFT)
#define TPU_LDI_ERROR_MASK_LSP_IN_PE_SHIFT           48 /* established */
#define TPU_LDI_ERROR_MASK_LSP_IN_PE_MASK            0x1ull
#define TPU_LDI_ERROR_MASK_LSP_IN_PE_INPLACE (TPU_LDI_ERROR_MASK_LSP_IN_PE_MASK << TPU_LDI_ERROR_MASK_LSP_IN_PE_SHIFT)
#define TPU_LDI_ERROR_MASK_RD_ERR_INST_SHIFT         47 /* established */
#define TPU_LDI_ERROR_MASK_RD_ERR_INST_MASK          0x1ull
#define TPU_LDI_ERROR_MASK_RD_ERR_INST_INPLACE (TPU_LDI_ERROR_MASK_RD_ERR_INST_MASK << TPU_LDI_ERROR_MASK_RD_ERR_INST_SHIFT)
#define TPU_LDI_ERROR_MASK_INST_PE_SHIFT             46 /* established */
#define TPU_LDI_ERROR_MASK_INST_PE_MASK              0x1ull
#define TPU_LDI_ERROR_MASK_INST_PE_INPLACE (TPU_LDI_ERROR_MASK_INST_PE_MASK << TPU_LDI_ERROR_MASK_INST_PE_SHIFT)
#define TPU_LDI_ERROR_MASK_R_ERR_SHIFT               45 /* established */
#define TPU_LDI_ERROR_MASK_R_ERR_MASK                0x1ull
#define TPU_LDI_ERROR_MASK_R_ERR_INPLACE (TPU_LDI_ERROR_MASK_R_ERR_MASK << TPU_LDI_ERROR_MASK_R_ERR_SHIFT)
#define TPU_LDI_ERROR_MASK_X_ERR_SHIFT               44 /* established */
#define TPU_LDI_ERROR_MASK_X_ERR_MASK                0x1ull
#define TPU_LDI_ERROR_MASK_X_ERR_INPLACE (TPU_LDI_ERROR_MASK_X_ERR_MASK << TPU_LDI_ERROR_MASK_X_ERR_SHIFT)
#define TPU_LDI_ERROR_MASK_FORCE_PE_SHIFT            43 /* established */
#define TPU_LDI_ERROR_MASK_FORCE_PE_MASK             0x1ull
#define TPU_LDI_ERROR_MASK_FORCE_PE_INPLACE (TPU_LDI_ERROR_MASK_FORCE_PE_MASK << TPU_LDI_ERROR_MASK_FORCE_PE_SHIFT)
#define TPU_LDI_ERROR_MASK_DISABLE_PARITY_SHIFT      42 /* established */
#define TPU_LDI_ERROR_MASK_DISABLE_PARITY_MASK       0x1ull
#define TPU_LDI_ERROR_MASK_DISABLE_PARITY_INPLACE (TPU_LDI_ERROR_MASK_DISABLE_PARITY_MASK << TPU_LDI_ERROR_MASK_DISABLE_PARITY_SHIFT)
#define TPU_LDI_ERROR_MASK_CPF_DONE_SHIFT            41 /* established */
#define TPU_LDI_ERROR_MASK_CPF_DONE_MASK             0x1ull
#define TPU_LDI_ERROR_MASK_CPF_DONE_INPLACE (TPU_LDI_ERROR_MASK_CPF_DONE_MASK << TPU_LDI_ERROR_MASK_CPF_DONE_SHIFT)
#define TPU_LDI_ERROR_MASK_BULK_MEM_DUMP_READY_SHIFT 40 /* established */
#define TPU_LDI_ERROR_MASK_BULK_MEM_DUMP_READY_MASK  0x1ull
#define TPU_LDI_ERROR_MASK_BULK_MEM_DUMP_READY_INPLACE (TPU_LDI_ERROR_MASK_BULK_MEM_DUMP_READY_MASK << TPU_LDI_ERROR_MASK_BULK_MEM_DUMP_READY_SHIFT)
#define TPU_LDI_ERROR_MASK_INPUT_OPCODE_ERR_SHIFT    39 /* established */
#define TPU_LDI_ERROR_MASK_INPUT_OPCODE_ERR_MASK     0x1ull
#define TPU_LDI_ERROR_MASK_INPUT_OPCODE_ERR_INPLACE (TPU_LDI_ERROR_MASK_INPUT_OPCODE_ERR_MASK << TPU_LDI_ERROR_MASK_INPUT_OPCODE_ERR_SHIFT)
#define TPU_LDI_ERROR_MASK_INPUT_IEEE_ERR_SHIFT      38 /* established */
#define TPU_LDI_ERROR_MASK_INPUT_IEEE_ERR_MASK       0x1ull
#define TPU_LDI_ERROR_MASK_INPUT_IEEE_ERR_INPLACE (TPU_LDI_ERROR_MASK_INPUT_IEEE_ERR_MASK << TPU_LDI_ERROR_MASK_INPUT_IEEE_ERR_SHIFT)
#define TPU_LDI_ERROR_MASK_INPUT_PE_SHIFT            37 /* established */
#define TPU_LDI_ERROR_MASK_INPUT_PE_MASK             0x1ull
#define TPU_LDI_ERROR_MASK_INPUT_PE_INPLACE (TPU_LDI_ERROR_MASK_INPUT_PE_MASK << TPU_LDI_ERROR_MASK_INPUT_PE_SHIFT)
#define TPU_LDI_ERROR_MASK_U_MEM_ODD_PE_SHIFT        36 /* established */
#define TPU_LDI_ERROR_MASK_U_MEM_ODD_PE_MASK         0x1ull
#define TPU_LDI_ERROR_MASK_U_MEM_ODD_PE_INPLACE (TPU_LDI_ERROR_MASK_U_MEM_ODD_PE_MASK << TPU_LDI_ERROR_MASK_U_MEM_ODD_PE_SHIFT)
#define TPU_LDI_ERROR_MASK_MEM_A_UPPER_PE_SHIFT      35 /* established */
#define TPU_LDI_ERROR_MASK_MEM_A_UPPER_PE_MASK       0x1ull
#define TPU_LDI_ERROR_MASK_MEM_A_UPPER_PE_INPLACE (TPU_LDI_ERROR_MASK_MEM_A_UPPER_PE_MASK << TPU_LDI_ERROR_MASK_MEM_A_UPPER_PE_SHIFT)
#define TPU_LDI_ERROR_MASK_MEM_A_LOWER_PE_SHIFT      34 /* established */
#define TPU_LDI_ERROR_MASK_MEM_A_LOWER_PE_MASK       0x1ull
#define TPU_LDI_ERROR_MASK_MEM_A_LOWER_PE_INPLACE (TPU_LDI_ERROR_MASK_MEM_A_LOWER_PE_MASK << TPU_LDI_ERROR_MASK_MEM_A_LOWER_PE_SHIFT)
#define TPU_LDI_ERROR_MASK_MEM_B_UPPER_PE_SHIFT      33 /* established */
#define TPU_LDI_ERROR_MASK_MEM_B_UPPER_PE_MASK       0x1ull
#define TPU_LDI_ERROR_MASK_MEM_B_UPPER_PE_INPLACE (TPU_LDI_ERROR_MASK_MEM_B_UPPER_PE_MASK << TPU_LDI_ERROR_MASK_MEM_B_UPPER_PE_SHIFT)
#define TPU_LDI_ERROR_MASK_MEM_B_LOWER_PE_SHIFT      32 /* established */
#define TPU_LDI_ERROR_MASK_MEM_B_LOWER_PE_MASK       0x1ull
#define TPU_LDI_ERROR_MASK_MEM_B_LOWER_PE_INPLACE (TPU_LDI_ERROR_MASK_MEM_B_LOWER_PE_MASK << TPU_LDI_ERROR_MASK_MEM_B_LOWER_PE_SHIFT)
#define TPU_LDI_ERROR_MASK_MEM_C_UPPER_PE_SHIFT      31 /* established */
#define TPU_LDI_ERROR_MASK_MEM_C_UPPER_PE_MASK       0x1ull
#define TPU_LDI_ERROR_MASK_MEM_C_UPPER_PE_INPLACE (TPU_LDI_ERROR_MASK_MEM_C_UPPER_PE_MASK << TPU_LDI_ERROR_MASK_MEM_C_UPPER_PE_SHIFT)
#define TPU_LDI_ERROR_MASK_MEM_C_LOWER_PE_SHIFT      30 /* established */
#define TPU_LDI_ERROR_MASK_MEM_C_LOWER_PE_MASK       0x1ull
#define TPU_LDI_ERROR_MASK_MEM_C_LOWER_PE_INPLACE (TPU_LDI_ERROR_MASK_MEM_C_LOWER_PE_MASK << TPU_LDI_ERROR_MASK_MEM_C_LOWER_PE_SHIFT)
#define TPU_LDI_ERROR_MASK_MEM_D_UPPER_PE_SHIFT      29 /* established */
#define TPU_LDI_ERROR_MASK_MEM_D_UPPER_PE_MASK       0x1ull
#define TPU_LDI_ERROR_MASK_MEM_D_UPPER_PE_INPLACE (TPU_LDI_ERROR_MASK_MEM_D_UPPER_PE_MASK << TPU_LDI_ERROR_MASK_MEM_D_UPPER_PE_SHIFT)
#define TPU_LDI_ERROR_MASK_MEM_D_LOWER_PE_SHIFT      28 /* established */
#define TPU_LDI_ERROR_MASK_MEM_D_LOWER_PE_MASK       0x1ull
#define TPU_LDI_ERROR_MASK_MEM_D_LOWER_PE_INPLACE (TPU_LDI_ERROR_MASK_MEM_D_LOWER_PE_MASK << TPU_LDI_ERROR_MASK_MEM_D_LOWER_PE_SHIFT)
#define TPU_LDI_ERROR_MASK_MEM_E_UPPER_PE_SHIFT      27 /* established */
#define TPU_LDI_ERROR_MASK_MEM_E_UPPER_PE_MASK       0x1ull
#define TPU_LDI_ERROR_MASK_MEM_E_UPPER_PE_INPLACE (TPU_LDI_ERROR_MASK_MEM_E_UPPER_PE_MASK << TPU_LDI_ERROR_MASK_MEM_E_UPPER_PE_SHIFT)
#define TPU_LDI_ERROR_MASK_MEM_E_LOWER_PE_SHIFT      26 /* established */
#define TPU_LDI_ERROR_MASK_MEM_E_LOWER_PE_MASK       0x1ull
#define TPU_LDI_ERROR_MASK_MEM_E_LOWER_PE_INPLACE (TPU_LDI_ERROR_MASK_MEM_E_LOWER_PE_MASK << TPU_LDI_ERROR_MASK_MEM_E_LOWER_PE_SHIFT)
#define TPU_LDI_ERROR_MASK_MEM_F_UPPER_PE_SHIFT      25 /* established */
#define TPU_LDI_ERROR_MASK_MEM_F_UPPER_PE_MASK       0x1ull
#define TPU_LDI_ERROR_MASK_MEM_F_UPPER_PE_INPLACE (TPU_LDI_ERROR_MASK_MEM_F_UPPER_PE_MASK << TPU_LDI_ERROR_MASK_MEM_F_UPPER_PE_SHIFT)
#define TPU_LDI_ERROR_MASK_MEM_F_LOWER_PE_SHIFT      24 /* established */
#define TPU_LDI_ERROR_MASK_MEM_F_LOWER_PE_MASK       0x1ull
#define TPU_LDI_ERROR_MASK_MEM_F_LOWER_PE_INPLACE (TPU_LDI_ERROR_MASK_MEM_F_LOWER_PE_MASK << TPU_LDI_ERROR_MASK_MEM_F_LOWER_PE_SHIFT)
#define TPU_LDI_ERROR_MASK_MEM_G_UPPER_PE_SHIFT      23 /* established */
#define TPU_LDI_ERROR_MASK_MEM_G_UPPER_PE_MASK       0x1ull
#define TPU_LDI_ERROR_MASK_MEM_G_UPPER_PE_INPLACE (TPU_LDI_ERROR_MASK_MEM_G_UPPER_PE_MASK << TPU_LDI_ERROR_MASK_MEM_G_UPPER_PE_SHIFT)
#define TPU_LDI_ERROR_MASK_MEM_G_LOWER_PE_SHIFT      22 /* established */
#define TPU_LDI_ERROR_MASK_MEM_G_LOWER_PE_MASK       0x1ull
#define TPU_LDI_ERROR_MASK_MEM_G_LOWER_PE_INPLACE (TPU_LDI_ERROR_MASK_MEM_G_LOWER_PE_MASK << TPU_LDI_ERROR_MASK_MEM_G_LOWER_PE_SHIFT)
#define TPU_LDI_ERROR_MASK_MEM_H_UPPER_PE_SHIFT      21 /* established */
#define TPU_LDI_ERROR_MASK_MEM_H_UPPER_PE_MASK       0x1ull
#define TPU_LDI_ERROR_MASK_MEM_H_UPPER_PE_INPLACE (TPU_LDI_ERROR_MASK_MEM_H_UPPER_PE_MASK << TPU_LDI_ERROR_MASK_MEM_H_UPPER_PE_SHIFT)
#define TPU_LDI_ERROR_MASK_MEM_H_LOWER_PE_SHIFT      20 /* established */
#define TPU_LDI_ERROR_MASK_MEM_H_LOWER_PE_MASK       0x1ull
#define TPU_LDI_ERROR_MASK_MEM_H_LOWER_PE_INPLACE (TPU_LDI_ERROR_MASK_MEM_H_LOWER_PE_MASK << TPU_LDI_ERROR_MASK_MEM_H_LOWER_PE_SHIFT)
#define TPU_LDI_ERROR_MASK_FP_A_OVERFLOW_ERR_SHIFT   17 /* established */
#define TPU_LDI_ERROR_MASK_FP_A_OVERFLOW_ERR_MASK    0x7ull
#define TPU_LDI_ERROR_MASK_FP_A_OVERFLOW_ERR_INPLACE (TPU_LDI_ERROR_MASK_FP_A_OVERFLOW_ERR_MASK << TPU_LDI_ERROR_MASK_FP_A_OVERFLOW_ERR_SHIFT)
#define TPU_LDI_ERROR_MASK_FP_B_OVERFLOW_ERR_SHIFT   14 /* established */
#define TPU_LDI_ERROR_MASK_FP_B_OVERFLOW_ERR_MASK    0x7ull
#define TPU_LDI_ERROR_MASK_FP_B_OVERFLOW_ERR_INPLACE (TPU_LDI_ERROR_MASK_FP_B_OVERFLOW_ERR_MASK << TPU_LDI_ERROR_MASK_FP_B_OVERFLOW_ERR_SHIFT)
#define TPU_LDI_ERROR_MASK_FX_ADD_OVERFLOW_ERR_SHIFT 13 /* established */
#define TPU_LDI_ERROR_MASK_FX_ADD_OVERFLOW_ERR_MASK  0x1ull
#define TPU_LDI_ERROR_MASK_FX_ADD_OVERFLOW_ERR_INPLACE (TPU_LDI_ERROR_MASK_FX_ADD_OVERFLOW_ERR_MASK << TPU_LDI_ERROR_MASK_FX_ADD_OVERFLOW_ERR_SHIFT)
#define TPU_LDI_ERROR_MASK_PORT_1_OVERFLOW_ERR_SHIFT 12 /* established */
#define TPU_LDI_ERROR_MASK_PORT_1_OVERFLOW_ERR_MASK  0x1ull
#define TPU_LDI_ERROR_MASK_PORT_1_OVERFLOW_ERR_INPLACE (TPU_LDI_ERROR_MASK_PORT_1_OVERFLOW_ERR_MASK << TPU_LDI_ERROR_MASK_PORT_1_OVERFLOW_ERR_SHIFT)
#define TPU_LDI_ERROR_MASK_PORT_2_OVERFLOW_ERR_SHIFT 11 /* established */
#define TPU_LDI_ERROR_MASK_PORT_2_OVERFLOW_ERR_MASK  0x1ull
#define TPU_LDI_ERROR_MASK_PORT_2_OVERFLOW_ERR_INPLACE (TPU_LDI_ERROR_MASK_PORT_2_OVERFLOW_ERR_MASK << TPU_LDI_ERROR_MASK_PORT_2_OVERFLOW_ERR_SHIFT)
#define TPU_LDI_ERROR_MASK_SM_STATUS_SHIFT           0 /* established */
#define TPU_LDI_ERROR_MASK_SM_STATUS_MASK            0x7ffull
#define TPU_LDI_ERROR_MASK_SM_STATUS_INPLACE (TPU_LDI_ERROR_MASK_SM_STATUS_MASK << TPU_LDI_ERROR_MASK_SM_STATUS_SHIFT)

/*
 * Sequencer register 16 (register address 108). Block size and jump-code bytes.
 */
/* ldi_lba_blk_size: rw64, reset unknown; shipped register header and shipped
 * driver objects, read in full */
#define TPU_LDI_LBA_BLK_SIZE                         0x300360 /* established */
#define TPU_LDI_LBA_BLK_SIZE_S_LBA_BLK_SIZE_SHIFT    48 /* established */
#define TPU_LDI_LBA_BLK_SIZE_S_LBA_BLK_SIZE_MASK     0xffffull
#define TPU_LDI_LBA_BLK_SIZE_S_LBA_BLK_SIZE_INPLACE (TPU_LDI_LBA_BLK_SIZE_S_LBA_BLK_SIZE_MASK << TPU_LDI_LBA_BLK_SIZE_S_LBA_BLK_SIZE_SHIFT)
#define TPU_LDI_LBA_BLK_SIZE_S_J_3_SHIFT             40 /* established */
#define TPU_LDI_LBA_BLK_SIZE_S_J_3_MASK              0xffull
#define TPU_LDI_LBA_BLK_SIZE_S_J_3_INPLACE (TPU_LDI_LBA_BLK_SIZE_S_J_3_MASK << TPU_LDI_LBA_BLK_SIZE_S_J_3_SHIFT)
#define TPU_LDI_LBA_BLK_SIZE_S_J_2_SHIFT             32 /* established */
#define TPU_LDI_LBA_BLK_SIZE_S_J_2_MASK              0xffull
#define TPU_LDI_LBA_BLK_SIZE_S_J_2_INPLACE (TPU_LDI_LBA_BLK_SIZE_S_J_2_MASK << TPU_LDI_LBA_BLK_SIZE_S_J_2_SHIFT)
#define TPU_LDI_LBA_BLK_SIZE_S_J_1_SHIFT             24 /* established */
#define TPU_LDI_LBA_BLK_SIZE_S_J_1_MASK              0xffull
#define TPU_LDI_LBA_BLK_SIZE_S_J_1_INPLACE (TPU_LDI_LBA_BLK_SIZE_S_J_1_MASK << TPU_LDI_LBA_BLK_SIZE_S_J_1_SHIFT)
#define TPU_LDI_LBA_BLK_SIZE_S_J_0_SHIFT             16 /* established */
#define TPU_LDI_LBA_BLK_SIZE_S_J_0_MASK              0xffull
#define TPU_LDI_LBA_BLK_SIZE_S_J_0_INPLACE (TPU_LDI_LBA_BLK_SIZE_S_J_0_MASK << TPU_LDI_LBA_BLK_SIZE_S_J_0_SHIFT)
#define TPU_LDI_LBA_BLK_SIZE_S_JUMP_CODE_3_SHIFT     8 /* established */
#define TPU_LDI_LBA_BLK_SIZE_S_JUMP_CODE_3_MASK      0xffull
#define TPU_LDI_LBA_BLK_SIZE_S_JUMP_CODE_3_INPLACE (TPU_LDI_LBA_BLK_SIZE_S_JUMP_CODE_3_MASK << TPU_LDI_LBA_BLK_SIZE_S_JUMP_CODE_3_SHIFT)
#define TPU_LDI_LBA_BLK_SIZE_S_JUMP_CODE_2_SHIFT     0 /* established */
#define TPU_LDI_LBA_BLK_SIZE_S_JUMP_CODE_2_MASK      0xffull
#define TPU_LDI_LBA_BLK_SIZE_S_JUMP_CODE_2_INPLACE (TPU_LDI_LBA_BLK_SIZE_S_JUMP_CODE_2_MASK << TPU_LDI_LBA_BLK_SIZE_S_JUMP_CODE_2_SHIFT)

/*
 * Sequencer register 17 (register address 109). Loop counter for the
 * instruction queue plus jump and branch controls.
 */
/* ldi_loop_cnt: rw64, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_LDI_LOOP_CNT                             0x300368 /* established */
#define TPU_LDI_LOOP_CNT_S_LOOP_CNT_SHIFT            32 /* established */
#define TPU_LDI_LOOP_CNT_S_LOOP_CNT_MASK             0xffffffffull
#define TPU_LDI_LOOP_CNT_S_LOOP_CNT_INPLACE (TPU_LDI_LOOP_CNT_S_LOOP_CNT_MASK << TPU_LDI_LOOP_CNT_S_LOOP_CNT_SHIFT)
#define TPU_LDI_LOOP_CNT_S_LOOP_SEL_1_SHIFT          31 /* established */
#define TPU_LDI_LOOP_CNT_S_LOOP_SEL_1_MASK           0x1ull
#define TPU_LDI_LOOP_CNT_S_LOOP_SEL_1_INPLACE (TPU_LDI_LOOP_CNT_S_LOOP_SEL_1_MASK << TPU_LDI_LOOP_CNT_S_LOOP_SEL_1_SHIFT)
#define TPU_LDI_LOOP_CNT_S_LOOP_SEL_2_SHIFT          30 /* established */
#define TPU_LDI_LOOP_CNT_S_LOOP_SEL_2_MASK           0x1ull
#define TPU_LDI_LOOP_CNT_S_LOOP_SEL_2_INPLACE (TPU_LDI_LOOP_CNT_S_LOOP_SEL_2_MASK << TPU_LDI_LOOP_CNT_S_LOOP_SEL_2_SHIFT)
#define TPU_LDI_LOOP_CNT_S_MANUAL_SHIFT              28 /* established */
#define TPU_LDI_LOOP_CNT_S_MANUAL_MASK               0x1ull
#define TPU_LDI_LOOP_CNT_S_MANUAL_INPLACE (TPU_LDI_LOOP_CNT_S_MANUAL_MASK << TPU_LDI_LOOP_CNT_S_MANUAL_SHIFT)
#define TPU_LDI_LOOP_CNT_S_JUMP_CODE_1_SHIFT         20 /* established */
#define TPU_LDI_LOOP_CNT_S_JUMP_CODE_1_MASK          0xffull
#define TPU_LDI_LOOP_CNT_S_JUMP_CODE_1_INPLACE (TPU_LDI_LOOP_CNT_S_JUMP_CODE_1_MASK << TPU_LDI_LOOP_CNT_S_JUMP_CODE_1_SHIFT)
#define TPU_LDI_LOOP_CNT_S_JUMP_CODE_0_SHIFT         12 /* established */
#define TPU_LDI_LOOP_CNT_S_JUMP_CODE_0_MASK          0xffull
#define TPU_LDI_LOOP_CNT_S_JUMP_CODE_0_INPLACE (TPU_LDI_LOOP_CNT_S_JUMP_CODE_0_MASK << TPU_LDI_LOOP_CNT_S_JUMP_CODE_0_SHIFT)
#define TPU_LDI_LOOP_CNT_S_B_BRANCH_ADDR_0_SHIFT     6 /* established */
#define TPU_LDI_LOOP_CNT_S_B_BRANCH_ADDR_0_MASK      0x3full
#define TPU_LDI_LOOP_CNT_S_B_BRANCH_ADDR_0_INPLACE (TPU_LDI_LOOP_CNT_S_B_BRANCH_ADDR_0_MASK << TPU_LDI_LOOP_CNT_S_B_BRANCH_ADDR_0_SHIFT)
#define TPU_LDI_LOOP_CNT_S_A_BRANCH_ADDR_0_SHIFT     0 /* established */
#define TPU_LDI_LOOP_CNT_S_A_BRANCH_ADDR_0_MASK      0x3full
#define TPU_LDI_LOOP_CNT_S_A_BRANCH_ADDR_0_INPLACE (TPU_LDI_LOOP_CNT_S_A_BRANCH_ADDR_0_MASK << TPU_LDI_LOOP_CNT_S_A_BRANCH_ADDR_0_SHIFT)

/*
 * Sequencer register 18 (register address 110). Diagnostic readback.
 */
/* ldi_diag_reg: r64, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_LDI_DIAG_REG                             0x300370 /* established */
#define TPU_LDI_DIAG_REG_VALUE_SHIFT                 0 /* established */
#define TPU_LDI_DIAG_REG_VALUE_MASK                  0xffffffffffffffffull
#define TPU_LDI_DIAG_REG_VALUE_INPLACE (TPU_LDI_DIAG_REG_VALUE_MASK << TPU_LDI_DIAG_REG_VALUE_SHIFT)

/*
 * Sequencer register 19 (register address 111). Timer and barrier source, read
 * in the barrier interrupt and returned to the user as the timer word. The
 * barrier status bits repeat the barrier bits of register 1 shifted down by 32.
 */
/* ldi_source: r64, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_LDI_SOURCE                               0x300378 /* established */
#define TPU_LDI_SOURCE_TIMER_SHIFT                   32 /* established */
#define TPU_LDI_SOURCE_TIMER_MASK                    0xffffffffull
#define TPU_LDI_SOURCE_TIMER_INPLACE (TPU_LDI_SOURCE_TIMER_MASK << TPU_LDI_SOURCE_TIMER_SHIFT)
#define TPU_LDI_SOURCE_IBAR_STAT_SHIFT               25 /* established */
#define TPU_LDI_SOURCE_IBAR_STAT_MASK                0x3full
#define TPU_LDI_SOURCE_IBAR_STAT_INPLACE (TPU_LDI_SOURCE_IBAR_STAT_MASK << TPU_LDI_SOURCE_IBAR_STAT_SHIFT)
#define TPU_LDI_SOURCE_PEND_HOLD_SRC_SHIFT           24 /* established */
#define TPU_LDI_SOURCE_PEND_HOLD_SRC_MASK            0x1ull
#define TPU_LDI_SOURCE_PEND_HOLD_SRC_INPLACE (TPU_LDI_SOURCE_PEND_HOLD_SRC_MASK << TPU_LDI_SOURCE_PEND_HOLD_SRC_SHIFT)
#define TPU_LDI_SOURCE_IBAR_WAIT_SRC_SHIFT           23 /* established */
#define TPU_LDI_SOURCE_IBAR_WAIT_SRC_MASK            0x1ull
#define TPU_LDI_SOURCE_IBAR_WAIT_SRC_INPLACE (TPU_LDI_SOURCE_IBAR_WAIT_SRC_MASK << TPU_LDI_SOURCE_IBAR_WAIT_SRC_SHIFT)
#define TPU_LDI_SOURCE_LSP_BARRIER_SRC_SHIFT         22 /* established */
#define TPU_LDI_SOURCE_LSP_BARRIER_SRC_MASK          0x1ull
#define TPU_LDI_SOURCE_LSP_BARRIER_SRC_INPLACE (TPU_LDI_SOURCE_LSP_BARRIER_SRC_MASK << TPU_LDI_SOURCE_LSP_BARRIER_SRC_SHIFT)
#define TPU_LDI_SOURCE_PEND_SRC_SHIFT                21 /* established */
#define TPU_LDI_SOURCE_PEND_SRC_MASK                 0x1ull
#define TPU_LDI_SOURCE_PEND_SRC_INPLACE (TPU_LDI_SOURCE_PEND_SRC_MASK << TPU_LDI_SOURCE_PEND_SRC_SHIFT)
#define TPU_LDI_SOURCE_RISC_SRC_SHIFT                20 /* established */
#define TPU_LDI_SOURCE_RISC_SRC_MASK                 0x1ull
#define TPU_LDI_SOURCE_RISC_SRC_INPLACE (TPU_LDI_SOURCE_RISC_SRC_MASK << TPU_LDI_SOURCE_RISC_SRC_SHIFT)
#define TPU_LDI_SOURCE_SINGLE_CYCLE_SRC_SHIFT        19 /* established */
#define TPU_LDI_SOURCE_SINGLE_CYCLE_SRC_MASK         0x1ull
#define TPU_LDI_SOURCE_SINGLE_CYCLE_SRC_INPLACE (TPU_LDI_SOURCE_SINGLE_CYCLE_SRC_MASK << TPU_LDI_SOURCE_SINGLE_CYCLE_SRC_SHIFT)
#define TPU_LDI_SOURCE_X_DONE_SRC_SHIFT              18 /* established */
#define TPU_LDI_SOURCE_X_DONE_SRC_MASK               0x1ull
#define TPU_LDI_SOURCE_X_DONE_SRC_INPLACE (TPU_LDI_SOURCE_X_DONE_SRC_MASK << TPU_LDI_SOURCE_X_DONE_SRC_SHIFT)
#define TPU_LDI_SOURCE_R_DONE_SRC_SHIFT              17 /* established */
#define TPU_LDI_SOURCE_R_DONE_SRC_MASK               0x1ull
#define TPU_LDI_SOURCE_R_DONE_SRC_INPLACE (TPU_LDI_SOURCE_R_DONE_SRC_MASK << TPU_LDI_SOURCE_R_DONE_SRC_SHIFT)
#define TPU_LDI_SOURCE_BARRIER_R_DONE_SHIFT          16 /* established */
#define TPU_LDI_SOURCE_BARRIER_R_DONE_MASK           0x1ull
#define TPU_LDI_SOURCE_BARRIER_R_DONE_INPLACE (TPU_LDI_SOURCE_BARRIER_R_DONE_MASK << TPU_LDI_SOURCE_BARRIER_R_DONE_SHIFT)
#define TPU_LDI_SOURCE_BARRIER_X_DONE_SHIFT          15 /* established */
#define TPU_LDI_SOURCE_BARRIER_X_DONE_MASK           0x1ull
#define TPU_LDI_SOURCE_BARRIER_X_DONE_INPLACE (TPU_LDI_SOURCE_BARRIER_X_DONE_MASK << TPU_LDI_SOURCE_BARRIER_X_DONE_SHIFT)
#define TPU_LDI_SOURCE_BARRIER_SINGLE_CYCLE_SHIFT    14 /* established */
#define TPU_LDI_SOURCE_BARRIER_SINGLE_CYCLE_MASK     0x1ull
#define TPU_LDI_SOURCE_BARRIER_SINGLE_CYCLE_INPLACE (TPU_LDI_SOURCE_BARRIER_SINGLE_CYCLE_MASK << TPU_LDI_SOURCE_BARRIER_SINGLE_CYCLE_SHIFT)
#define TPU_LDI_SOURCE_BARRIER_RISC_SHIFT            13 /* established */
#define TPU_LDI_SOURCE_BARRIER_RISC_MASK             0x1ull
#define TPU_LDI_SOURCE_BARRIER_RISC_INPLACE (TPU_LDI_SOURCE_BARRIER_RISC_MASK << TPU_LDI_SOURCE_BARRIER_RISC_SHIFT)
#define TPU_LDI_SOURCE_BARRIER_INTERRUPT_SHIFT       12 /* established */
#define TPU_LDI_SOURCE_BARRIER_INTERRUPT_MASK        0x1ull
#define TPU_LDI_SOURCE_BARRIER_INTERRUPT_INPLACE (TPU_LDI_SOURCE_BARRIER_INTERRUPT_MASK << TPU_LDI_SOURCE_BARRIER_INTERRUPT_SHIFT)
#define TPU_LDI_SOURCE_BARRIER_CLEAR_SELECT_SHIFT    11 /* established */
#define TPU_LDI_SOURCE_BARRIER_CLEAR_SELECT_MASK     0x1ull
#define TPU_LDI_SOURCE_BARRIER_CLEAR_SELECT_INPLACE (TPU_LDI_SOURCE_BARRIER_CLEAR_SELECT_MASK << TPU_LDI_SOURCE_BARRIER_CLEAR_SELECT_SHIFT)
#define TPU_LDI_SOURCE_BARRIER_CND_SELECT_SHIFT      10 /* established */
#define TPU_LDI_SOURCE_BARRIER_CND_SELECT_MASK       0x1ull
#define TPU_LDI_SOURCE_BARRIER_CND_SELECT_INPLACE (TPU_LDI_SOURCE_BARRIER_CND_SELECT_MASK << TPU_LDI_SOURCE_BARRIER_CND_SELECT_SHIFT)
#define TPU_LDI_SOURCE_BARRIER_LSP_SHIFT             8 /* established */
#define TPU_LDI_SOURCE_BARRIER_LSP_MASK              0x1ull
#define TPU_LDI_SOURCE_BARRIER_LSP_INPLACE (TPU_LDI_SOURCE_BARRIER_LSP_MASK << TPU_LDI_SOURCE_BARRIER_LSP_SHIFT)
#define TPU_LDI_SOURCE_BARRIER_STATUS_CODE_SHIFT     0 /* established */
#define TPU_LDI_SOURCE_BARRIER_STATUS_CODE_MASK      0xffull
#define TPU_LDI_SOURCE_BARRIER_STATUS_CODE_INPLACE (TPU_LDI_SOURCE_BARRIER_STATUS_CODE_MASK << TPU_LDI_SOURCE_BARRIER_STATUS_CODE_SHIFT)

/*
 * Sequencer registers 20 to 27 (register addresses 112 to 119): input pipe
 * start address and block size, eight buses. The header builds a value from a
 * byte address (shifted right by 3, so the unit is 8-byte words) and a block
 * size. Cleared by the driver.
 */
/* ldi_pipe_in_bus: rw64, reset unknown; shipped register header and shipped
 * driver objects, read in full */
#define TPU_LDI_PIPE_IN_BUS                          0x300380 /* established */
#define TPU_LDI_PIPE_IN_BUS_COUNT                    8
#define TPU_LDI_PIPE_IN_BUS_STRIDE                   8
#define TPU_LDI_PIPE_IN_BUS_START_ADDR_SHIFT         32 /* established */
#define TPU_LDI_PIPE_IN_BUS_START_ADDR_MASK          0x1fffffffull
#define TPU_LDI_PIPE_IN_BUS_START_ADDR_INPLACE (TPU_LDI_PIPE_IN_BUS_START_ADDR_MASK << TPU_LDI_PIPE_IN_BUS_START_ADDR_SHIFT)
#define TPU_LDI_PIPE_IN_BUS_BLK_SIZE_SHIFT           0 /* established */
#define TPU_LDI_PIPE_IN_BUS_BLK_SIZE_MASK            0x3fffffull
#define TPU_LDI_PIPE_IN_BUS_BLK_SIZE_INPLACE (TPU_LDI_PIPE_IN_BUS_BLK_SIZE_MASK << TPU_LDI_PIPE_IN_BUS_BLK_SIZE_SHIFT)

/*
 * Sequencer register 28 (register address 120). Receive block size and start
 * address (the header calls this register the receive block size).
 */
/* ldi_r_risc_sadr: rw64, reset unknown; shipped register header and shipped
 * driver objects, read in full */
#define TPU_LDI_R_RISC_SADR                          0x3003c0 /* established */
#define TPU_LDI_R_RISC_SADR_S_C_DONE_SHIFT           56 /* established */
#define TPU_LDI_R_RISC_SADR_S_C_DONE_MASK            0xffull
#define TPU_LDI_R_RISC_SADR_S_C_DONE_INPLACE (TPU_LDI_R_RISC_SADR_S_C_DONE_MASK << TPU_LDI_R_RISC_SADR_S_C_DONE_SHIFT)
#define TPU_LDI_R_RISC_SADR_S_BK_DMP_SHIFT           48 /* established */
#define TPU_LDI_R_RISC_SADR_S_BK_DMP_MASK            0xffull
#define TPU_LDI_R_RISC_SADR_S_BK_DMP_INPLACE (TPU_LDI_R_RISC_SADR_S_BK_DMP_MASK << TPU_LDI_R_RISC_SADR_S_BK_DMP_SHIFT)
#define TPU_LDI_R_RISC_SADR_S_RCV_BLK_SIZE_SHIFT     32 /* established */
#define TPU_LDI_R_RISC_SADR_S_RCV_BLK_SIZE_MASK      0xffffull
#define TPU_LDI_R_RISC_SADR_S_RCV_BLK_SIZE_INPLACE (TPU_LDI_R_RISC_SADR_S_RCV_BLK_SIZE_MASK << TPU_LDI_R_RISC_SADR_S_RCV_BLK_SIZE_SHIFT)
#define TPU_LDI_R_RISC_SADR_R_RISC_S_ADR_SHIFT       0 /* established */
#define TPU_LDI_R_RISC_SADR_R_RISC_S_ADR_MASK        0x1fffffffull
#define TPU_LDI_R_RISC_SADR_R_RISC_S_ADR_INPLACE (TPU_LDI_R_RISC_SADR_R_RISC_S_ADR_MASK << TPU_LDI_R_RISC_SADR_R_RISC_S_ADR_SHIFT)

/*
 * Sequencer register 29 (register address 121). Receive sample increment.
 */
/* ldi_samp_inc: rw64, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_LDI_SAMP_INC                             0x3003c8 /* established */
#define TPU_LDI_SAMP_INC_R_SAMP_INC_2_SHIFT          32 /* established */
#define TPU_LDI_SAMP_INC_R_SAMP_INC_2_MASK           0x1fffffffull
#define TPU_LDI_SAMP_INC_R_SAMP_INC_2_INPLACE (TPU_LDI_SAMP_INC_R_SAMP_INC_2_MASK << TPU_LDI_SAMP_INC_R_SAMP_INC_2_SHIFT)
#define TPU_LDI_SAMP_INC_R_SAMP_INC_1_SHIFT          0 /* established */
#define TPU_LDI_SAMP_INC_R_SAMP_INC_1_MASK           0x1fffffffull
#define TPU_LDI_SAMP_INC_R_SAMP_INC_1_INPLACE (TPU_LDI_SAMP_INC_R_SAMP_INC_1_MASK << TPU_LDI_SAMP_INC_R_SAMP_INC_1_SHIFT)

/*
 * Sequencer register 30 (register address 122). Receive output line size.
 */
/* ldi_o_line_size: rw64, reset unknown; shipped register header and shipped
 * driver objects, read in full */
#define TPU_LDI_O_LINE_SIZE                          0x3003d0 /* established */
#define TPU_LDI_O_LINE_SIZE_R_O_LINE_SIZE_2_SHIFT    32 /* established */
#define TPU_LDI_O_LINE_SIZE_R_O_LINE_SIZE_2_MASK     0x1fffffffull
#define TPU_LDI_O_LINE_SIZE_R_O_LINE_SIZE_2_INPLACE (TPU_LDI_O_LINE_SIZE_R_O_LINE_SIZE_2_MASK << TPU_LDI_O_LINE_SIZE_R_O_LINE_SIZE_2_SHIFT)
#define TPU_LDI_O_LINE_SIZE_R_O_LINE_SIZE_1_SHIFT    0 /* established */
#define TPU_LDI_O_LINE_SIZE_R_O_LINE_SIZE_1_MASK     0x1fffffffull
#define TPU_LDI_O_LINE_SIZE_R_O_LINE_SIZE_1_INPLACE (TPU_LDI_O_LINE_SIZE_R_O_LINE_SIZE_1_MASK << TPU_LDI_O_LINE_SIZE_R_O_LINE_SIZE_1_SHIFT)

/*
 * Sequencer register 31 (register address 123). Port offsets, warning masks and
 * host barrier controls. The driver writes host_barrier_disable at attach and
 * before each run; the other fields are the header's.
 */
/* ldi_i_mask: rw64, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_LDI_I_MASK                               0x3003d8 /* established */
#define TPU_LDI_I_MASK_S_R_PORT_OFF_SHIFT            48 /* established */
#define TPU_LDI_I_MASK_S_R_PORT_OFF_MASK             0xffffull
#define TPU_LDI_I_MASK_S_R_PORT_OFF_INPLACE (TPU_LDI_I_MASK_S_R_PORT_OFF_MASK << TPU_LDI_I_MASK_S_R_PORT_OFF_SHIFT)
#define TPU_LDI_I_MASK_S_ANGLE_MEM_SHIFT             47 /* established */
#define TPU_LDI_I_MASK_S_ANGLE_MEM_MASK              0x1ull
#define TPU_LDI_I_MASK_S_ANGLE_MEM_INPLACE (TPU_LDI_I_MASK_S_ANGLE_MEM_MASK << TPU_LDI_I_MASK_S_ANGLE_MEM_SHIFT)
#define TPU_LDI_I_MASK_S_PAR_FORCE_R_SHIFT           43 /* established */
#define TPU_LDI_I_MASK_S_PAR_FORCE_R_MASK            0xfull
#define TPU_LDI_I_MASK_S_PAR_FORCE_R_INPLACE (TPU_LDI_I_MASK_S_PAR_FORCE_R_MASK << TPU_LDI_I_MASK_S_PAR_FORCE_R_SHIFT)
#define TPU_LDI_I_MASK_S_R_WRN_MSK_SHIFT             42 /* established */
#define TPU_LDI_I_MASK_S_R_WRN_MSK_MASK              0x1ull
#define TPU_LDI_I_MASK_S_R_WRN_MSK_INPLACE (TPU_LDI_I_MASK_S_R_WRN_MSK_MASK << TPU_LDI_I_MASK_S_R_WRN_MSK_SHIFT)
#define TPU_LDI_I_MASK_S_X_WRN_MSK_SHIFT             41 /* established */
#define TPU_LDI_I_MASK_S_X_WRN_MSK_MASK              0x1ull
#define TPU_LDI_I_MASK_S_X_WRN_MSK_INPLACE (TPU_LDI_I_MASK_S_X_WRN_MSK_MASK << TPU_LDI_I_MASK_S_X_WRN_MSK_SHIFT)
#define TPU_LDI_I_MASK_S_HOST_BARRIER_PEND_SHIFT     39 /* established */
#define TPU_LDI_I_MASK_S_HOST_BARRIER_PEND_MASK      0x1ull
#define TPU_LDI_I_MASK_S_HOST_BARRIER_PEND_INPLACE (TPU_LDI_I_MASK_S_HOST_BARRIER_PEND_MASK << TPU_LDI_I_MASK_S_HOST_BARRIER_PEND_SHIFT)
#define TPU_LDI_I_MASK_S_HOST_BARRIER_DISABLE_SHIFT  38 /* established */
#define TPU_LDI_I_MASK_S_HOST_BARRIER_DISABLE_MASK   0x1ull
#define TPU_LDI_I_MASK_S_HOST_BARRIER_DISABLE_INPLACE (TPU_LDI_I_MASK_S_HOST_BARRIER_DISABLE_MASK << TPU_LDI_I_MASK_S_HOST_BARRIER_DISABLE_SHIFT)
#define TPU_LDI_I_MASK_S_HOST_BARRIER_LOGIC_CND_SHIFT 37 /* established */
#define TPU_LDI_I_MASK_S_HOST_BARRIER_LOGIC_CND_MASK 0x1ull
#define TPU_LDI_I_MASK_S_HOST_BARRIER_LOGIC_CND_INPLACE (TPU_LDI_I_MASK_S_HOST_BARRIER_LOGIC_CND_MASK << TPU_LDI_I_MASK_S_HOST_BARRIER_LOGIC_CND_SHIFT)
#define TPU_LDI_I_MASK_S_HOST_BARRIER_IBAR_WAIT_SHIFT 36 /* established */
#define TPU_LDI_I_MASK_S_HOST_BARRIER_IBAR_WAIT_MASK 0x1ull
#define TPU_LDI_I_MASK_S_HOST_BARRIER_IBAR_WAIT_INPLACE (TPU_LDI_I_MASK_S_HOST_BARRIER_IBAR_WAIT_MASK << TPU_LDI_I_MASK_S_HOST_BARRIER_IBAR_WAIT_SHIFT)
#define TPU_LDI_I_MASK_S_HOST_BARRIER_LSP_BARRIER_SHIFT 35 /* established */
#define TPU_LDI_I_MASK_S_HOST_BARRIER_LSP_BARRIER_MASK 0x1ull
#define TPU_LDI_I_MASK_S_HOST_BARRIER_LSP_BARRIER_INPLACE (TPU_LDI_I_MASK_S_HOST_BARRIER_LSP_BARRIER_MASK << TPU_LDI_I_MASK_S_HOST_BARRIER_LSP_BARRIER_SHIFT)
#define TPU_LDI_I_MASK_S_HOST_BARRIER_SINGLE_CYCLE_SHIFT 34 /* established */
#define TPU_LDI_I_MASK_S_HOST_BARRIER_SINGLE_CYCLE_MASK 0x1ull
#define TPU_LDI_I_MASK_S_HOST_BARRIER_SINGLE_CYCLE_INPLACE (TPU_LDI_I_MASK_S_HOST_BARRIER_SINGLE_CYCLE_MASK << TPU_LDI_I_MASK_S_HOST_BARRIER_SINGLE_CYCLE_SHIFT)
#define TPU_LDI_I_MASK_S_HOST_BARRIER_X_DONE_SHIFT   33 /* established */
#define TPU_LDI_I_MASK_S_HOST_BARRIER_X_DONE_MASK    0x1ull
#define TPU_LDI_I_MASK_S_HOST_BARRIER_X_DONE_INPLACE (TPU_LDI_I_MASK_S_HOST_BARRIER_X_DONE_MASK << TPU_LDI_I_MASK_S_HOST_BARRIER_X_DONE_SHIFT)
#define TPU_LDI_I_MASK_S_HOST_BARRIER_R_DONE_SHIFT   32 /* established */
#define TPU_LDI_I_MASK_S_HOST_BARRIER_R_DONE_MASK    0x1ull
#define TPU_LDI_I_MASK_S_HOST_BARRIER_R_DONE_INPLACE (TPU_LDI_I_MASK_S_HOST_BARRIER_R_DONE_MASK << TPU_LDI_I_MASK_S_HOST_BARRIER_R_DONE_SHIFT)
#define TPU_LDI_I_MASK_S_ADD_LINE_COUNT_SHIFT        0 /* established */
#define TPU_LDI_I_MASK_S_ADD_LINE_COUNT_MASK         0x1fffffffull
#define TPU_LDI_I_MASK_S_ADD_LINE_COUNT_INPLACE (TPU_LDI_I_MASK_S_ADD_LINE_COUNT_MASK << TPU_LDI_I_MASK_S_ADD_LINE_COUNT_SHIFT)

/*
 * Sequencer register 32 (register address 124). Flag register T. The driver
 * clears it and otherwise never writes it; same layout as the B flag.
 */
/* ldi_t_flag: rw64, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_LDI_T_FLAG                               0x3003e0 /* established */
#define TPU_LDI_T_FLAG_LSP_BP_RST_SHIFT              15 /* established */
#define TPU_LDI_T_FLAG_LSP_BP_RST_MASK               0x1ull
#define TPU_LDI_T_FLAG_LSP_BP_RST_INPLACE (TPU_LDI_T_FLAG_LSP_BP_RST_MASK << TPU_LDI_T_FLAG_LSP_BP_RST_SHIFT)
#define TPU_LDI_T_FLAG_JMP_RST_SHIFT                 14 /* established */
#define TPU_LDI_T_FLAG_JMP_RST_MASK                  0x1ull
#define TPU_LDI_T_FLAG_JMP_RST_INPLACE (TPU_LDI_T_FLAG_JMP_RST_MASK << TPU_LDI_T_FLAG_JMP_RST_SHIFT)
#define TPU_LDI_T_FLAG_C_ERR_STAT_CLEAR_SHIFT        13 /* established */
#define TPU_LDI_T_FLAG_C_ERR_STAT_CLEAR_MASK         0x1ull
#define TPU_LDI_T_FLAG_C_ERR_STAT_CLEAR_INPLACE (TPU_LDI_T_FLAG_C_ERR_STAT_CLEAR_MASK << TPU_LDI_T_FLAG_C_ERR_STAT_CLEAR_SHIFT)
#define TPU_LDI_T_FLAG_R_SYS_GO_SHIFT                12 /* established */
#define TPU_LDI_T_FLAG_R_SYS_GO_MASK                 0x1ull
#define TPU_LDI_T_FLAG_R_SYS_GO_INPLACE (TPU_LDI_T_FLAG_R_SYS_GO_MASK << TPU_LDI_T_FLAG_R_SYS_GO_SHIFT)
#define TPU_LDI_T_FLAG_RISC_BARRIER_SET_SHIFT        11 /* established */
#define TPU_LDI_T_FLAG_RISC_BARRIER_SET_MASK         0x1ull
#define TPU_LDI_T_FLAG_RISC_BARRIER_SET_INPLACE (TPU_LDI_T_FLAG_RISC_BARRIER_SET_MASK << TPU_LDI_T_FLAG_RISC_BARRIER_SET_SHIFT)
#define TPU_LDI_T_FLAG_CHAIN_GO_SHIFT                10 /* established */
#define TPU_LDI_T_FLAG_CHAIN_GO_MASK                 0x1ull
#define TPU_LDI_T_FLAG_CHAIN_GO_INPLACE (TPU_LDI_T_FLAG_CHAIN_GO_MASK << TPU_LDI_T_FLAG_CHAIN_GO_SHIFT)
#define TPU_LDI_T_FLAG_BOOT_SHIFT                    9 /* established */
#define TPU_LDI_T_FLAG_BOOT_MASK                     0x1ull
#define TPU_LDI_T_FLAG_BOOT_INPLACE (TPU_LDI_T_FLAG_BOOT_MASK << TPU_LDI_T_FLAG_BOOT_SHIFT)
#define TPU_LDI_T_FLAG_P_OVERRIDE_SHIFT              8 /* established */
#define TPU_LDI_T_FLAG_P_OVERRIDE_MASK               0x1ull
#define TPU_LDI_T_FLAG_P_OVERRIDE_INPLACE (TPU_LDI_T_FLAG_P_OVERRIDE_MASK << TPU_LDI_T_FLAG_P_OVERRIDE_SHIFT)
#define TPU_LDI_T_FLAG_DIAG_STAT_CLEAR_SHIFT         7 /* established */
#define TPU_LDI_T_FLAG_DIAG_STAT_CLEAR_MASK          0x1ull
#define TPU_LDI_T_FLAG_DIAG_STAT_CLEAR_INPLACE (TPU_LDI_T_FLAG_DIAG_STAT_CLEAR_MASK << TPU_LDI_T_FLAG_DIAG_STAT_CLEAR_SHIFT)
#define TPU_LDI_T_FLAG_ERR_STAT_CLEAR_SHIFT          6 /* established */
#define TPU_LDI_T_FLAG_ERR_STAT_CLEAR_MASK           0x1ull
#define TPU_LDI_T_FLAG_ERR_STAT_CLEAR_INPLACE (TPU_LDI_T_FLAG_ERR_STAT_CLEAR_MASK << TPU_LDI_T_FLAG_ERR_STAT_CLEAR_SHIFT)
#define TPU_LDI_T_FLAG_SYS_GO_SHIFT                  5 /* established */
#define TPU_LDI_T_FLAG_SYS_GO_MASK                   0x1ull
#define TPU_LDI_T_FLAG_SYS_GO_INPLACE (TPU_LDI_T_FLAG_SYS_GO_MASK << TPU_LDI_T_FLAG_SYS_GO_SHIFT)
#define TPU_LDI_T_FLAG_ADVANCE_ADR_SHIFT             4 /* established */
#define TPU_LDI_T_FLAG_ADVANCE_ADR_MASK              0x1ull
#define TPU_LDI_T_FLAG_ADVANCE_ADR_INPLACE (TPU_LDI_T_FLAG_ADVANCE_ADR_MASK << TPU_LDI_T_FLAG_ADVANCE_ADR_SHIFT)
#define TPU_LDI_T_FLAG_B_INTERRUPT_CLEAR_SHIFT       3 /* established */
#define TPU_LDI_T_FLAG_B_INTERRUPT_CLEAR_MASK        0x1ull
#define TPU_LDI_T_FLAG_B_INTERRUPT_CLEAR_INPLACE (TPU_LDI_T_FLAG_B_INTERRUPT_CLEAR_MASK << TPU_LDI_T_FLAG_B_INTERRUPT_CLEAR_SHIFT)
#define TPU_LDI_T_FLAG_P_RESET_SHIFT                 2 /* established */
#define TPU_LDI_T_FLAG_P_RESET_MASK                  0x1ull
#define TPU_LDI_T_FLAG_P_RESET_INPLACE (TPU_LDI_T_FLAG_P_RESET_MASK << TPU_LDI_T_FLAG_P_RESET_SHIFT)
#define TPU_LDI_T_FLAG_TIMER_STAT_CLEAR_SHIFT        1 /* established */
#define TPU_LDI_T_FLAG_TIMER_STAT_CLEAR_MASK         0x1ull
#define TPU_LDI_T_FLAG_TIMER_STAT_CLEAR_INPLACE (TPU_LDI_T_FLAG_TIMER_STAT_CLEAR_MASK << TPU_LDI_T_FLAG_TIMER_STAT_CLEAR_SHIFT)
#define TPU_LDI_T_FLAG_TIMER_START_SHIFT             0 /* established */
#define TPU_LDI_T_FLAG_TIMER_START_MASK              0x1ull
#define TPU_LDI_T_FLAG_TIMER_START_INPLACE (TPU_LDI_T_FLAG_TIMER_START_MASK << TPU_LDI_T_FLAG_TIMER_START_SHIFT)

/*
 * Sequencer register 33 (register address 125). Flag register B, the driver's
 * control register. Bits are strobes or levels written in sequence: attach
 * pulses sys_go then chain_go with p_override held; a run writes boot with
 * p_override and then boot, r_sys_go and 0; the interrupt handlers set and
 * clear one clear bit each (read-modify-write, set then toggle off).
 */
/* ldi_b_flag: rw64, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_LDI_B_FLAG                               0x3003e8 /* established */
#define TPU_LDI_B_FLAG_LSP_BP_RST_SHIFT              15 /* established */
#define TPU_LDI_B_FLAG_LSP_BP_RST_MASK               0x1ull
#define TPU_LDI_B_FLAG_LSP_BP_RST_INPLACE (TPU_LDI_B_FLAG_LSP_BP_RST_MASK << TPU_LDI_B_FLAG_LSP_BP_RST_SHIFT)
#define TPU_LDI_B_FLAG_JMP_RST_SHIFT                 14 /* established */
#define TPU_LDI_B_FLAG_JMP_RST_MASK                  0x1ull
#define TPU_LDI_B_FLAG_JMP_RST_INPLACE (TPU_LDI_B_FLAG_JMP_RST_MASK << TPU_LDI_B_FLAG_JMP_RST_SHIFT)
#define TPU_LDI_B_FLAG_C_ERR_STAT_CLEAR_SHIFT        13 /* established */
#define TPU_LDI_B_FLAG_C_ERR_STAT_CLEAR_MASK         0x1ull
#define TPU_LDI_B_FLAG_C_ERR_STAT_CLEAR_INPLACE (TPU_LDI_B_FLAG_C_ERR_STAT_CLEAR_MASK << TPU_LDI_B_FLAG_C_ERR_STAT_CLEAR_SHIFT)
#define TPU_LDI_B_FLAG_R_SYS_GO_SHIFT                12 /* established */
#define TPU_LDI_B_FLAG_R_SYS_GO_MASK                 0x1ull
#define TPU_LDI_B_FLAG_R_SYS_GO_INPLACE (TPU_LDI_B_FLAG_R_SYS_GO_MASK << TPU_LDI_B_FLAG_R_SYS_GO_SHIFT)
#define TPU_LDI_B_FLAG_RISC_BARRIER_SET_SHIFT        11 /* established */
#define TPU_LDI_B_FLAG_RISC_BARRIER_SET_MASK         0x1ull
#define TPU_LDI_B_FLAG_RISC_BARRIER_SET_INPLACE (TPU_LDI_B_FLAG_RISC_BARRIER_SET_MASK << TPU_LDI_B_FLAG_RISC_BARRIER_SET_SHIFT)
#define TPU_LDI_B_FLAG_CHAIN_GO_SHIFT                10 /* established */
#define TPU_LDI_B_FLAG_CHAIN_GO_MASK                 0x1ull
#define TPU_LDI_B_FLAG_CHAIN_GO_INPLACE (TPU_LDI_B_FLAG_CHAIN_GO_MASK << TPU_LDI_B_FLAG_CHAIN_GO_SHIFT)
#define TPU_LDI_B_FLAG_BOOT_SHIFT                    9 /* established */
#define TPU_LDI_B_FLAG_BOOT_MASK                     0x1ull
#define TPU_LDI_B_FLAG_BOOT_INPLACE (TPU_LDI_B_FLAG_BOOT_MASK << TPU_LDI_B_FLAG_BOOT_SHIFT)
#define TPU_LDI_B_FLAG_P_OVERRIDE_SHIFT              8 /* established */
#define TPU_LDI_B_FLAG_P_OVERRIDE_MASK               0x1ull
#define TPU_LDI_B_FLAG_P_OVERRIDE_INPLACE (TPU_LDI_B_FLAG_P_OVERRIDE_MASK << TPU_LDI_B_FLAG_P_OVERRIDE_SHIFT)
#define TPU_LDI_B_FLAG_DIAG_STAT_CLEAR_SHIFT         7 /* established */
#define TPU_LDI_B_FLAG_DIAG_STAT_CLEAR_MASK          0x1ull
#define TPU_LDI_B_FLAG_DIAG_STAT_CLEAR_INPLACE (TPU_LDI_B_FLAG_DIAG_STAT_CLEAR_MASK << TPU_LDI_B_FLAG_DIAG_STAT_CLEAR_SHIFT)
#define TPU_LDI_B_FLAG_ERR_STAT_CLEAR_SHIFT          6 /* established */
#define TPU_LDI_B_FLAG_ERR_STAT_CLEAR_MASK           0x1ull
#define TPU_LDI_B_FLAG_ERR_STAT_CLEAR_INPLACE (TPU_LDI_B_FLAG_ERR_STAT_CLEAR_MASK << TPU_LDI_B_FLAG_ERR_STAT_CLEAR_SHIFT)
#define TPU_LDI_B_FLAG_SYS_GO_SHIFT                  5 /* established */
#define TPU_LDI_B_FLAG_SYS_GO_MASK                   0x1ull
#define TPU_LDI_B_FLAG_SYS_GO_INPLACE (TPU_LDI_B_FLAG_SYS_GO_MASK << TPU_LDI_B_FLAG_SYS_GO_SHIFT)
#define TPU_LDI_B_FLAG_ADVANCE_ADR_SHIFT             4 /* established */
#define TPU_LDI_B_FLAG_ADVANCE_ADR_MASK              0x1ull
#define TPU_LDI_B_FLAG_ADVANCE_ADR_INPLACE (TPU_LDI_B_FLAG_ADVANCE_ADR_MASK << TPU_LDI_B_FLAG_ADVANCE_ADR_SHIFT)
#define TPU_LDI_B_FLAG_B_INTERRUPT_CLEAR_SHIFT       3 /* established */
#define TPU_LDI_B_FLAG_B_INTERRUPT_CLEAR_MASK        0x1ull
#define TPU_LDI_B_FLAG_B_INTERRUPT_CLEAR_INPLACE (TPU_LDI_B_FLAG_B_INTERRUPT_CLEAR_MASK << TPU_LDI_B_FLAG_B_INTERRUPT_CLEAR_SHIFT)
#define TPU_LDI_B_FLAG_P_RESET_SHIFT                 2 /* established */
#define TPU_LDI_B_FLAG_P_RESET_MASK                  0x1ull
#define TPU_LDI_B_FLAG_P_RESET_INPLACE (TPU_LDI_B_FLAG_P_RESET_MASK << TPU_LDI_B_FLAG_P_RESET_SHIFT)
#define TPU_LDI_B_FLAG_TIMER_STAT_CLEAR_SHIFT        1 /* established */
#define TPU_LDI_B_FLAG_TIMER_STAT_CLEAR_MASK         0x1ull
#define TPU_LDI_B_FLAG_TIMER_STAT_CLEAR_INPLACE (TPU_LDI_B_FLAG_TIMER_STAT_CLEAR_MASK << TPU_LDI_B_FLAG_TIMER_STAT_CLEAR_SHIFT)
#define TPU_LDI_B_FLAG_TIMER_START_SHIFT             0 /* established */
#define TPU_LDI_B_FLAG_TIMER_START_MASK              0x1ull
#define TPU_LDI_B_FLAG_TIMER_START_INPLACE (TPU_LDI_B_FLAG_TIMER_START_MASK << TPU_LDI_B_FLAG_TIMER_START_SHIFT)

/*
 * Sequencer register 34 (register address 126). Diagnostic compare. The driver
 * writes 0xdeadbeefcafefeed here at attach and before each run; the value is a
 * pattern, not a field layout.
 */
/* ldi_diag_part: rw64, reset unknown; shipped register header and shipped
 * driver objects, read in full */
#define TPU_LDI_DIAG_PART                            0x3003f0 /* established */
#define TPU_LDI_DIAG_PART_VALUE_SHIFT                0 /* established */
#define TPU_LDI_DIAG_PART_VALUE_MASK                 0xffffffffffffffffull
#define TPU_LDI_DIAG_PART_VALUE_INPLACE (TPU_LDI_DIAG_PART_VALUE_MASK << TPU_LDI_DIAG_PART_VALUE_SHIFT)

/*
 * Sequencer register 35 (register address 127). Jump condition masks.
 */
/* ldi_jmp_cnd: rw64, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_LDI_JMP_CND                              0x3003f8 /* established */
#define TPU_LDI_JMP_CND_S_J_7_SHIFT                  56 /* established */
#define TPU_LDI_JMP_CND_S_J_7_MASK                   0xffull
#define TPU_LDI_JMP_CND_S_J_7_INPLACE (TPU_LDI_JMP_CND_S_J_7_MASK << TPU_LDI_JMP_CND_S_J_7_SHIFT)
#define TPU_LDI_JMP_CND_S_J_6_SHIFT                  48 /* established */
#define TPU_LDI_JMP_CND_S_J_6_MASK                   0xffull
#define TPU_LDI_JMP_CND_S_J_6_INPLACE (TPU_LDI_JMP_CND_S_J_6_MASK << TPU_LDI_JMP_CND_S_J_6_SHIFT)
#define TPU_LDI_JMP_CND_S_J_5_SHIFT                  40 /* established */
#define TPU_LDI_JMP_CND_S_J_5_MASK                   0xffull
#define TPU_LDI_JMP_CND_S_J_5_INPLACE (TPU_LDI_JMP_CND_S_J_5_MASK << TPU_LDI_JMP_CND_S_J_5_SHIFT)
#define TPU_LDI_JMP_CND_S_J_4_SHIFT                  32 /* established */
#define TPU_LDI_JMP_CND_S_J_4_MASK                   0xffull
#define TPU_LDI_JMP_CND_S_J_4_INPLACE (TPU_LDI_JMP_CND_S_J_4_MASK << TPU_LDI_JMP_CND_S_J_4_SHIFT)
#define TPU_LDI_JMP_CND_S_JUMP_CODE_6_SHIFT          24 /* established */
#define TPU_LDI_JMP_CND_S_JUMP_CODE_6_MASK           0xffull
#define TPU_LDI_JMP_CND_S_JUMP_CODE_6_INPLACE (TPU_LDI_JMP_CND_S_JUMP_CODE_6_MASK << TPU_LDI_JMP_CND_S_JUMP_CODE_6_SHIFT)
#define TPU_LDI_JMP_CND_S_JUMP_CODE_5_SHIFT          16 /* established */
#define TPU_LDI_JMP_CND_S_JUMP_CODE_5_MASK           0xffull
#define TPU_LDI_JMP_CND_S_JUMP_CODE_5_INPLACE (TPU_LDI_JMP_CND_S_JUMP_CODE_5_MASK << TPU_LDI_JMP_CND_S_JUMP_CODE_5_SHIFT)
#define TPU_LDI_JMP_CND_S_JUMP_CODE_4_SHIFT          8 /* established */
#define TPU_LDI_JMP_CND_S_JUMP_CODE_4_MASK           0xffull
#define TPU_LDI_JMP_CND_S_JUMP_CODE_4_INPLACE (TPU_LDI_JMP_CND_S_JUMP_CODE_4_MASK << TPU_LDI_JMP_CND_S_JUMP_CODE_4_SHIFT)
#define TPU_LDI_JMP_CND_S_TIMER_CODE_SHIFT           0 /* established */
#define TPU_LDI_JMP_CND_S_TIMER_CODE_MASK            0xffull
#define TPU_LDI_JMP_CND_S_TIMER_CODE_INPLACE (TPU_LDI_JMP_CND_S_TIMER_CODE_MASK << TPU_LDI_JMP_CND_S_TIMER_CODE_SHIFT)

/*
 * Sequencer instruction memory: 64 instructions of two 64-bit words, upper word
 * first (element 2i is the upper word of instruction i, element 2i + 1 the
 * lower word); register addresses 128 to 255. Layout of the two words is the
 * LDI_INST_UPPER and LDI_INST_LOWER words below. The driver fills every
 * instruction with the barrier-wait instruction at attach and loads instruction
 * 0 with a bootstrap DMA before a run; reading instruction memory needs
 * read_back in the x_risc_sadr register and p_override in the B flag.
 */
/* ldi_inst: rw64, reset unknown; shipped register header and shipped driver
 * objects, read in full */
#define TPU_LDI_INST                                 0x300400 /* established */
#define TPU_LDI_INST_COUNT                           128
#define TPU_LDI_INST_STRIDE                          8

/*
 * Lower word of a sequencer instruction.
 */
/* word LDI_INST_LOWER: 64 bits; shipped register header (instruction word
 * macros) */
#define TPU_LDI_INST_LOWER_WIDTH                     64 /* established */
#define TPU_LDI_INST_LOWER_HOST_ADDR_SHIFT           32 /* established */
#define TPU_LDI_INST_LOWER_HOST_ADDR_MASK            0xffffffffull
#define TPU_LDI_INST_LOWER_HOST_ADDR_INPLACE (TPU_LDI_INST_LOWER_HOST_ADDR_MASK << TPU_LDI_INST_LOWER_HOST_ADDR_SHIFT)
#define TPU_LDI_INST_LOWER_BLOCK_SHIFT               0 /* established */
#define TPU_LDI_INST_LOWER_BLOCK_MASK                0xffffffffull
#define TPU_LDI_INST_LOWER_BLOCK_INPLACE (TPU_LDI_INST_LOWER_BLOCK_MASK << TPU_LDI_INST_LOWER_BLOCK_SHIFT)

/*
 * Upper word of a sequencer instruction; only bits 30:0 are defined (the header
 * masks the stored word with 0x7fffffff). The register-address field overlays
 * the low byte; instructions that carry an LSP opcode use its low 4 bits
 * instead (the header gives the opcode the same shift as the register address).
 */
/* word LDI_INST_UPPER: 64 bits; shipped register header (instruction word
 * macros); driver objects build exactly two instructions */
#define TPU_LDI_INST_UPPER_WIDTH                     64 /* established */
#define TPU_LDI_INST_UPPER_ICODE_SHIFT               27 /* established */
#define TPU_LDI_INST_UPPER_ICODE_MASK                0xfull
#define TPU_LDI_INST_UPPER_ICODE_INPLACE (TPU_LDI_INST_UPPER_ICODE_MASK << TPU_LDI_INST_UPPER_ICODE_SHIFT)
#define TPU_LDI_INST_UPPER_XSEL_SHIFT                25 /* established */
#define TPU_LDI_INST_UPPER_XSEL_MASK                 0x3ull
#define TPU_LDI_INST_UPPER_XSEL_INPLACE (TPU_LDI_INST_UPPER_XSEL_MASK << TPU_LDI_INST_UPPER_XSEL_SHIFT)
#define TPU_LDI_INST_UPPER_MASK_SHIFT                8 /* established */
#define TPU_LDI_INST_UPPER_MASK_MASK                 0x1ffffull
#define TPU_LDI_INST_UPPER_MASK_INPLACE (TPU_LDI_INST_UPPER_MASK_MASK << TPU_LDI_INST_UPPER_MASK_SHIFT)
#define TPU_LDI_INST_UPPER_REG_ADDR_SHIFT            0 /* established */
#define TPU_LDI_INST_UPPER_REG_ADDR_MASK             0xffull
#define TPU_LDI_INST_UPPER_REG_ADDR_INPLACE (TPU_LDI_INST_UPPER_REG_ADDR_MASK << TPU_LDI_INST_UPPER_REG_ADDR_SHIFT)

#define TPU_ATT_PAGE_16K                             0x0u /* established */
#define TPU_ATT_PAGE_16M                             0x5u /* established */
#define TPU_ATT_PAGE_1M                              0x3u /* established */
#define TPU_ATT_PAGE_256K                            0x2u /* established */
#define TPU_ATT_PAGE_256M                            0x7u /* established */
#define TPU_ATT_PAGE_4M                              0x4u /* established */
#define TPU_ATT_PAGE_64K                             0x1u /* established */
#define TPU_ATT_PAGE_64M                             0x6u /* established */
#define TPU_ATT_REGS_OFFSET                          0x80000u /* established */
#define TPU_ATT_SIZE                                 0x80u /* established */
#define TPU_DMA0_REGS_OFFSET                         0x100000u /* established */
#define TPU_DMA1_REGS_OFFSET                         0x200000u /* established */
#define TPU_ICODE_BARRIER_WAIT                       0xau /* established */
#define TPU_ICODE_BLOCK                              0x1u /* established */
#define TPU_ICODE_CPF                                0x2u /* established */
#define TPU_ICODE_C_WRITE                            0xbu /* established */
#define TPU_ICODE_DMA                                0x6u /* established */
#define TPU_ICODE_DMA_RESET                          0x8u /* established */
#define TPU_ICODE_I_DMA_CTR                          0xcu /* established */
#define TPU_ICODE_JUMP2                              0x3u /* established */
#define TPU_ICODE_JUMP3                              0x4u /* established */
#define TPU_ICODE_L_SREG                             0x5u /* established */
#define TPU_ICODE_MIS_CLK                            0x7u /* established */
#define TPU_ICODE_NOP                                0x9u /* established */
#define TPU_ICODE_OPCODE                             0x0u /* established */
#define TPU_ICODE_R_SEL                              0xeu /* established */
#define TPU_ICODE_TST                                0xfu /* established */
#define TPU_ICODE_X_SEL                              0xdu /* established */
#define TPU_IM_BIT_B_INTERRUPT                       0xcu /* established */
#define TPU_IM_BIT_CLEAR_SELECT                      0xbu /* established */
#define TPU_IM_BIT_CND_SELECT                        0xau /* established */
#define TPU_IM_BIT_LSP_ENABLE                        0x8u /* established */
#define TPU_IM_BIT_RISC                              0xdu /* established */
#define TPU_IM_BIT_R_DONE                            0x10u /* established */
#define TPU_IM_BIT_SINGLE_CYCLE                      0xeu /* established */
#define TPU_IM_BIT_X_DONE                            0xfu /* established */
#define TPU_INST_MEM_COUNT                           0x40u /* established */
#define TPU_LDI_BOOT_BLOCK                           0xa4u /* established */
#define TPU_LDI_BOOT_REG_ADDR                        0x5cu /* established */
#define TPU_LDI_REGS_OFFSET                          0x300000u /* established */
#define TPU_LSP_IO_LBA                               0x3u /* established */
#define TPU_LSP_IO_LCA                               0x1u /* established */
#define TPU_LSP_IO_LMA                               0x7u /* established */
#define TPU_LSP_IO_LRA                               0x5u /* established */
#define TPU_LSP_IO_LSA                               0x2u /* established */
#define TPU_LSP_IO_NOP                               0x0u /* established */
#define TPU_LSP_IO_PAR                               0x4u /* established */
#define TPU_LSP_IO_SBA                               0x9u /* established */
#define TPU_LSP_IO_SCA                               0x8u /* established */
#define TPU_LSP_IO_SMA                               0xau /* established */
#define TPU_LSP_IO_SRA                               0xbu /* established */
#define TPU_LSP_IO_SST                               0xfu /* established */
#define TPU_STATE_IDLE                               0x1u /* established */
#define TPU_WIDGET_MFGR_NUM                          0x24u /* established */
#define TPU_WIDGET_NIC                               0x5cu /* established */
#define TPU_WIDGET_PART_NUM                          0xc202u /* established */
#define TPU_XSEL_COEF                                0x1u /* established */
#define TPU_XSEL_DATA                                0x2u /* established */
#define TPU_XSEL_INST                                0x3u /* established */
#define TPU_XSEL_PIPE                                0x0u /* established */
#define TPU_XTK_REGS_OFFSET                          0x0u /* established */

#endif /* TPU_GEN_H */
