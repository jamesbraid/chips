/* generated from devices/pic/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 da4aa0808b3a5280359ea787cc4e0fc977d8e96251e3ad22fb37e8c826acc070 */
/* PIC (dual-head PCI-X bridge), Origin 3000 family */
/* Names are PIC_*; name source: imported-unchecked. */
#ifndef HW_PIC_REGS_H
#define HW_PIC_REGS_H

#include "hw/core/registerfields.h"

REG64(PIC_PCIBR_BRIDGE_PTR, 0x0) /* established */

REG64(PIC_BUS_ERR, 0x18) /* established */

REG64(PIC_SSRAM_SIZE, 0x20) /* established */

REG64(PIC_REQ_TIMEOUT, 0x28) /* established */

REG64(PIC_INTR_DST_TARGET_ID, 0x38) /* established */

REG64(PIC_CMDWORD_ERR, 0x40) /* established */

REG64(PIC_LLP_CFG, 0x48) /* established */

REG64(PIC_TFLUSH, 0x50) /* established */

REG64(PIC_LINKSIDE_ERR, 0x58) /* established */

REG64(PIC_RESP_ERR_BUF, 0x60) /* established */

REG64(PIC_RESP_ERR, 0x68) /* established */

REG64(PIC_LINKSIDE_ERR_ADDR, 0x78) /* established */

REG64(PIC_DIRMAP_WID, 0x80) /* established */

REG64(PIC_SSRAM_PARITY, 0x90) /* established */

REG64(PIC_ARBITRATION, 0xa0) /* established */

REG64(PIC_PARITY_ERR, 0xb0) /* established */

REG64(PIC_TIMEOUT, 0xc0) /* established */

REG64(PIC_TYPE1_CNTR, 0xc8) /* established */

REG64(PIC_PCI_BUS_ADDR, 0xd8) /* established */

REG64(PIC_INTR_STATUS, 0x100) /* established */

REG64(PIC_INTR_ENABLE, 0x108) /* established */

REG64(PIC_INTR_RESET, 0x110) /* established */

REG64(PIC_INTR_MODE, 0x118) /* established */

REG64(PIC_INTR_DEVICE, 0x120) /* established */

REG64(PIC_INTR_HOST_ERR, 0x128) /* established */

REG64(PIC_INTR_ADDR_VECT, 0x130) /* established */
#define PIC_INTR_ADDR_VECT_COUNT 8
#define PIC_INTR_ADDR_VECT_STRIDE 0x8

REG64(PIC_INTR_VIEW, 0x170) /* established */

REG64(PIC_INTR_MULTIPLE, 0x178) /* established */

REG64(PIC_FORCE_ALWAYS, 0x180) /* established */
#define PIC_FORCE_ALWAYS_COUNT 8
#define PIC_FORCE_ALWAYS_STRIDE 0x8

REG64(PIC_FORCE_INTR, 0x1c0) /* established */
#define PIC_FORCE_INTR_COUNT 8
#define PIC_FORCE_INTR_STRIDE 0x8

REG64(PIC_DEVICE, 0x200) /* established */
#define PIC_DEVICE_COUNT 4
#define PIC_DEVICE_STRIDE 0x8

REG64(PIC_WRB_FLUSH, 0x240) /* established */
#define PIC_WRB_FLUSH_COUNT 4
#define PIC_WRB_FLUSH_STRIDE 0x8

REG64(PIC_RRB, 0x280) /* established */
#define PIC_RRB_COUNT 2
#define PIC_RRB_STRIDE 0x8

REG64(PIC_RRB_STATUS, 0x290) /* established */

REG64(PIC_RRB_CLEAR, 0x298) /* established */

REG64(PIC_PCIX_BUS_ERR_ADDR, 0x600) /* established */

REG64(PIC_PCIX_BUS_ERR_ATTR, 0x608) /* established */

REG64(PIC_PCIX_BUS_ERR_DATA, 0x610) /* established */

REG64(PIC_PCIX_PIO_SPLIT_ADDR, 0x618) /* established */

REG64(PIC_PCIX_PIO_SPLIT_ATTR, 0x620) /* established */

REG64(PIC_PCIX_REQ_ERR_ATTR, 0x628) /* established */

REG64(PIC_PCIX_REQ_ERR_ADDR, 0x630) /* established */

REG64(PIC_INT_ATE, 0x10000) /* established */

REG64(PIC_ATTACH2, 0x18000) /* established */

REG64(PIC_ATTACH2_18800, 0x18800) /* established */

REG64(PIC_ATTACH2_19000, 0x19000) /* established */

REG64(PIC_EXT_ATE, 0x80000) /* established */

#define PIC_INTR_ADDR_VECT_B_10_0 0x7ffu /* inferred */
#define PIC_INTR_ADDR_VECT_B_7_0 0xffu /* inferred */
#define PIC_INTR_DST_TARGET_ID_V_A5A5 0xa5a5u /* inferred */
#define PIC_INTR_DST_TARGET_ID_V_A5A50000 0xa5a50000u /* inferred */
#define PIC_INT_ATE_B_10_0 0x7ffu /* inferred */
#define PIC_LINKSIDE_ERR_ADDR_V_BEEF 0xbeefu /* inferred */
#define PIC_PCIBR_BRIDGE_PTR_B_10_0 0x7ffu /* inferred */
#define PIC_PCIBR_BRIDGE_PTR_B_15_0 0xffffu /* inferred */
#define PIC_RRB_B_10_0 0x7ffu /* inferred */
#define PIC_SSRAM_SIZE_B_5_4 0x30u /* inferred */

#endif /* HW_PIC_REGS_H */
