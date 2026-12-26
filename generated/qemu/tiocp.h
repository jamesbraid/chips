/* generated from devices/tiocp/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 d6f6655bd6fb5a37f273137f74ba4d966a9ab7a5bf092b29d5f7b0e0d54bb78e */
/* TIOCP (PCI-X bridge, later family), as the Origin 3000 family Bridge driver
 * reaches it */
/* Names are TIOCP_*; name source: imported-unchecked. */
#ifndef HW_TIOCP_REGS_H
#define HW_TIOCP_REGS_H

#include "hw/core/registerfields.h"

REG64(TIOCP_ID, 0x0) /* established */

REG64(TIOCP_BUS_ERR, 0x18) /* established */

REG64(TIOCP_SSRAM_SIZE, 0x20) /* established */

REG64(TIOCP_REQ_TIMEOUT, 0x28) /* established */

REG64(TIOCP_INTR_DST_TARGET_ID, 0x38) /* established */

REG64(TIOCP_CMDWORD_ERR, 0x40) /* established */

REG64(TIOCP_TFLUSH, 0x50) /* established */

REG64(TIOCP_LINKSIDE_ERR, 0x58) /* established */

REG64(TIOCP_RESP_ERR_BUF, 0x60) /* established */

REG64(TIOCP_RESP_ERR_ADDR, 0x68) /* established */

REG64(TIOCP_LINKSIDE_ERR_ADDR, 0x78) /* established */

REG64(TIOCP_DIRMAP_DIROFF, 0x80) /* established */

REG64(TIOCP_SSRAM_PARITY, 0x90) /* established */

REG64(TIOCP_ARBITRATION, 0xa0) /* established */

REG64(TIOCP_PARITY_ERR, 0xb0) /* established */

REG64(TIOCP_TIMEOUT, 0xc0) /* established */

REG64(TIOCP_TYPE1_CNTR, 0xc8) /* established */

REG64(TIOCP_PCI_BUS_ADDR_ADDR, 0xd8) /* established */

REG64(TIOCP_INTR_STATUS, 0x100) /* established */

REG64(TIOCP_INTR_ENABLE, 0x108) /* established */

REG64(TIOCP_INTR_RESET, 0x110) /* established */

REG64(TIOCP_INTR_MODE, 0x118) /* established */

REG64(TIOCP_INTR_DEVICE, 0x120) /* established */

REG64(TIOCP_INTR_HOST_ERR, 0x128) /* established */

REG64(TIOCP_INTR_ADDR_VECT, 0x130) /* established */
#define TIOCP_INTR_ADDR_VECT_COUNT 8
#define TIOCP_INTR_ADDR_VECT_STRIDE 0x8

REG64(TIOCP_INTR_VIEW, 0x170) /* established */

REG64(TIOCP_INTR_MULTIPLE, 0x178) /* established */

REG64(TIOCP_FORCE_ALWAYS, 0x180) /* established */
#define TIOCP_FORCE_ALWAYS_COUNT 8
#define TIOCP_FORCE_ALWAYS_STRIDE 0x8

REG64(TIOCP_FORCE_INTR, 0x1c0) /* established */
#define TIOCP_FORCE_INTR_COUNT 8
#define TIOCP_FORCE_INTR_STRIDE 0x8

REG64(TIOCP_DEVICE, 0x200) /* established */
#define TIOCP_DEVICE_COUNT 4
#define TIOCP_DEVICE_STRIDE 0x8

REG64(TIOCP_WRB_FLUSH, 0x240) /* established */
#define TIOCP_WRB_FLUSH_COUNT 4
#define TIOCP_WRB_FLUSH_STRIDE 0x8

REG64(TIOCP_RRB, 0x280) /* established */
#define TIOCP_RRB_COUNT 2
#define TIOCP_RRB_STRIDE 0x8

REG64(TIOCP_RRB_STATUS, 0x290) /* established */

REG64(TIOCP_RRB_CLEAR, 0x298) /* established */

REG64(TIOCP_PCIX_BUS_ERR_ADDR, 0x600) /* established */

REG64(TIOCP_PCIX_BUS_ERR_ATTR, 0x608) /* established */

REG64(TIOCP_PCIX_BUS_ERR_DATA, 0x610) /* established */

REG64(TIOCP_PCIX_PIO_SPLIT_ADDR, 0x618) /* established */

REG64(TIOCP_PCIX_PIO_SPLIT_ATTR, 0x620) /* established */

REG64(TIOCP_PCIX_REQ_ERR_ATTR, 0x628) /* established */

REG64(TIOCP_PCIX_REQ_ERR_ADDR, 0x630) /* established */

REG64(TIOCP_INT_ATE, 0x10000) /* established */

REG64(TIOCP_EXT_ATE, 0x80000) /* established */

#define TIOCP_ID_B_10_0 0x7ffu /* inferred */
#define TIOCP_ID_B_15_0 0xffffu /* inferred */
#define TIOCP_INTR_ADDR_VECT_B_10_0 0x7ffu /* inferred */
#define TIOCP_INTR_ADDR_VECT_B_7_0 0xffu /* inferred */
#define TIOCP_INTR_DST_TARGET_ID_V_A5A5 0xa5a5u /* inferred */
#define TIOCP_INTR_DST_TARGET_ID_V_A5A50000 0xa5a50000u /* inferred */
#define TIOCP_INT_ATE_B_10_0 0x7ffu /* inferred */
#define TIOCP_LINKSIDE_ERR_ADDR_V_BEEF 0xbeefu /* inferred */
#define TIOCP_RRB_B_10_0 0x7ffu /* inferred */
#define TIOCP_SSRAM_SIZE_B_5_4 0x30u /* inferred */

#endif /* HW_TIOCP_REGS_H */
